#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x1406832d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406832e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406832e0

// @f4 0x140683320
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140683330 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140683330

// @f4 0x1406835b0
// BSFaceGenMorphDataHead::~BSFaceGenMorphDataHead   bsfacegenmorphdata.cpp:203
namespace f4m_1406835c0 {
struct BSFaceGenMorphDataHead;
struct Object2;
struct Object3;

struct BSFaceGenMorphDataHead
{
    void* m0;
    uint8_t pad8[0x80];
    void* pWrinkleWeightData;
    uint8_t DynamicMorphA;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    int m10;
};

extern int DAT_1438cce00;
extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142ceafc8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTSmallArrayHeapAllocatorCore_Deallocate(void*);

void* BSFaceGenMorphDataHead_dtor(BSFaceGenMorphDataHead* apThis)
{
    apThis->m0 = DAT_142ceafc8;
    if (apThis->pWrinkleWeightData != 0)
    {
        uint64_t index = 0;
        uint64_t count = 0x36;
        do
        {
            Object2* entry = (Object2*)(*(void**)((uint8_t*)apThis->pWrinkleWeightData + index));
            if (entry != 0)
            {
                void* block = entry->m8;
                if (DAT_1438cce00 != 2)
                {
                    void* savedBlock = block;
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    block = savedBlock;
                }
                MemoryManager_Deallocate(DAT_1438cc980, block, 0);
                entry->m8 = 0;
                if (DAT_1438cce00 != 2)
                {
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, entry, 0);
                *(void**)((uint8_t*)apThis->pWrinkleWeightData + index) = 0;
            }
            index += 8;
            --count;
        } while (count != 0);
        void* table = apThis->pWrinkleWeightData;
        if (DAT_1438cce00 != 2)
        {
            void* savedTable = apThis->pWrinkleWeightData;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            table = savedTable;
        }
        MemoryManager_Deallocate(DAT_1438cc980, table, 0);
        apThis->pWrinkleWeightData = 0;
    }
    Object3* dyn = (Object3*)((uint8_t*)apThis + 0x90);
    void* data = (dyn->m0 & 0x80000000) != 0 ? (void*)((uint8_t*)dyn + 8) : dyn->m8;
    if (data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(dyn);
        dyn->m10 = 0;
    }
    BSTArrayBase_dtor((uint8_t*)dyn + 0x10);
    apThis->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    return DAT_142c4cc38;
}
}   // namespace f4m_1406835c0

// @f4 0x140683bd0
// BSFaceGenMorphDataHead::ApplyDynamicMorph   bsfacegenmorphdata.cpp:456
namespace f4m_140683be0 {
// A 16-byte scratch handle the lookup fills in; its destructor drops the reference it holds.
struct FUN_140683be0_LookupScratch
{
    struct Counted
    {
        void* vtable;
        long refCount;  // 08
    };

    FUN_140683be0_LookupScratch();
    ~FUN_140683be0_LookupScratch();

    Counted* object;  // 00
    void* extra;      // 08
};

struct FUN_140683be0_MorphOwner;
struct FUN_140683be0_Morph;

FUN_140683be0_LookupScratch* CompactingStore_Accessor_ctor(FUN_140683be0_LookupScratch* scratch) throw();
void CompactingStore_Accessor_dtor(FUN_140683be0_LookupScratch* scratch) throw();
FUN_140683be0_Morph* BSFaceGenMorphDataHead_GetDynamicMorph(FUN_140683be0_MorphOwner* owner, FUN_140683be0_LookupScratch* scratch, const void* name) throw();
void BSFaceGenMorph_ApplyMorphsToBase(int count, FUN_140683be0_Morph** morphs, float* values, void* target) throw();
void BSFaceGenMorph_ApplyMorphs(int count, FUN_140683be0_Morph** morphs, float* weights, float* values, void* target) throw();

inline FUN_140683be0_LookupScratch::FUN_140683be0_LookupScratch() { CompactingStore_Accessor_ctor(this); }
inline FUN_140683be0_LookupScratch::~FUN_140683be0_LookupScratch() { CompactingStore_Accessor_dtor(this); }

bool BSFaceGenMorphDataHead_ApplyDynamicMorph(FUN_140683be0_MorphOwner* owner, const void* name, void* target, float value, bool absolute)
{
    bool applied = false;
    FUN_140683be0_LookupScratch scratch;
    FUN_140683be0_Morph* morph = BSFaceGenMorphDataHead_GetDynamicMorph(owner, &scratch, name);
    if (morph)
    {
        if (absolute)
            BSFaceGenMorph_ApplyMorphsToBase(1, &morph, &value, target);
        else
            BSFaceGenMorph_ApplyMorphs(1, &morph, 0, &value, target);
        applied = true;
    }
    return applied;
}
}   // namespace f4m_140683be0

// @f4 0x140683c80
// BSFaceGenMorphDataHead::ApplyMorphs   bsfacegenmorphdata.cpp:414
namespace f4m_140683c90 {
class BSTriShape;
struct WrinkleWeightData;

namespace CompactingStore
{
    struct StoreBlock;

    // src: PC_PDB_2019 accessor symbols and stack layout
    class Accessor
    {
    public:
        // Q14: The accessor construction and destruction do not unwind.
        Accessor() throw();
        ~Accessor() throw();

