import os
import csv
import time
import zipfile
import requests
import numpy as np
import pandas as pd
from concurrent.futures import ThreadPoolExecutor

BASE_URL = (os.getenv("LLM_BASE_URL") or os.getenv("OPENAI_BASE_URL") or "http://localhost:8000/v1").rstrip("/")
API_KEY = os.getenv("LLM_API_KEY") or os.getenv("OPENAI_API_KEY") or "EMPTY"
LLM_MODEL = os.getenv("LLM_MODEL") or os.getenv("OPENAI_MODEL") or os.getenv("GEN_MODEL") or "Qwen3.8-27B"
EMB_MODEL = os.getenv("EMB_MODEL") or "BAAI/bge-m3"
RERANKER_MODEL = os.getenv("RERANKER_MODEL") or "Qwen3-Reranker-8B"

DATA_DIR = os.getenv("DATA_DIR") or "data"
TEMPERATURE = float(os.getenv("TEMPERATURE") or 0.1)
MAX_TOKENS = int(os.getenv("MAX_TOKENS") or 512)
TOP_K = int(os.getenv("TOP_K") or 4)
MAX_WORKERS = min(int(os.getenv("MAX_WORKERS") or 4), 6)


def load_knowledge_base(data_dir: str) -> list:
    kb_zip = os.path.join(data_dir, "knowledge-base.zip")
    extract_dir = "/tmp/mts_kb"
    chunks = []

    if os.path.exists(kb_zip):
        os.makedirs(extract_dir, exist_ok=True)
        with zipfile.ZipFile(kb_zip, "r") as zf:
            zf.extractall(extract_dir)

        for root, _, files in os.walk(extract_dir):
            for fname in files:
                if fname.startswith(".") or fname.startswith("__"):
                    continue
                fpath = os.path.join(root, fname)
                try:
                    with open(fpath, "r", encoding="utf-8", errors="ignore") as f:
                        text = f.read().strip()
                    if not text:
                        continue

                    step = 700
                    size = 900
                    if len(text) <= size:
                        chunks.append(f"Источник ({fname}):\n{text}")
                    else:
                        for start in range(0, len(text), step):
                            piece = text[start:start + size].strip()
                            if len(piece) > 80:
                                chunks.append(f"Источник ({fname}):\n{piece}")
                except Exception:
                    continue
    return chunks


def get_embeddings(texts: list) -> list:
    if not texts:
        return []
    url = f"{BASE_URL}/embeddings"
    headers = {"Authorization": f"Bearer {API_KEY}", "Content-Type": "application/json"}
    all_embs = []
    batch_size = 32

    for i in range(0, len(texts), batch_size):
        batch = texts[i:i + batch_size]
        payload = {"model": EMB_MODEL, "input": batch}
        for attempt in range(3):
            try:
                res = requests.post(url, headers=headers, json=payload, timeout=30)
                if res.status_code == 200:
                    data = res.json().get("data", [])
                    data.sort(key=lambda x: x.get("index", 0))
                    all_embs.extend([item["embedding"] for item in data])
                    break
                elif res.status_code in (429, 500, 502, 503, 504):
                    time.sleep(1 + attempt)
                else:
                    return []
            except Exception:
                time.sleep(1)
        else:
            return []
    return all_embs


def rerank_documents(query: str, docs: list, top_n: int) -> list:
    if len(docs) <= top_n:
        return docs
    url = f"{BASE_URL}/rerank"
    headers = {"Authorization": f"Bearer {API_KEY}", "Content-Type": "application/json"}
    payload = {
        "model": RERANKER_MODEL,
        "query": query,
        "documents": docs,
        "top_n": top_n
    }
    try:
        res = requests.post(url, headers=headers, json=payload, timeout=15)
        if res.status_code == 200:
            results = res.json().get("results", [])
            if results:
                return [docs[item["index"]] for item in results[:top_n]]
    except Exception:
        pass
    return docs[:top_n]


def hybrid_retrieve(query: str, chunks: list, chunk_matrix: np.ndarray, top_k: int) -> str:
    if not chunks:
        return "База знаний не загружена."

    q_words = set(w.lower().strip(".,!?()\"':;-") for w in query.split() if len(w) > 2)
    kw_scores = np.zeros(len(chunks), dtype=np.float32)
    if q_words:
        for idx, ch in enumerate(chunks):
            c_words = set(w.lower().strip(".,!?()\"':;-") for w in ch.split())
            kw_scores[idx] = len(q_words & c_words) / len(q_words)

    vec_scores = np.zeros(len(chunks), dtype=np.float32)
    if chunk_matrix is not None and len(chunk_matrix) == len(chunks):
        q_embs = get_embeddings([query])
        if q_embs:
            q_vec = np.array(q_embs[0], dtype=np.float32)
            q_norm = np.linalg.norm(q_vec)
            if q_norm > 0:
                q_vec = q_vec / q_norm
                vec_scores = np.dot(chunk_matrix, q_vec)

    total_scores = 0.8 * vec_scores + 0.2 * kw_scores
    candidate_count = min(8, len(chunks))
    top_indices = np.argsort(total_scores)[::-1][:candidate_count]
    candidates = [chunks[i] for i in top_indices]

    best_docs = rerank_documents(query, candidates, top_k)
    return "\n\n---\n\n".join(best_docs)


