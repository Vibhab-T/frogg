#pragma once

#include "EntityManager.h"
#include "raylib.h"
#include "raymath.h"
#include "World.h"
#include "GameState.h"

#include <cstdlib>

class Game
{
    EntityManager m_entities;

    std::shared_ptr<Entity> m_player;

    World m_world;

    GameState m_state = GameState::INTRO;

    int8_t m_menuSelection = 0; // 0 - 3,  levelselect, endless, settings, exit
    int8_t m_levelSelection = 0;

    std::string currLevel;

    int m_currFrame = 0;
    bool m_running = false;
    Camera3D m_camera = {};

    bool m_debug = false;

    void init(const std::string &configPath);
    void initLevel(const std::string &levelPath);
    void spawnPlayer();
    void spawnObstacles();
    void resetPlayer();

    // systems
    void sPlayerInput();
    void sMenuInput();

    void sPlayerMovement();
    void sObstacleMovement();

    void sCamera();

    void sCollision();

    void sRender();
    void renderGame();
    void renderMainMenu();
    void renderLevelSelect();

    void renderDebug();

public:
    Game(const std::string &configPath);
    void run();
};