
#pragma once

struct LTC_GameState
{
    float playerX = 0.0f;
    float playerY = 0.0f;
    float playerZ = 0.0f;

    bool crystalCollected = false;
    bool gameStarted = false;
    bool paused = false;
};

void LTC_Initialize();
void LTC_NewGame();

void LTC_MoveForward(float amount);
void LTC_MoveBackward(float amount);
void LTC_MoveLeft(float amount);
void LTC_MoveRight(float amount);

void LTC_CollectCrystal();
void LTC_SetPaused(bool paused);

LTC_GameState LTC_GetState();

int LTC_SaveWorld(int worldNumber);
int LTC_LoadWorld(int worldNumber);
