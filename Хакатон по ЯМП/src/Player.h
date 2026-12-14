#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#pragma once
#include <string>

struct Player
{
    std::string name;

    int knowledge = 0;
    int connections = 0;
    int freedom = 0;

    int kirillTrust = 0;
    int alinaTrust = 0;
    int maximTrust = 0;
    int gromovTrust = 0;

    bool knowsKirill = false;
    bool knowsAlina = false;

    bool discoveredLab = false;
};

#endif // PLAYER_H_INCLUDED
