#pragma once

#include "raylib.h"
#include <vector>

enum LaneType
{
    GRASS,
    ROAD,
    WATER,
};

struct Lane
{
    int z; // world position of the lane
    LaneType type;

    Lane(int zin, LaneType t) : z(zin), type(t) {}
};
