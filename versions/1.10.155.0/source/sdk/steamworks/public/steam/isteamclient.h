#pragma once

// The first number of the callbacks of each interface.
enum { k_iSteamUserCallbacks = 100 };
enum { k_iSteamFriendsCallbacks = 300 };
enum { k_iSteamAppsCallbacks = 1000 };

struct SteamCallback_t {
    SteamCallback_t();
};
