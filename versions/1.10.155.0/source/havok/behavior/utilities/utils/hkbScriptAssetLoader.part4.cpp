#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a5daa0
// hkbScriptAssetLoader::hkbScriptAssetLoader   hkbscriptassetloader.cpp:25
namespace f4m_141a5dab0 {
// Vtable of the script asset loader.  src: PDB 1.10.155
extern "C" const unsigned char DAT_142dfcd28[];

// Operations passed by value to the cached hash map constructor.  src: PDB 1.10.155
struct hkStringMapOperations {};

// Constructs the cached hash map at +0x18.  src: PDB 1.10.155
void hkCachedHashMap_ctor(void* map, hkStringMapOperations ops);

// Script asset loader object.  src: PDB 1.10.155
struct hkbScriptAssetLoader {
    const void* vtable;                // +0
    uint32_t m_memSizeAndRefCount;     // +8
    char pad00c[4];
    bool m_precompileScripts;          // +0x10
    char pad011[7];
    char m_scriptEntries[0x18];        // +0x18

    hkbScriptAssetLoader();
};

// Initializes the loader, its script map and the precompile flag.  src: PC_PDB_2019 0x141a5dab0
hkbScriptAssetLoader::hkbScriptAssetLoader()
{
    m_memSizeAndRefCount = 0xffff0001;
    vtable = DAT_142dfcd28;
    m_precompileScripts = true;
    hkCachedHashMap_ctor(m_scriptEntries, hkStringMapOperations());
}
}   // namespace f4m_141a5dab0

// @f4 0x141a5dfd0
// hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *,hkContainerHeapAllocator>::hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *,hkContainerHeapAllocator>
namespace f4m_141a5dfe0 {
// src: PC_PDB_2019 0x141a5dfe0

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

class hkbScriptAssetLoader
{
public:
    struct ScriptEntry
    {
    };
};

template<class Ops, class Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
};

template<class T, class Alloc>
class hkStorageStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStorageStringMap();
};

template<class T, class Alloc>
hkStorageStringMap<T, Alloc>::hkStorageStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator>;
}   // namespace f4m_141a5dfe0
