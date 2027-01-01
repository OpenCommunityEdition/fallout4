#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <windows.h>
#include <string.h>
#include <cstring>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include <DirectXMath.h>
#include <stddef.h>

// @f4 0x140139260
// DestructibleObjectStage::CreateReplacementModel   bgsdestructibleobjectform.cpp:166
namespace f4m_140139270 {
// The engine's memory manager.  src: shared symbol (?Allocate@MemoryManager@@IEAAPEAX_KI_N@Z)
class MemoryManager {
public:
    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abZero);
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* apManager, int* apiState);

// The engine's allocation front end (inlined into its callers).
// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 (BGSModelMaterialSwap), 64 bytes
class BGSModelMaterialSwap {
public:
    BGSModelMaterialSwap() throw();

private:
    uint8_t m_data[0x40];       // +0x00
};

// src: PC_PDB_2019 (DestructibleObjectStage), 48 bytes
class DestructibleObjectStage {
public:
    void CreateReplacementModel();

private:
    uint8_t cModelDamageStage;          // +0x00
    uint8_t cHealthPercentage;          // +0x01
    uint8_t cFlags;                     // +0x02
    uint8_t m_pad003;                   // +0x03
    uint32_t iSelfDamagePerSecond;      // +0x04
    void* pExplosion;                   // +0x08
    void* pDebris;                      // +0x10
    uint32_t iDebrisCount;              // +0x18
    uint8_t m_pad01c[4];                // +0x1c
    BGSModelMaterialSwap* pReplacementModel;    // +0x20
    class BSFixedString {
    public:
        void* pData;
    } cSequenceName;                    // +0x28
};

// src: PC_PDB_2019 0x140139270
//
// Brings up the stage's replacement model once.  The constructor does not
// throw, so `new` needs no exception state and the allocation failure path
// simply leaves the slot null.
void DestructibleObjectStage::CreateReplacementModel()
{
    if (pReplacementModel == NULL)
        pReplacementModel = new BGSModelMaterialSwap();
}
}   // namespace f4m_140139270

// @f4 0x1401392d0
// DestructibleObjectStage::Copy   bgsdestructibleobjectform.cpp:2440
namespace f4m_1401392e0 {
// Copy-assignment of a polymorphic record with a smart pointer and an owned array.
// src: reasoned name

extern "C" {
    void MemoryManager_UpdateInitState(void* manager, void* state);
    void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t count, uint32_t flags);
    void* BGSModelMaterialSwap_ctor(void* block);
    void BSFixedString_op_assign(void* dst, void* src);
}

extern int DAT_1438cce00;
extern char DAT_1438cc980[];

struct Clonable {
    virtual void Release(uint32_t amount) = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void CopyFrom(void* other) = 0;
};

struct OwnedArray {
    uint32_t size;
};

struct Record {
    uint8_t f00;
    uint8_t f01;
    uint8_t f02;
    uint8_t pad03;
    uint32_t f04;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad1c;
    Clonable* ptr20;
    OwnedArray arr28;
};

void DestructibleObjectStage_Copy(Record* self, Record* src)
{
    if (!src) return;

    self->f01 = src->f01;
    self->f04 = src->f04;
    self->f00 = src->f00;
    self->f02 = src->f02;
    self->f08 = src->f08;
    self->f10 = src->f10;
    self->f18 = src->f18;

    if (self->ptr20) {
        self->ptr20->Release(1);
        self->ptr20 = nullptr;
    }

    if (src->ptr20) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* block = MemoryManager_Allocate(DAT_1438cc980, 0x40, 0, 0);
        Clonable* clone = nullptr;
        if (block)
            clone = static_cast<Clonable*>(BGSModelMaterialSwap_ctor(block));
        self->ptr20 = clone;
        Clonable*& target = self->ptr20;
        target->CopyFrom(src->ptr20);
    }

    BSFixedString_op_assign(&self->arr28, &src->arr28);
}
}   // namespace f4m_1401392e0

// @f4 0x140139440
// DestructibleObjectData::~DestructibleObjectData   bgsdestructibleobjectform.cpp:128
namespace f4m_140139450 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class Releasable {
public:
    virtual void Destroy(uint32_t flags);
};

struct Counted {
    virtual void Destroy(uint32_t flags);
    uint8_t unk08[0x28];
    int32_t refCount;
};

struct Node {
    uint8_t unk00[0x20];
    Releasable* owner;
    BSFixedString name;
};

class NodeTable_FUN_140139450 {
public:
    void DestructibleObjectData_dtor();
    uint8_t unk00[4];
    uint8_t count;
    uint8_t unk05[3];
    Node** nodes;
    uint8_t unk10[0x10];
    Counted* shared;
};

void NodeTable_FUN_140139450::DestructibleObjectData_dtor()
{
    for (uint32_t i = 0; i < count; ++i) {
        Node* node = nodes[i];
        if (node) {
            if (node->owner)
                node->owner->Destroy(1);
            node->name.~BSFixedString();
            HeapFree(node);
        }
    }
    HeapFree(nodes);
    Counted* old = shared;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->Destroy(1);
    }
}
}   // namespace f4m_140139450

// @f4 0x1401395c0
// BGSDestructibleObjectForm::ClearDataComponent   bgsdestructibleobjectform.cpp:198
namespace f4m_1401395d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void DestructibleObjectData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BGSDestructibleObjectForm_ClearDataComponent(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[1]);
    if (ptr != nullptr) {
        DestructibleObjectData_dtor(ptr);
        HeapFree(ptr);
        self[1] = nullptr;
        return;
    }
    self[1] = nullptr;
}
}   // namespace f4m_1401395d0

// @f4 0x140139940
// BGSDestructibleObjectForm::CopyComponent   bgsdestructibleobjectform.cpp:2083
namespace f4m_140139950 {
// MemoryManager bootstrap state and the shared allocator buffer.  src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* pFence);                       // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* pBuffer, size_t uiSize, unsigned int uiAlign, bool bZeroed); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* pBuffer, void* pBlock, bool bAligned);                // MemoryManager::Deallocate
void BSFixedString_dtor(void* pSelf);                                              // BSFixedString::~BSFixedString
void DestructibleObjectData_dtor(void* pSelf);                                              // DestructibleObjectData::~DestructibleObjectData
void** BGSDestructibleObjectForm_AllocateStages(void* pSelf, unsigned __int8 ucCount);                   // BGSDestructibleObjectForm::AllocateStages
void DestructibleObjectStage_Copy(void* pDest, void* pSource);                                // DestructibleObjectStage::Copy
void BGSTypedFormValuePair_Copy(void** ppDest, void* pSource);                              // BSTArray copy of damage types
void BGSTypedFormValuePair_Clear(void* pDest);                                              // BSTArray clear of damage types

// src: PDB 1.10.155
class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();
};

// src: PDB 1.10.155
class DestructibleObjectStage
{
public:
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    void* pExplosion;
    void* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// src: PDB 1.10.155
struct DestructibleObjectData
{
    unsigned int iHealth;
    unsigned __int8 cNumStages;
    unsigned __int8 cFlags;
    DestructibleObjectStage** pStagesArray;
    void* pDamageTypesA;
    int iReplacementModelRefCount;
    void* spPreloadedReplacementModels;
};

// src: PC_PDB_2019 0x140139950
class BaseFormComponent
{
public:
    virtual void BaseFormComponent_CopyComponent(BaseFormComponent* apFetch);
};

class BGSDestructibleObjectForm;

// src: PC_PDB_2019 0x140139950
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x140139950
void BGSDestructibleObjectForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSDestructibleObjectForm* pCopy = dynamic_cast<BGSDestructibleObjectForm*>(apCopyFC);
    if (pCopy == nullptr)
        return;

