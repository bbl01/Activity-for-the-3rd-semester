import json
import unittest
from pathlib import Path

TASKS_PATH = Path(__file__).resolve().parents[1] / "src" / "tasks.json"


class TaskCatalogTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tasks = json.loads(TASKS_PATH.read_text(encoding="utf-8"))

    def test_catalog_is_non_empty(self):
        self.assertGreater(len(self.tasks), 0)

    def test_task_ids_are_unique(self):
        ids = [task["id"] for task in self.tasks]
        self.assertEqual(len(ids), len(set(ids)))

    def test_required_fields_exist(self):
        required = {"id", "title", "level", "topics", "text", "hint", "grades"}
        for task in self.tasks:
            with self.subTest(task_id=task.get("id")):
                self.assertTrue(required.issubset(task.keys()))
                self.assertTrue(task["title"].strip())
                self.assertTrue(task["text"].strip())
                self.assertTrue(task["hint"].strip())

    def test_levels_and_grades_are_supported(self):
        allowed_levels = {"Easy", "Medium", "Hard"}
        allowed_grades = {"junior", "middle", "senior"}
        for task in self.tasks:
            self.assertIn(task["level"], allowed_levels)
            self.assertTrue(set(task["grades"]).issubset(allowed_grades))

    def test_tracks_are_supported(self):
        allowed_tracks = {"backend", "frontend", "mobile"}
        for task in self.tasks:
            tracks = task.get("tracks", "all")
            if tracks != "all":
                self.assertTrue(set(tracks).issubset(allowed_tracks))


if __name__ == "__main__":
    unittest.main()
