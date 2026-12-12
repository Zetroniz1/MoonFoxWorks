#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include "sdk\public\steam\steam_api.h"

#pragma comment(lib, "C:\\Users\\Zetronizz\\source\\repos\\SteamworksExecutable\\SteamworksExecutable\\sdk\\redistributable_bin\\steam_api.lib") // This is my path to Steamworks SDK

void UnlockAllAchievements() {
    ISteamUserStats* userStats = SteamUserStats();
    if (!userStats) {
        std::cout << "[Error] ISteamUserStats is not available.\n";
        return;
    }

    uint32 numAchievements = userStats->GetNumAchievements();
    if (numAchievements == 0) {
        std::cout << "[Info] No achievements found for this AppID.\n";
        return;
    }

    std::cout << "[Info] Found " << numAchievements << " achievements. Unlocking...\n";

    for (uint32 i = 0; i < numAchievements; ++i) {
        const char* achName = userStats->GetAchievementName(i);
        if (achName) {
            bool achieved = false;
            userStats->GetAchievement(achName, &achieved);

            if (!achieved) {
                userStats->SetAchievement(achName);
                std::cout << "  -> Unlocked: " << achName << "\n";
            }
        }
    }

    if (userStats->StoreStats()) {
        std::cout << "[Success] All achievements stored and synced with Steam!\n";
    }
    else {
        std::cout << "[Error] Failed to store stats.\n";
    }
}

int main() {
    std::ifstream appidFile("steam_appid.txt");
    if (!appidFile.is_open()) {
        std::cout << "Error: steam_appid.txt not found! Create it next to the .exe and put your AppID inside.\n";
        system("pause");
        return 1;
    }
    appidFile.close();

    if (!SteamAPI_Init()) {
        std::cout << "Error: Cannot connect to Steam (check if Steam is running and AppID is valid)\n";
        system("pause");
        return 1;
    }

    std::cout << "Connected to Steam! Active AppID: " << SteamUtils()->GetAppID() << "\n";

    std::string statusText = "";
    std::string displayText = "";

    std::ifstream presenceFile("custom_presence.txt");
    if (presenceFile.is_open()) {
        std::getline(presenceFile, statusText);
        std::getline(presenceFile, displayText);
        presenceFile.close();
        std::cout << "Loaded custom Rich Presence from custom_presence.txt\n";
    }
    else {
        std::cout << "custom_presence.txt not found, using empty Rich Presence\n";
    }

    if (!statusText.empty() && statusText.back() == '\r') statusText.pop_back();
    if (!displayText.empty() && displayText.back() == '\r') displayText.pop_back();

    SteamFriends()->SetRichPresence("status", statusText.c_str());
    SteamFriends()->SetRichPresence("steam_display", displayText.c_str());

    std::cout << "\nIf you want to farm time in game, don't close this window\n";
    std::cout << "Press [Ctrl + Alt] anywhere to unlock all achievements\n";
    std::cout << "Press Ctrl+C or close window to exit\n\n";

    bool hotkeyHandled = false;

    while (true) {
        SteamAPI_RunCallbacks();

        bool ctrlPressed = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
        bool altPressed = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;

        if (ctrlPressed && altPressed) {
            if (!hotkeyHandled) {
                UnlockAllAchievements();
                hotkeyHandled = true;
            }
        }
        else {
            hotkeyHandled = false;
        }

        
        Sleep(50);
    }

    SteamAPI_Shutdown();
    return 0;
}