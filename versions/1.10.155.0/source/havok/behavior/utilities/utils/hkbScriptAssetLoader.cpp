#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkbScriptAssetLoader::ScriptEntry::ScriptEntry(const hkStringPtr &filePath, int contentBufferSize) {
    m_precompiled = false;
    m_filePath = filePath;
    m_content._setSize(hkContainerHeapAllocator::s_alloc, contentBufferSize);
}

hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator> &hkbScriptAssetLoader::accessScriptEntries() {
    return m_scriptEntries;
}
