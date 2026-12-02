#include "TheLostCity.h"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>

namespace {
int failures = 0;

void check(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}
}

int main()
{
    LTC_Initialize();
    auto state = LTC_GetState();
    check(!state.gameStarted, "initialize leaves game stopped");

    LTC_NewGame();
    state = LTC_GetState();
    check(state.gameStarted, "new game starts game");
    check(!state.paused, "new game is not paused");

    LTC_MoveForward(3.0f);
    LTC_MoveRight(2.0f);
    state = LTC_GetState();
    check(std::fabs(state.playerZ - 3.0f) < 0.0001f, "forward movement updates Z");
    check(std::fabs(state.playerX - 2.0f) < 0.0001f, "right movement updates X");

    LTC_SetPaused(true);
    LTC_MoveForward(10.0f);
    state = LTC_GetState();
    check(std::fabs(state.playerZ - 3.0f) < 0.0001f, "paused movement is ignored");

    LTC_SetPaused(false);
    LTC_CollectCrystal();
    state = LTC_GetState();
    check(state.crystalCollected, "crystal collection is recorded");

    check(LTC_SaveWorld(1) == 1, "world 1 saves");
    LTC_NewGame();
    check(LTC_LoadWorld(1) == 1, "world 1 loads");
    state = LTC_GetState();
    check(std::fabs(state.playerX - 2.0f) < 0.0001f, "loaded X position matches save");
    check(std::fabs(state.playerZ - 3.0f) < 0.0001f, "loaded Z position matches save");
    check(state.crystalCollected, "loaded crystal state matches save");

    check(LTC_SaveWorld(0) == 0, "invalid save slot is rejected");
    check(LTC_LoadWorld(3) == 0, "invalid load slot is rejected");

    std::error_code ec;
    std::filesystem::remove_all("Saved Worlds", ec);

    if (failures != 0)
    {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }

    std::cout << "All THE LOST CITY core tests passed.\n";
    return EXIT_SUCCESS;
}