    DestructibleObjectData* pCopyData = pCopy->pData;
    if (pCopyData != nullptr)
    {
        if (this->pData == nullptr)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            DestructibleObjectData* pData = (DestructibleObjectData*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
            if (pData != nullptr)
            {
                pData->iHealth = 0;
                pData->cNumStages = 0;
                pData->cFlags = 0;
                pData->pStagesArray = nullptr;
                pData->pDamageTypesA = nullptr;
                pData->iReplacementModelRefCount = 0;
                pData->spPreloadedReplacementModels = nullptr;
            }
            else
            {
                pData = nullptr;
            }
            this->pData = pData;
        }
        else
        {
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
            {
                DestructibleObjectStage* pStage = this->pData->pStagesArray[i];
                if (pStage != nullptr)
                {
                    if (pStage->pReplacementModel != nullptr)
                        delete pStage->pReplacementModel;
                    BSFixedString_dtor(&pStage->cSequenceName);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    MemoryManager_Deallocate(DAT_1438cc980, pStage, false);
                }
            }
            DestructibleObjectStage** ppStages = this->pData->pStagesArray;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, ppStages, false);
            this->pData->pStagesArray = nullptr;
        }

        this->pData->cFlags = pCopyData->cFlags;
        this->pData->iHealth = pCopyData->iHealth;
        this->pData->cNumStages = pCopyData->cNumStages;
        if (this->pData->cNumStages != 0)
        {
            this->pData->pStagesArray = (DestructibleObjectStage**)BGSDestructibleObjectForm_AllocateStages(this, this->pData->cNumStages);
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
                DestructibleObjectStage_Copy(this->pData->pStagesArray[i], pCopyData->pStagesArray[i]);
        }

        if (pCopyData->pDamageTypesA != nullptr)
            BGSTypedFormValuePair_Copy(&this->pData->pDamageTypesA, pCopyData->pDamageTypesA);
        else
            BGSTypedFormValuePair_Clear(&this->pData->pDamageTypesA);
    }
    else
    {
        DestructibleObjectData* pOldData = this->pData;
        if (pOldData != nullptr)
        {
            DestructibleObjectData_dtor(pOldData);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pOldData, false);
        }
        this->pData = nullptr;
    }
}
}   // namespace f4m_140139950

// @f4 0x140139df0
// BGSDestructibleObjectForm::InitHealthFromOwner   bgsdestructibleobjectform.cpp:2322
namespace f4m_140139e00 {
extern "C" void* BSTSingletonImplicit_QInstance();

struct Cls_140139e00 {
    uint8_t unk00[8];
    int* ptr08;
};

struct Cls_140139e00_arg {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Cls_140139e00_vt {
    uint8_t unk00[8];
    float (*fn08)(void*, void*);
};

struct Cls_140139e00_130 {
    Cls_140139e00_vt* vt;
};

extern "C" void BGSDestructibleObjectForm_InitHealthFromOwner(Cls_140139e00* self, Cls_140139e00_arg* arg)
{
    if (self->ptr08 == nullptr) {
        return;
    }
    if (arg == nullptr) {
        return;
    }
    if (arg->b1a != 0x2d) {
        return;
    }
    void* rax = BSTSingletonImplicit_QInstance();
    Cls_140139e00_130* p130 = reinterpret_cast<Cls_140139e00_130*>(reinterpret_cast<uint8_t*>(arg) + 0x130);
    Cls_140139e00_vt* vt = p130->vt;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd8);
    float result = vt->fn08(p130, rdx);
    int* out = self->ptr08;
    *out = static_cast<int>(result);
}
}   // namespace f4m_140139e00

// @f4 0x140139e50
// BGSDestructibleObjectForm::AllocateStages   bgsdestructibleobjectform.cpp:2341
namespace f4m_140139e60 {
struct BSStringPoolEntry;  // src: PDB 1.10.155
struct BGSExplosion;       // src: PDB 1.10.155
struct BGSDebris;          // src: PDB 1.10.155
struct BGSModelMaterialSwap; // src: PDB 1.10.155
struct BGSDestructibleObjectForm; // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];  // MemoryManager cbuffer
extern unsigned DAT_1438cce00;         // MemoryManager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

// BSFixedString is one pointer wide.  // src: PDB 1.10.155
struct BSFixedString
{
    BSStringPoolEntry* pData;
};

void BSFixedString_ctor(BSFixedString* self);  // BSFixedString::BSFixedString  // src: PDB 1.10.155

// DestructibleObjectStage layout.  // src: PDB 1.10.155
struct DestructibleObjectStage
{
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// BGSDestructibleObjectForm::AllocateStages  // src: PDB 1.10.155
DestructibleObjectStage** BGSDestructibleObjectForm_AllocateStages(BGSDestructibleObjectForm* this_ptr, unsigned __int8 acStagesCount)
{
    if (acStagesCount == 0)
        return nullptr;

    DestructibleObjectStage** stages = new DestructibleObjectStage*[acStagesCount];

    for (unsigned int i = 0; i < acStagesCount; ++i)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        DestructibleObjectStage* stage = (DestructibleObjectStage*)MemoryManager_Allocate(
            DAT_1438cc980, sizeof(DestructibleObjectStage), 0, false);
        if (stage != nullptr)
        {
            stage->cModelDamageStage = 0;
            stage->cHealthPercentage = 0;
            stage->cFlags = 0;
            stage->iSelfDamagePerSecond = 0;
            stage->pExplosion = nullptr;
            stage->pDebris = nullptr;
            stage->iDebrisCount = 0;
            stage->pReplacementModel = nullptr;
            BSFixedString_ctor(&stage->cSequenceName);
        }
        else
        {
            stage = nullptr;
        }
        stages[i] = stage;
    }

    return stages;
}
}   // namespace f4m_140139e60

// @f4 0x140139f80
// BGSDestructibleObjectForm::SortStages   bgsdestructibleobjectform.cpp:2356
namespace f4m_140139f90 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class DestructionStageData
{
public:
    uint8_t cHealthPercent;   // 0x00
    uint8_t cIndex;           // 0x01
};

class DestructibleObjectData
{
public:
    uint32_t uiHealth;                  // 0x00
    uint8_t cNumStages;                 // 0x04
    DestructionStageData** ppStages;    // 0x08
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void SortStages();

    DestructibleObjectData* pData;   // 0x08
};

// Orders the destruction stages by their stage index.
// src: PC_PDB_2019 0x140139f90
void BGSDestructibleObjectForm::SortStages()
{
    if (pData && pData->cNumStages)
    {
        for (uint32_t i = 0; i < pData->cNumStages - 1u; ++i)
        {
            uint32_t uiFound = i;
            for (uint32_t j = i + 1; j < pData->cNumStages; ++j)
            {
                if (pData->ppStages[j]->cIndex > pData->ppStages[uiFound]->cIndex)
                    uiFound = j;
            }
            DestructionStageData* pStage = pData->ppStages[uiFound];
            for (uint32_t k = uiFound; k > i; --k)
                pData->ppStages[k] = pData->ppStages[k - 1];
            pData->ppStages[i] = pStage;
        }
    }
}
}   // namespace f4m_140139f90