        StoreBlock* pStoreBlock;
        void* pAddress;
    };
}

// src: PC_PDB_2019 morph symbols
struct FffTriMorphS
{
    const char* label;
    unsigned char cType;
};

struct FffTriDiffMorphS : FffTriMorphS
{
};

struct FffTriStatMorphS : FffTriMorphS
{
};

struct FffTriFileDataS
{
    // Q14: Reading a morph does not unwind the accessor.
    const FffTriDiffMorphS* GetDiffMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const throw();
    const FffTriStatMorphS* GetStatMorph(CompactingStore::Accessor& arAccess, unsigned int auiIndex) const throw();
};


// src: PC_PDB_2019 0x140682290
namespace BSFaceGenMorph
{
    // Q14: Applying morphs does not unwind the accessor.
    void ApplyMorphs(unsigned int auiNumMorphs, FffTriMorphS** apMorphs, WrinkleWeightData** apWrinkleWeights, float* apModifierValues, BSTriShape* apGeom) throw();
}

// src: RTTI and tri-file access
class BSFaceGenMorphData : public NiRefObject
{
public:
    const FffTriFileDataS& rTri;
};

// src: PC_PDB_2019 class layout
class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    enum
    {
        MORPH_MAPPING_SIZE = 108,
        MAX_MORPHS = MORPH_MAPPING_SIZE / 2,
        FIRST_STAT_MORPH = 0xB0,
        NO_MORPH = 0xFF,
    };

    void ApplyMorphs(unsigned int auiNumMorphs, unsigned int* apMorphIndices, float* apModifierValues, BSTriShape* apGeom);

    unsigned char MorphMapping[MORPH_MAPPING_SIZE];
    WrinkleWeightData** pWrinkleWeightData;
};


// src: PC_PDB_2019 0x140683c90
void BSFaceGenMorphDataHead::ApplyMorphs(unsigned int auiNumMorphs, unsigned int* apMorphIndices, float* apModifierValues, BSTriShape* apGeom)
{
    FffTriMorphS* morphsA[MAX_MORPHS];
    float morphvaluesA[MAX_MORPHS];
    FffTriMorphS** pMorph = morphsA;
    float* pValue = morphvaluesA;
    MemoryManager::AutoScrapBuffer wbuffer(auiNumMorphs * sizeof(WrinkleWeightData*), sizeof(WrinkleWeightData*));
    WrinkleWeightData** pWrinkleWeights = static_cast<WrinkleWeightData**>(wbuffer.pPtr);
    WrinkleWeightData** pWrinkle = pWrinkleWeights;
    CompactingStore::Accessor maccess;

    for (unsigned int i = 0; i < auiNumMorphs; ++i)
    {
        unsigned char ucMorph = static_cast<unsigned char>(apMorphIndices[i]);
        const FffTriMorphS* pFound = 0;
        for (unsigned int j = 0; j < MORPH_MAPPING_SIZE; j += 2)
        {
            if (pFound)
                break;
            if (MorphMapping[j] == ucMorph)
            {
                unsigned int uiIndex = MorphMapping[j + 1];
                const FffTriMorphS* mappedMorph = 0;
                if (uiIndex < FIRST_STAT_MORPH)
                    mappedMorph = rTri.GetDiffMorph(maccess, uiIndex);
                else if (uiIndex < NO_MORPH)
                    mappedMorph = rTri.GetStatMorph(maccess, uiIndex - FIRST_STAT_MORPH);
                pFound = mappedMorph;
            }
        }
        if (pFound)
        {
            *pMorph++ = const_cast<FffTriMorphS*>(pFound);
            *pValue++ = apModifierValues[i];
        }
        if (pWrinkleWeightData && pWrinkleWeightData[apMorphIndices[i]])
            *pWrinkle++ = pWrinkleWeightData[apMorphIndices[i]];
        else
            *pWrinkle++ = 0;
    }

    unsigned int uiNumFound = static_cast<unsigned int>(pMorph - morphsA);
    if (uiNumFound)
        BSFaceGenMorph::ApplyMorphs(uiNumFound, morphsA, pWrinkleWeights, morphvaluesA, apGeom);
}
}   // namespace f4m_140683c90

// @f4 0x140683e30
// BSFaceGenMorphDataHead::MorphExists   bsfacegenmorphdata.cpp:232
namespace f4m_140683e40 {
class BSFaceGenMorphData
{
public:
    virtual ~BSFaceGenMorphData();

    uint64_t unk08;
    uint64_t unk10;
};

struct WrinkleWeightData;

template<class T, unsigned N>
class BSTSmallArray
{
public:
    uint32_t unk00;
    uint32_t unk04;
    T*       unk08;
    uint64_t unk10;
};

class BSFaceGenMorphDataHead : public BSFaceGenMorphData
{
public:
    bool MorphExists(unsigned char aeIndex) const;

    unsigned char                MorphMapping[108];
    WrinkleWeightData**          pWrinkleWeightData;
    BSTSmallArray<unsigned char, 4> DynamicMorphA;
};

// MorphMapping holds (morph, slot) pairs; the morph is the even byte.
// src: PC_PDB_2019 0x140683e40
bool BSFaceGenMorphDataHead::MorphExists(unsigned char aeIndex) const
{
    bool bFound = false;
    for (unsigned int i = 0; i < sizeof(MorphMapping) / 2; ++i)
    {
        if (bFound)
        {
            break;
        }
        bFound = MorphMapping[i * 2] == aeIndex;
    }
    return bFound;
}
}   // namespace f4m_140683e40

// @f4 0x140683eb0
// BSFaceGenMorphDataHead::GetDiffMorphNames   bsfacegenmorphdata.cpp:258
namespace f4m_140683ec0 {
// src: reasoned (a scoped lock on the shared table)
struct TableLock_140683ec0
{
    uint8_t data[0x10];
};

void        CompactingStore_Accessor_ctor(TableLock_140683ec0* lock) throw(); // locks
void        CompactingStore_Accessor_dtor(TableLock_140683ec0* lock) throw(); // unlocks
const void* FffTriFileDataS_GetDiffMorph(void* table, TableLock_140683ec0* lock, uint32_t index) throw(); // the name at the index
void*       BSTObjectArena_Reserve(void* list) throw();                                            // adds an empty slot
void        BSFixedString_ctor(void* dest, const void* source) throw();                        // copies a name

// src: reasoned (the name table: count at 0x10)
struct NameTable_140683ec0
{
    uint8_t  unk00[0x10];
    uint32_t count; // 0x10
};

// src: reasoned
struct Owner_140683ec0
{
    void BSFaceGenMorphDataHead_GetDiffMorphNames(void* list);

