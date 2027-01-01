#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

void *hkbAssetLoader::loadUniqueAsset(const char *apString, const char *apString2, const hkClass &arClass) {
    return loadAsset(apString, apString2, arClass);
}

void hkbAssetLoader::unloadUniqueAsset(const char *apString, const char *apString2, void *apBuffer) {
    unloadAsset(apString, apString2);
}