// @f4 0x14013a080
// BGSDestructibleObjectForm::AddStage   bgsdestructibleobjectform.cpp:2379
namespace f4m_14013a090 {
// Engine heap; the state word reaches 2 once it is set up.
struct MemoryManager
{
    void MemoryManager_UpdateInitState(int* initState);              // finishes setting the heap up
    void MemoryManager_Deallocate(void* block, bool aligned);  // frees a block
};

extern MemoryManager DAT_1438cc980;
extern int           DAT_1438cce00;

struct PrioritizedEntry
{
    uint8_t unk00;
    uint8_t priority;  // 01: higher sorts first
};

// Entry list kept sorted by descending priority.
struct PrioritizedEntryList
{
    uint32_t           unk00;
    uint8_t            count;  // 04
    PrioritizedEntry** items;  // 08
};

struct PrioritizedEntryOwner
{
    PrioritizedEntry** BGSDestructibleObjectForm_AllocateStages(uint8_t capacity);  // allocates an item array
    void BGSDestructibleObjectForm_AddStage(PrioritizedEntry* entry);

    void*                 unk00;
    PrioritizedEntryList* entries;  // 08
};

// Inserts entry ahead of the first item with a lower priority, reallocating the item array.
void PrioritizedEntryOwner::BGSDestructibleObjectForm_AddStage(PrioritizedEntry* entry)
{
    uint8_t newCount = entries->count + 1;
    PrioritizedEntry** newItems = BGSDestructibleObjectForm_AllocateStages(newCount);

    uint32_t written = 0;
    bool inserted = false;
    for (uint32_t index = 0; index < entries->count; ++index) {
        if (entry->priority > entries->items[index]->priority && !inserted) {
            newItems[written++] = entry;
            inserted = true;
        }
        newItems[written++] = entries->items[index];
    }
    if (!inserted) {
        newItems[written] = entry;
    }

    PrioritizedEntry** oldItems = entries->items;
    if (DAT_1438cce00 != 2) {
        DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    }
    DAT_1438cc980.MemoryManager_Deallocate(oldItems, false);
    entries->count = newCount;
    entries->items = newItems;
}
}   // namespace f4m_14013a090

// @f4 0x14013a190
// BGSDestructibleObjectForm::RemoveStage   bgsdestructibleobjectform.cpp:2412
namespace f4m_14013a1a0 {
// src: PC_PDB_2019 0x14013a1a0

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class StageObject
{
public:
    virtual void Destroy(int aFlags);
};

class BSFixedString
{
public:
    ~BSFixedString();

private:
    void* m_data;
};

class DestructibleObjectStage
{
public:
    uint16_t unk00;                        // 0x00
    uint8_t unk02;                         // 0x02
    uint8_t unk03;                         // 0x03
    uint32_t unk04;                        // 0x04
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    uint32_t unk18;                        // 0x18
    uint32_t unk1C;                        // 0x1c
    StageObject* pObject;                  // 0x20
    BSFixedString name;                    // 0x28
};

class DestructibleObjectData
{
public:
    uint32_t unk00;                        // 0x00
    uint8_t numStages;                     // 0x04
    uint8_t unk05;                         // 0x05
    uint8_t unk06;                         // 0x06
    uint8_t unk07;                         // 0x07
    DestructibleObjectStage** stages;      // 0x08
};

extern "C"
{
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abUnk);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectStage** AllocateStages(unsigned char auiCount);
    void RemoveStage(unsigned int aiIndex);

    DestructibleObjectData* pData;         // 0x08
};

void BGSDestructibleObjectForm::RemoveStage(unsigned int aiIndex)
{
    unsigned char count = this->pData->numStages;
    if (count == 0)
        return;
    if (aiIndex >= count)
        return;

    unsigned char newCount = count - 1;
    DestructibleObjectStage** ppNewStages = this->AllocateStages(newCount);

    unsigned int uiDest = 0;
    for (unsigned int i = 0; i < this->pData->numStages; ++i)
    {
        if (i != aiIndex)
        {
            ppNewStages[uiDest++] = this->pData->stages[i];
        }
        else
        {
            DestructibleObjectStage* pStage = this->pData->stages[i];
            if (pStage)
            {
                if (pStage->pObject)
                    pStage->pObject->Destroy(1);
                pStage->name.~BSFixedString();
                MemoryManager::GetSingleton()->Deallocate(pStage, false);
            }
        }
    }

    DestructibleObjectStage** ppOldStages = this->pData->stages;
    MemoryManager::GetSingleton()->Deallocate(ppOldStages, false);
    this->pData->numStages = newCount;
    this->pData->stages = ppNewStages;
}
}   // namespace f4m_14013a1a0

// @f4 0x14013a350
// BGSDestructibleObjectForm::GetDestructionForm   bgsdestructibleobjectform.cpp:229
namespace f4m_14013a360 {
struct Form_14013a360 {
    char unk00[0x1a];
    unsigned char formType;
};

// src: PC_PDB_2019 0x14013a360
void* fn_14013a360(Form_14013a360* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x21:
            res = (char*)f + 0x140;
            break;
        case 0x30:
            res = (char*)f + 0x158;
            break;
        case 0x1f:
        case 0x2b:
            res = (char*)f + 0xe0;
            break;
        case 0x23:
        case 0x26:
        case 0x2f:
        case 0x8f:
            res = (char*)f + 0xe8;
            break;
        case 0x1e:
            res = (char*)f + 0x100;
            break;
        case 0x1d:
            res = (char*)f + 0xa0;
            break;
        case 0x22:
        case 0x2c:
            res = (char*)f + 0xf0;
            break;
        case 0x1b:
        case 0x1c:
        case 0x20:
        case 0x29:
        case 0x2a:
        case 0x37:
            res = (char*)f + 0xb8;
            break;
        case 0x33:
            res = (char*)f + 0xb0;
            break;
        case 0x2d:
            res = (char*)f + 0x138;
            break;
        default:
            break;
        }
    }
    return res;
}
}   // namespace f4m_14013a360

// @f4 0x14013a4b0
// BGSDestructibleObjectForm::GetModelSwapIndex   bgsdestructibleobjectform.cpp:348
namespace f4m_14013a4c0 {
// An element of the pointer array: the compared key sits at offset 0x20.
struct ArrayEntry14013A4C0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    void* key;
};

// The array object reached through the sub-object returned by BGSDestructibleObjectForm_GetDestructionForm.
struct PointerArray14013A4C0 {
    uint32_t size;
    uint8_t count;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    ArrayEntry14013A4C0** data;
};

struct SubObject14013A4C0 {
    void* unk00;
    PointerArray14013A4C0* array;
};

extern "C" SubObject14013A4C0* BGSDestructibleObjectForm_GetDestructionForm(void* a1);

int BGSDestructibleObjectForm_GetModelSwapIndex(void* a1, void* a2)
{
    SubObject14013A4C0* sub = BGSDestructibleObjectForm_GetDestructionForm(a1);
    if (!sub)
        return -1;

    PointerArray14013A4C0* array = sub->array;
    if (!array)
        return -1;

    uint32_t count = array->count;
    uint32_t index = 0;
    if (!count)
        return -1;

    ArrayEntry14013A4C0** data = array->data;
    for (; index < count; ++index) {
        ArrayEntry14013A4C0* entry = data[index];
        if (entry->key == a2)
            return index;
    }
    return -1;
}
}   // namespace f4m_14013a4c0

