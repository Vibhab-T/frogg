#include "Game.h"
#include "Lane.h"

Game::Game(const std::string &configPath)
{
    init(configPath);
}

void Game::init(const std::string &configPath)
{
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Why?");
    DisableCursor();
    SetTargetFPS(70);

    m_running = true;
    // camera
    m_camera.position = {10.0f, 10.0f, 10.0f};
    m_camera.target = {0.0f, 0.0f, 0.0f};
    m_camera.up = {0.0f, 1.0f, 0.0f};
    m_camera.fovy = 45.0f;
    m_camera.projection = CAMERA_PERSPECTIVE;

    SetExitKey(KEY_DELETE);
}

void Game::initLevel(const std::string &levelPath)
{
    // clear existing entities if any
    for (auto &e : m_entities.getEntities())
    {
        e->destroy();
    }
    m_entities.update();

    spawnPlayer();
    m_world.loadLevel(levelPath);
    spawnObstacles();
}

void Game::spawnPlayer()
{
    auto entity = m_entities.addEntity("player");
    entity->cTransform = std::make_shared<CTransform>(Vector3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, 0.0f});
    entity->cModel = std::make_shared<CModel>("assets/animal-cat.glb");
    entity->cPlayerInput = std::make_shared<CPlayerInput>();
    entity->cBBox = std::make_shared<CCollisionBox>(Vector3{0.4f, 0.8f, 0.4f});

    m_player = entity;
}

void Game::spawnObstacles()
{
    for (Lane &lane : m_world.lanes)
    {
        switch (lane.type)
        {
        case LaneType::ROAD:
            // two groups going opposite directions
            for (int8_t dir : {-1, 1})
            {
                int8_t count = rand() % 3 + 2;     // 2-4 cars per direction
                float speed = 3.0f + (rand() % 4); // 3 - 6 units per second

                for (size_t i = 0; i < count; i++)
                {
                    // spread em
                    float xPos = (float)(i * 20 - 30) + (rand() % 5 - 2);

                    auto car = m_entities.addEntity("car");
                    car->cTransform = std::make_shared<CTransform>(
                        Vector3{xPos, 0.0f, (float)lane.z},
                        Vector3{dir * speed, 0.0f, 0.0f});
                    car->cObstacle = std::make_shared<CObstacle>(speed, dir);
                    car->cModel = std::make_shared<CModel>("assets/ambulance.glb");
                    car->cBBox = std::make_shared<CCollisionBox>(Vector3{0.9f, 0.8f, 0.4f});
                }
            }
            break;
        case LaneType::WATER:
            int8_t dir = (rand() % 2) ? 1 : -1; // logs go the same direction per lane
            int8_t count = rand() % 2 + 2;      // 2 to 3 logs
            float speed = 1.5f + (rand() % 3);  // alik slow, 1.5 - 3.5 units/sec

            for (size_t i = 0; i < count; i++)
            {
                float xPos = (float)(i * 25 - 25) + (rand() % 5 - 2);

                auto log = m_entities.addEntity("log");
                log->cTransform = std::make_shared<CTransform>(Vector3{xPos, 0.0f, (float)lane.z},
                                                               Vector3{dir * speed, 0.0f, 0.0f});
                log->cObstacle = std::make_shared<CObstacle>(speed, dir);
                log->cModel = std::make_shared<CModel>("assets/debris-plate-a.glb");
                log->cBBox = std::make_shared<CCollisionBox>(Vector3{1.2f, 0.5f, 0.4f});
            }
        }
    }
}

void Game::resetPlayer()
{
    m_player->cTransform->position = {0.0f, 0.0f, 0.0f};
}

void Game::run()
{
    while (!WindowShouldClose() && m_running)
    {
        if (IsKeyPressed(KEY_F1))
            m_debug = !m_debug;

        switch (m_state)
        {
        case GameState::INTRO:
        case GameState::MAIN_MENU:
        case GameState::LEVEL_SELECT:
        case GameState::SETTINGS:
        case GameState::ENDLESS:
            sMenuInput();
            break;

        case GameState::PLAYING:

            m_entities.update();
            m_world.update((uint32_t)std::floor(m_player->cTransform->position.z));

            sPlayerInput();
            sPlayerMovement();
            sObstacleMovement();
            sCollision();
            sCamera();
            break;
        }

        sRender();

        m_currFrame++;
    }
    CloseWindow();
}

