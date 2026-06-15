#pragma once

#include <deque> //double ended queue
#include <cstdint>
#include <fstream>
#include <string>
#include <iostream>
#include "Lane.h"

class World
{
public:
    std::deque<Lane> lanes;

    std::uint8_t maxLanesAhead = 10;
    std::uint8_t maxLanesBehind = 10;

    std::uint32_t currentLane;

    void update(std::uint32_t playerLane);

    void render();

    static LaneType parseLaneType(const std::string &s);

    void loadLevel(const std::string &path);
};
