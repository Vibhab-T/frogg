#include "EntityManager.h"
#include <algorithm>

EntityManager::EntityManager() {}

void EntityManager::update()
{
    // add entities from m_entitiesToAdd
    for (auto &entity : m_entitiesToAdd)
    {
        m_entities.push_back(entity);
        m_entityMap[entity->tag()].push_back(entity);
    }
    m_entitiesToAdd.clear();

    // remove dead entities
    removeDeadEntities(m_entities);
    for (auto &[tag, entVec] : m_entityMap)
    {
        removeDeadEntities(entVec);
    }
}

void EntityManager::removeDeadEntities(EntityVec &vec)
{
    vec.erase(
        std::remove_if(vec.begin(), vec.end(),
                       [](const std::shared_ptr<Entity> &e)
                       { return !e->isActive(); }),
        vec.end());
}

std::shared_ptr<Entity> EntityManager::addEntity(const std::string &tag)
{
    auto entity = std::shared_ptr<Entity>(new Entity(m_totalEntities++, tag));
    m_entitiesToAdd.push_back(entity);
    return entity;
}

const EntityVec &EntityManager::getEntities()
{
    return m_entities;
}

const EntityVec &EntityManager::getEntities(const std::string &tag)
{
    return m_entityMap[tag];
}