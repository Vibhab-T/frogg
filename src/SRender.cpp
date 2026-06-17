#include "Game.h"

void renderIntro()
{
    DrawText("CHICKEN CROSSING", 450, 250, 40, WHITE);
    DrawText("PRESS ENTER", 500, 320, 20, WHITE);
}

void Game::renderMainMenu()
{

    DrawText("MAIN MENU", 500, 100, 40, WHITE);

    DrawText(m_menuSelection == 0 ? "> Level Select" : "  Level Select", 450, 220, 30, WHITE);
    DrawText(m_menuSelection == 1 ? "> Endless Mode" : "  Endless Mode", 450, 270, 30, WHITE);
    DrawText(m_menuSelection == 2 ? "> Settings" : "  Settings", 450, 320, 30, WHITE);
    DrawText(m_menuSelection == 3 ? "> Quit" : "  Quit", 450, 370, 30, WHITE);
}

void Game::renderLevelSelect()
{
    DrawText("LEVEL SELECT", 450, 100, 40, WHITE);

    DrawText(m_levelSelection == 0 ? "> Level One" : "  Level One", 450, 220, 30, WHITE);
    DrawText(m_levelSelection == 1 ? "> Level Two" : "  Level Two", 450, 270, 30, WHITE);

    DrawText("ESC - Back", 450, 500, 20, GRAY);
}

void renderSettings()
{
    DrawText("SETTINGS", 500, 250, 40, WHITE);
}

void renderEndless()
{
    DrawText("ENDLESS MODE", 450, 250, 40, WHITE);
}

void Game::renderGame()
{

    BeginMode3D(m_camera);
    {
        ClearBackground(SKYBLUE);

        DrawGrid(100, 1.0f);
        m_world.render(); // the world ofc

        // draw player
        DrawModel(
            m_player->cModel->model,
            m_player->cTransform->position,
            1.0f,
            WHITE);

        // draw cars
        for (auto &car : m_entities.getEntities("car"))
        {
            if (car->cModel)
                DrawModel(car->cModel->model, car->cTransform->position, 1.0f, WHITE);
            else
                DrawCube(car->cTransform->position, 1.8f, 1.0f, 1.0f, YELLOW);
        }

        // draw logs
        for (auto &log : m_entities.getEntities("log"))
        {
            if (log->cModel)
                DrawModel(log->cModel->model, log->cTransform->position, 1.0f, WHITE);
            else
                DrawCube(log->cTransform->position, 2.4f, 0.5f, 0.8f, BROWN);
        }

        // if debug, debug
        if (m_debug)
            renderDebug();
    }
    EndMode3D();

    DrawFPS(10, 10);
}

void Game::sRender()
{
    BeginDrawing();

    ClearBackground(BLACK);

    switch (m_state)
    {
    case GameState::INTRO:
        renderIntro();
        break;

    case GameState::MAIN_MENU:
        renderMainMenu();
        break;

    case GameState::LEVEL_SELECT:
        renderLevelSelect();
        break;

    case GameState::SETTINGS:
        renderSettings();
        break;

    case GameState::ENDLESS:
        renderEndless();
        break;

    case GameState::PLAYING:
        renderGame();
        break;
    }

    EndDrawing();
}

void Game::renderDebug()
{
    // player bbox
    DrawBoundingBox(m_player->cBBox->box, LIME);

    for (auto &car : m_entities.getEntities("car"))
        DrawBoundingBox(car->cBBox->box, RED);

    for (auto &log : m_entities.getEntities("log"))
        DrawBoundingBox(log->cBBox->box, ORANGE);
}
