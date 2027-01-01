#include "game/savegame/bgssaveloadstructs.local.h"

unsigned int SizeTracker::GetTotalSize() {
    return iTotalDebugOverhead + iTotalOverhead + iTotalDataSize;
}

float SizeTracker::GetAverageSize() {
    return static_cast<float>(iTotalDebugOverhead + iTotalOverhead + iTotalDataSize) / static_cast<float>(iCount);
}

unsigned int SizeTracker::GetTotalCompressedSize() {
    return iTotalDebugOverhead + iTotalOverhead + iTotalCompressedSize;
}

namespace BGSSaveLoadGameUtil {

BuildStatsFunctor::~BuildStatsFunctor() {}

}  // namespace BGSSaveLoadGameUtil

bool BGSChangeFlagStats::operator>(const BGSChangeFlagStats &arStats) const {
    return arStats.uiSize > uiSize;
}

bool BGSSaveLoadBaseObjectStats::operator>(const BGSSaveLoadBaseObjectStats &arStats) const {
    return arStats.uiSize > uiSize;
}
