#include "World.h"
#include <cstdlib>

void World::update(std::uint32_t playerLane)
{
    currentLane = playerLane;

    // no need for generation when loading from file.
}

LaneType World::parseLaneType(const std::string &s)
{
    if (s == "GRASS")
        return LaneType::GRASS;
    if (s == "WATER")
        return LaneType::WATER;
    if (s == "ROAD")
        return LaneType::ROAD;

    return LaneType::GRASS; // for fallbacl
}

void World::render()
{
    for (auto &lane : lanes)
    {
        Color laneColor;

        switch (lane.type)
        {
        case LaneType::GRASS:
            laneColor = GREEN;
            break;
        case LaneType::WATER:
            laneColor = BLUE;
            break;
        case LaneType::ROAD:
            laneColor = GRAY;
            break;
        }

        for (int x = -50; x <= 50; x++)
        {
            DrawCube(
                Vector3{(float)(x), -1.0f, (float)(lane.z - 0.5)},
                1.0f, 1.0f, 1.0f,
                laneColor);
        }
    }
}

void World::loadLevel(const std::string &p)
{
    lanes.clear();

    std::ifstream file(p);

    if (!file.is_open())
    {
        std::cout << "Failed to open level: " << p << '\n';
        return;
    }
    std::string line;

    int32_t z = 0;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        lanes.emplace_back(z, parseLaneType(line));
        z++;
    }
}