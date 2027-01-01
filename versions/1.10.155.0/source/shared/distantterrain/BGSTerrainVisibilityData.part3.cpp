#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407cb1a0
// BGSTerrainVisibilityData::BGSTerrainVisibilityData   bgsterrainvisibilitydata.cpp:26
namespace f4m_1407cb1b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager's singleton allocator block and its initialization fence. // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* apFence);                  // MemoryManager::UpdateInitState
extern void* MemoryManager_Allocate(void* aPool, unsigned aBytes, unsigned aFlags, bool aZero); // MemoryManager::Allocate
extern void* BSBitField_ctor(void* apDest, void* apSource);                             // BSBitField copy constructor

struct BSBitField; // BSBitField<BSBitFieldHeapAllocator> // src: PDB 1.10.155

struct BGSTerrainVisibilityData // src: PDB 1.10.155
{
    BSBitField* pVisData;
};

// BGSTerrainVisibilityData::BGSTerrainVisibilityData // src: PDB 1.10.155
BGSTerrainVisibilityData* BGSTerrainVisibilityData_ctor_2(BGSTerrainVisibilityData* apThis,
                                       BGSTerrainVisibilityData* apVisibilityData)
{
    if (apVisibilityData == nullptr || apVisibilityData->pVisData == nullptr)
    {
        *apThis = BGSTerrainVisibilityData();
        return apThis;
    }
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    BSBitField* allocated = (BSBitField*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
    apThis->pVisData = allocated
        ? (BSBitField*)BSBitField_ctor(allocated, apVisibilityData->pVisData)
        : allocated;
    return apThis;
}
}   // namespace f4m_1407cb1b0

// @f4 0x1407cb240
// BGSTerrainVisibilityData::~BGSTerrainVisibilityData   bgsterrainvisibilitydata.cpp:33
namespace f4m_1407cb250 {
// src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// The heap-backed array that is released here.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The owner of the optional array.  src: reasoned name
struct ArrayOwner {
    HeapArray* array;   // +0x00
};

// Frees the owner's array and its storage.
void BGSTerrainVisibilityData_dtor(ArrayOwner* self)
{
    HeapArray* array = self->array;
    if (array == NULL)
        return;

    if (array->base.size > 1) {
        void* data = array->allocator.data;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(data, false);
        memset(&array->allocator, 0, sizeof(array->allocator));
    }

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)DAT_1438cc980)->Deallocate(array, false);
}
}   // namespace f4m_1407cb250

// @f4 0x1407cb2e0
// BGSTerrainVisibilityData::QVisible   bgsterrainvisibilitydata.cpp:49
namespace f4m_1407cb2f0 {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BSBitFieldHeapAllocator {
    unsigned int* allocation;
};

template <class Allocator> class BSBitField : private Allocator {
    union {
        unsigned int localWord;
        unsigned int* words;
    };
    unsigned int wordCount;
    unsigned int GetWord(unsigned int index) const {
        if (index < wordCount) {
            if (wordCount == 1)
                return localWord;
            return words[index];
        }
        return 0;
    }
public:
    bool Test(unsigned int index) const {
        unsigned int word = index / 32;
        unsigned int bit = index % 32;
        return (GetWord(word) & (1u << bit)) != 0;
    }
};

class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* visibleNodes;
public:
    bool QVisible(BGSTerrainNode* node) const;
};

// src: PC_PDB_2019 0x1407cb2f0
bool BGSTerrainVisibilityData::QVisible(BGSTerrainNode* node) const {
    if (visibleNodes)
        return visibleNodes->Test(node->visibilityIndex);
    return true;
}
}   // namespace f4m_1407cb2f0

// @f4 0x1407cb340
// BGSTerrainVisibilityData::SetVisible   bgsterrainvisibilitydata.cpp:38
namespace f4m_1407cb350 {
struct BSBitField_1407cb350 {
    uint64_t unk00;
    union {
        uint32_t uiSingle;
        uint32_t* puiData;
    };
    uint32_t uiSize;
};

class BGSTerrainVisibilityData_1407cb350 {
public:
    void BGSTerrainVisibilityData_SetVisible(void* apNode, bool abVisible);
    BSBitField_1407cb350* pVisData;
};

void BGSTerrainVisibilityData_1407cb350::BGSTerrainVisibilityData_SetVisible(void* apNode, bool abVisible)
{
    BSBitField_1407cb350* vis = pVisData;
    if (vis) {
        uint32_t nodeID = *(uint32_t*)((char*)apNode + 0x44);
        uint32_t index = nodeID >> 5;
        uint32_t bit = nodeID & 0x1f;
        if (index < vis->uiSize) {
            uint32_t* bits;
            if (vis->uiSize == 1) {
                bits = &vis->uiSingle;
            } else {
                bits = &vis->puiData[index];
            }
            if (abVisible) {
                *bits |= 1u << bit;
            } else {
                *bits &= ~(1u << bit);
            }
        }
    }
}
}   // namespace f4m_1407cb350

// @f4 0x1407cb770
// BSBitField<BSBitFieldHeapAllocator>::`scalar deleting destructor'
namespace f4m_1407cb780 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct Holder_1407cb780 {
    void* data;          
    void* unk08;         
    uint32_t count;      
};

Holder_1407cb780* BSBitField_scalar_deleting_destructor(Holder_1407cb780* holder, uint32_t flags)
{
    if (holder->count > 1)
    {
        void* data = holder->data;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(data, false);
        holder->data = 0;
        holder->unk08 = 0;
    }
    if ((uint8_t)flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1407cb780
