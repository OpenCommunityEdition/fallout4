#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"

hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator> &hkbScriptAssetLoader::accessScriptEntries() {
    return m_scriptEntries;
}