    uint8_t              unk00[0x10];
    NameTable_140683ec0* table; // 0x10
};

// Copies up to 176 names from the table into the list, under the table lock.
void Owner_140683ec0::BSFaceGenMorphDataHead_GetDiffMorphNames(void* list)
{
    TableLock_140683ec0 lock;
    CompactingStore_Accessor_ctor(&lock);
    uint32_t count = table->count;
    if (count > 0xB0)
        count = 0xB0;
    for (uint32_t i = 0; i < count; ++i)
    {
        const void* name = FffTriFileDataS_GetDiffMorph(table, &lock, i);
        if (name)
        {
            void* slot = BSTObjectArena_Reserve(list);
            if (slot)
                BSFixedString_ctor(slot, name);
        }
    }
    CompactingStore_Accessor_dtor(&lock);
}
}   // namespace f4m_140683ec0

// @f4 0x140683f60
// BSFaceGenMorphDataHead::GetMorphByIndex   bsfacegenmorphdata.cpp:221
namespace f4m_140683f70 {
void* FffTriFileDataS_GetDiffMorph(void* arrays, void* context, uint32_t index);
void* FffTriFileDataS_GetStatMorph(void* arrays, void* context, uint32_t index);

struct LookupOwner {
    uint64_t reserved0;
    uint64_t reserved8;
    void* records;
    uint8_t mapping[0x6c];

    // src: reasoned name -- scans the byte-key mapping and resolves a record from one of the two arrays.
    void* FindRecord(void* context, uint8_t key);
};

void* LookupOwner::FindRecord(void* context, uint8_t key)
{
    void* found = nullptr;
    for (uint32_t i = 0; i < 0x6c; i += 2) {
        if (found)
            break;
        if (mapping[i] == key) {
            uint32_t slot = mapping[i + 1];
            void* match = nullptr;
            if (slot < 0xb0)
                match = FffTriFileDataS_GetDiffMorph(records, context, slot);
            else if (slot < 0xff)
                match = FffTriFileDataS_GetStatMorph(records, context, slot - 0xb0);
            found = match;
        }
    }
    return found;
}
}   // namespace f4m_140683f70

// @f4 0x140684000
// BSFaceGenMorphDataHead::GetDynamicMorph   bsfacegenmorphdata.cpp:243
namespace f4m_140684010 {
struct ModelKey {
    uint64_t value;
};

class ModelDatabase;
class ModelOwner;
ModelKey* FffTriFileDataS_GetDiffMorph(ModelDatabase* database, ModelOwner* owner, uint32_t index);
ModelKey* FffTriFileDataS_GetStatMorph(ModelDatabase* database, ModelOwner* owner, uint32_t index);

struct ModelIndexList {
    uint8_t unk00[0x10];
    ModelDatabase* database;
    uint8_t unk18[0x78];
    uint32_t flags;
    uint32_t unk94;
    union {
        uint8_t* heapBytes;
        uint8_t localBytes[8];
    };
    uint32_t count;

};

// Finds the listed model whose key equals key; indices below 0xb0 are primary, 0xb0 to 0xfe secondary.
ModelKey* BSFaceGenMorphDataHead_GetDynamicMorph(ModelIndexList* list, ModelOwner* owner, const ModelKey* key) {
    for (uint32_t i = 0; i < list->count; ++i) {
        const uint8_t* bytes = (list->flags & 0x80000000) ? list->localBytes : list->heapBytes;
        uint32_t index = bytes[i];
        ModelKey* model;
        if (index < 0xb0) {
            model = FffTriFileDataS_GetDiffMorph(list->database, owner, index);
        } else if (index < 0xff) {
            model = FffTriFileDataS_GetStatMorph(list->database, owner, index - 0xb0);
        } else {
            continue;
        }
        if (model && model->value == key->value) {
            return model;
        }
    }
    return 0;
}
}   // namespace f4m_140684010

// @f4 0x1406840c0
// BSFaceGenMorphDataHair::BSFaceGenMorphDataHair   bsfacegenmorphdata.cpp:481
namespace f4m_1406840d0 {
extern "C" void* DAT_142c4cc38;
extern "C" void* DAT_142ceb0a8;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct FUN_1406840d0_Struct {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
};

extern "C" FUN_1406840d0_Struct* BSFaceGenMorphDataHair_ctor(FUN_1406840d0_Struct* self, void* param)
{
    self->vtable = &DAT_142c4cc38;
    self->unk08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->unk10 = param;
    self->vtable = &DAT_142ceb0a8;
    uint32_t value = 0xFF;
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param) + 0x10) > 0) {
        value = 0;
    }
    self->unk18 = value;
    return self;
}
}   // namespace f4m_1406840d0

// @f4 0x140684100
// BSFaceGenMorphDataHair::~BSFaceGenMorphDataHair   bsfacegenmorphdata.cpp:489
namespace f4m_140684110 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void BSFaceGenMorphDataHair_dtor(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace f4m_140684110

// @f4 0x1406841e0
// BSFaceGenBaseMorphExtraData::AllocateBaseVerts   bsfacegenmorphdata.cpp:595
#pragma push_macro("MemoryManager_1406841f0")
namespace f4m_1406841f0 {
// addr: 0x1406841f0
// src: Fallout BSFaceGenBaseMorphExtraData::AllocateBaseVerts (PC_PDB_2019 0x1406841f0)

#define MemoryManager_1406841f0 MemoryManager
class MemoryManager_1406841f0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static MemoryManager_1406841f0* GetSingleton_1406841f0();
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980;

inline MemoryManager_1406841f0* MemoryManager_1406841f0::GetSingleton_1406841f0()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager_1406841f0*)&DAT_1438cc980;
}