// @f4 0x14013a580
// BGSDestructibleObjectForm::GetMaxHealth   bgsdestructibleobjectform.cpp:394
namespace f4m_14013a590 {
struct Context
{
    void* unknown000;
    uint32_t* value;
};

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual float unknown018(uint64_t value);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x3d];
    Interface unknown058;
};

struct Manager
{
    uint8_t unknown000[0xd8];
    uint64_t unknown0d8;
};

Manager* BSTSingletonImplicit_QInstance();

int64_t BGSDestructibleObjectForm_GetMaxHealth(Context* context, Object* object)
{
    if (object != NULL)
    {
        Object* selected = (object->unknown01a == 0x41) ? object : NULL;
        if (selected != NULL)
        {
            Manager* manager = BSTSingletonImplicit_QInstance();
            return (int64_t)selected->unknown058.unknown018(manager->unknown0d8);
        }
    }
    return *context->value;
}
}   // namespace f4m_14013a590

// @f4 0x14013b920
// BGSDestructibleObjectForm::SpawnExplosionsAtBlastNodes   bgsdestructibleobjectform.cpp:861
namespace f4m_14013b930 {
struct NiType {
  const char *name;
  const NiType *base;
};
extern const NiType BSBlastNode_ms_RTTI;
extern const char *FixedStrings_strRefAttachNode;
struct SceneObject;
struct SceneNode;
struct ObjectMethods {
  void *lifetime[2];
  const NiType *(*type)(SceneObject *);
  void *asObject;
  SceneNode *(*asNode)(SceneObject *);
};
struct Point3 {
  float x, y, z;
};
struct Rotation {
  float row[3][4];
  void assign(const Rotation &other) {
    for (unsigned i = 0; i < 3; ++i)
      for (unsigned j = 0; j < 4; ++j)
        row[i][j] = other.row[i][j];
  }
};
struct SceneObject {
  ObjectMethods *methods;
  unsigned __int64 references;
  const char *name;
  char localTransform[0x58];
  Rotation worldRotation;
  Point3 worldPosition;
  bool BSRangeNode_SetCurrent(unsigned char stage);
};
struct SceneNode : SceneObject {
  char sceneState[0x78];
  SceneObject **children;
  unsigned short capacity, count;
  SceneObject *child(unsigned i) { return children[i]; }
};
struct WorldReference;
struct ReferenceMethods {
  void *baseMethods[182];
  void *(*getWorldSpace)(WorldReference *);
};
struct WorldReference {
  ReferenceMethods *methods;
  char formState[0xb0];
  void *cell;
};
struct ExplosionPlacement {
  void *explosion;
  void *cell;
  WorldReference *source, *owner;
  void *world, *cause, *target, *effect;
  Point3 position;
  float positionAlignment;
  Rotation rotation;
  float scale;
  ExplosionPlacement(void *form, WorldReference *reference)
      : explosion(form), cell(0), source(0), owner(0), world(0), cause(0),
        target(0), effect(0), scale(1.0f) {}
};
extern void Explosion_SpawnExplosion(ExplosionPlacement *);
unsigned BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(void *visitor, SceneObject *object, void *form,
                       unsigned stage, WorldReference *reference) {
  if (!object)
    return 0;
  unsigned total = 0;
  const NiType *type = object->methods->type(object);
  bool matched = false;
  for (; type; type = type->base)
    if (type == &BSBlastNode_ms_RTTI) {
      matched = true;
      break;
    }
  if (matched && object->BSRangeNode_SetCurrent(static_cast<unsigned char>(stage))) {
    ExplosionPlacement placement(form, reference);
    placement.source = reference;
    placement.world = reference->methods->getWorldSpace(reference);
    placement.cell = reference->cell;
    placement.owner = reference;
    placement.position = object->worldPosition;
    placement.rotation.assign(object->worldRotation);
    Explosion_SpawnExplosion(&placement);
    total = 1;
  }
  SceneNode *node = object->methods->asNode(object);
  if (node && node->name != FixedStrings_strRefAttachNode) {
    for (unsigned i = 0; i < node->count; ++i)
      total += BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(visitor, node->child(i), form, stage, reference);
  }
  return total;
}
}   // namespace f4m_14013b930

// @f4 0x14013bb50
// BGSDestructibleObjectForm::FindBlastNodes   bgsdestructibleobjectform.cpp:900
namespace f4m_14013bb60 {
struct Type{const char* name;Type* parent;};extern Type BSBlastNode_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_Add(Object*);};
struct Walker{void BGSDestructibleObjectForm_FindBlastNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSBlastNode_ms_RTTI)return o;type=type->parent;}return 0;}
void Walker::BGSDestructibleObjectForm_FindBlastNodes(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->BSTArray_Add(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindBlastNodes(node->children[i],level,result);}}}
}   // namespace f4m_14013bb60

// @f4 0x14013bc40
// BGSDestructibleObjectForm::SpawnDebrisAtDebrisNodes   bgsdestructibleobjectform.cpp:927
namespace f4m_14013bc50 {
typedef __int64 (*Callback)(__int64);
extern unsigned char FixedStrings_strRefAttachNode[];
extern unsigned char BSDebrisNode_ms_RTTI[];
int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64, __int64, __int64, int, __int64, int);
void BGSDebris_SpawnDebris(__int64, __int64, __int64, int, float, __int64);
float TESObjectREFR_GetScale(__int64);
unsigned char BSRangeNode_SetCurrent(__int64, int);

int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64 value, __int64 obj, __int64 value2, int value3, __int64 obj2, int value4)
{
    __int64 ptr;
    __int64 value5;
    unsigned int result;
    __int64 ptr2;
    __int64 value6;
    __int64 ptr3;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    if (obj == 0) {
        return 0;
    }
    ptr = *(__int64*)obj;
    value5 = 0;
    result = (unsigned int)value5;
    ptr2 = ((Callback)*(__int64*)((char*)ptr + 0x10))(obj);
    if (ptr2 != 0) {
        again:
        if (ptr2 != (__int64)BSDebrisNode_ms_RTTI) {
            ptr2 = *(__int64*)((char*)ptr2 + 8);
            if (ptr2 != 0) goto again;
            goto done;
        }
        if (BSRangeNode_SetCurrent(obj, (unsigned int)(unsigned char)(unsigned int)value3) != 0) {
            value6 = *(__int64*)((char*)obj2 + 0xb8);
            BGSDebris_SpawnDebris(value2, value6, obj + 160, (unsigned int)value4, TESObjectREFR_GetScale(obj2), value5);
            result = 1;
        }
    }
    done:
    ptr3 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
    if (ptr3 != 0) {
        if (*(__int64*)((char*)ptr3 + 0x10) != *(__int64*)FixedStrings_strRefAttachNode) {
            if ((unsigned short)value5 < *(unsigned short*)((char*)ptr3 + 0x132)) {
                do {
                    value7 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x128) + (__int64)(unsigned int)value5 * 8);
                    value8 = BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(value, value7, value2, (unsigned int)value3, obj2, (unsigned int)value4);
                    value9 = *(unsigned short*)((char*)ptr3 + 0x132);
                    value5 = (unsigned int)value5 + 1;
                    result = result + value8;
                } while ((unsigned int)value5 < value9);
            }
        }
    }
    return result;
}
}   // namespace f4m_14013bc50

