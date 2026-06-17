#pragma once

#include "Components.h"

#include <memory>
#include <string>

class Entity
{
    friend class EntityManager;

    bool m_active = true;
    size_t m_id = 0;
    std::string m_tag = "default";

    // private construction,. accessed by EntityManager Class
    Entity(size_t id, const std::string &tag) : m_id(id), m_tag(tag) {}

public:
    // components
    std::shared_ptr<CTransform> cTransform;
    std::shared_ptr<CModel> cModel;
    std::shared_ptr<CCollisionBox> cBBox;
    std::shared_ptr<CPlayerInput> cPlayerInput;
    std::shared_ptr<CObstacle> cObstacle;

    bool isActive() const { return m_active; }
    const std::string &tag() const { return m_tag; }
    size_t id() const { return m_id; }
    void destroy() { m_active = false; }
};