struct NiPoint3_1406841f0
{
    float x, y, z;
    static void* operator new[](unsigned __int64 size)
    {
        return MemoryManager_1406841f0::GetSingleton_1406841f0()->Allocate(size, 0, false);
    }
};

struct BSFaceGenBaseMorphExtraData_1406841f0
{
    char pad[24];
    NiPoint3_1406841f0* pBaseVerts;
    unsigned int iVertsCount;
    unsigned int iVertsModelCount;
};

void BSFaceGenBaseMorphExtraData_AllocateBaseVerts(BSFaceGenBaseMorphExtraData_1406841f0* self)
{
    if (self->iVertsCount)
        self->pBaseVerts = new NiPoint3_1406841f0[self->iVertsCount];
    else
        self->pBaseVerts = 0;
}
}   // namespace f4m_1406841f0
#pragma pop_macro("MemoryManager_1406841f0")

// @f4 0x140684270
// BSFaceGenBaseMorphExtraData::FreeBaseVerts   bsfacegenmorphdata.cpp:617
namespace f4m_140684280 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void BSFaceGenBaseMorphExtraData_FreeBaseVerts(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, 0);
    }
}
}   // namespace f4m_140684280

// @f4 0x140684430
// BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData   bsfacegenmorphdata.cpp:557
namespace f4m_140684440 {
// src: PC_PDB_2019 0x140684440
// BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry* apMesh) (Shared/FaceGen/BSFaceGenMorphData.cpp):
// copies the base vertex positions of a dynamic face mesh (half floats) into the extra data.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFixedString;
class NiPoint3;

extern const BSFixedString BSFaceGenBaseMorphExtraData_sTag;   // the extra data's name

// src: PC_PDB_2019 (CompactingStore::Accessor)
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor() throw();
        ~Accessor() throw();

        void* pStore;       // 00
        void* pEntry;       // 08
    };
}

// src: PC_PDB_2019 (BSGraphics::Utility)
namespace BSGraphics
{
    namespace Utility
    {
        void ConvertHALFToNiPoint3Stream(const unsigned short* apSource, NiPoint3* apDest, unsigned int auiCount,
            unsigned int auiStride) throw();
    }
}

class BSDynamicTriShape;

// BSDynamicTriShape::LockDynamicDataForRead (src: PC_PDB_2019)
const unsigned short* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* apShape) throw();

// src: PC_PDB_2019 (BSGeometry, reduced)
class BSGeometry
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual BSDynamicTriShape* IsDynamicTriShape();   // 0b

    char pad008[0x150 - 0x8];
    unsigned __int64 uiVertexDesc;   // 150
};

// src: PC_PDB_2019 (BSDynamicTriShape, reduced)
class BSDynamicTriShape : public BSGeometry
{
public:
    void UnlockDynamicData() throw();

    char pad158[0x164 - 0x158];
    unsigned short usNumVertices;    // 164 (BSTriShape)
};

// src: PC_PDB_2019 (NiExtraData, reduced)
class NiExtraData
{
public:
    NiExtraData(const BSFixedString& arName) throw();
    virtual ~NiExtraData();

    char pad08[0x18 - 0x8];
};

// src: PC_PDB_2019 (BSFaceGenBaseMorphExtraData)
class BSFaceGenBaseMorphExtraData : public NiExtraData
{
public:
    BSFaceGenBaseMorphExtraData(BSGeometry* apMesh);
    virtual ~BSFaceGenBaseMorphExtraData();

protected:
    void AllocateBaseVerts() throw();

    NiPoint3* pBaseVerts;               // 18
    unsigned int iVertsCount;           // 20
    unsigned int iVertsModelCount;      // 24
};

BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData(BSGeometry* apMesh) throw() : NiExtraData(BSFaceGenBaseMorphExtraData_sTag)
{
    MemoryContextScope scope(0x50);
    BSDynamicTriShape* pDynamicShape = apMesh->IsDynamicTriShape();
    if (pDynamicShape) {
        iVertsCount = iVertsModelCount = pDynamicShape->usNumVertices;
        AllocateBaseVerts();
        CompactingStore::Accessor maccess;
        NiPoint3* pDest = pBaseVerts;
        const unsigned short* pSource = BSDynamicTriShape_LockDynamicDataForRead(pDynamicShape);
        BSGraphics::Utility::ConvertHALFToNiPoint3Stream(pSource, pDest, iVertsCount,
            (unsigned int)(pDynamicShape->uiVertexDesc >> 2) & 0x3c);
        pDynamicShape->UnlockDynamicData();
    } else {
        pBaseVerts = 0;
        iVertsCount = 0;
        iVertsModelCount = 0;
    }
}
}   // namespace f4m_140684440

// @f4 0x140684530
// BSFaceGenBaseMorphExtraData::~BSFaceGenBaseMorphExtraData   bsfacegenmorphdata.cpp:586
namespace f4m_140684540 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142ceb188[];
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(Object*);

void BSFaceGenBaseMorphExtraData_dtor(Object* apThis)
{
	unsigned __int64 v0 = apThis->u18;
	apThis->pVtable = DAT_142ceb188;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	NiExtraData_dtor(apThis);
}
}   // namespace f4m_140684540

