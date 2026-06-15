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
    spawnPlayer();
    m_world.loadLevel(levelPath);
}

void Game::spawnPlayer()
{
    auto entity = m_entities.addEntity("player");
    entity->cTransform = std::make_shared<CTransform>(Vector3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, 0.0f});
    entity->cModel = std::make_shared<CModel>("assets/animal-cat.glb");
    entity->cPlayerInput = std::make_shared<CPlayerInput>();

    m_player = entity;
}

void Game::run()
{
    while (!WindowShouldClose() && m_running)
    {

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
        {
            if (m_menuSelection > 0)
                m_menuSelection--;
        }
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
        {
            if (m_menuSelection < 3)
                m_menuSelection++;
        }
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
        m_player->cTransform->position.z = m_player->cTransform->position.z + 1.0f;
    }
    if (m_player->cPlayerInput->backward)
    {
        m_player->cTransform->position.z = m_player->cTransform->position.z - 1.0f;
    }
    if (m_player->cPlayerInput->left)
    {
        m_player->cTransform->position.x = m_player->cTransform->position.x + 1.0f;
    }
    if (m_player->cPlayerInput->right)
    {
        m_player->cTransform->position.x = m_player->cTransform->position.x - 1.0f;
    }
}

void Game::sCollision()
{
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
