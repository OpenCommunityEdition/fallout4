// The inline functions and templates of headers that the original's compiler wrote out for hkbScriptAssetLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbScriptAssetLoader;

#include "havok/behavior/utilities/utils/hkbscriptassetloader.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>();
template hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>();
template hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::~hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>();
template hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::~hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>();
template void hkArray<char, hkContainerHeapAllocator>::append(char const *, int);
template void hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::clear();
template void hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::clear();
template Dummy * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::findKey(char const *) const;
template Dummy * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::getIterator() const;
template char const * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template hkbScriptAssetLoader::ScriptEntry * hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template char const * hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::insert(char const *, hkbScriptAssetLoader::ScriptEntry *);
template void hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::insert(char const *, hkbScriptAssetLoader::ScriptEntry *);
template hkBool hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>::setValue(Dummy *, hkbScriptAssetLoader::ScriptEntry *);
