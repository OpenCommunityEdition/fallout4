#include "f4_common.h"
#include "NiExtraData.h"

// @f4 0x141cdd7c0
// BSBoneMap::~BSBoneMap   bsbonemap.cpp:39
namespace f4m_141cdd7d0 {
// src: PC_PDB_2019 0x141cdd7d0

class NiAVObject;

class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiReserved;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
};

void BSTScatterTableKernel_NoOpFunctor(void* apEntry, void* apValue);

template <class Traits>
class BSTScatterTableBase
{
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableEntry<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage> BoneEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BoneEntry>, 8> > BoneTableBase;

class BoneNameMap : public BoneTableBase
{
public:
    uint32_t uiPad;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BoneEntry* pSentinel;
    BSTScatterTableHeapAllocator<BoneEntry> Allocator;

};

class BSBoneMap : public NiExtraData
{
public:
    virtual ~BSBoneMap();
    uint64_t uiMapPad;
    BoneNameMap mBoneNames;
};

BSBoneMap::~BSBoneMap()
{
    BoneNameMap& boneNames = mBoneNames;
    if (boneNames.Allocator.pEntries)
    {
        BoneEntry* entry = boneNames.Allocator.pEntries;
        for (uint32_t remaining = boneNames.uiCapacity; remaining; )
        {
            --remaining;
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->value);
                entry->pNext = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
    }
    else
    {
        boneNames.uiCapacity = 0;
    }
    boneNames.uiFree = boneNames.uiCapacity;
    boneNames.uiLastFree = boneNames.uiCapacity;
}
}   // namespace f4m_141cdd7d0
