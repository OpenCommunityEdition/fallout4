#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/assertion.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Platform.h"

namespace bnet {

enum class Platform {
    GOOGLEPLAY,
    XBOXLIVE,
    PLAYSTATIONNETWORK,
    WINDOWS,
    APPLEGAMECENTER,
    LINUX,
    BNET,
    NINTENDONETWORK,
    UNKNOWN_PLATFORM,
    COUNT = 8,
    GOOGLEANDROID = 0,
    DURANGO,
    ORBIS,
    IOS = 4,
};

Platform GetCurrentPlatform();

inline const char *PlatformEnumToString(Platform platform) {
    switch (platform) {
    case Platform::GOOGLEPLAY:
        return "ANDROID";
    case Platform::XBOXLIVE:
        return "XB1";
    case Platform::PLAYSTATIONNETWORK:
        return "PS4";
    case Platform::WINDOWS:
        return "WINDOWS";
    case Platform::APPLEGAMECENTER:
        return "iOS";
    case Platform::LINUX:
        return "LINUX";
    case Platform::BNET:
        return "BNET";
    case Platform::NINTENDONETWORK:
        return "NINTENDONETWORK";
    case Platform::UNKNOWN_PLATFORM:
        break;
    default:
        BNET_ASSERT(83, false, "Invalid platform specified");
        break;
    }
    return "";
}

}  // namespace bnet