// @f4 0x1406845a0
// BSFaceGenBaseMorphExtraData::AccessBaseVerts   bsfacegenmorphdata.cpp:635
namespace f4m_1406845b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSFaceGenBaseMorphExtraData_AccessBaseVerts(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1406845b0

// @f4 0x1406845b0
// BSFaceGenBaseMorphExtraData::ResetAllBaseVertices   bsfacegenmorphdata.cpp:673
namespace f4m_1406845c0 {
extern "C" void* BSDynamicTriShape_LockDynamicDataForRead(void* self);
extern "C" void BSDynamicTriShape_UnlockDynamicData(void* self);
extern "C" void CompactingStore_Accessor_ctor(void* self);
extern "C" void CompactingStore_Accessor_dtor(void* self);
extern "C" void BSGraphics_Utility_ConvertHALFToNiPoint3Stream(void* self, void* a, uint32_t b, uint32_t c);

struct Cls_1406845c0 {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[4];
    uint32_t unk24;
};

struct Cls_1406845c0_b {
    uint8_t unk00[0x150];
    uint32_t unk150;
};

extern "C" void BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(Cls_1406845c0* self, Cls_1406845c0_b* other)
{
    if (other == nullptr) {
        return;
    }
    void* rdi = BSDynamicTriShape_LockDynamicDataForRead(other);
    uint64_t ebx = other->unk150;
    uint8_t local[0x10];
    ebx = (ebx >> 2) & 0x3c;
    CompactingStore_Accessor_ctor(local);
    BSGraphics_Utility_ConvertHALFToNiPoint3Stream(rdi, self->unk18, self->unk24, static_cast<uint32_t>(ebx));
    BSDynamicTriShape_UnlockDynamicData(other);
    CompactingStore_Accessor_dtor(local);
}
}   // namespace f4m_1406845c0

// @f4 0x140684640
// BSFaceGenBaseMorphExtraData::InitSDM   bsfacegenmorphdata.cpp:656
namespace f4m_140684650 {
extern "C" void* BSFixedString_ctor_2(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_op_assign(void* self, void* str);
extern "C" char DAT_142ceb634;
extern "C" char BSFaceGenBaseMorphExtraData_sTag;

extern "C" void BSFaceGenBaseMorphExtraData_InitSDM()
{
    char buffer[8];
    void* str = BSFixedString_ctor_2(buffer, &DAT_142ceb634);
    BSFixedString_op_assign(&BSFaceGenBaseMorphExtraData_sTag, str);
    BSFixedString_dtor(buffer);
}
}   // namespace f4m_140684650

// @f4 0x140684680
// BSFaceGenBaseMorphExtraData::KillSDM   bsfacegenmorphdata.cpp:664
namespace f4m_140684690 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const char* pString);
    ~BSFixedString();
    void* m_pData;   // +0x00
};

// The global fixed string.  src: data in the executable
extern "C" BSFixedString BSFaceGenBaseMorphExtraData_sTag;

// Swaps the two fixed strings.  src: traced callee
extern "C" void BSFixedString_op_assign(BSFixedString* pFirst, BSFixedString* pSecond);

// Swaps the global string with an empty one.  src: reasoned name
void BSFaceGenBaseMorphExtraData_KillSDM()
{
    BSFixedString_op_assign(&BSFaceGenBaseMorphExtraData_sTag, &BSFixedString(NULL));
}
}   // namespace f4m_140684690

// @f4 0x140684700
// BSVisit::TraverseScenegraphGeometries<ExtractWrinkleDataFunctor>   bsnodevisitation.h:130
namespace f4m_140684710 {
struct Node_140684710;
struct Leaf_140684710;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140684710 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140684710* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140684710* AsLeaf();
};

struct Node_140684710 {
    uint8_t unk00[0x128];
    Object_140684710** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int ExtractWrinkleDataFunctor_op_call(void* visitor, Leaf_140684710* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140684710* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140684710* leaf = object->AsLeaf()) {
            result = ExtractWrinkleDataFunctor_op_call(visitor, leaf);
        } else if (Node_140684710* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140684710* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140684710

// @f4 0x1406847d0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:43
namespace f4m_1406847e0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_1406847e0

// @f4 0x140684800
// BSTSmallArray<unsigned char,4>::BSTSmallArray<unsigned char,4>   bstsmallarray.inl:129
namespace f4m_140684810 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140684810

// @f4 0x140684890
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::~BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:155
namespace f4m_1406848a0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1406848a0

// @f4 0x1406848d0
// BSTSmallArray<unsigned char,4>::~BSTSmallArray<unsigned char,4>
namespace f4m_1406848e0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_1406848e0

// @f4 0x140684920
// WrinkleWeightData::~WrinkleWeightData   bsfacegenmorphdata.h:93
namespace f4m_140684930 {
// Unregisters the creator held by an ownership wrapper around an auto-registering
// factory creator and clears the wrapper's handle.
// src: reasoned, from the neighbouring auto-register creator code and the
// factory manager's registration guard used here.

class CombatObjectBase;
template <class T, class TManager>
class BSTCreateFactoryManager;

// The factory manager's registration guard state word, and the manager object.
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Takes the guard for the manager once, then adds or removes a creator.
void MemoryManager_UpdateInitState(void* manager, int32_t* guardState);
void MemoryManager_Deallocate(void* manager, void* creator, bool remove);

// Wrapper that owns the creator it registers with the manager.
class CreatorHolder {
public:
    void WrinkleWeightData_dtor();

    void* owner;        // unread by this function
    void* creator;      // registered with the factory manager
};

void CreatorHolder::WrinkleWeightData_dtor()
{
    void* creator = this->creator;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, creator, false);
    this->creator = 0;
}
}   // namespace f4m_140684930

// @f4 0x140684bb0
// BSFaceGenBaseMorphExtraData::`scalar deleting destructor'
namespace f4m_140684bc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

inline void* GetMemoryManager_140684bc0()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct NiExtraData_FUN_141b96670 {
    virtual ~NiExtraData_FUN_141b96670() throw();
    char unknown[0x10];
};

struct BSFaceGenBaseMorphExtraData : NiExtraData_FUN_141b96670 {
    void* morphData;

    ~BSFaceGenBaseMorphExtraData() throw()
    {
        void* buffer = morphData;
        if (buffer) {
            void* manager = GetMemoryManager_140684bc0();
            MemoryManager_Deallocate(manager, buffer, false);
        }
    }

    static void operator delete(void* memory)
    {
        MemoryManager_Deallocate(GetMemoryManager_140684bc0(), memory, false);
    }