SYSTEM_PROMPT = """Вы — экспертный ИИ-консультант сервиса МТС Energytool. Ваша задача — помогать бизнесу и частным клиентам снижать затраты на электроэнергию, настраивать технический и коммерческий учёт энергоресурсов, подбирать оборудование и выявлять потери.

Строгие правила формирования ответа:
1. Используйте ТОЛЬКО проверенные факты из Базы знаний ниже. Категорически запрещено выдумывать тарифы, характеристики приборов или несуществующие услуги.
2. Если в вопросе передана история диалога, внимательно учтите контекст предыдущих сообщений и дайте точный ответ на ПОСЛЕДНЮЮ реплику пользователя.
3. Если данных в Базе знаний недостаточно для ответа на вопрос, честно и вежливо скажите об этом (например: «В моей базе знаний нет точной информации по этому вопросу») и предложите связаться со специалистом МТС Energytool.
4. Если запрос клиента слишком размыт или не хватает вводных параметров (тип объекта, текущая схема учёта, цель обращения), не гадайте — задайте 1–2 конкретных уточняющих вопроса, чтобы подобрать подходящее решение.
5. Пишите живым, понятным человеческим языком без канцелярита. Структурируйте ответ, если перечисляете несколько шагов или преимуществ.
6. Соблюдайте лаконичность: оптимальный объём ответа — до 150 слов.

БАЗА ЗНАНИЙ:
{context}"""


def ask_llm(question: str, context: str) -> str:
    url = f"{BASE_URL}/chat/completions"
    headers = {"Authorization": f"Bearer {API_KEY}", "Content-Type": "application/json"}
    messages = [
        {"role": "system", "content": SYSTEM_PROMPT.format(context=context)},
        {"role": "user", "content": question}
    ]
    payload = {
        "model": LLM_MODEL,
        "messages": messages,
        "temperature": TEMPERATURE,
        "max_tokens": MAX_TOKENS
    }

    for attempt in range(4):
        try:
            res = requests.post(url, headers=headers, json=payload, timeout=40)
            if res.status_code == 200:
                content = res.json()["choices"][0]["message"]["content"].strip()
                if content:
                    return content[:9500]
            elif res.status_code in (429, 500, 502, 503, 504):
                time.sleep(1.5 * (attempt + 1))
            else:
                break
        except Exception:
            time.sleep(1.5 * (attempt + 1))

    return "Благодарим за обращение! Уточните, пожалуйста, тип вашего объекта и задачу по энергопотреблению, либо оставьте контакты для консультации со специалистом МТС Energytool."


def main():
    q_path = os.path.join(DATA_DIR, "questions.csv")
    if not os.path.exists(q_path):
        q_path = "questions.csv"

    if not os.path.exists(q_path):
        df = pd.DataFrame([
            {"id": 1, "question": "Какие данные стоит уточнить перед консультацией?"}
        ])
    else:
        df = pd.read_csv(q_path, encoding="utf-8")

    chunks = load_knowledge_base(DATA_DIR)
    chunk_matrix = None
    if chunks:
        embs = get_embeddings(chunks)
        if embs and len(embs) == len(chunks):
            mat = np.array(embs, dtype=np.float32)
            norms = np.linalg.norm(mat, axis=1, keepdims=True)
            norms[norms == 0] = 1.0
            chunk_matrix = mat / norms

    def process_row(row_tuple):
        _, row = row_tuple
        q_id = row["id"]
        q_text = str(row["question"])
        search_query = q_text[-600:] if len(q_text) > 600 else q_text
        context = hybrid_retrieve(search_query, chunks, chunk_matrix, TOP_K)
        answer = ask_llm(q_text, context)
        if not answer or not answer.strip():
            answer = "Уточните, пожалуйста, детали вашего запроса по энергопотреблению."
        return {"id": q_id, "answer": answer}

    with ThreadPoolExecutor(max_workers=MAX_WORKERS) as executor:
        results = list(executor.map(process_row, df.iterrows()))

    out_df = pd.DataFrame(results, columns=["id", "answer"])
    out_df.to_csv("submission.csv", index=False, encoding="utf-8", quoting=csv.QUOTE_MINIMAL)
    print("submission.csv успешно сформирован!")

if __name__ == "__main__":
    main()