// @f4 0x14013bd80
// BGSDestructibleObjectForm::FindDebrisNodes   bgsdestructibleobjectform.cpp:958
namespace f4m_14013bd90 {
// Reference: FNV bhkrigidbody.cpp recursive traversal; target RTTI and filtered callback from disassembly.
struct Type {const char* name;const Type* base;};
extern const Type BSDebrisNode_ms_RTTI;
extern void* FixedStrings_strRefAttachNode;
struct Node {virtual void slot0();virtual void slot1();virtual const Type* GetType();virtual void slot3();virtual Node* GetNode();
void* field008;
void* name;
void* field018;
void* field020;
void* field028;
void* field030;
void* field038;
void* field040;
void* field048;
void* field050;
void* field058;
void* field060;
void* field068;
void* field070;
void* field078;
void* field080;
void* field088;
void* field090;
void* field098;
void* field0a0;
void* field0a8;
void* field0b0;
void* field0b8;
void* field0c0;
void* field0c8;
void* field0d0;
void* field0d8;
void* field0e0;
void* field0e8;
void* field0f0;
void* field0f8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Node** children;unsigned short capacity,count;unsigned int field134;void* field138;unsigned short field140;unsigned char first,last;bool IsKindOf(const Type* wanted){const Type* type=GetType();while(type){if(type==wanted)return true;type=type->base;}return false;}};
struct Context {void BSTArray_Add_2(Node*);};
struct Visitor {void BGSDestructibleObjectForm_FindDebrisNodes(Node*,unsigned int,Context*);};
void Visitor::BGSDestructibleObjectForm_FindDebrisNodes(Node* object,unsigned int range,Context* context){if(object){if(object->IsKindOf(&BSDebrisNode_ms_RTTI)&&range>=object->first&&range<=object->last)context->BSTArray_Add_2(object);Node* node=object->GetNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned int i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDebrisNodes(node->children[i],range,context);}}}
}   // namespace f4m_14013bd90

// @f4 0x14013be70
// BGSDestructibleObjectForm::UpdateDamageStageNodes   bgsdestructibleobjectform.cpp:981
namespace f4m_14013be80 {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();void BSRangeNode_SetCurrent(unsigned char);};
struct Node{unsigned long long unk00,unk08;void* name;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Object** children;unsigned short capacity,count;};
inline Object* AsTarget(Object* object){Type* type=object->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return object;type=type->parent;}return 0;}
void BGSDestructibleObjectForm_UpdateDamageStageNodes(Object* object,unsigned value){if(object){Object* target=AsTarget(object);if(target)target->BSRangeNode_SetCurrent((unsigned char)value);Node* node=object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_UpdateDamageStageNodes(node->children[i],value);}}}
}   // namespace f4m_14013be80

// @f4 0x14013bf30
// BGSDestructibleObjectForm::FindDamageStageNodes   bgsdestructibleobjectform.cpp:1004
namespace f4m_14013bf40 {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_Add_3(Object*);};
struct Walker{void BGSDestructibleObjectForm_FindDamageStageNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return o;type=type->parent;}return 0;}
void Walker::BGSDestructibleObjectForm_FindDamageStageNodes(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->BSTArray_Add_3(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDamageStageNodes(node->children[i],level,result);}}}
}   // namespace f4m_14013bf40

// @f4 0x14013c2d0
// BGSDestructibleObjectForm::FindModelSwapNodes   bgsdestructibleobjectform.cpp:1135
namespace f4m_14013c2e0 {
struct NiNode;

extern BSFixedString FixedStrings_strRefAttachNode;
extern BSFixedString FixedStrings_strModelSwapNode;

const char* BSFixedString_QString(const BSFixedString* string);

// Scene-graph object.
struct NiAVObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* GetAsNiNode();  // slot 4
};

// Scene-graph node with a name and children.
struct NiNode : NiAVObject
{
    uint8_t pad08[0x10 - 0x08];
    BSFixedString name;             // 0x10
    uint8_t pad18[0x128 - 0x18];
    NiAVObject** children;          // 0x128
    uint16_t childCapacity;         // 0x130
    uint16_t childCount;            // 0x132
};

// BSTArray<NiNode*>: the shared heap block followed by the element count.
struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiNode** items() const { return static_cast<NiNode**>(data); }

};

// Walks a scene graph collecting nodes with a given name.
struct NodeCollector
{
    void BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* object, NodeArray& nodes);
};

// Collects every node under object named FixedStrings_strModelSwapNode, skipping subtrees named FixedStrings_strRefAttachNode.
void NodeCollector::BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* object, NodeArray& nodes)
{
    if (!object)
        return;
    NiNode* node = object->GetAsNiNode();
    if (node && node->name.pData != FixedStrings_strRefAttachNode.pData)
    {
        if (BSFixedString_QString(&node->name) && node->name.pData == FixedStrings_strModelSwapNode.pData)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&nodes);
            uint32_t index = nodes.AddUninitialized(allocator, nodes.capacity, sizeof(NiNode*));
            if (index != (uint32_t)-1)
                new (&nodes.items()[index]) NiNode*(node);
        }
        for (uint32_t i = 0; i < node->childCount; ++i)
            BGSDestructibleObjectForm_FindModelSwapNodes(node->children[i], nodes);
    }
}
}   // namespace f4m_14013c2e0

// @f4 0x14013c550
// BGSDestructibleObjectForm::RemoveDestructibleObject   bgsdestructibleobjectform.cpp:1178
namespace f4m_14013c560 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* obj);
extern "C" void* Destructible_QDestructibleObjects();
extern "C" void NiTMapBase_RemoveAt(void* self, void* arg);

struct Obj_14013c560 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void BGSDestructibleObjectForm_RemoveDestructibleObject(Obj_14013c560* obj)
{
    uint32_t value;
    if (obj != nullptr && (obj->flags & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value, obj);
    }
    void* mgr = Destructible_QDestructibleObjects();
    NiTMapBase_RemoveAt(mgr, &value);
}
}   // namespace f4m_14013c560