    void* BSFaceGenBaseMorphExtraData_scalar_deleting_destructor(uint32_t flags);
};

void* BSFaceGenBaseMorphExtraData::BSFaceGenBaseMorphExtraData_scalar_deleting_destructor(uint32_t flags)
{
    this->BSFaceGenBaseMorphExtraData::~BSFaceGenBaseMorphExtraData();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_140684bc0

// @f4 0x140684c60
// BSFaceGenMorphData::`scalar deleting destructor'
namespace f4m_140684c70 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140684c70 {
public:
    void* vtbl;         // +0x00

    Cls140684c70* BSFaceGenMorphData_scalar_deleting_destructor(int flags);
};

Cls140684c70* Cls140684c70::BSFaceGenMorphData_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140684c70

// @f4 0x140684cc0
// BSFaceGenMorphDataHair::`scalar deleting destructor'
namespace f4m_140684cd0 {
extern char DAT_142c4cc38;
extern long NiRefObject_ms_uiObjects;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140684cd0 {
public:
    void* vtbl;         // +0x00

    Cls140684cd0* BSFaceGenMorphDataHair_scalar_deleting_destructor(int flags);
};

Cls140684cd0* Cls140684cd0::BSFaceGenMorphDataHair_scalar_deleting_destructor(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140684cd0

// @f4 0x140684d20
// BSFaceGenMorphDataHead::`scalar deleting destructor'
namespace f4m_140684d30 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenMorphDataHead_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenMorphDataHead_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenMorphDataHead_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140684d30

// @f4 0x140684d80
// WrinkleWeightData::`scalar deleting destructor'
namespace f4m_140684d90 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct Object_140684d90 {
    void* unk00;                     
    void* block;                     
};

Object_140684d90* WrinkleWeightData_scalar_deleting_destructor(Object_140684d90* object, int flags)
{
    void* block = object->block;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
    object->block = 0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140684d90

// @f4 0x140684e40
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Add   bstarray.inl:602
namespace f4m_140684e50 {
// src: PDB 1.10.155

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;

    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() {
        return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add_140684e50(T&& item);
};

template <>
uint32_t BSTArray<uint8_t, BSTSmallArrayHeapAllocator<4>>::Add_140684e50(uint8_t&& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(uint8_t));
    ::new (static_cast<uint8_t*>(GetData()) + idx) uint8_t(item);
    return idx;
}
}   // namespace f4m_140684e50

// @f4 0x140684eb0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::AddUninitialized   bstarray.inl:731
namespace f4m_140684ec0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize1(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x1);
}
}   // namespace f4m_140684ec0

// @f4 0x140684ef0
// BSTArray<unsigned char,BSTSmallArrayHeapAllocator<4> >::Clear   bstarray.inl:1188
namespace f4m_140684f00 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140684f00 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140684f00 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140684f00 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140684f00::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140684f00

// @f4 0x140684f40
// BSFaceGenBaseMorphExtraData::GetRTTI   bsfacegenmorphdata.h:182
namespace f4m_140684f50 {
struct NiRTTI;
extern const NiRTTI BSFaceGenBaseMorphExtraData_ms_RTTI;

class BSFaceGenBaseMorphExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenBaseMorphExtraData::GetRTTI() const
{
    return &BSFaceGenBaseMorphExtraData_ms_RTTI;
}
}   // namespace f4m_140684f50

// @f4 0x140684f50
// BSFaceGenMorphData::GetRTTI   bsfacegenmorphdata.h:59
namespace f4m_140684f60 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphData_ms_RTTI;

class BSFaceGenMorphData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphData::GetRTTI() const
{
    return &BSFaceGenMorphData_ms_RTTI;
}
}   // namespace f4m_140684f60

// @f4 0x140684f60
// BSFaceGenMorphDataHair::GetRTTI   bsfacegenmorphdata.h:148
namespace f4m_140684f70 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphDataHair_ms_RTTI;

class BSFaceGenMorphDataHair {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHair::GetRTTI() const
{
    return &BSFaceGenMorphDataHair_ms_RTTI;
}
}   // namespace f4m_140684f70

// @f4 0x140684f70
// BSFaceGenMorphDataHead::GetRTTI   bsfacegenmorphdata.h:110
namespace f4m_140684f80 {
struct NiRTTI;
extern const NiRTTI BSFaceGenMorphDataHead_ms_RTTI;

class BSFaceGenMorphDataHead {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenMorphDataHead::GetRTTI() const
{
    return &BSFaceGenMorphDataHead_ms_RTTI;
}
}   // namespace f4m_140684f80

// @f4 0x140684f80
// BSFaceGenMorphData::IsBhkBlendCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_140684f90 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkBlendCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684f90

// @f4 0x140684f90
// BSFaceGenMorphData::IsBhkLimitedHingeConstraint   bsfacegenmorphdata.h:59
namespace f4m_140684fa0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkLimitedHingeConstraint(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fa0

// @f4 0x140684fa0
// BSFaceGenMorphData::IsBhkNiCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_140684fb0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkNiCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fb0

// @f4 0x140684fb0
// BSFaceGenMorphData::IsBhkRigidBody   bsfacegenmorphdata.h:59
namespace f4m_140684fc0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsBhkRigidBody(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fc0

// @f4 0x140684fc0
// BSFaceGenMorphData::IsDynamicTriShape   bsfacegenmorphdata.h:59
namespace f4m_140684fd0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsDynamicTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fd0

// @f4 0x140684fd0
// BSFaceGenMorphData::IsFadeNode   bsfacegenmorphdata.h:59
namespace f4m_140684fe0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsFadeNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684fe0

// @f4 0x140684fe0
// BSFaceGenMorphData::IsGeometry   bsfacegenmorphdata.h:59
namespace f4m_140684ff0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsGeometry(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140684ff0

// @f4 0x140684ff0
// BSFaceGenMorphData::IsLight   bsfacegenmorphdata.h:59
namespace f4m_140685000 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLight(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685000

// @f4 0x140685000
// BSFaceGenMorphData::IsLinesGeom   bsfacegenmorphdata.h:59
namespace f4m_140685010 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsLinesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685010

// @f4 0x140685010
// BSFaceGenMorphData::IsMultiBoundNode   bsfacegenmorphdata.h:59
namespace f4m_140685020 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsMultiBoundNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685020

// @f4 0x140685020
// BSFaceGenMorphData::IsNiGeometry   bsfacegenmorphdata.h:59
namespace f4m_140685030 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiGeometry(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685030

// @f4 0x140685030
// BSFaceGenMorphData::IsNiTriBasedGeom   bsfacegenmorphdata.h:59
namespace f4m_140685040 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriBasedGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685040

// @f4 0x140685040
// BSFaceGenMorphData::IsNiTriShape   bsfacegenmorphdata.h:59
namespace f4m_140685050 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNiTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685050

// @f4 0x140685050
// BSFaceGenMorphData::IsNode   bsfacegenmorphdata.h:59
namespace f4m_140685060 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685060

// @f4 0x140685060
// BSFaceGenMorphData::IsNode   bsfacegenmorphdata.h:59
namespace f4m_140685070 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsNode_2(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685070

// @f4 0x140685070
// BSFaceGenMorphData::IsParticleSystem   bsfacegenmorphdata.h:59
namespace f4m_140685080 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticleSystem(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685080

// @f4 0x140685080
// BSFaceGenMorphData::IsParticlesGeom   bsfacegenmorphdata.h:59
namespace f4m_140685090 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsParticlesGeom(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_140685090

// @f4 0x140685090
// BSFaceGenMorphData::IsSegmentedTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850a0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSegmentedTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850a0

// @f4 0x1406850a0
// BSFaceGenMorphData::IsSubIndexTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850b0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSubIndexTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850b0

// @f4 0x1406850b0
// BSFaceGenMorphData::IsSwitchNode   bsfacegenmorphdata.h:59
namespace f4m_1406850c0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsSwitchNode(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850c0

// @f4 0x1406850c0
// BSFaceGenMorphData::IsTriShape   bsfacegenmorphdata.h:59
namespace f4m_1406850d0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriShape(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850d0

// @f4 0x1406850d0
// BSFaceGenMorphData::IsTriStrips   bsfacegenmorphdata.h:59
namespace f4m_1406850e0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsTriStrips(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850e0

// @f4 0x1406850e0
// BSFaceGenMorphData::IsbhkNPCollisionObject   bsfacegenmorphdata.h:59
namespace f4m_1406850f0 {
class BSFaceGenMorphData;

int BSFaceGenMorphData_IsbhkNPCollisionObject(const BSFaceGenMorphData*)
{
    return 0;
}
}   // namespace f4m_1406850f0

// @f4 0x1406850f0
// FffTriFileDataS::NumAdditionalVerts   trifileio.hpp:340
namespace f4m_140685100 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140685100 {
    uint8_t unknown0[64];
    int value;
};

// Reads the value through argument 1.
int FffTriFileDataS_NumAdditionalVerts(Owner_140685100* p) { return p->value; }
}   // namespace f4m_140685100

// @f4 0x140685100
// FffTriMorphS::QName   trifileio.hpp:232
namespace f4m_140685110 {
// Returns the object itself.
void* FffTriMorphS_QName(void* self) { return self; }
}   // namespace f4m_140685110

// @f4 0x140685110
// BSResource::ID::Set   bsresourceid.h:143
namespace f4m_140685120 {
void BSResource_ID_GenerateFromPath(void* apThis);

void* BSResource_ID_Set(void* apThis)
{
	BSResource_ID_GenerateFromPath(apThis);
	return apThis;
}
}   // namespace f4m_140685120

// @f4 0x142a53b10
// `dynamic initializer for 'BSFaceGenMorphData::Morphs''   bsfacegenmorphdata.cpp:84
namespace f4m_142a53b20 {
struct FacialControl {
    const char* internedName;
    bool enabled;
};

extern FacialControl BSFaceGenMorphData_Morphs[54];
extern void BSFixedString_ctor_2(const char** slot, const char* name);
extern int atexit_f(void (*cleanup)());
extern void destroy_Morphs();

static inline void InitializeControl(FacialControl& control, const char* name, bool enabled)
{
    BSFixedString_ctor_2(&control.internedName, name);
    control.enabled = enabled;
}

// src: facial animation channel names and the registered array cleanup.
int init_Morphs()
{
    InitializeControl(BSFaceGenMorphData_Morphs[0], "BrowSqueeze", true);
    InitializeControl(BSFaceGenMorphData_Morphs[1], "JawFwd", false);
    InitializeControl(BSFaceGenMorphData_Morphs[2], "JawOpen", false);
    InitializeControl(BSFaceGenMorphData_Morphs[3], "LBrowOutUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[4], "LCheekUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[5], "LFrown", false);
    InitializeControl(BSFaceGenMorphData_Morphs[6], "LJaw", false);
    InitializeControl(BSFaceGenMorphData_Morphs[7], "LLipCornerIn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[8], "LLipCornerOut", false);
    InitializeControl(BSFaceGenMorphData_Morphs[9], "LLwrLidDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[10], "LLwrLidUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[11], "LLwrLipDn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[12], "LLwrLipUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[13], "LMidBrowDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[14], "LMidBrowUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[15], "LNoseUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[16], "LOutBrowDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[17], "LSmile", false);
    InitializeControl(BSFaceGenMorphData_Morphs[18], "LUprLidDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[19], "LUprLidUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[20], "LUprLipDn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[21], "LUprLipUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[22], "LwrLipFunnel", false);
    InitializeControl(BSFaceGenMorphData_Morphs[23], "LwrLipRollIn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[24], "LwrLipRollOut", false);
    InitializeControl(BSFaceGenMorphData_Morphs[25], "Pucker", false);
    InitializeControl(BSFaceGenMorphData_Morphs[26], "RBrowOutUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[27], "RCheekUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[28], "RFrown", false);
    InitializeControl(BSFaceGenMorphData_Morphs[29], "RJaw", false);
    InitializeControl(BSFaceGenMorphData_Morphs[30], "RLipCornerIn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[31], "RLipCornerOut", false);
    InitializeControl(BSFaceGenMorphData_Morphs[32], "RLwrLidDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[33], "RLwrLidUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[34], "RLwrLipDn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[35], "RLwrLipUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[36], "RMidBrowDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[37], "RMidBrowUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[38], "RNoseUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[39], "ROutBrowDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[40], "RSmile", false);
    InitializeControl(BSFaceGenMorphData_Morphs[41], "RUprLidDn", true);
    InitializeControl(BSFaceGenMorphData_Morphs[42], "RUprLidUp", true);
    InitializeControl(BSFaceGenMorphData_Morphs[43], "RUprLipDn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[44], "RUprLipUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[45], "StickyLips", false);
    InitializeControl(BSFaceGenMorphData_Morphs[46], "UprLipFunnel", false);
    InitializeControl(BSFaceGenMorphData_Morphs[47], "UprLipRollIn", false);
    InitializeControl(BSFaceGenMorphData_Morphs[48], "UprLipRollOut", false);
    InitializeControl(BSFaceGenMorphData_Morphs[49], "Tongue", false);
    InitializeControl(BSFaceGenMorphData_Morphs[50], "LookUp", false);
    InitializeControl(BSFaceGenMorphData_Morphs[51], "LookDown", false);
    InitializeControl(BSFaceGenMorphData_Morphs[52], "LookLeft", false);
    InitializeControl(BSFaceGenMorphData_Morphs[53], "LookRight", false);
    return atexit_f(destroy_Morphs);
}
}   // namespace f4m_142a53b20

// @f4 0x142a540a0
// `dynamic initializer for 'BSFaceGenBaseMorphExtraData::ms_RTTI''   bsfacegenmorphdata.cpp:38
namespace f4m_142a540b0 {
extern unsigned char BSFaceGenBaseMorphExtraData_ms_RTTI[];
extern unsigned char NiExtraData_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, void*);

void init_ms_RTTI()
{
    NiRTTI_ctor(BSFaceGenBaseMorphExtraData_ms_RTTI, "BSFaceGenBaseMorphExtraData", NiExtraData_ms_RTTI);
}
}   // namespace f4m_142a540b0

// @f4 0x142a540c0
// `dynamic initializer for 'BSFaceGenMorphData::ms_RTTI''   bsfacegenmorphdata.cpp:39
namespace f4m_142a540d0 {
extern unsigned char BSFaceGenMorphData_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, int);

void init_ms_RTTI_2()
{
    NiRTTI_ctor(BSFaceGenMorphData_ms_RTTI, "BSFaceGenMorphData", 0);
}
}   // namespace f4m_142a540d0

// @f4 0x142a540e0
// `dynamic initializer for 'BSFaceGenMorphDataHair::ms_RTTI''   bsfacegenmorphdata.cpp:41
namespace f4m_142a540f0 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSFaceGenMorphDataHair_ms_RTTI;
extern uint8_t BSFaceGenMorphData_ms_RTTI;
}

// src: string BSFaceGenMorphDataHair; registers this Gamebryo type.
void RegisterType_BSFaceGenMorphDataHair()
{
    NiRTTI_ctor(&BSFaceGenMorphDataHair_ms_RTTI, "BSFaceGenMorphDataHair", &BSFaceGenMorphData_ms_RTTI);
}
}   // namespace f4m_142a540f0

// @f4 0x142a54100
// `dynamic initializer for 'BSFaceGenMorphDataHead::ms_RTTI''   bsfacegenmorphdata.cpp:40
namespace f4m_142a54110 {
extern unsigned char BSFaceGenMorphData_ms_RTTI[];
extern unsigned char BSFaceGenMorphDataHead_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, void*);

void init_ms_RTTI_3()
{
    NiRTTI_ctor(BSFaceGenMorphDataHead_ms_RTTI, "BSFaceGenMorphDataHead", BSFaceGenMorphData_ms_RTTI);
}
}   // namespace f4m_142a54110

// @f4 0x142a54120
// `dynamic initializer for 'BSFaceGenBaseMorphExtraData::sTag''   bsfacegenmorphdata.cpp:47
namespace f4m_142a54130 {
void BSFixedString_ctor_3(void* object);
void atexit_f(void (*callback)());
void destroy_sTag();
extern uint64_t BSFaceGenBaseMorphExtraData_sTag;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_sTag() {
    BSFixedString_ctor_3(&BSFaceGenBaseMorphExtraData_sTag);
    atexit_f(destroy_sTag);
}
}   // namespace f4m_142a54130

// @f4 0x142bb7480
// `dynamic atexit destructor for 'BSFaceGenMorphData::Morphs''
namespace f4m_142bb7490 {
struct Element_142bb7490 {
    char data[0x10];
};
extern Element_142bb7490 BSFaceGenMorphData_Morphs[54];
void BSFixedString_dtor(Element_142bb7490* element);  // destroys one element

// Destroys the 54 elements of the global array at 0x145a00f00 at exit, last first.
void destroy_Morphs()
{
    Element_142bb7490* element = BSFaceGenMorphData_Morphs + 54;
    int count = 53;
    do {
        --element;
        BSFixedString_dtor(element);
    } while (--count >= 0);
}
}   // namespace f4m_142bb7490

// @f4 0x142bb74c0
// `dynamic atexit destructor for 'BSFaceGenBaseMorphExtraData::sTag''
namespace f4m_142bb74d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFaceGenBaseMorphExtraData_sTag;
void BSFixedString_dtor(void *object);

void destroy_sTag_2() { BSFixedString_dtor(&BSFaceGenBaseMorphExtraData_sTag); }
}   // namespace f4m_142bb74d0
