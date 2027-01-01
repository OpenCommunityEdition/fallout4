#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407cb190
// BGSTerrainVisibilityData::BGSTerrainVisibilityData   bgsterrainvisibilitydata.cpp:21
namespace f4m_1407cb1a0 {
void* BGSTerrainVisibilityData_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1407cb1a0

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

// @f4 0x1407cb490
// <lambda_319456fe57b4354b6642e5f490defc9b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407cb4a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_319456fe_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407cb4a0

// @f4 0x1407cb580
// <lambda_a57482d80dc8655fa17f861244af2183>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407cb590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_a57482d8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407cb590

// @f4 0x1407cb5a0
// <lambda_a57482d80dc8655fa17f861244af2183>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407cb5b0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_a57482d8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407cb5b0

// @f4 0x1407cb610
// BSBitField<BSBitFieldHeapAllocator>::BSBitField<BSBitFieldHeapAllocator>   bsbitfield.h:121
namespace f4m_1407cb620 {
struct ArrayCopy_1407cb620 {
    void* unk00;                      
    union {
        void* data;                   
        uint32_t inlineValue;         
    };
    uint32_t count;                   
};

void BSBitFieldHeapAllocator_Allocate(ArrayCopy_1407cb620* array, uint32_t count);

ArrayCopy_1407cb620* BSBitField_ctor(ArrayCopy_1407cb620* dest, const ArrayCopy_1407cb620* source)
{
    dest->unk00 = 0;
    dest->data = 0;
    uint32_t count = source->count;
    dest->count = count;
    if (count > 1) {
        BSBitFieldHeapAllocator_Allocate(dest, count);
        void* buffer = dest->unk00;
        uint32_t byteCount = dest->count * 4;
        dest->data = buffer;
        memcpy_s(buffer, byteCount, source->data, byteCount);
        return dest;
    }
    dest->inlineValue = source->inlineValue;
    return dest;
}
}   // namespace f4m_1407cb620

// @f4 0x1407cb680
// BSBitField<BSBitFieldHeapAllocator>::BSBitField<BSBitFieldHeapAllocator>   bsbitfield.h:95
namespace f4m_1407cb690 {
uint64_t BSBitFieldHeapAllocator_Allocate(uint64_t, uint32_t);

uint64_t BSBitField_ctor_2(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = ((static_cast<uint32_t>(arg2) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(arg2) + 0x1f) >> 5) <= 1) {
        return arg1;
    }
    BSBitFieldHeapAllocator_Allocate(arg1, ((static_cast<uint32_t>(arg2) + 0x1f) >> 5));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value5;
    return arg1;
}
}   // namespace f4m_1407cb690

// @f4 0x1407cb6d0
// BSBitField<BSBitFieldHeapAllocator>::~BSBitField<BSBitFieldHeapAllocator>   bsbitfield.h:129
namespace f4m_1407cb6e0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSBitField_dtor(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace f4m_1407cb6e0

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

// @f4 0x1407cb810
// BSBitFieldHeapAllocator::Allocate   bsbitfield.h:70
namespace f4m_1407cb820 {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, uint32_t);
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint32_t);

inline void* operator new[](size_t n)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, n, 0, 0);
}

void BSBitFieldHeapAllocator_Allocate(void** a1, unsigned int count)
{
    void* old = *a1;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, old, 0);
    *a1 = 0;
    *a1 = new int[count];
}
}   // namespace f4m_1407cb820

// @f4 0x1407cb900
// BSBitField<BSBitFieldHeapAllocator>::CopyArray   bsbitfield.h:171
namespace f4m_1407cb910 {
// src: PC_PDB_2019 0x1407cb910

class BSBitFieldHeapAllocator {
public:
    void* block;
    void Allocate(uint32_t count);
};

union BitFieldData {
    uint32_t bits[2];
    void* block;
};

template <class Allocator>
class BSBitField : public Allocator {
    BitFieldData data;
    uint32_t uiArraySize;

    void CopyArray(const BSBitField& arOther);
};

void BSBitField<BSBitFieldHeapAllocator>::CopyArray(const BSBitField& arOther) {
    const uint32_t count = arOther.uiArraySize;
    uiArraySize = count;
    if (count > 1) {
        Allocate(count);
        void* const dest = block;
        const uint32_t byteCount = uiArraySize * 4;
        data.block = dest;
        memcpy_s(dest, byteCount, arOther.data.block, byteCount);
    } else {
        data.bits[0] = arOther.data.bits[0];
    }
}
}   // namespace f4m_1407cb910

// @f4 0x1407cb960
// BSBitFieldHeapAllocator::Deallocate   bsbitfield.h:71
namespace f4m_1407cb970 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSBitFieldHeapAllocator_Deallocate(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_1407cb970

// @f4 0x1407cb9b0
// BSBitField<BSBitFieldHeapAllocator>::DestroyArray   bsbitfield.h:158
namespace f4m_1407cb9c0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSBitField_DestroyArray(Object* apThis)
{
	if (apThis->u10 > 1)
	{
	unsigned __int64 v0 = apThis->u0;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	}
}
}   // namespace f4m_1407cb9c0

// @f4 0x1407cba10
// BSBitField<BSBitFieldHeapAllocator>::InitArray   bsbitfield.h:146
namespace f4m_1407cba20 {
uint64_t BSBitFieldHeapAllocator_Allocate(uint64_t, uint32_t);

void BSBitField_InitArray(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = ((static_cast<uint32_t>(arg2) + 0x1f) >> 5);
    if (((static_cast<uint32_t>(arg2) + 0x1f) >> 5) <= 1) {
        return;
    }
    BSBitFieldHeapAllocator_Allocate(arg1, ((static_cast<uint32_t>(arg2) + 0x1f) >> 5));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    return;
}
}   // namespace f4m_1407cba20