// @f4 0x14013c6c0
// BGSDestructibleObjectForm::HideSmallDebris   bgsdestructibleobjectform.cpp:1221
namespace f4m_14013c6d0 {
void BSVisit_TraverseScenegraphNPCollision(void* apThis, bool** appResult);

bool BGSDestructibleObjectForm_HideSmallDebris(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphNPCollision(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_14013c6d0

// @f4 0x14013c940
// BGSDestructibleObjectForm::PreloadReplacementModels   bgsdestructibleobjectform.cpp:1268
namespace f4m_14013c950 {
struct BGSDestructibleObjectForm;
struct Object2;
struct Object3;
struct Object4;

struct BGSDestructibleObjectForm
{
    uint8_t pad0[0x8];
    Object2* pData; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object4* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char Destructible_PreloadedModelLock[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BGSDestructibleObjectForm_QueueFiles(BGSDestructibleObjectForm*, void*, int, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* QueuedFile_ctor(void*, int, int, unsigned char);
int QueuedFile_GetChildCount(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void BGSDestructibleObjectForm_PreloadReplacementModels(BGSDestructibleObjectForm* apThis, void* apObject)
{
    if (apThis->pData != 0)
    {
        EnterCriticalSection(Destructible_PreloadedModelLock);
        if (apThis->pData->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            void* result3 = MemoryManager_Allocate(DAT_1438cc980, 0 + 0x60, 0, 0);
            Object3* value5 = (Object3*)result3;
            if (result3 != 0)
            {
                Object3* result4 = (Object3*)(QueuedFile_ctor(result3, 0 + 5, 0, 1));
                value5 = result4;
            }
            if ((void*)apThis->pData->m20 != (void*)value5)
            {
                Object2* value8 = apThis->pData;
                Object4* value9 = apThis->pData->m20;
                if (value5 != 0)
                {
                    void* value6 = apThis->pData;
                    void* value7 = apThis->pData->m20;
                    _InterlockedIncrement((long*)&value5->m30);
                    value8 = (Object2*)value6;
                    value9 = (Object4*)value7;
                }
                value8->m20 = (Object4*)value5;
                if (value9 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value9->m30);
                    if (count0 == 0)
                    {
                        value9->vf0(1);
                    }
                }
            }
            BGSDestructibleObjectForm_QueueFiles(apThis, apObject, 5, apThis->pData->m20);
            if (apThis->pData->m20 != 0)
            {
                int result7 = QueuedFile_GetChildCount(apThis->pData->m20);
                if (result7 == 0 && apThis->pData->m20 != 0)
                {
                    Object4* value14 = apThis->pData->m20;
                    apThis->pData->m20 = 0;
                    if (_InterlockedDecrement((long*)&value14->m30) == 0)
                    {
                        value14->vf0(1);
                    }
                }
            }
        }
        if (apThis->pData->m20 != 0)
        {
            _InterlockedIncrement((long*)&apThis->pData->m18);
        }
        LeaveCriticalSection(Destructible_PreloadedModelLock);
    }
}
}   // namespace f4m_14013c950

// @f4 0x14013ca80
// BGSDestructibleObjectForm::UnloadReplacementModels   bgsdestructibleobjectform.cpp:1289
namespace f4m_14013ca90 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" void* imp_EnterCriticalSection;
extern "C" void* imp_LeaveCriticalSection;
extern "C" char Destructible_PreloadedModelLock;

struct Cls_14013ca90 {
    uint8_t unk00[8];
    uint8_t* unk08;
};

struct Inner_14013ca90 {
    uint8_t unk00[0x18];
    volatile long refCount18;
    uint8_t unk1c[4];
    void* ptr20;
};

struct Ref_14013ca90 {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void BGSDestructibleObjectForm_UnloadReplacementModels(Cls_14013ca90* self)
{
    if (self->unk08 == nullptr) {
        return;
    }
    EnterCriticalSection(&Destructible_PreloadedModelLock);
    Inner_14013ca90* inner = reinterpret_cast<Inner_14013ca90*>(self->unk08);
    if (inner->ptr20 != nullptr) {
        _InterlockedDecrement(&inner->refCount18);
        Inner_14013ca90* inner2 = reinterpret_cast<Inner_14013ca90*>(self->unk08);
        if (inner2->refCount18 <= 0) {
            Inner_14013ca90* inner3 = reinterpret_cast<Inner_14013ca90*>(self->unk08);
            Ref_14013ca90* ref = static_cast<Ref_14013ca90*>(inner3->ptr20);
            if (ref != nullptr) {
                inner3->ptr20 = nullptr;
                if (_InterlockedDecrement(&ref->refCount30) == 0) {
                    void** vtbl = ref->vtable;
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ref, 1);
                }
            }
        }
    }
    LeaveCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace f4m_14013ca90

// @f4 0x14013ccb0
// BGSDestructibleObjectForm::CalculateDangerousExplosionDamage   bgsdestructibleobjectform.cpp:1364
namespace f4m_14013ccc0 {
extern const float DAT_142c48d68;
extern const float DAT_142c4b198;

struct Item {
    uint8_t pad0[0x120];
    float minValue;
    uint8_t pad124[0x4];
    float maxValue;
};

struct Slot {
    uint8_t pad0;
    uint8_t level;
    uint8_t pad2[0x6];
    Item* item;
};

struct Table {
    uint32_t base;
    uint8_t count;
    uint8_t pad5[0x3];
    Slot** entries;
};

struct Holder {
    uint64_t unk0;
    Table* table;
};

float BGSDestructibleObjectForm_CalculateDangerousExplosionDamage(Holder* holder, uint8_t level, float maxV, float minV, void** outItem)
{
    Table* table = holder->table;
    float result = DAT_142c48d68;
    uint32_t i = 0;
    uint32_t count = table->count;
    if (count != 0) {
        Slot** p = table->entries;
        do {
            Slot* slot = *p;
            if (slot->level < level) {
                Item* item = slot->item;
                if (item && !(maxV > item->maxValue) && !(minV > item->minValue)) {
                    result = (float)(int)(level - slot->level) * DAT_142c4b198 * (float)table->base;
                    if (outItem)
                        *outItem = slot->item;
                    break;
                }
            }
            i++;
            p++;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_14013ccc0

// @f4 0x14013d520
// BGSDestructibleObjectForm::ClearStages   bgsdestructibleobjectform.cpp:1898
namespace f4m_14013d530 {
// The manager's singleton storage and its initialisation state.
// src: reasoned name (the object passed to every allocation in this unit)
extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// A pooled block header: a flag byte, then the payload pointer.  src: reasoned name
struct PooledBlock {
    char pad00[4];
    uint8_t flag;     // +0x04
    char pad05[3];
    void* payload;    // +0x08
};

// The object whose pool block is released here.  src: reasoned name
struct PooledObject {
    char pad00[8];
    PooledBlock* block;   // +0x08
};

// Clears the block's flag, returns its payload to the heap manager and drops
// the block pointer.  src: reasoned name
void BGSDestructibleObjectForm_ClearStages(PooledObject* self)
{
    if (self->block == NULL)
        return;

    self->block->flag = 0;
    void* payload = self->block->payload;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(payload, false);
    self->block->payload = NULL;
}
}   // namespace f4m_14013d530

// @f4 0x14013d640
// Destructible::QDestructibleObjects   bgsdestructibleobjectform.cpp:142
namespace f4m_14013d650 {
// Lazily constructed global NiTMap of TESObjectREFR handles.  The thread-local
// slot guards against re-entrant initialization; the global flag records that
// the one-time setup has already run.  src: RTTI (NiTMap vtables)

extern __declspec(thread) int etMemContextS;     // thread-local initialization guard
extern int _tls_index;

extern int DAT_1458d3470;                        // one-time initialization flag
extern unsigned int DAT_1458d3458;               // bucket count
extern void* DestructibleObjects_f;                      // vtable slot of the static map
extern void* DAT_1458d3460;                      // bucket array
extern int DAT_1458d3468;                        // map field

extern char DAT_142c57fd8[];                     // NiTMapBase vtable
extern char DAT_142c58018[];                     // NiTMap vtable

void* NiMalloc(unsigned __int64 size);
void atexit_f(void (*callback)());
void QDestructibleObjects_2_destroy_DestructibleObjects();

struct TlsSave { int value; };

void* Destructible_QDestructibleObjects()
{
    TlsSave saved;
    saved.value = etMemContextS;
    etMemContextS = 0x56;
    int flags = DAT_1458d3470;
    if (!(flags & 1)) {
        DAT_1458d3458 = 37;
        DAT_1458d3470 = flags | 1;
        DestructibleObjects_f = DAT_142c57fd8;
        DAT_1458d3468 = 0;
        void* buckets = NiMalloc(0x128);
        DAT_1458d3460 = buckets;
        memset(buckets, 0, (unsigned __int64)DAT_1458d3458 * 8);
        DestructibleObjects_f = DAT_142c58018;
        atexit_f(&QDestructibleObjects_2_destroy_DestructibleObjects);
    }
    etMemContextS = saved.value;
    return &DestructibleObjects_f;
}
}   // namespace f4m_14013d650

// @f4 0x14013d790
// <lambda_f9d1a1607f61be7dba029dda5af9f761>::operator()   bgsdestructibleobjectform.cpp:1226
namespace f4m_14013d7a0 {
struct Local18;
struct Result0;
struct Object;
struct Type3_0;
struct Arg1;
class Type5_10;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	Type5_10* p10;
};

class Type5_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char, unsigned int);
};

Result0* bhkNPCollisionObject_GetCollisionFilterInfo(Arg1*, void*);

unsigned int lambda_f9d1a160_op_call(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	Result0* r0 = bhkNPCollisionObject_GetCollisionFilterInfo(apArg1, &kLocal18);
	unsigned int v0 = r0->u0 & 0x7f;
	if ((unsigned char)(v0) == 0x13)
	{
	apThis->p0->u0 = 1;
	apArg1->p10->V45(1, v0);
	}
	return 0;
}
}   // namespace f4m_14013d7a0

// @f4 0x14013d880
// <lambda_beba0da3752fbcaff1a27d6a1d05af42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14013d890 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_beba0da3_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d890

// @f4 0x14013d900
// <lambda_995df95814280eedb2cf2fd40fc1da9b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14013d910 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_995df958_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14013d910

// @f4 0x14013da60
// <lambda_36de2614ebf6f5acf5d8d5c6bf564521>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14013da70 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_36de2614_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14013da70

// @f4 0x14013da80
// <lambda_36de2614ebf6f5acf5d8d5c6bf564521>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14013da90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_36de2614(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14013da90

// @f4 0x14013dab0
// <lambda_671860a5ac5b60c88509e59f5116a830>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14013dac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_671860a5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14013dac0

// @f4 0x14013de40
// BGSTypedFormValuePair::ForEachPair<<lambda_e2f88da39e5cd8b8a2220c9842b7dd2b> >   tesform.h:1571
namespace f4m_14013de50 {
extern float DAT_142c48d60;
extern const float DAT_142c4b198;

class ActorValueInfo;

struct BGSdamageType : public TESForm {
    ActorValueInfo* pResistance;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArrayConstIterator {
    const T* item;
public:
    BSTArrayConstIterator() : item(0) {}
    explicit BSTArrayConstIterator(const T* p) : item(p) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* last) const { return item != last; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0) return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }
    const T* end() const {
        if (size == 0) return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

struct ApplyDamageResistance {
    ActorValueInfo* const& pResistance;
    float& fDamage;
};

void BGSTypedFormValuePair_ForEachPair(const ApplyDamageResistance& arFunc, const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* apPairs)
{
    if (apPairs) {
        BSTArrayConstIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > current = apPairs->begin();
        const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = apPairs->end();
        if (current != end) {
            float fScale = DAT_142c4b198;
            float fMax = DAT_142c48d60;
            do {
                const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& pair = *current;
                TESForm* form = pair.first;
                int64_t value = pair.second.i;
                if (form != 0 && form->cFormType == 0x0c && (int)value != 0 &&
                    static_cast<BGSdamageType*>(form)->pResistance == arFunc.pResistance) {
                    float fPercent = (float)value * fScale;
                    if (fPercent > fMax)
                        fPercent = fMax;
                    arFunc.fDamage = (fMax - fPercent) * arFunc.fDamage;
                }
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace f4m_14013de50

// @f4 0x14013df50
// BSVisit::TraverseScenegraphNPCollision<<lambda_f9d1a1607f61be7dba029dda5af9f761> >   bsnodevisitation.h:241
namespace f4m_14013df60 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_f9d1a160_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f9d1a160_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14013df60

// @f4 0x14013e1a0
// DestructibleObjectStage::DestructibleObjectStage   bgsdestructibleobjectform.h:69
namespace f4m_14013e1b0 {
struct CachedStringStorage {
  const char *entry;
};
extern void BSFixedString_ctor(CachedStringStorage *string);

struct CachedEntryState {
  CachedEntryState();
  bool selected;
  bool loaded;
  bool enabled;
  uint32_t flags;
  void *first;
  void *second;
  uint32_t count;
  void *owner;
  CachedStringStorage name;
};

// src: reasoned initialization of entry state and a cached default string.
CachedEntryState::CachedEntryState()
    : selected(false), loaded(false), enabled(false), flags(0), first(0), second(0), count(0), owner(0) {
  BSFixedString_ctor(&name);
}
}   // namespace f4m_14013e1b0

// @f4 0x14013e310
// BGSObjectInstanceT<TESObjectWEAP>::operator=
namespace f4m_14013e320 {
void BGSObjectInstance_op_assign(void* apThis);

void* BGSObjectInstanceT_op_assign(void* apThis)
{
	BGSObjectInstance_op_assign(apThis);
	return apThis;
}
}   // namespace f4m_14013e320

// @f4 0x14013e370
// NiMatrix3::operator*   nimatrix3.inl:633
namespace f4m_14013e380 {
struct NiPoint4 {
    NiPoint4() {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];   // 0x0
};

// src: PC_PDB_2019 0x14013e380
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    __m128 row0 = mat.m_pEntry[0].Packed();
    __m128 axis0 = m_pEntry[0].Packed();
    __m128 axis1 = m_pEntry[1].Packed();
    __m128 axis2 = m_pEntry[2].Packed();
    __m128 row1 = mat.m_pEntry[1].Packed();
    __m128 out0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2));
    __m128 row2 = mat.m_pEntry[2].Packed();
    __m128 out1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2));
    __m128 out2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2));
    return NiMatrix3(out0, out1, out2);
}
}   // namespace f4m_14013e380

// @f4 0x14013e580
// DestructibleObjectData::`scalar deleting destructor'
namespace f4m_14013e590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DestructibleObjectData_dtor(void* object);

void* DestructibleObjectData_scalar_deleting_destructor(void* object, unsigned int flags)
{
    DestructibleObjectData_dtor(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14013e590

// @f4 0x14013e5e0
// DestructibleObjectStage::`scalar deleting destructor'
namespace f4m_14013e5f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* DestructibleObjectStage_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
    }
    BSFixedString_dtor(&apArg1->m28);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14013e5f0

// @f4 0x14013e770
// DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int> >::Allocate   nitdefaultallocator.h:30
namespace f4m_14013e780 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* DFALL_Allocate(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&DAT_1438cc980, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_14013e780

// @f4 0x14013e800
// BGSDestructibleObjectForm::CreateData   bgsdestructibleobjectform.h:338
namespace f4m_14013e810 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Child_14013e810
{
    Child_14013e810() throw() : a(0), b(0), c(0), d(0), e(0), f(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    uint32_t a;         // 0x00
    uint16_t b;         // 0x04
    void* c;            // 0x08
    void* d;            // 0x10
    uint32_t e;         // 0x18
    void* f;            // 0x20
};

class Owner_14013e810
{
public:
    void BGSDestructibleObjectForm_CreateData();

    char pad00[8];
    Child_14013e810* child;     // 0x08
};

void Owner_14013e810::BGSDestructibleObjectForm_CreateData()
{
    if (!child)
        child = new Child_14013e810();
}
}   // namespace f4m_14013e810

// @f4 0x14013ed40
// NiTMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned int>::NewItem   nitmap.inl:26
namespace f4m_14013ed50 {
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* NiTMap_NewItem(void* self)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&DAT_1438cc980, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace f4m_14013ed50

// @f4 0x14013f030
// BGSDestructibleObjectForm::RemoveData   bgsdestructibleobjectform.h:339
namespace f4m_14013f040 {
struct MemoryManager;
struct OwnedRecord;

struct RecordOwner
{
    const void* dispatch;
    OwnedRecord* record;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void DestructibleObjectData_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeRecordMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

void BGSDestructibleObjectForm_RemoveData(RecordOwner* owner)
{
    OwnedRecord* record = owner->record;
    if (record)
    {
        DestructibleObjectData_dtor(record);
        FreeRecordMemory(record);
    }
    owner->record = 0;
}
}   // namespace f4m_14013f040

// @f4 0x14013f240
// Explosion::SetWeaponSource   explosion.h:332
namespace f4m_14013f250 {
struct Object;

struct Object
{
    uint8_t pad0[0x5b0];
    unsigned char m8; // +0x8
};

void BGSObjectInstance_op_assign(void*);

void Explosion_SetWeaponSource(Object* apArg1)
{
    BGSObjectInstance_op_assign(&apArg1->m8);
}
}   // namespace f4m_14013f250

// @f4 0x14013f250
// NiMatrix3::Transpose   nimatrix3.h:119
#pragma push_macro("NDEBUG")
namespace f4m_14013f260 {
#define NDEBUG

extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    explicit NiMatrix3(const DirectX::XMMATRIX& input)
    {
        _mm_store_ps(m_pEntry[0].m_pt, input.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, input.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, input.r[2]);
    }
    NiMatrix3 Transpose() const;
};

// src: PC_PDB_2019 0x14013f260
NiMatrix3 NiMatrix3::Transpose() const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    return NiMatrix3(DirectX::XMMATRIX(
        _mm_shuffle_ps(lowXY, lowZW, 0x88),
        _mm_shuffle_ps(lowXY, lowZW, 0xdd),
        _mm_shuffle_ps(highXY, highZW, 0x88),
        identity));
}
}   // namespace f4m_14013f260
#pragma pop_macro("NDEBUG")

// @f4 0x14013f2b0
// NiMatrix3::Transpose   nimatrix3.inl:383
namespace f4m_14013f2c0 {
extern const __m128 DirectX_g_XMIdentityR3; // DirectXMath identity row 3

// src: PC_PDB_2019 NiPoint4
class __declspec(align(16)) NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
    NiPoint4 m_pEntry[3];
public:
    NiMatrix3& Transpose(NiMatrix3& arTrans) const;
};

// src: PC_PDB_2019 0x14013f2c0
NiMatrix3& NiMatrix3::Transpose(NiMatrix3& arTrans) const
{
    const __m128 first = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 second = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 third = _mm_load_ps(m_pEntry[2].m_pt);
    const __m128 identity = DirectX_g_XMIdentityR3;
    const __m128 lowXY = _mm_shuffle_ps(first, second, 0x44);
    const __m128 highXY = _mm_shuffle_ps(first, second, 0xee);
    const __m128 lowZW = _mm_shuffle_ps(third, identity, 0x44);
    const __m128 highZW = _mm_shuffle_ps(third, identity, 0xee);
    _mm_store_ps(arTrans.m_pEntry[0].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0x88));
    _mm_store_ps(arTrans.m_pEntry[1].m_pt, _mm_shuffle_ps(lowXY, lowZW, 0xdd));
    _mm_store_ps(arTrans.m_pEntry[2].m_pt, _mm_shuffle_ps(highXY, highZW, 0x88));
    return arTrans;
}
}   // namespace f4m_14013f2c0

// @f4 0x1429aa950
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429aa960 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429aa960

// @f4 0x1429aa980
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429aa990 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429aa990

// @f4 0x1429aa9b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429aa9c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429aa9c0

// @f4 0x1429aa9c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429aa9d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429aa9d0

// @f4 0x1429aa9d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429aa9e0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429aa9e0

// @f4 0x1429aaa30
// Destructible::`dynamic initializer for 'PreloadedModelLock''   bgsdestructibleobjectform.cpp:148
namespace f4m_1429aaa40 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* lpCriticalSection);

void atexit_f(void* destructor);

extern unsigned char Destructible_PreloadedModelLock[];
extern unsigned char Destructible_destroy_PreloadedModelLock[];

void Destructible_init_PreloadedModelLock()
{
    InitializeCriticalSection(Destructible_PreloadedModelLock);
    atexit_f(Destructible_destroy_PreloadedModelLock);
}
}   // namespace f4m_1429aaa40

// @f4 0x1429aaa60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429aaa70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429aaa70

// @f4 0x1429aaa80
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429aaa90 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429aaa90

// @f4 0x1429aaaa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429aaab0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429aaab0

// @f4 0x1429aaac0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429aaad0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429aaad0

// @f4 0x1429aaae0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429aaaf0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d3444;
extern "C" float DAT_1458d3448;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d3444 = v;
    DAT_1458d3448 = v;
}
}   // namespace f4m_1429aaaf0

// @f4 0x1429aab10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429aab20 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d3434;
extern "C" float DAT_1458d3438;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d3434 = v;
    DAT_1458d3438 = v;
}
}   // namespace f4m_1429aab20

// @f4 0x142b57190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b571a0 {
class BSHandleRefObject142b571a0 {
public:
    virtual ~BSHandleRefObject142b571a0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b571a0 {
    BSHandleRefObject142b571a0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b571a0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b571a0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b571a0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b571a0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b571a0

// @f4 0x142b57210
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b57220 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b57220

// @f4 0x142b57220
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b57230 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b57230

// @f4 0x142b57230
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b57240 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b57240

// @f4 0x142b57240
// `Destructible::QDestructibleObjects'::`2'::`dynamic atexit destructor for 'DestructibleObjects''
namespace f4m_142b57250 {
// The map class's two vtables, kept as data because the template classes are
// not re-created here.  src: RTTI (NiTMap and NiTMapBase vtables)
extern char DAT_142c58018[];
extern char DAT_142c57fd8[];

// Walks the bucket chains of a map and releases every entry through the
// key and value cleanup slots, then clears the item count.
// src: reasoned name (NiTMapBase entry clearing)
void NiTMapBase_RemoveAll(void* map);

// Returns a block to the engine heap.  src: reasoned name
void NiFree_f(void* block);

// The storage of one global handle map: vtable, bucket count, bucket array and
// item count.  src: reasoned name (layout read from the code)
struct HandleMapStorage {
    void* vftable;          // +0x00
    uint32_t bucketCount;   // +0x08
    uint32_t unk0c;         // +0x0c
    void* buckets;          // +0x10
    uint32_t itemCount;     // +0x18
};

extern HandleMapStorage DestructibleObjects_f;  // src: reasoned name (global handle map)

// Tears the global handle map down: clears the entries at both class levels and
// frees the bucket array.
void QDestructibleObjects_2_destroy_DestructibleObjects()
{
    DestructibleObjects_f.vftable = &DAT_142c58018;
    NiTMapBase_RemoveAll(&DestructibleObjects_f);
    DestructibleObjects_f.vftable = &DAT_142c57fd8;
    NiTMapBase_RemoveAll(&DestructibleObjects_f);
    NiFree_f(DestructibleObjects_f.buckets);
}
}   // namespace f4m_142b57250

// @f4 0x142b57290
// Destructible::`dynamic atexit destructor for 'PreloadedModelLock''
namespace f4m_142b572a0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION Destructible_PreloadedModelLock;

void Destructible_destroy_PreloadedModelLock_2()
{
    DeleteCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace f4m_142b572a0
