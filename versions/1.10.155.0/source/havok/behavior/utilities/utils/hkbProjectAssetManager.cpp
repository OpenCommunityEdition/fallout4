#include "havok/behavior/utilities/utils/hkbprojectassetmanager.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

hkbAssetLoader *hkbProjectAssetManager::accessAssetLoader() const {
    return m_behaviorAssetLoader;
}
