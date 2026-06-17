#pragma once

#include "raylib.h"
#include <memory>
#include <string>

class CTransform
{
public:
    Vector3 position = {0.0f, 0.0f, 0.0f};
    Vector3 velocity = {0.0f, 0.0f, 0.0f};

    CTransform(const Vector3 &p, const Vector3 &v) : position(p), velocity(v) {}
};

class CModel
{
public:
    Model model;

    CModel(const std::string &m) : model(LoadModel(m.c_str()))
    {
    }
};

class CCollisionBox
{
public:
    BoundingBox box = {0};
    Vector3 localHalfSize = {0.5f, 1.0f, 0.5f};

    CCollisionBox(const Vector3 &halfSize) : localHalfSize(halfSize) {}

    void update(const Vector3 &pos)
    {
        box.min = {pos.x - localHalfSize.x, pos.y, pos.z - localHalfSize.z};
        box.max = {pos.x + localHalfSize.x, pos.y + localHalfSize.y * 2.0f, pos.z + localHalfSize.z};
    }
};

class CPlayerInput
{
public:
    bool forward = false;
    bool backward = false;
    bool left = false;
    bool right = false;
    CPlayerInput() {}
};

class CObstacle
{
public:
    float speed;
    int8_t direction;
    CObstacle(float s, int8_t d) : speed(s), direction(d) {}
};
