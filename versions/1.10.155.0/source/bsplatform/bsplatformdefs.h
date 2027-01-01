#pragma once

namespace BSPlatform {

struct BSExternalServerStatusInfo {
    enum Status : unsigned int {
        Up,
        Down,
        Unknown,
    };
    BSExternalServerStatusInfo() : eCreationClubStatus(Unknown), eModsStatus(Unknown) {}
    void Reset() {
        eCreationClubStatus = Unknown;
        eModsStatus = Unknown;
    }
    BSPlatform::BSExternalServerStatusInfo::Status eCreationClubStatus;  // 0x0
    BSPlatform::BSExternalServerStatusInfo::Status eModsStatus;  // 0x4
};

}  // namespace BSPlatform