void Game::sPlayerInput()
{
    m_player->cPlayerInput->forward = IsKeyPressed(KEY_W);
    m_player->cPlayerInput->backward = IsKeyPressed(KEY_S);
    m_player->cPlayerInput->right = IsKeyPressed(KEY_A);
    m_player->cPlayerInput->left = IsKeyPressed(KEY_D);
}

void Game::sMenuInput()
{
    switch (m_state)
    {
    case GameState::INTRO:
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            m_state = GameState::MAIN_MENU;
        }
        break;
    }
    case GameState::MAIN_MENU:
    {
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))
            if (m_menuSelection > 0)
                m_menuSelection--;

        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
            if (m_menuSelection < 3)
                m_menuSelection++;

        if (IsKeyPressed(KEY_ENTER))
        {
            switch (m_menuSelection)
            {
            case 0:
                m_state = GameState::LEVEL_SELECT;
                break;

            case 1:
                m_state = GameState::ENDLESS;
                break;

            case 2:
                m_state = GameState::SETTINGS;
                break;

            case 3:
                m_running = false;
                break;
            }
        }
        break;
    }
    case GameState::LEVEL_SELECT:
    {
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))
        {
            if (m_levelSelection > 0)
                m_levelSelection--;
        }
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
        {
            if (m_levelSelection < 2)
                m_levelSelection++;
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            switch (m_levelSelection)
            {
            case 0:
                initLevel("level/one.cfigl");
                break;
            case 1:
                initLevel("level/two.cfigl");
                break;
            }

            m_state = GameState::PLAYING;
        }

        if (IsKeyPressed(KEY_ESCAPE))
        {
            m_state = GameState::MAIN_MENU;
        }
        break;
    }
    case GameState::SETTINGS:
    {
        if (IsKeyPressed(KEY_ESCAPE))
        {
            m_state = GameState::MAIN_MENU;
        }

        break;
    }
    default:
        break;
    }
}

void Game::sPlayerMovement()
{
    if (m_player->cPlayerInput->forward)
    {
        m_player->cTransform->position.z += 1.0f;
    }
    if (m_player->cPlayerInput->backward)
    {
        m_player->cTransform->position.z -= 1.0f;
    }
    if (m_player->cPlayerInput->left)
    {
        m_player->cTransform->position.x += 1.0f;
    }
    if (m_player->cPlayerInput->right)
    {
        m_player->cTransform->position.x -= 1.0f;
    }
}

void Game::sObstacleMovement()
{
    float dt = GetFrameTime();

    // will wrap around

    // once for car, once for log
    for (auto &e : m_entities.getEntities("car"))
    {
        e->cTransform->position.x += e->cTransform->velocity.x * dt;
        if (e->cTransform->position.x > 55.0f)
            e->cTransform->position.x = -55.0f;
        if (e->cTransform->position.x < -55.0f)
            e->cTransform->position.x = 55.0f;
        e->cBBox->update(e->cTransform->position);
    }

    for (auto &e : m_entities.getEntities("log"))
    {
        e->cTransform->position.x += e->cTransform->velocity.x * dt;
        if (e->cTransform->position.x > 55.0f)
            e->cTransform->position.x = -55.0f;
        if (e->cTransform->position.x < -55.0f)
            e->cTransform->position.x = 55.0f;
        e->cBBox->update(e->cTransform->position);
    }
}

void Game::sCollision()
{
    auto &playerPos = m_player->cTransform->position;
    m_player->cBBox->update(playerPos);

    // car hit, die
    for (auto &car : m_entities.getEntities("car"))
    {
        if (CheckCollisionBoxes(m_player->cBBox->box, car->cBBox->box))
        {
            resetPlayer();
            return;
        }
    }

    // log hit, ride
    bool onLog = false;
    for (auto &log : m_entities.getEntities("log"))
    {
        if (CheckCollisionBoxes(m_player->cBBox->box, log->cBBox->box))
        {
            playerPos.x += log->cTransform->velocity.x * GetFrameTime(); // moce the player according to the log's velocity
            onLog = true;
        }
    }

    // find the lane uunder
    LaneType currentLaneType = LaneType::GRASS; // jumping to assumptions
    for (auto &lane : m_world.lanes)
    {
        if ((int)std::round(playerPos.z) == lane.z)
        {
            currentLaneType = lane.type;
            break;
        }
    }

    // water, no log, die
    if (currentLaneType == LaneType::WATER && !onLog)
    {
        resetPlayer();
        return;
    }
}

void Game::sCamera()
{
    auto pos = m_player->cTransform->position;
    m_camera.target = pos;
    m_camera.position = {
        pos.x + 10.0f,
        pos.y + 10.0f,
        pos.z + 10.0f};
}
