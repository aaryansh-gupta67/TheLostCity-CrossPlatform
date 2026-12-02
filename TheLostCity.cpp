
#include "GameCore.h"

#include <fstream>
#include <filesystem>
#include <string>
#include <system_error>
#include <cmath>

// ========================================
// THE LOST CITY - GAME CORE
// BTVG95 Inc.
// C++20
// ========================================

static LTC_GameState state{};

// Exact save directory
static const std::filesystem::path saveDirectory =
    std::filesystem::current_path() / "Saved Worlds";

// ========================================
// SAVE FILE PATH
// ========================================

static std::filesystem::path getSavePath(int worldNumber)
{
    return saveDirectory /
        ("World" + std::to_string(worldNumber) + ".sav");
}

// ========================================
// INITIALIZATION
// ========================================

void LTC_Initialize()
{
    state = LTC_GameState{};
}

// ========================================
// NEW GAME
// ========================================

void LTC_NewGame()
{
    state = LTC_GameState{};

    state.playerX = 0.0f;
    state.playerY = 0.0f;
    state.playerZ = 0.0f;

    state.crystalCollected = false;
    state.gameStarted = true;
    state.paused = false;
}

// ========================================
// PLAYER MOVEMENT
// ========================================

void LTC_MoveForward(float amount)
{
    if (!state.gameStarted || state.paused)
        return;

    state.playerZ += amount;
}

void LTC_MoveBackward(float amount)
{
    if (!state.gameStarted || state.paused)
        return;

    state.playerZ -= amount;
}

void LTC_MoveLeft(float amount)
{
    if (!state.gameStarted || state.paused)
        return;

    state.playerX -= amount;
}

void LTC_MoveRight(float amount)
{
    if (!state.gameStarted || state.paused)
        return;

    state.playerX += amount;
}

// ========================================
// CRYSTAL COLLECTION
// ========================================

void LTC_CollectCrystal()
{
    if (!state.gameStarted || state.paused)
        return;

    state.crystalCollected = true;
}

// ========================================
// PAUSE SYSTEM
// ========================================

void LTC_SetPaused(bool paused)
{
    state.paused = paused;
}

// ========================================
// GET GAME STATE
// ========================================

LTC_GameState LTC_GetState()
{
    return state;
}

// ========================================
// SAVE WORLD
// ========================================

int LTC_SaveWorld(int worldNumber)
{
    if (worldNumber < 1 || worldNumber > 2)
        return 0;

    std::error_code ec;

    std::filesystem::create_directories(
        saveDirectory, ec
    );

    if (ec)
        return 0;

    std::ofstream file(
        getSavePath(worldNumber),
        std::ios::out | std::ios::trunc
    );

    if (!file)
        return 0;

    file
        << state.playerX << '\n'
        << state.playerY << '\n'
        << state.playerZ << '\n'
        << (state.crystalCollected ? 1 : 0) << '\n'
        << (state.gameStarted ? 1 : 0) << '\n'
        << (state.paused ? 1 : 0) << '\n';

    file.flush();

    return file.good() ? 1 : 0;
}

// ========================================
// LOAD WORLD
// ========================================

int LTC_LoadWorld(int worldNumber)
{
    if (worldNumber < 1 || worldNumber > 2)
        return 0;

    std::ifstream file(getSavePath(worldNumber));

    if (!file)
        return 0;

    LTC_GameState loaded{};

    int crystal = 0;
    int started = 0;
    int paused = 0;

    if (!(file
        >> loaded.playerX
        >> loaded.playerY
        >> loaded.playerZ
        >> crystal
        >> started
        >> paused))
    {
        return 0;
    }

    // Validate save data
    if (!std::isfinite(loaded.playerX) ||
        !std::isfinite(loaded.playerY) ||
        !std::isfinite(loaded.playerZ))
    {
        return 0;
    }

    if ((crystal != 0 && crystal != 1) ||
        (started != 0 && started != 1) ||
        (paused != 0 && paused != 1))
    {
        return 0;
    }

    loaded.crystalCollected = crystal != 0;
    loaded.gameStarted = started != 0;
    loaded.paused = paused != 0;

    state = loaded;

    return 1;
}
