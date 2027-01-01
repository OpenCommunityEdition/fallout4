#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "BSSimpleList.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "BSHandleRefObject.h"
#include "NiTransform.h"
#include "BSPointerHandle.h"
#include "NiObject.h"
#include <new>
#include <type_traits>
#include <utility>
#include "BSScrapArray.h"

// @f4 0x1403ac340
// CELLJobs::AnimatedRefJobData::AnimatedRefJobData   tesobjectcell.cpp:544
namespace f4m_1403ac350 {
// addr: 0x1403ac350
// src: reasoned

struct NiObject_1403ac350 {
    virtual ~NiObject_1403ac350();
    volatile long m_uiRefCount;
};

struct BSXFlags_1403ac350 {
    uint8_t pad00[0x18];
    uint32_t iFlags;
};

template <class T>
struct NiPointer_1403ac350 {
    T* m_pObject;
    NiPointer_1403ac350(T* p) : m_pObject(p) {
        if (m_pObject) {
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
        }
    }
};

struct BSPointerHandle_1403ac350 {
    uint32_t iBits;
    BSPointerHandle_1403ac350(const BSPointerHandle_1403ac350& other) : iBits(other.iBits) {}
};

BSXFlags_1403ac350* BSXFlags_Find(void* apObj);

struct AnimatedRefJobData_1403ac350 {
    NiPointer_1403ac350<NiObject_1403ac350> sp3D;
    BSPointerHandle_1403ac350 hRef;
    float fTime;
    uint32_t uiFlags;
    bool bAllowTransformUpdates;
    AnimatedRefJobData_1403ac350(float afTime, BSPointerHandle_1403ac350 aHandle, NiObject_1403ac350* ap3D, bool abAllowTransformUpdates);
};

AnimatedRefJobData_1403ac350::AnimatedRefJobData_1403ac350(
    float afTime,
    BSPointerHandle_1403ac350 aHandle,
    NiObject_1403ac350* ap3D,
    bool abAllowTransformUpdates)
    : sp3D(ap3D), hRef(aHandle), fTime(afTime), uiFlags(0), bAllowTransformUpdates(abAllowTransformUpdates)
{
    if (!bAllowTransformUpdates) {
        BSXFlags_1403ac350* pFlags = BSXFlags_Find(ap3D);
        bAllowTransformUpdates = pFlags && (bool)((pFlags->iFlags >> 8) & 1);
    }
}
}   // namespace f4m_1403ac350

// @f4 0x1403ac470
// CELLJobs::Clear   tesobjectcell.cpp:1014
namespace f4m_1403ac480 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1459d6d38;
extern void* CELLJobs_AnimatedRefJobDataA;
void BSTArrayHeapAllocator_Deallocate(void*);

void CELLJobs_Clear(unsigned char apArg1)
{
    Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value6 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (DAT_1459d6d38 != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = DAT_1459d6d38;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (apArg1 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        }
        DAT_1459d6d38 = 0;
        value7 = value6;
    }
}
}   // namespace f4m_1403ac480

// @f4 0x1403acad0
// CELLJobs::GetJobData   tesobjectcell.cpp:707
namespace f4m_1403acae0 {
// One 24-byte entry of a dynamically allocated table.
struct TableEntry1403acae0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern TableEntry1403acae0* CELLJobs_AnimatedRefJobDataA;

// Returns the table entry at the index.
TableEntry1403acae0* CELLJobs_GetJobData(uint32_t index)
{
    return &CELLJobs_AnimatedRefJobDataA[index];
}
}   // namespace f4m_1403acae0

// @f4 0x1403acaf0
// EXTERIOR_DATA::operator=   tesobjectcell.cpp:1217
namespace f4m_1403acb00 {
struct Source
{
    int32_t unknown000;
    int32_t unknown004;
    uint8_t unknown008;
};

struct Destination
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint8_t unknown008[0x14];
    float unknown01c;
    float unknown020;
    uint8_t unknown024;
};

Destination* EXTERIOR_DATA_op_assign(Destination* object, const Source* source)
{
    object->unknown000 = source->unknown000;
    object->unknown004 = source->unknown004;
    object->unknown01c = (float)(source->unknown000 << 0xc);
    object->unknown020 = (float)(source->unknown004 << 0xc);
    object->unknown024 = source->unknown008;
    return object;
}
}   // namespace f4m_1403acb00

// @f4 0x1403acb30
// EXTERIOR_DATA::~EXTERIOR_DATA   tesobjectcell.cpp:1030
namespace f4m_1403acb40 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BGSTerrainVisibilityData_dtor(uint64_t);

void EXTERIOR_DATA_dtor(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  
  value1 = *(uint64_t *)(argument1 + 8);
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  value2 = *(int64_t *)(argument1 + 0x10);
  if (value2 != 0) {
    BGSTerrainVisibilityData_dtor((uint64_t)(value2));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  }
  return;
}
}   // namespace f4m_1403acb40

// @f4 0x1403acbc0
// TESObjectCELL::TESObjectCELL   tesobjectcell.cpp:1043
namespace f4m_1403acbd0 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_1436e9e0c[];
void MemoryManager_UpdateInitState(void* mgr, unsigned int* fence) throw();
void* MemoryManager_Allocate(void* mgr, unsigned long long size, unsigned int align, bool aligned) throw();
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
void BSTArrayBase_ctor(BSTArrayBase* self) throw();

class TESForm {
public:
    TESForm() throw();
    virtual ~TESForm();
    virtual void Unk01();
    void SetInitialized(bool abValue) throw();
    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[5];
};

class BGSLocalizedString {
public:
    BGSLocalizedString() throw();
    uint32_t uiID;
    uint32_t uiPad;
};

class TESFullName {
public:
    TESFullName() {}
    virtual ~TESFullName();
    BGSLocalizedString kFullName;
};

class ExtraDataList {
public:
    ExtraDataList() throw();
    static void* operator new(size_t aiSize) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, aiSize, 0, false);
    }
    static void operator delete(void*) {}
    volatile long uiRefCount;
    uint8_t pad[0x24];
};

template <class T> struct SmartPtr {
    T* ptr;
    SmartPtr() throw() : ptr(0) {}
    SmartPtr(T* p) throw() : ptr(p) { if (p) _InterlockedIncrement(&p->uiRefCount); }
};

struct CellSpinLock {
    BSSpinLock lock;
    CellSpinLock() throw()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
    }
};

struct CellRefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    CellRefArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct CellWaterSet {
    uint64_t uiPad0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeIdx;
    uint32_t uiPad1;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    CellWaterSet() throw() : uiFreeCount(0), uiFreeIdx(0), uiPad1(0), pSentinel(DAT_1436e9e0c), pEntries(0) {}
};

struct CellVisHandle {
    void* pEntry;
    CellVisHandle() throw() : pEntry(0) {}
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESObjectCELL() throw();

    CellSpinLock GrassCreateLock;
    CellSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    SmartPtr<ExtraDataList> spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    void* pNavMeshes;
    CellRefArray ReferencesA;
    SmartPtr<ExtraDataList> spAutoWater;
    CellWaterSet WaterSet;
    CellSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    CellVisHandle hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;
};

// src: PC_PDB_2019 0x1403acbd0
TESObjectCELL::TESObjectCELL() throw()
    : spExtraList(new ExtraDataList())
{
    sCellFlags = 0;
    sCellGameFlags = 0;
    cCellState = 0;
    bAutoWaterLoaded = false;
    pLightingTemplate = 0;
    pCellData = 0;
    pCellLand = 0;
    fWaterHeight = FLT_MAX;
    pNavMeshes = 0;
    cFormType = 0x3f;
    pWorldSpace = 0;
    usVisCalcDate = 0;
    usPreCombineDate = 0;
    RootVisibilityCellID = 0xffffffff;
    pLoadedData = 0;
    bCellDetached = false;
    SetInitialized(true);
}
}   // namespace f4m_1403acbd0

// @f4 0x1403acff0
// TESObjectCELL::ClearData   tesobjectcell.cpp:1178
namespace f4m_1403ad000 {
struct MemoryManager;

extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern bool DAT_1436e9c18;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);

inline void DeallocateMemory(void* ptr)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class ExtraDataList
{
public:
    void RemoveNonPersistentCellData();
};

struct EXTERIOR_DATA
{
    ~EXTERIOR_DATA();
};

void EXTERIOR_DATA_dtor(EXTERIOR_DATA* data);

struct INTERIOR_DATA;
class BGSLightingTemplate;

class TESObjectCELL
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();

    uint8_t unk08[0x38];
    uint16_t sCellFlags;                    // 0x40
    uint16_t sCellGameFlags;                // 0x42
    uint8_t cCellState;                     // 0x44
    bool bAutoWaterLoaded;                  // 0x45
    bool bCellDetached;                     // 0x46
    ExtraDataList* spExtraList;             // 0x48
    union
    {
        void* pCellData;
        EXTERIOR_DATA* pCellDataExterior;
        INTERIOR_DATA* pCellDataInterior;
    };                                      // 0x50
    uint8_t unk58[0xd8 - 0x58];
    BGSLightingTemplate* pLightingTemplate; // 0xd8
    uint8_t unkE0[0xec - 0xe0];
    uint16_t usVisCalcDate;                 // 0xec
    uint16_t usPreCombineDate;              // 0xee
};

// src: PC_PDB_2019 0x1403ad000
void TESObjectCELL::ClearData()
{
    AllocationContextScope scope;
    scope.Enter(0x67);

    spExtraList->RemoveNonPersistentCellData();

    if ((sCellFlags & 1) != 0)
    {
        DeallocateMemory(pCellDataInterior);
    }
    else
    {
        EXTERIOR_DATA* exterior = pCellDataExterior;
        if (exterior)
        {
            EXTERIOR_DATA_dtor(exterior);
            DeallocateMemory(exterior);
        }
    }

    pCellData = 0;
    pLightingTemplate = 0;
    if (DAT_1436e9c18)
    {
        usVisCalcDate = 0;
        usPreCombineDate = 0;
    }

    scope.Leave();
}
}   // namespace f4m_1403ad000

// @f4 0x1403ad0c0
// TESObjectCELL::CreateDuplicateForm   tesobjectcell.cpp:2029
namespace f4m_1403ad0d0 {
class TESObjectCELL;

int TESObjectCELL_CreateDuplicateForm(const TESObjectCELL*)
{
    return 0;
}
}   // namespace f4m_1403ad0d0

// @f4 0x1403add00
// TESObjectCELL::InitItemImpl   tesobjectcell.cpp:1513
namespace f4m_1403add10 {
struct TESObjectCELL;

struct LoadGameBuffer
{
    void* const* vtable;
    char* data;
    void* heap;
    uint32_t capacity;
    void* loadContext;
};

struct FormLoadState
{
    void* form;
    uint32_t changeFlags;
    void* source;
    void* referenceTable;
    uint16_t version;
    uint8_t formType;
};

struct LoadFormBuffer : LoadGameBuffer
{
    FormLoadState formState;
};

extern void* const DAT_142c56c68[];
void BGSLoadGameBuffer_ctor(LoadGameBuffer* buffer);
void BGSLoadFormData_ctor(FormLoadState* state);
void TESObjectCELL_InitItem(TESObjectCELL* cell, LoadFormBuffer* buffer);
void BGSLoadGameBuffer_dtor(LoadGameBuffer* buffer);

void TESObjectCELL_InitItemImpl(TESObjectCELL* cell)
{
    LoadFormBuffer buffer;
    BGSLoadGameBuffer_ctor(&buffer);
    BGSLoadFormData_ctor(&buffer.formState);
    buffer.vtable = DAT_142c56c68;
    TESObjectCELL_InitItem(cell, &buffer);
    BGSLoadGameBuffer_dtor(&buffer);
}
}   // namespace f4m_1403add10

// @f4 0x1403ae430
// TESObjectCELL::BelongsInGroup   tesobjectcell.cpp:2137
namespace f4m_1403ae440 {
struct Cell_1403ae440;
struct GroupForm_1403ae440;
struct RelatedForm_1403ae440;

extern uint32_t DAT_1436d6810;

bool TESForm_BelongsInGroup(Cell_1403ae440* cell, GroupForm_1403ae440* group, bool allow, bool currentOnly);
bool TESForm_FormIDMatchesWithoutIndex(RelatedForm_1403ae440* form, uint32_t formID);
uint32_t TESObjectCELL_GetGroupBlockKey(Cell_1403ae440* cell);
uint32_t TESObjectCELL_GetGroupSubBlockKey(Cell_1403ae440* cell);

struct GroupForm_1403ae440 {
    uint32_t formType; 
    uint32_t unk04; 
    uint32_t formID; 
    uint32_t groupType; 
};

struct RelatedForm_1403ae440 {
    virtual void unk00_1403ae440() = 0;
    virtual void unk01_1403ae440() = 0;
    virtual void unk02_1403ae440() = 0;
    virtual void unk03_1403ae440() = 0;
    virtual void unk04_1403ae440() = 0;
    virtual void unk05_1403ae440() = 0;
    virtual void unk06_1403ae440() = 0;
    virtual void unk07_1403ae440() = 0;
    virtual void unk08_1403ae440() = 0;
    virtual void unk09_1403ae440() = 0;
    virtual void unk0a_1403ae440() = 0;
    virtual void unk0b_1403ae440() = 0;
    virtual void unk0c_1403ae440() = 0;
    virtual void unk0d_1403ae440() = 0;
    virtual void unk0e_1403ae440() = 0;
    virtual void unk0f_1403ae440() = 0;
    virtual void unk10_1403ae440() = 0;
    virtual void unk11_1403ae440() = 0;
    virtual void unk12_1403ae440() = 0;
    virtual void unk13_1403ae440() = 0;
    virtual void unk14_1403ae440() = 0;
    virtual void unk15_1403ae440() = 0;
    virtual void unk16_1403ae440() = 0;
    virtual void unk17_1403ae440() = 0;
    virtual void unk18_1403ae440() = 0;
    virtual void unk19_1403ae440() = 0;
    virtual void unk1a_1403ae440() = 0;
    virtual void unk1b_1403ae440() = 0;
    virtual void unk1c_1403ae440() = 0;
    virtual void unk1d_1403ae440() = 0;
    virtual void unk1e_1403ae440() = 0;
    virtual void unk1f_1403ae440() = 0;
    virtual void unk20_1403ae440() = 0;
    virtual void unk21_1403ae440() = 0;
    virtual void unk22_1403ae440() = 0;
    virtual void unk23_1403ae440() = 0;
    virtual void unk24_1403ae440() = 0;
    virtual void unk25_1403ae440() = 0;
    virtual void unk26_1403ae440() = 0;
    virtual void unk27_1403ae440() = 0;
    virtual void unk28_1403ae440() = 0;
    virtual void unk29_1403ae440() = 0;
    virtual void unk2a_1403ae440() = 0;
    virtual void unk2b_1403ae440() = 0;
    virtual void unk2c_1403ae440() = 0;
    virtual void unk2d_1403ae440() = 0;
    virtual void unk2e_1403ae440() = 0;
    virtual void unk2f_1403ae440() = 0;
    virtual void unk30_1403ae440() = 0;
    virtual void unk31_1403ae440() = 0;
    virtual void unk32_1403ae440() = 0;
    virtual void unk33_1403ae440() = 0;
    virtual void unk34_1403ae440() = 0;
    virtual void unk35_1403ae440() = 0;
    virtual void unk36_1403ae440() = 0;
    virtual bool matchesGroup_1403ae440(GroupForm_1403ae440* group, bool allow, bool currentOnly) = 0;
};

struct Cell_1403ae440 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint32_t formFlags; 
    uint32_t unk14; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint8_t cellFlagBits; 
    uint8_t unk41; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unka0; 
    uint64_t unka8; 
    uint64_t unkb0; 
    uint64_t unkb8; 
    uint64_t unkc0; 
    RelatedForm_1403ae440* related; 
};

// src: PC_PDB_2019 0x1403ae440
bool TESObjectCELL_BelongsInGroup(Cell_1403ae440* cell, GroupForm_1403ae440* group, bool allowParentGroups, bool currentOnly)
{
    bool result = false;

    if (group != 0 && group->formType == DAT_1436d6810)
    {
        uint8_t cellFlag = cell->cellFlagBits & 1;
        RelatedForm_1403ae440* related = cellFlag ? 0 : cell->related;

        switch (group->groupType)
        {
        case 0:
            if (!allowParentGroups)
                break;
            if (cellFlag)
                result = TESForm_BelongsInGroup(cell, group, allowParentGroups, currentOnly);
            else
                result = related->matchesGroup_1403ae440(group, allowParentGroups, currentOnly);
            break;
        case 1:
            if (cellFlag)
                break;
            if (!TESForm_FormIDMatchesWithoutIndex(related, group->formID))
                break;
            if (allowParentGroups || (cell->formFlags & 0x400))
                result = true;
            break;
        case 2:
        case 4:
            if (!(cell->formFlags & 0x400) && allowParentGroups && group->formID == TESObjectCELL_GetGroupBlockKey(cell))
                result = true;
            break;
        case 3:
        case 5:
            if (!(cell->formFlags & 0x400))
            {
                if (group->formID == TESObjectCELL_GetGroupSubBlockKey(cell))
                    result = true;
            }
            break;
        }
    }

    return result;
}
}   // namespace f4m_1403ae440

// @f4 0x1403ae570
// TESObjectCELL::CreateGroupData   tesobjectcell.cpp:2209
namespace f4m_1403ae580 {
extern uint32_t DAT_1436d6810;
extern uint32_t DAT_1436d6ed0;
extern uint32_t DAT_1436d6dc8;

struct CellKey_1403ae580 {
    uint32_t formID;    // 0x00
    uint32_t unk04;     // 0x04
    uint32_t id;        // 0x08
    uint32_t type;      // 0x0c
    uint32_t unk10;     // 0x10
};

struct ExteriorData_1403ae580 {
    char pad00[0x14];
    uint32_t id;        // 0x14
};

class TESObjectCELL {   // src: RTTI (owner of virtual slot 56)
public:
    void TESObjectCELL_CreateGroupData(CellKey_1403ae580* out, const CellKey_1403ae580* in);
    uint32_t TESObjectCELL_GetGroupBlockKey();
    uint32_t TESObjectCELL_GetGroupSubBlockKey();

    bool IsInterior() const { return (cellFlags & 1) != 0; }
    ExteriorData_1403ae580* GetExterior() const { return IsInterior() ? 0 : exterior; }

    char pad00[0x10];
    uint32_t formFlags;     // 0x10
    char pad14[0x40 - 0x14];
    uint16_t cellFlags;     // 0x40
    char pad42[0xc8 - 0x42];
    ExteriorData_1403ae580* exterior;   // 0xc8
};

void TESObjectCELL::TESObjectCELL_CreateGroupData(CellKey_1403ae580* out, const CellKey_1403ae580* in) {
    if (!out)
        return;
    out->formID = 0;
    if (!IsInterior()) {
        if (!in)
            return;
        switch (in->type) {
        case 0:
            if (in->id == DAT_1436d6ed0) {
                out->formID = DAT_1436d6810;
                out->type = 1;
                out->id = GetExterior()->id;
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 1:
            if (in->id == GetExterior()->id && !(formFlags & 0x400)) {
                out->formID = DAT_1436d6810;
                out->type = 4;
                out->id = TESObjectCELL_GetGroupBlockKey();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 4:
            if (in->id == TESObjectCELL_GetGroupBlockKey() && !(formFlags & 0x400)) {
                out->formID = DAT_1436d6810;
                out->type = 5;
                out->id = TESObjectCELL_GetGroupSubBlockKey();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        }
    } else if (!in) {
        out->formID = DAT_1436d6810;
        out->type = 0;
        out->id = DAT_1436d6dc8;
        out->unk04 = 0;
        out->unk10 = 0;
    } else {
        switch (in->type) {
        case 0:
            if (in->id == DAT_1436d6dc8) {
                out->formID = DAT_1436d6810;
                out->type = 2;
                out->id = TESObjectCELL_GetGroupBlockKey();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        case 2:
            if (in->id == TESObjectCELL_GetGroupBlockKey()) {
                out->formID = DAT_1436d6810;
                out->type = 3;
                out->id = TESObjectCELL_GetGroupSubBlockKey();
                out->unk04 = 0;
                out->unk10 = 0;
            }
            break;
        }
    }
}
}   // namespace f4m_1403ae580

// @f4 0x1403ae710
// TESObjectCELL::GetGroupBlockKey   tesobjectcell.cpp:2407
namespace f4m_1403ae720 {
struct TESFile;
struct TESObjectCELL;

TESFile* TESForm_GetFile(TESObjectCELL* form, int index);
bool TESFile_GetSmallFile(TESFile* file);

struct CellCoordinates
{
    int32_t x;
    int32_t y;
};

struct TESObjectCELL
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
    void* fullNameVtable;
    void* fullName;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cellFlags;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48;
    CellCoordinates* coordinates;

    uint32_t TESObjectCELL_GetGroupBlockKey();
};

// Exterior cells: the grid coordinates divided by 32, packed as x in the high word and y in the low word.
// Interior cells: the form index within its file (12 bits for small files, 24 otherwise) modulo 10.
uint32_t TESObjectCELL::TESObjectCELL_GetGroupBlockKey()
{
    if (!(cellFlags & 1)) {
        int32_t x;
        int32_t y;
        if (coordinates) {
            x = coordinates->x;
            y = coordinates->y;
        } else {
            x = 0;
            y = 0;
        }
        return ((uint32_t)(int16_t)(x >> 5) << 16) | (uint16_t)(y >> 5);
    }
    uint32_t mask = (TESForm_GetFile(this, 0) && TESFile_GetSmallFile(TESForm_GetFile(this, 0))) ? 0xFFF : 0xFFFFFF;
    return (formID & mask) % 10;
}
}   // namespace f4m_1403ae720

// @f4 0x1403ae7a0
// TESObjectCELL::GetGroupSubBlockKey   tesobjectcell.cpp:2431
namespace f4m_1403ae7b0 {
// Packs a form's grid position, or (for forms stored in a plugin) derives a small digit from its id.

class TESFile;

class TESForm {
public:
    virtual void Unknown00();
    TESFile* GetFile(int index);
    uint32_t unknown_08[3];
    uint32_t formID;                // 0x14
    char     unknown_18[0x28];
    uint8_t  flags;                 // 0x40
    char     unknown_41[0xf];
    int32_t* position;              // 0x50
};

bool TESFile_GetSmallFile(TESFile* file);

int32_t TESObjectCELL_GetGroupSubBlockKey(TESForm* form)
{
    if (!(form->flags & 1))
    {
        int32_t x;
        int32_t y;
        if (form->position)
        {
            x = form->position[0];
            y = form->position[1];
        }
        else
        {
            x = 0;
            y = 0;
        }
        return ((int16_t)(x >> 3) << 16) | (uint16_t)(y >> 3);
    }
    uint32_t mask;
    if (form->GetFile(0) && TESFile_GetSmallFile(form->GetFile(0)))
        mask = 0xfff;
    else
        mask = 0xffffff;
    uint32_t id = form->formID & mask;
    return (id % 100) / 10;
}
}   // namespace f4m_1403ae7b0

// @f4 0x1403ae830
// TESObjectCELL::CalcExtGroupBlockKey   tesobjectcell.cpp:2456
namespace f4m_1403ae840 {
// src: groups signed cell coordinates in 32-cell intervals and packs the resulting pair.
uint32_t PackCellBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 5);
    uint16_t row = static_cast<uint16_t>(y >> 5);
    return (static_cast<uint32_t>(column) << 16) | row;
}
}   // namespace f4m_1403ae840

// @f4 0x1403ae850
// TESObjectCELL::CalcExtGroupSubBlockKey   tesobjectcell.cpp:2471
namespace f4m_1403ae860 {
// src: groups signed cell coordinates in 8-cell intervals and packs the resulting pair.
uint32_t PackCellSubBlockCoordinates(int x, int y)
{
    int16_t column = static_cast<int16_t>(x >> 3);
    uint16_t row = static_cast<uint16_t>(y >> 3);
    return (static_cast<uint32_t>(column) << 16) | row;
}
}   // namespace f4m_1403ae860

// @f4 0x1403aeef0
// TESObjectCELL::RunReferenceMovement   tesobjectcell.cpp:10816
namespace f4m_1403aef00 {
struct Cell;
struct LoadedCellData;
class UpdateParameters;
typedef uint32_t ReferenceHandle;

extern float DAT_145b5b6d0;

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct CellReferenceVisitor
{
    Cell* cell;
    float* distance;
    UpdateParameters* parameters;
};

VisitResult lambda_ecfda5c3_op_call(CellReferenceVisitor* visitor, const ReferenceHandle* reference, bool* erase);
void BSTArrayBase_MoveItems(uint32_t* count, ReferenceHandle* entries, uint32_t index,
                   uint32_t end, uint32_t shift, uint32_t elementSize);

struct HandleIterator
{
    ReferenceHandle* current;

    explicit HandleIterator(ReferenceHandle* reference) throw() : current(reference) {}
    ~HandleIterator() throw() {}
    bool operator!=(const HandleIterator& other) const throw() { return current != other.current; }
};

struct HandleArray
{
    ReferenceHandle* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    __forceinline ReferenceHandle* At(uint32_t index)
    {
        if (!count)
            return 0;
        return entries + index;
    }

    __forceinline ReferenceHandle* Erase(const HandleIterator& iterator) throw()
    {
        uint32_t index = static_cast<uint32_t>(iterator.current - entries);
        const uint32_t tail = count - index - 1;
        const uint32_t shift = tail < 1 ? tail : 1;
        BSTArrayBase_MoveItems(&count, entries, index, count - shift, shift, sizeof(*entries));
        --count;
        return At(index);
    }
};


struct CellSpinLock
{
    uint32_t threadId;
    uint32_t lockCount;
};

struct CellReferenceArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const void* chainEnd;
    uint64_t allocatorReserved;
    void* entries;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFormFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    void* extraData;
    void* cellData;
    void* land;
    float waterHeight;
    void* navMeshes;
    CellReferenceArray references;
    void* autoWater;
    CellWaterSet waterSet;
    CellSpinLock waterLock;
    void* worldSpace;
    LoadedCellData* loadedData;
};

static_assert(offsetof(Cell, cellState) == 0x44, "cell state offset");
static_assert(offsetof(Cell, loadedData) == 0xd0, "loaded data offset");

struct LoadedCellData
{
    __forceinline HandleArray& UpdateHandles()
    {
        return *reinterpret_cast<HandleArray*>(reinterpret_cast<char*>(this) + 0x120);
    }
};

void TESObjectCELL_RunReferenceMovement(Cell* cell, UpdateParameters* parameters)
{
    bool erase;

    const uint8_t attachedState = 8;
    if (cell->cellState == attachedState)
    {
        LoadedCellData* loadedData = cell->loadedData;
        if (loadedData)
        {
            float distance = DAT_145b5b6d0;
            CellReferenceVisitor visitor = { cell, &distance, parameters };
            HandleArray& references = loadedData->UpdateHandles();
            HandleIterator iterator(references.At(0));
            VisitResult result = Continue;

            while (iterator != HandleIterator(references.At(references.count)) && result == Continue)
            {
                erase = false;
                result = lambda_ecfda5c3_op_call(&visitor, iterator.current, &erase);
                if (erase)
                    iterator.current = references.Erase(iterator);
                else
                    ++iterator.current;
            }
        }
    }
}
}   // namespace f4m_1403aef00

// @f4 0x1403af3e0
// TESObjectCELL::GetFormEditorID   tesobjectcell.cpp:9431
namespace f4m_1403af3f0 {
struct Ctx_1403af3f0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x07];
    void* child;
};

extern char* DAT_1436e9b10;
extern char DAT_142c4bb83;

void* ExtraDataList_GetEditorID(void* object);

char* TESObjectCELL_GetFormEditorID(Ctx_1403af3f0* ctx)
{
    if (ExtraDataList_GetEditorID(ctx->child) != 0)
        return (char*)ExtraDataList_GetEditorID(ctx->child);

    if (!(ctx->flags & 1))
        return DAT_1436e9b10;
    return &DAT_142c4bb83;
}
}   // namespace f4m_1403af3f0

// @f4 0x1403af490
// TESObjectCELL::GetPersistentCell   tesobjectcell.cpp:9409
namespace f4m_1403af4a0 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t TESObjectCELL_GetPersistentCell(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_1403af4a0

// @f4 0x1403af4a0
// TESObjectCELL::SetPersistentCell   tesobjectcell.cpp:9419
namespace f4m_1403af4b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x400;
    } else {
        fields[4] &= ~0x400;
    }
}
}   // namespace f4m_1403af4b0

// @f4 0x1403af4c0
// TESObjectCELL::GetLocation   tesobjectcell.cpp:7508
namespace f4m_1403af4d0 {
struct Target_1403af4d0
{
    void* unk00;                     
    void* unk08;                     
    void* unk10;                     
    void* unk18;                     
    void* unk20;                     
    void* field28;                   
};

struct Source_1403af4d0
{
    uint64_t unk00[0x3e];            
    Target_1403af4d0* field1F0;      
};

struct Owner_1403af4d0
{
    uint64_t unk00[8];               
    uint8_t flag40;                  
    uint8_t unk41[7];                
    void* field48;                   
    uint64_t unk50[15];              
    void* fieldC8;                   
    Source_1403af4d0* fieldD0;       
};

extern void* BGSEncounterZone_pNoZone;

Target_1403af4d0* TESObjectCELL_CalculateEncounterZone(Owner_1403af4d0* owner);
void* ExtraDataList_GetLocation(void* arg);
void* TESWorldSpace_GetLocation(void* arg);

void* TESObjectCELL_GetLocation(Owner_1403af4d0* owner)
{
    Target_1403af4d0* target = owner->fieldD0 ? owner->fieldD0->field1F0 : TESObjectCELL_CalculateEncounterZone(owner);

    if (target != 0 && target != BGSEncounterZone_pNoZone && target->field28 != 0)
        return target->field28;

    void* result = ExtraDataList_GetLocation(owner->field48);
    if (result == 0 && (owner->flag40 & 1) == 0) {
        void* other = owner->fieldC8;
        if (other != 0)
            return TESWorldSpace_GetLocation(other);
    }
    return result;
}
}   // namespace f4m_1403af4d0

// @f4 0x1403af530
// TESObjectCELL::SetLowestProcessToMiddleLow   tesobjectcell.cpp:9326
namespace f4m_1403af540 {
// src: modding community, reference-counted handle subobject
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long handleRefCount;
};

// src: RTTI and primary vtable
class TESForm {
public:
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual001();
    virtual void UnknownVirtual002();
    virtual void UnknownVirtual003();
    virtual void UnknownVirtual004();
    virtual void UnknownVirtual005();
    virtual void UnknownVirtual006();
    virtual void UnknownVirtual007();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual009();
    virtual void UnknownVirtual00A();
    virtual void UnknownVirtual00B();
    virtual void UnknownVirtual00C();
    virtual void UnknownVirtual00D();
    virtual void UnknownVirtual00E();
    virtual void UnknownVirtual00F();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual011();
    virtual void UnknownVirtual012();
    virtual void UnknownVirtual013();
    virtual void UnknownVirtual014();
    virtual void UnknownVirtual015();
    virtual void UnknownVirtual016();
    virtual void UnknownVirtual017();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual019();
    virtual void UnknownVirtual01A();
    virtual void UnknownVirtual01B();
    virtual void UnknownVirtual01C();
    virtual void UnknownVirtual01D();
    virtual void UnknownVirtual01E();
    virtual void UnknownVirtual01F();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual021();
    virtual void UnknownVirtual022();
    virtual void UnknownVirtual023();
    virtual void UnknownVirtual024();
    virtual void UnknownVirtual025();
    virtual void UnknownVirtual026();
    virtual void UnknownVirtual027();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual029();
    virtual void UnknownVirtual02A();
    virtual void UnknownVirtual02B();
    virtual void UnknownVirtual02C();
    virtual void UnknownVirtual02D();
    virtual void UnknownVirtual02E();
    virtual void UnknownVirtual02F();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual031();
    virtual void UnknownVirtual032();
    virtual void UnknownVirtual033();
    virtual void UnknownVirtual034();
    virtual void UnknownVirtual035();
    virtual void UnknownVirtual036();
    virtual void UnknownVirtual037();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual039();
    virtual void UnknownVirtual03A();
    virtual void UnknownVirtual03B();
    virtual void UnknownVirtual03C();
    virtual void UnknownVirtual03D();
    virtual void UnknownVirtual03E();
    virtual void UnknownVirtual03F();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual041();
    virtual void UnknownVirtual042();
    virtual void UnknownVirtual043();
    virtual void UnknownVirtual044();
    virtual void UnknownVirtual045();
    virtual void UnknownVirtual046();
    virtual void UnknownVirtual047();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual049();
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
};

// src: RTTI and primary vtable, with a reasoned name for the cell callback
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnknownVirtual04A();
    virtual void UnknownVirtual04B();
    virtual void UnknownVirtual04C();
    virtual void UnknownVirtual04D();
    virtual void UnknownVirtual04E();
    virtual void UnknownVirtual04F();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual051();
    virtual void UnknownVirtual052();
    virtual void UnknownVirtual053();
    virtual void UnknownVirtual054();
    virtual void UnknownVirtual055();
    virtual void UnknownVirtual056();
    virtual void UnknownVirtual057();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual059();
    virtual void UnknownVirtual05A();
    virtual void UnknownVirtual05B();
    virtual void UnknownVirtual05C();
    virtual void UnknownVirtual05D();
    virtual void UnknownVirtual05E();
    virtual void UnknownVirtual05F();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual061();
    virtual void UnknownVirtual062();
    virtual void UnknownVirtual063();
    virtual void UnknownVirtual064();
    virtual void UnknownVirtual065();
    virtual void UnknownVirtual066();
    virtual void UnknownVirtual067();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual069();
    virtual void UnknownVirtual06A();
    virtual void UnknownVirtual06B();
    virtual void UnknownVirtual06C();
    virtual void UnknownVirtual06D();
    virtual void UnknownVirtual06E();
    virtual void UnknownVirtual06F();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual071();
    virtual void UnknownVirtual072();
    virtual void UnknownVirtual073();
    virtual void UnknownVirtual074();
    virtual void UnknownVirtual075();
    virtual void UnknownVirtual076();
    virtual void UnknownVirtual077();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual079();
    virtual void UnknownVirtual07A();
    virtual void UnknownVirtual07B();
    virtual void UnknownVirtual07C();
    virtual void UnknownVirtual07D();
    virtual void UnknownVirtual07E();
    virtual void UnknownVirtual07F();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual081();
    virtual void UnknownVirtual082();
    virtual void UnknownVirtual083();
    virtual void UnknownVirtual084();
    virtual void UnknownVirtual085();
    virtual void UnknownVirtual086();
    virtual void UnknownVirtual087();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual089();
    virtual void UnknownVirtual08A();
    virtual void UnknownVirtual08B();
    virtual void UnknownVirtual08C();
    virtual void UnknownVirtual08D();
    virtual void UnknownVirtual08E();
    virtual void UnknownVirtual08F();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual091();
    virtual void UnknownVirtual092();
    virtual void UnknownVirtual093();
    virtual void UnknownVirtual094();
    virtual void UnknownVirtual095();
    virtual void UnknownVirtual096();
    virtual void UnknownVirtual097();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual099();
    virtual void UnknownVirtual09A();
    virtual void UnknownVirtual09B();
    virtual void UnknownVirtual09C();
    virtual void UnknownVirtual09D();
    virtual void UnknownVirtual09E();
    virtual void UnknownVirtual09F();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A1();
    virtual void UnknownVirtual0A2();
    virtual void UnknownVirtual0A3();
    virtual void UnknownVirtual0A4();
    virtual void UnknownVirtual0A5();
    virtual void UnknownVirtual0A6();
    virtual void UnknownVirtual0A7();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0A9();
    virtual void UnknownVirtual0AA();
    virtual void UnknownVirtual0AB();
    virtual void UnknownVirtual0AC();
    virtual void UnknownVirtual0AD();
    virtual void UnknownVirtual0AE();
    virtual void UnknownVirtual0AF();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B1();
    virtual void UnknownVirtual0B2();
    virtual void UnknownVirtual0B3();
    virtual void UnknownVirtual0B4();
    virtual void UnknownVirtual0B5();
    virtual void UnknownVirtual0B6();
    virtual void UnknownVirtual0B7();
    virtual void UnknownVirtual0B8();
    virtual void UpdateCellState();
};

// src: RTTI for the base and reasoned name for the count-bearing extra data
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint64_t unknown10;
};

struct CellLoadExtra : BSExtraData {
    uint32_t loadCount;
};

// src: unlock symbol and matching read and write lock operations
class BSReadWriteLock {
public:
    void UnlockWrite() throw();

    uint32_t writerThread;
    uint32_t lockState;
};

// src: reasoned names for the extra data and its lock
struct CellExtraDataList {
    uint64_t unknown00;
    BSExtraData* head;
    uint64_t unknown10;
    uint64_t unknown18;
    BSReadWriteLock lock;
};

// src: reasoned name for the cell's array of reference pointers
struct CellReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESObjectREFR* operator[](int64_t index) const
    {
        return static_cast<TESObjectREFR**>(data)[index];
    }
};

// src: reasoned name from the cell's extra data and reference array
class TESObjectCELL : public TESForm {
public:
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    CellExtraDataList* extraData;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    CellReferenceArray references;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    BSSpinLock referenceLock;

    void TESObjectCELL_SetLowestProcessToMiddleLow(bool acquire);
    void TESObjectCELL_CellRefLockEnter();
};

extern BSSpinLock DAT_1459d6d40;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

// src: reasoned name for the per-thread allocation context
struct ThreadAllocationState {
    uint32_t context;
};
extern __declspec(thread) ThreadAllocationState etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
CellLoadExtra* ExtraProcessMiddleLow_ctor(void* storage);
void BaseExtraList_AddExtra(BSExtraData** head, BSExtraData* entry) throw();
void BaseExtraList_RemoveExtra(BSExtraData** head, BSExtraData* entry, bool destroy) throw();
BSExtraData* BaseExtraList_GetExtraData(BSExtraData** head, uint8_t type) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct CellExtraDataReadGuard {
    explicit CellExtraDataReadGuard(BSReadWriteLock* readLock) : lock(readLock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~CellExtraDataReadGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock* lock;
};

struct CellExtraDataWriteGuard {
    explicit CellExtraDataWriteGuard(BSReadWriteLock* writeLock) : lock(writeLock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~CellExtraDataWriteGuard()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

// src: reasoned name from the ownership and recursion count checks
inline void ReleaseCellSpinLock(BSSpinLock& lock)
{
    lock.Unlock();
}

// src: reasoned name from the cell load entry's acquisition and release
void TESObjectCELL::TESObjectCELL_SetLowestProcessToMiddleLow(bool acquire)
{
    BSSpinLock_Lock(&DAT_1459d6d40, 0);
    ThreadAllocationState savedContext = etMemContextS;
    etMemContextS.context = 94;

    CellLoadExtra* entry;
    {
        CellExtraDataList* extraData = this->extraData;
        CellExtraDataReadGuard readLock(&extraData->lock);
        entry = static_cast<CellLoadExtra*>(BaseExtraList_GetExtraData(&extraData->head, 9));
    }

    if (!entry) {
        if (!acquire)
            goto restoreContext;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* storage = DAT_1438cc980.Allocate(sizeof(CellLoadExtra), 0, false);
        entry = storage ? ExtraProcessMiddleLow_ctor(storage) : nullptr;

        {
            CellExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            BaseExtraList_AddExtra(&extraData->head, entry);
        }

        TESObjectCELL_CellRefLockEnter();
        int32_t index = static_cast<int32_t>(references.size) - 1;
        while (index >= 0) {
            TESObjectREFR* reference = references[index];
            if (reference) {
                _InterlockedIncrement(&reference->handleRefCount);
                reference->UpdateCellState();
                BSHandleRefObject* handle = reference;
                if ((_InterlockedDecrement(&handle->handleRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            --index;
        }

        ReleaseCellSpinLock(referenceLock);
    }

    if (entry) {
        if (acquire)
            ++entry->loadCount;
        else
            --entry->loadCount;
        if (entry->loadCount == 0) {
            CellExtraDataList* extraData = this->extraData;
            CellExtraDataWriteGuard writeLock(&extraData->lock);
            BaseExtraList_RemoveExtra(&extraData->head, entry, true);
        }
    }

restoreContext:
    etMemContextS = savedContext;
    ReleaseCellSpinLock(DAT_1459d6d40);
}
}   // namespace f4m_1403af540

// @f4 0x1403af750
// TESObjectCELL::GetLowestProcessMiddleLow   tesobjectcell.cpp:9372
namespace f4m_1403af760 {
extern void BSReadWriteLock_LockForRead(void* lock);
extern void BSReadWriteLock_UnlockRead(void* lock);
extern void* BaseExtraList_GetExtraData(void* list, unsigned char type);
struct ExtraDataLockGuard
{
    void* lock;
    ExtraDataLockGuard(void* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~ExtraDataLockGuard() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};
// src: reasoned name; checks for extra-data type 9 while holding the list lock.
bool HasLockedExtraDataType9(void* object) throw()
{
    char* data = *reinterpret_cast<char**>(static_cast<char*>(object) + 0x48);
    void* result;
    {
        ExtraDataLockGuard guard(data + 0x20);
        result = BaseExtraList_GetExtraData(data + 8, 9);
    }
    return result != 0;
}
}   // namespace f4m_1403af760

// @f4 0x1403af7a0
// TESObjectCELL::IsActorCellOwner   tesobjectcell.cpp:4783
namespace f4m_1403af7b0 {
// addr: 0x1403af7b0
// src: public symbol PC_PDB_2019 0x1403af7b0
// TESObjectCELL::IsActorCellOwner(apActor): true when the acting reference, its owner, or its base owns the cell.

class TESActorBase_1403af7b0;

class TESForm_1403af7b0
{
public:
    uint64_t unk00;             // 0x00
    uint64_t unk08;             // 0x08
    unsigned int iFormFlags;    // 0x10
    unsigned int iFormID;       // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;    // 0x1A
};

struct OBJ_REFR_1403af7b0
{
    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    TESForm_1403af7b0* pObject; // 0x20
    uint64_t unk28; // 0x28
};

class TESObjectREFR_1403af7b0
{
public:
    TESForm_1403af7b0* TESObjectREFR_GetOwner() const;

    uint64_t unk00; // 0x00
    uint64_t unk08; // 0x08
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint64_t unk28; // 0x28
    uint64_t unk30; // 0x30
    uint64_t unk38; // 0x38
    uint64_t unk40; // 0x40
    uint64_t unk48; // 0x48
    uint64_t unk50; // 0x50
    uint64_t unk58; // 0x58
    uint64_t unk60; // 0x60
    uint64_t unk68; // 0x68
    uint64_t unk70; // 0x70
    uint64_t unk78; // 0x78
    uint64_t unk80; // 0x80
    uint64_t unk88; // 0x88
    uint64_t unk90; // 0x90
    uint64_t unk98; // 0x98
    uint64_t unkA0; // 0xA0
    uint64_t unkA8; // 0xA8
    uint64_t unkB0; // 0xB0
    uint64_t unkB8; // 0xB8
    OBJ_REFR_1403af7b0 data;  // 0xC0
};

class TESObjectCELL_1403af7b0
{
public:
    TESForm_1403af7b0* TESObjectCELL_GetOwner() const;
    bool TESObjectCELL_IsActorBaseCellOwner(TESActorBase_1403af7b0* apActorBase);
    bool TESObjectCELL_IsActorCellOwner(TESObjectREFR_1403af7b0* apActor);
};

class TESActorBase_1403af7b0 : public TESForm_1403af7b0
{
};

bool TESObjectCELL_1403af7b0::TESObjectCELL_IsActorCellOwner(TESObjectREFR_1403af7b0* apActor)
{
    bool bResult = false;

    if (apActor && apActor->data.pObject->cFormType == 0x2D)
    {
        TESForm_1403af7b0* pOwner = apActor->TESObjectREFR_GetOwner();
        if (!pOwner || pOwner->cFormType != 0x2D)
        {
            if (pOwner && TESObjectCELL_GetOwner() == pOwner)
                bResult = true;
            pOwner = apActor->data.pObject;
        }
        if (!bResult)
            bResult = TESObjectCELL_IsActorBaseCellOwner(static_cast<TESActorBase_1403af7b0*>(pOwner));
    }

    return bResult;
}
}   // namespace f4m_1403af7b0

// @f4 0x1403af850
// TESObjectCELL::IsActorTrespassing   tesobjectcell.cpp:4811
namespace f4m_1403af860 {
class TESForm;
class PlayerCharacter : public Actor {
public:
    bool ReportsCrime() const {
        return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(this) + 0xdff) & 0x20) != 0;
    }
};
extern "C" PlayerCharacter* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer;
class TESObjectCELL {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(TESObjectREFR*);
    bool IsActorTrespassing(TESObjectREFR* actor);
    uint16_t Flags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x40); }
    bool IsPublicArea() const { return (Flags() & 0x20) != 0; }
    bool IsHandChanged() const { return (Flags() & 0x40) != 0; }
};

// src: PC_PDB_2019 0x1403af860
bool TESObjectCELL::IsActorTrespassing(TESObjectREFR* actor)
{
    bool trespassing = false;
    if ((actor != TESObjectREFR_pPlayerRefr || pPlayer->ReportsCrime()) &&
        GetOwner() && !IsPublicArea() && !IsHandChanged())
        trespassing = !IsActorCellOwner(actor);
    return trespassing;
}
}   // namespace f4m_1403af860

// @f4 0x1403af8d0
// TESObjectCELL::IsActorBaseCellOwner   tesobjectcell.cpp:4829
namespace f4m_1403af8e0 {
extern "C" int ExtraDataList_GetRank(void* self);
extern "C" void* TESObjectCELL_GetOwner(void* self);
extern "C" void TESObjectCELL_CheckOwnership(void* a, void* b, uint32_t c);

struct Cls_1403af8e0 {
    uint8_t unk00[0x48];
    void* ptr48;
};

extern "C" void TESObjectCELL_IsActorBaseCellOwner(Cls_1403af8e0* self, void* arg)
{
    int idx = ExtraDataList_GetRank(self->ptr48);
    if (idx == -1) {
        idx = 0;
    }
    void* p = TESObjectCELL_GetOwner(self);
    TESObjectCELL_CheckOwnership(arg, p, static_cast<uint32_t>(idx));
}
}   // namespace f4m_1403af8e0

// @f4 0x1403af930
// TESObjectCELL::CheckOwnership   tesobjectcell.cpp:4839
namespace f4m_1403af940 {
struct Form
{
    void* virtualFunctions;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t revision;
    uint8_t formType;
};

struct Faction;
struct FactionRanks
{
    void* virtualFunctions;
};

struct ActorBase : Form
{
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    FactionRanks ranks;
};

struct CharacterState;
struct PlayerData;

extern PlayerData* pPlayer;
ActorBase* Actor_GetActorBase(PlayerData* data);
CharacterState* Actor_GetNPC(PlayerData* data);
int32_t BGSRelationship_GetRelationshipFavorPointsValue(CharacterState* state, Form* actorBase);
int8_t TESActorBaseData_GetFactionRank(FactionRanks* ranks, Faction* faction, bool usePlayerRules);
int32_t PlayerCharacter_GetOwnerFactionFriendshipValue(PlayerData* data, Faction* faction);

bool TESObjectCELL_CheckOwnership(ActorBase* actor, Form* criterion, int32_t minimumRank)
{
    bool qualifies = false;
    if (criterion && actor)
    {
        if (criterion->formType == 0x2d)
        {
            if (criterion == actor ||
                (actor == Actor_GetActorBase(pPlayer) &&
                    BGSRelationship_GetRelationshipFavorPointsValue(Actor_GetNPC(pPlayer), criterion) > 0))
            {
                qualifies = true;
            }
        }
        else if (criterion->formType == 0x0e)
        {
            Faction* faction = reinterpret_cast<Faction*>(criterion);
            if (TESActorBaseData_GetFactionRank(&actor->ranks, faction, actor->formId == 7) >= minimumRank)
            {
                qualifies = true;
            }
            else if (actor == Actor_GetActorBase(pPlayer) && PlayerCharacter_GetOwnerFactionFriendshipValue(pPlayer, faction) > 0)
            {
                qualifies = true;
            }
        }
    }
    return qualifies;
}
}   // namespace f4m_1403af940

// @f4 0x1403afa10
// TESObjectCELL::GetFormDetailedString   tesobjectcell.cpp:9456
namespace f4m_1403afa20 {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {};

struct ExteriorCellData {
    int gridX;
    int gridY;
};

class TESObjectCELL : public TESForm {
public:
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;

private:
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    bool IsPersistent() const { return (formFlags >> 10) & 1; }
    int GetGridX() const { return exteriorData ? exteriorData->gridX : 0; }
    int GetGridY() const { return exteriorData ? exteriorData->gridY : 0; }

    char cellComponents[0x20];
    uint16_t cellFlags;
    char cellEditorData[0xE];
    ExteriorCellData* exteriorData;
    char cellRuntimeData[0x70];
    TESWorldSpace* worldSpace;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: PC_PDB_2019 0x1403afa20
void TESObjectCELL::GetFormDetailedString(char* buffer, unsigned int capacity) const
{
    if (IsInterior()) {
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "'%s' (%08X)", GetFormEditorID(), cellID);
    } else if (TESWorldSpace* world = worldSpace) {
        const unsigned int worldID = world->formID;
        const int gridY = GetGridY();
        const int gridX = GetGridX();
        const bool persistent = IsPersistent();
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "%s'%s' (%08X) (%i, %i) in WorldSpace '%s' (%08X)",
                         persistent ? "Persistent cell " : "", GetFormEditorID(), cellID, gridX, gridY,
                         world->GetFormEditorID(), worldID);
    } else {
        const unsigned int cellID = formID;
        FormatTextBuffer(buffer, capacity, "'%s' (%08X) Invalid WorldSpace", GetFormEditorID(), cellID);
    }
}
}   // namespace f4m_1403afa20

// @f4 0x1403afea0
// TESObjectCELL::GetExteriorData   tesobjectcell.cpp:2755
namespace f4m_1403afeb0 {
uint64_t TESObjectCELL_GetExteriorData(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) == 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    return value2;
}
}   // namespace f4m_1403afeb0

// @f4 0x1403afec0
// TESObjectCELL::GetInteriorData   tesobjectcell.cpp:2773
namespace f4m_1403afed0 {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct CellSpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

class ExtraDataList;
struct InteriorCellData;
struct TESObjectCELL : TESForm, TESFullName
{
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        void* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* TESObjectCELL_GetInteriorData() const;
};

InteriorCellData* TESObjectCELL::TESObjectCELL_GetInteriorData() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace f4m_1403afed0

// @f4 0x1403afee0
// TESObjectCELL::GetExteriorData   tesobjectcell.cpp:2764
namespace f4m_1403afef0 {
// Reasoned: the object at 0x50, or NULL while flag 1 (at 0x40) is set.
struct FUN_1403afef0_Object
{
    void* TESObjectCELL_GetExteriorData_2() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0xf];
    void*   object; // 0x50
};

void* FUN_1403afef0_Object::TESObjectCELL_GetExteriorData_2() const
{
    if (flags & 1)
        return NULL;
    return object;
}
}   // namespace f4m_1403afef0

// @f4 0x1403aff00
// TESObjectCELL::GetInteriorData   tesobjectcell.cpp:2782
namespace f4m_1403aff10 {
class TESFileArray;
class TESFullName
{
public:
    virtual ~TESFullName();
    const char* fullName;
};

struct CellSpinLock
{
    uint32_t owningThread;
    uint32_t lockCount;
};

class ExtraDataList;
struct InteriorCellData;
struct TESObjectCELL : TESForm, TESFullName
{
    CellSpinLock grassCreateLock;
    CellSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraList;
    union
    {
        void* cellData;
        InteriorCellData* interiorData;
    };
    InteriorCellData* TESObjectCELL_GetInteriorData_2() const;
};

InteriorCellData* TESObjectCELL::TESObjectCELL_GetInteriorData_2() const
{
    if ((cellFlags & 1) == 0)
        return nullptr;
    return interiorData;
}
}   // namespace f4m_1403aff10

// @f4 0x1403b00c0
// TESObjectCELL::GetDataAmbientColor   tesobjectcell.cpp:2947
namespace f4m_1403b00d0 {
// addr: 0x1403b00d0
// src: reasoned name, ambient color getter of a cell

struct LightingTemplate_1403b00d0;

extern "C" unsigned int BGSLightingTemplate_GetDataAmbient(LightingTemplate_1403b00d0* tmpl);

struct InteriorData_1403b00d0
{
    unsigned int uiAmbient;    // +0x00
    char pad0[0x54];
    unsigned char ucFlags;     // +0x58
};

struct Cell_1403b00d0
{
    char pad0[0x40];
    unsigned char ucCellFlags;                     // +0x40
    char pad1[0x0f];
    InteriorData_1403b00d0* pInteriorData;         // +0x50
    char pad2[0x80];
    LightingTemplate_1403b00d0* pLightingTemplate; // +0xd8
};

void TESObjectCELL_GetDataAmbientColor(Cell_1403b00d0* self, float* acolColor)
{
    unsigned int uiColor;
    if ((self->ucCellFlags & 1) && self->pInteriorData) {
        if ((self->pInteriorData->ucFlags & 1) && self->pLightingTemplate)
            uiColor = BGSLightingTemplate_GetDataAmbient(self->pLightingTemplate);
        else
            uiColor = self->pInteriorData->uiAmbient;
    } else {
        uiColor = 0;
    }
    acolColor[0] = (float)(unsigned char)uiColor * (1.0f / 255.0f);
    acolColor[1] = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor[2] = (float)(unsigned char)(uiColor >> 16) * (1.0f / 255.0f);
}
}   // namespace f4m_1403b00d0

// @f4 0x1403b01b0
// TESObjectCELL::GetDataDirectionalColor   tesobjectcell.cpp:2991
namespace f4m_1403b01c0 {
// src: PDB 1.10.155
struct NiColor
{
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155
struct INTERIOR_DATA
{
    unsigned int iAmbient;                           // 00
    unsigned int iDirectional;                       // 04
    unsigned int iFogColorNear;                      // 08
    float fFogNear;                                  // 0C
    float fFogFar;                                   // 10
    unsigned int iDirectionalXY;                     // 14
    unsigned int iDirectionalZ;                      // 18
    float fDirectionalFade;                          // 1C
    float fClipDist;                                 // 20
    float fFogPower;                                 // 24
    char gap28[0x30];                                // 28
    unsigned int uiLightingTemplateInheritanceFlags; // 58
};

// src: PDB 1.10.155
struct BGSLightingTemplate
{
    char gap0[0x20];                                 // 00
};

// src: PDB 1.10.155
struct TESObjectCELL
{
    char gap0[0x40];                                 // 00
    unsigned __int16 sCellFlags;                     // 40
    char gap42[0xE];                                 // 42
    union
    {
        void* pCellData;                             // 50
        INTERIOR_DATA* pCellDataInterior;
    } ___u10;
    char gap58[0x80];                                // 58
    BGSLightingTemplate* pLightingTemplate;          // D8

    // src: PDB 1.10.155
    void GetDataDirectionalColor(NiColor* acolColor);
};

int __fastcall BGSLightingTemplate_GetDataDirectional(BGSLightingTemplate* thisPtr); // BGSLightingTemplate::GetDataDirectional

// Fills the cell's directional colour, each byte channel scaled from 0..255 to 0..1.
void __fastcall TESObjectCELL::GetDataDirectionalColor(NiColor* acolColor)
{
    int dataDirectional;

    if ((this->sCellFlags & 1) != 0 && this->___u10.pCellData != nullptr)
    {
        if ((this->___u10.pCellDataInterior->uiLightingTemplateInheritanceFlags & 2) != 0 && this->pLightingTemplate != nullptr)
            dataDirectional = BGSLightingTemplate_GetDataDirectional(this->pLightingTemplate);
        else
            dataDirectional = this->___u10.pCellDataInterior->iDirectional;
    }
    else
    {
        dataDirectional = 0;
    }

    acolColor->r = (float)(unsigned __int8)dataDirectional * 0.003921569f;
    acolColor->g = (float)(unsigned __int8)((unsigned __int16)dataDirectional >> 8) * 0.003921569f;
    acolColor->b = (float)(unsigned __int8)((unsigned int)dataDirectional >> 16) * 0.003921569f;
}
}   // namespace f4m_1403b01c0

// @f4 0x1403b0260
// TESObjectCELL::GetDataDirectionalXY   tesobjectcell.cpp:3016
namespace f4m_1403b0270 {
// name: returns base form id or owner's

// src: reasoned name (reads a form's base object and returns its form ID, following an owner reference)
struct TESForm {
    uint32_t pad00[5];
    uint32_t formID;
    uint64_t pad18[8];
    uint8_t flags;
    uint64_t pad59[16];
    void* owner;
};

struct TESObjectREFR {
    uint64_t pad00[8];
    uint8_t flags;
    uint8_t pad41[0xf];
    TESForm* baseForm;
    uint64_t pad58[16];
    void* owner;
};

uint32_t BGSLightingTemplate_GetDataDirectionalXY(void* owner);

// src: reasoned name (returns the form ID of the reference's base form, or of the owner's base form)
uint32_t GetReferenceBaseFormID_1403b0270(TESObjectREFR* ref)
{
    if ((ref->flags & 1) != 0) {
        TESForm* base = ref->baseForm;
        if (base != nullptr) {
            if ((base->flags & 0x20) != 0) {
                void* owner = ref->owner;
                if (owner != nullptr) {
                    return BGSLightingTemplate_GetDataDirectionalXY(owner);
                }
            }
            return base->formID;
        }
    }
    return 0;
}
}   // namespace f4m_1403b0270

// @f4 0x1403b02a0
// TESObjectCELL::SetDataDirectionalXY   tesobjectcell.cpp:3032
namespace f4m_1403b02b0 {
void TESObjectCELL_SetDataDirectionalXY(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x14) = (static_cast<uint32_t>(arg2) > 0x168) ? 0x168 : static_cast<uint32_t>(arg2);
    return;
}
}   // namespace f4m_1403b02b0

// @f4 0x1403b02d0
// TESObjectCELL::GetDataDirectionalZ   tesobjectcell.cpp:3046
namespace f4m_1403b02e0 {
struct Data1403b02e0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b02e0 {
    char pad00[0x18];
    uint32_t value;
};

struct Object1403b02e0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b02e0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t TESObjectCELL_GetDataDirectionalZ();
};

uint32_t BGSLightingTemplate_GetDataDirectionalZ(void* override);

uint32_t Object1403b02e0::TESObjectCELL_GetDataDirectionalZ()
{
    if (flags & 1) {
        Value1403b02e0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b02e0*>(d)->flags & 0x20) {
                void* o = override;
                if (o)
                    return BGSLightingTemplate_GetDataDirectionalZ(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b02e0

// @f4 0x1403b0310
// TESObjectCELL::SetDataDirectionalZ   tesobjectcell.cpp:3061
namespace f4m_1403b0320 {
void TESObjectCELL_SetDataDirectionalZ(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if ((value1 & 1) == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x41);
    if ((value2 & 1) != 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value3 + 0x18) = (static_cast<uint32_t>(arg2) > 0x168) ? 0x168 : static_cast<uint32_t>(arg2);
    return;
}
}   // namespace f4m_1403b0320

// @f4 0x1403b0340
// TESObjectCELL::GetDataDirectionalFade   tesobjectcell.cpp:3074
namespace f4m_1403b0350 {
extern "C" float BGSLightingTemplate_GetDataDirectionalFade(void* self);

extern "C" float DAT_142c48d60;

struct Obj_1403b0350 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0xf];
    void* unk50;
    uint8_t unk58[0x80];
    void* unkD8;
};

struct Sub_1403b0350 {
    uint8_t unk00[0x1c];
    float value1c;
    uint8_t unk20[0x38];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataDirectionalFade(Obj_1403b0350* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0350* sub = static_cast<Sub_1403b0350*>(self->unk50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x40) != 0) {
                void* p = self->unkD8;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataDirectionalFade(p);
                }
            }
            return sub->value1c;
        }
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1403b0350

// @f4 0x1403b0380
// TESObjectCELL::SetDataDirectionalFade   tesobjectcell.cpp:3089
namespace f4m_1403b0390 {
struct FUN_1403b0390_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataDirectionalFade(FUN_1403b0390_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x1c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0390

// @f4 0x1403b03b0
// TESObjectCELL::GetDataFogNear   tesobjectcell.cpp:3160
namespace f4m_1403b03c0 {
struct Data1403b03c0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b03c0 {
    char pad00[0x8];
    uint32_t value;
};

struct Object1403b03c0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b03c0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t TESObjectCELL_GetDataFogNear();
};

uint32_t BGSLightingTemplate_GetDataFogNear(void* override);

uint32_t Object1403b03c0::TESObjectCELL_GetDataFogNear()
{
    if (flags & 1) {
        Value1403b03c0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b03c0*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return BGSLightingTemplate_GetDataFogNear(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b03c0

// @f4 0x1403b03f0
// TESObjectCELL::GetDataFogFar   tesobjectcell.cpp:3172
namespace f4m_1403b0400 {
struct ValueOverride;

// Base record that carries a default value.
struct ValueSource
{
    uint8_t pad00[0x48];
    uint32_t value;  // 0x48
    uint8_t pad4C[0x0C];
    uint8_t flags;   // 0x58: bit 2 allows the owner to override the value
};

// Holder of a value source and an optional override.
struct ValueHolder
{
    uint8_t pad00[0x40];
    uint8_t flags;            // 0x40: bit 0 marks the source as valid
    uint8_t pad41[0x0F];
    ValueSource* source;      // 0x50
    uint8_t pad58[0x80];
    ValueOverride* override;  // 0xD8

    uint32_t TESObjectCELL_GetDataFogFar();
};

uint32_t BGSLightingTemplate_GetDataFogFar(ValueOverride* override);

// Returns the override's value when one applies, else the source's value, or 0 without a valid source.
uint32_t ValueHolder::TESObjectCELL_GetDataFogFar()
{
    if (!(flags & 1) || !source)
        return 0;
    if ((source->flags & 4) && override)
        return BGSLightingTemplate_GetDataFogFar(override);
    return source->value;
}
}   // namespace f4m_1403b0400

// @f4 0x1403b0430
// TESObjectCELL::GetDataFogNearColor   tesobjectcell.cpp:3214
namespace f4m_1403b0440 {
// src: PC_PDB_2019 0x1403b0440 (TESObjectCELL::GetDataFogNearColor, Shared/TESForms/World/TESObjectCELL.cpp)

struct NiColor
{
	float r;
	float g;
	float b;
};

union Color
{
	struct
	{
		uint8_t cRed;
		uint8_t cGreen;
		uint8_t cBlue;
		uint8_t cAlpha;
	};
	uint32_t iColor;
};

struct INTERIOR_DATA
{
	Color AmbientColor;                  // 00
	Color DirectionalColor;              // 04
	Color FogColorNear;                  // 08
	uint8_t pad0C[0x58 - 0x0C];
	uint32_t iInheritFlags;              // 58
	uint8_t pad5C[0x70 - 0x5C];
	float fFogHighNearScale;             // 70
};

class BGSLightingTemplate
{
public:
	float GetDataFogHighNearColorScale();

	uint8_t pad00[0x28];
	Color FogColorNear;                  // 28
};

uint32_t BGSLightingTemplate_GetDataFogNear(const BGSLightingTemplate* apTemplate);

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1,
	};
	enum
	{
		INHERIT_FOG_NEAR_COLOR = 4,
	};

	bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }

	uint32_t GetFogNearColor() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return BGSLightingTemplate_GetDataFogNear(pLightingTemplate);
			return pCellDataInterior->FogColorNear.iColor;
		}
		return 0;
	}

	float GetDataFogHighNearColorScale() const
	{
		if (IsInterior() && pCellDataInterior)
		{
			if ((pCellDataInterior->iInheritFlags & INHERIT_FOG_NEAR_COLOR) && pLightingTemplate)
				return pLightingTemplate->GetDataFogHighNearColorScale();
			return pCellDataInterior->fFogHighNearScale;
		}
		return 0.0f;
	}

	void GetDataFogNearColor(NiColor& acolColor);

	uint8_t pad00[0x40];
	uint16_t sCellFlags;                 // 40
	uint8_t pad42[0x50 - 0x42];
	INTERIOR_DATA* pCellDataInterior;    // 50
	uint8_t pad58[0xD8 - 0x58];
	BGSLightingTemplate* pLightingTemplate; // D8
};

void TESObjectCELL::GetDataFogNearColor(NiColor& acolColor)
{
	uint32_t iColor = GetFogNearColor();
	acolColor.r = (uint8_t)iColor * (1.0f / 255.0f);
	acolColor.g = (uint8_t)((uint16_t)iColor >> 8) * (1.0f / 255.0f);
	acolColor.b = (uint8_t)(iColor >> 16) * (1.0f / 255.0f);

	float fScale = GetDataFogHighNearColorScale();
	acolColor.r *= fScale;
	acolColor.g *= fScale;
	acolColor.b *= fScale;
}
}   // namespace f4m_1403b0440

// @f4 0x1403b0530
// TESObjectCELL::GetDataFogFarColor   tesobjectcell.cpp:3223
namespace f4m_1403b0540 {
struct Owner_1403b0540;

struct Data_1403b0540
{
	char pad0[0x48];
	uint32_t color;         // 0x48
	char pad4c[0x58 - 0x4c];
	uint32_t flags;         // 0x58
	char pad5c[0x74 - 0x5c];
	float fade;             // 0x74
};

uint32_t BGSLightingTemplate_GetDataFogFar(Owner_1403b0540* owner);
float BGSLightingTemplate_GetDataFogFarColorScale(Owner_1403b0540* owner);

struct Light_1403b0540
{
	char pad0[0x40];
	uint32_t flags;             // 0x40
	char pad44[0x50 - 0x44];
	Data_1403b0540* data;       // 0x50
	char pad58[0xd8 - 0x58];
	Owner_1403b0540* owner;     // 0xd8

	uint32_t GetColor()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return BGSLightingTemplate_GetDataFogFar(owner);
			return data->color;
		}
		return 0;
	}

	float GetFade()
	{
		if ((flags & 1) && data) {
			if ((data->flags & 4) && owner)
				return BGSLightingTemplate_GetDataFogFarColorScale(owner);
			return data->fade;
		}
		return 0.0f;
	}

	void TESObjectCELL_GetDataFogFarColor(float* out);
};

void Light_1403b0540::TESObjectCELL_GetDataFogFarColor(float* out)
{
	uint32_t color = GetColor();
	const float scale = 1.0f / 255.0f;
	out[0] = (float)(int)(uint8_t)color * scale;
	out[1] = (float)(int)(uint8_t)((uint16_t)color >> 8) * scale;
	out[2] = (float)(int)(uint8_t)(color >> 16) * scale;
	float fade = GetFade();
	out[0] = out[0] * fade;
	out[1] = out[1] * fade;
	out[2] = out[2] * fade;
}
}   // namespace f4m_1403b0540

// @f4 0x1403b0630
// TESObjectCELL::SetDataFogNear   tesobjectcell.cpp:3254
namespace f4m_1403b0640 {
struct FUN_1403b0640_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogNear(FUN_1403b0640_Target* self, uint32_t edx_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                uint32_t* target = (uint32_t*)rax_val;
                target[0x8 / 4] = edx_val;
            }
        }
    }
}
}   // namespace f4m_1403b0640

// @f4 0x1403b0650
// TESObjectCELL::SetDataFogFar   tesobjectcell.cpp:3264
namespace f4m_1403b0660 {
struct BindingTarget
{
    uint8_t targetState[0x48];
    uint32_t value;
};
struct ObjectBinding
{
    uint8_t bindingState[0x40];
    uint8_t activationFlags;
    uint8_t updateFlags;
    void* owner;
    BindingTarget* target;
};

void TESObjectCELL_SetDataFogFar(ObjectBinding* binding, uint32_t value)
{
    if ((binding->activationFlags & 1) && !(binding->updateFlags & 1))
    {
        BindingTarget* target = binding->target;
        if (target)
            target->value = value;
    }
}
}   // namespace f4m_1403b0660

// @f4 0x1403b0670
// TESObjectCELL::GetDataFogHighNear   tesobjectcell.cpp:3185
namespace f4m_1403b0680 {
struct Data1403b0680 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b0680 {
    char pad00[0x64];
    uint32_t value;
};

struct Object1403b0680 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b0680* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t TESObjectCELL_GetDataFogHighNear();
};

uint32_t BGSLightingTemplate_GetDataFogHighNear(void* override);

uint32_t Object1403b0680::TESObjectCELL_GetDataFogHighNear()
{
    if (flags & 1) {
        Value1403b0680* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b0680*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return BGSLightingTemplate_GetDataFogHighNear(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b0680

// @f4 0x1403b06b0
// TESObjectCELL::GetDataFogHighFar   tesobjectcell.cpp:3197
namespace f4m_1403b06c0 {
struct Data1403b06c0 {
    char pad00[0x58];
    uint8_t flags;     // 58
};

struct Value1403b06c0 {
    char pad00[0x68];
    uint32_t value;
};

struct Object1403b06c0 {
    char pad00[0x40];
    uint8_t flags;     // 40
    char pad41[0x0f];
    Value1403b06c0* data;     // 50
    char pad58[0x80];
    void* override;    // d8
    uint32_t TESObjectCELL_GetDataFogHighFar();
};

uint32_t BGSLightingTemplate_GetDataFogHighFar(void* override);

uint32_t Object1403b06c0::TESObjectCELL_GetDataFogHighFar()
{
    if (flags & 1) {
        Value1403b06c0* d = data;
        if (d) {
            if (reinterpret_cast<Data1403b06c0*>(d)->flags & 4) {
                void* o = override;
                if (o)
                    return BGSLightingTemplate_GetDataFogHighFar(o);
            }
            return d->value;
        }
    }
    return 0;
}
}   // namespace f4m_1403b06c0

// @f4 0x1403b06f0
// TESObjectCELL::GetDataFogHighNearColor   tesobjectcell.cpp:3233
namespace f4m_1403b0700 {
extern "C" int BGSLightingTemplate_GetDataFogHighNear(void* self);
extern "C" float BGSLightingTemplate_GetDataFogHighNearColorScale(void* self);
extern "C" float DAT_142c5b73c;

struct Cls_1403b0700 {
    uint8_t unk00[0x40];
    uint8_t unk40;
    uint8_t unk41[0xf];
    void* unk50;
    uint8_t unk58[0x80];
    void* unk_d8;
};

extern "C" void TESObjectCELL_GetDataFogHighNearColor(Cls_1403b0700* self, float* out)
{
    uint32_t color;
    if ((self->unk40 & 1) != 0 && self->unk50 != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->unk50);
        if ((p[0x58] & 4) != 0 && self->unk_d8 != nullptr) {
            color = static_cast<uint32_t>(BGSLightingTemplate_GetDataFogHighNear(self->unk_d8));
        } else {
            color = *reinterpret_cast<uint32_t*>(p + 0x64);
        }
    } else {
        color = 0;
    }

    const float scale = DAT_142c5b73c;
    uint32_t c = color;
    uint32_t b0 = c & 0xff;
    uint16_t w = static_cast<uint16_t>(c);
    uint16_t secondWord = static_cast<uint16_t>(w >> 8);
    uint8_t b1 = static_cast<uint8_t>(secondWord);
    uint32_t b2 = (c >> 0x10) & 0xff;

    out[0] = static_cast<float>(static_cast<int>(b0)) * scale;
    out[1] = static_cast<float>(static_cast<int>(b1)) * scale;
    out[2] = static_cast<float>(static_cast<int>(b2)) * scale;

    float mul;
    if ((self->unk40 & 1) != 0 && self->unk50 != nullptr) {
        uint8_t* p = static_cast<uint8_t*>(self->unk50);
        if ((p[0x58] & 4) != 0 && self->unk_d8 != nullptr) {
            mul = BGSLightingTemplate_GetDataFogHighNearColorScale(self->unk_d8);
        } else {
            mul = *reinterpret_cast<float*>(p + 0x78);
        }
    } else {
        mul = 0.0f;
    }

    out[0] = mul * out[0];
    out[1] = mul * out[1];
    out[2] = mul * out[2];
}
}   // namespace f4m_1403b0700

// @f4 0x1403b07f0
// TESObjectCELL::GetDataFogHighFarColor   tesobjectcell.cpp:3242
namespace f4m_1403b0800 {
// src: PC_PDB_2019 0x1403b0800

class NiColor;

class BGSLightingTemplate
{
public:
    float GetDataFogHighFarColorScale();
};

unsigned int BGSLightingTemplate_GetDataFogHighFar(BGSLightingTemplate* pTemplate);

class NiColor
{
public:
    float r;                            // 0x00
    float g;                            // 0x04
    float b;                            // 0x08
};

// The data block an interior cell points at.
struct INTERIOR_DATA
{
    uint8_t  m_reserved[0x58];
    uint8_t  flags;                     // 0x58 bit 2: the lighting template overrides the block
    uint8_t  m_reserved2[0x0F];
    uint32_t uiFogHighFar;              // 0x68
    uint8_t  m_reserved3[0x10];
    float    fFogHighFarScale;          // 0x7C
};

class TESObjectCELL
{
public:
    void GetDataFogHighFarColor(NiColor& acolColor);

private:
    uint8_t m_reserved[0x40];
    uint16_t sCellFlags;                            // 0x40 bit 0: interior
    uint8_t m_reserved2[0x0E];
    INTERIOR_DATA* pCellData;                       // 0x50
    uint8_t m_reserved3[0x80];
    BGSLightingTemplate* pLightingTemplate;         // 0xD8
};

void TESObjectCELL::GetDataFogHighFarColor(NiColor& acolColor)
{
    unsigned int uiColor;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            uiColor = BGSLightingTemplate_GetDataFogHighFar(pLightingTemplate);
        else
            uiColor = pCellData->uiFogHighFar;
    }
    else
    {
        uiColor = 0;
    }

    acolColor.r = (float)(int)(uiColor & 0xFF) * (1.0f / 255.0f);
    acolColor.g = (float)(unsigned char)((unsigned short)uiColor >> 8) * (1.0f / 255.0f);
    acolColor.b = (float)(int)((uiColor >> 16) & 0xFF) * (1.0f / 255.0f);

    float fScale;
    if ((sCellFlags & 1) != 0 && pCellData != 0)
    {
        if ((pCellData->flags & 4) != 0 && pLightingTemplate != 0)
            fScale = pLightingTemplate->GetDataFogHighFarColorScale();
        else
            fScale = pCellData->fFogHighFarScale;
    }
    else
    {
        fScale = 0.0f;
    }

    acolColor.r *= fScale;
    acolColor.g *= fScale;
    acolColor.b *= fScale;
}
}   // namespace f4m_1403b0800

// @f4 0x1403b0af0
// TESObjectCELL::GetDataFogNearPlane   tesobjectcell.cpp:3384
namespace f4m_1403b0b00 {
extern "C" float BGSLightingTemplate_GetDataFogNearPlane(void* self);

struct Obj_1403b0b00 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0b00 {
    uint8_t unk00[0x0C];
    float value0C;
    uint8_t unk10[0x48];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataFogNearPlane(Obj_1403b0b00* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0b00* sub = static_cast<Sub_1403b0b00*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 8) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataFogNearPlane(p);
                }
            }
            return sub->value0C;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0b00

// @f4 0x1403b0b30
// TESObjectCELL::SetDataFogNearPlane   tesobjectcell.cpp:3399
namespace f4m_1403b0b40 {
struct FUN_1403b0b40_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogNearPlane(FUN_1403b0b40_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x0c / 4] = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0b40

// @f4 0x1403b0b60
// TESObjectCELL::GetDataFogFarPlane   tesobjectcell.cpp:3414
namespace f4m_1403b0b70 {
struct Lookup50;
struct ObjectD8;

// Stand-in for the object owning the lookup pointer.
struct Owner {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0f];
    Lookup50* field50;
    uint8_t unk58[0x80];
    ObjectD8* fieldD8;
};

// Stand-in for the entry found at Owner+0x50.
struct Lookup50 {
    uint8_t unk00[0x10];
    float value10;
    uint8_t unk14[0x44];
    uint8_t flags58;
};

struct ObjectD8 {
    uint8_t unk00[0x30];
    float value30;
};

float BGSLightingTemplate_GetDataFogFarPlane(ObjectD8* obj);

// Returns the lookup value; when the entry is flagged, the alternate
// object's value is used instead.
float TESObjectCELL_GetDataFogFarPlane(Owner* self)
{
    if ((self->flags40 & 1) != 0) {
        Lookup50* entry = self->field50;
        if (entry != 0) {
            if ((entry->flags58 & 0x10) != 0) {
                ObjectD8* other = self->fieldD8;
                if (other != 0)
                    return BGSLightingTemplate_GetDataFogFarPlane(other);
            }
            return entry->value10;
        }
    }

    return 0.0f;
}
}   // namespace f4m_1403b0b70

// @f4 0x1403b0ba0
// TESObjectCELL::SetDataFogFarPlane   tesobjectcell.cpp:3429
namespace f4m_1403b0bb0 {
struct FUN_1403b0bb0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarPlane(FUN_1403b0bb0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(rax_val);
                target[0x10 / 4] = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0bb0

// @f4 0x1403b0bd0
// TESObjectCELL::GetDataFogHeightMid   tesobjectcell.cpp:3444
namespace f4m_1403b0be0 {
struct ValueOverride;

struct ValueSettings
{
    uint8_t settingsStorage[0x58];
    uint32_t flags;
    float value;
};

struct ValueSource
{
    uint8_t sourceStorage[0x40];
    uint32_t flags;
    uint32_t updateFlags;
    void* owner;
    const ValueSettings* settings;
    uint8_t sourceState[0x80];
    const ValueOverride* overrideValue;
};

float BGSLightingTemplate_GetDataFogHeightMid(const ValueOverride* overrideValue);

float TESObjectCELL_GetDataFogHeightMid(const ValueSource* source)
{
    if (source->flags & 1)
    {
        if (const ValueSettings* settings = source->settings)
        {
            if ((settings->flags & 4) && source->overrideValue)
            {
                return BGSLightingTemplate_GetDataFogHeightMid(source->overrideValue);
            }
            return settings->value;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0be0

// @f4 0x1403b0c10
// TESObjectCELL::SetDataFogHeightMid   tesobjectcell.cpp:3459
namespace f4m_1403b0c20 {
struct FUN_1403b0c20_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHeightMid(FUN_1403b0c20_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x5c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0c20

// @f4 0x1403b0c40
// TESObjectCELL::GetDataFogHeightRange   tesobjectcell.cpp:3474
namespace f4m_1403b0c50 {
extern "C" float BGSLightingTemplate_GetDataFogHeightRange(void* self);

struct Obj_1403b0c50 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0c50 {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x06];
    float value60;
};

extern "C" float TESObjectCELL_GetDataFogHeightRange(Obj_1403b0c50* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0c50* sub = static_cast<Sub_1403b0c50*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 4) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataFogHeightRange(p);
                }
            }
            return sub->value60;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0c50

// @f4 0x1403b0c80
// TESObjectCELL::SetDataFogHeightRange   tesobjectcell.cpp:3489
namespace f4m_1403b0c90 {
struct FUN_1403b0c90_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHeightRange(FUN_1403b0c90_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x60);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0c90

// @f4 0x1403b0cb0
// TESObjectCELL::GetDataFogFarHeightMid   tesobjectcell.cpp:3504
namespace f4m_1403b0cc0 {
extern float BGSLightingTemplate_GetDataFogFarHeightMid(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideScalar(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 4) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataFogFarHeightMid(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x80);
    }
  }
  return 0;
}
}   // namespace f4m_1403b0cc0

// @f4 0x1403b0cf0
// TESObjectCELL::SetDataFogFarHeightMid   tesobjectcell.cpp:3519
namespace f4m_1403b0d00 {
struct FUN_1403b0d00_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarHeightMid(FUN_1403b0d00_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x80);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0d00

// @f4 0x1403b0d20
// TESObjectCELL::GetDataFogFarHeightRange   tesobjectcell.cpp:3534
namespace f4m_1403b0d30 {
struct EffectMagnitudeOverride;

struct EffectDefinition
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint32_t flags;
    uint32_t reserved5c;
    uint32_t reserved60;
    uint32_t reserved64;
    uint32_t reserved68;
    uint32_t reserved6c;
    uint32_t reserved70;
    uint32_t reserved74;
    uint32_t reserved78;
    uint32_t reserved7c;
    uint32_t reserved80;
    float magnitude;
};

struct EffectEntry
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
    uint64_t reserved30;
    uint64_t reserved38;
    uint32_t flags;
    uint32_t reserved44;
    uint64_t reserved48;
    EffectDefinition* definition;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    EffectMagnitudeOverride* magnitudeOverride;
};

float BGSLightingTemplate_GetDataFogFarHeightRange(const EffectMagnitudeOverride* magnitudeOverride);

float TESObjectCELL_GetDataFogFarHeightRange(const EffectEntry* entry)
{
    if ((entry->flags & 1) && entry->definition)
    {
        if ((entry->definition->flags & 4) && entry->magnitudeOverride)
        {
            return BGSLightingTemplate_GetDataFogFarHeightRange(entry->magnitudeOverride);
        }
        return entry->definition->magnitude;
    }
    return 0.0f;
}
}   // namespace f4m_1403b0d30

// @f4 0x1403b0d60
// TESObjectCELL::SetDataFogFarHeightRange   tesobjectcell.cpp:3549
namespace f4m_1403b0d70 {
struct FUN_1403b0d70_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogFarHeightRange(FUN_1403b0d70_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x84);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0d70

// @f4 0x1403b0d90
// TESObjectCELL::GetDataFogPower   tesobjectcell.cpp:3565
namespace f4m_1403b0da0 {
extern float DAT_142c48d60;
extern float BGSLightingTemplate_GetDataFogPower(void* arg);

struct RefrData_1403b0da0
{
    char pad00[0x24];
    float scale;                 
};

// src: RTTI
struct TESObjectREFR
{
    char pad00[0x40];
    uint8_t flags;               
    char pad41[0x0f];
    RefrData_1403b0da0* pData;             
    char pad58[0x80];
    void* pExtraData;            
};

float TESObjectCELL_GetDataFogPower(TESObjectREFR* pRefr)
{
    if ((pRefr->flags & 1) != 0)
    {
        RefrData_1403b0da0* pData = pRefr->pData;
        if (pData != NULL)
        {
            if ((*(uint32_t*)((char*)pData + 0x58) & 0x100) != 0)
            {
                void* pExtra = pRefr->pExtraData;
                if (pExtra != NULL)
                    return BGSLightingTemplate_GetDataFogPower(pExtra);
            }

            return pData->scale;
        }
    }

    return DAT_142c48d60;
}
}   // namespace f4m_1403b0da0

// @f4 0x1403b0dd0
// TESObjectCELL::SetDataFogPower   tesobjectcell.cpp:3580
namespace f4m_1403b0de0 {
struct FUN_1403b0de0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogPower(FUN_1403b0de0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x24);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0de0

// @f4 0x1403b0e00
// TESObjectCELL::GetDataFogClamp   tesobjectcell.cpp:3595
namespace f4m_1403b0e10 {
struct Source_1403b0e10 {
    char pad[0x4c];
    float value;            // 0x4c
    char pad50[0x58 - 0x50];
    uint32_t flags;         // 0x58
};

struct Provider_1403b0e10;

struct Owner_1403b0e10 {
    char pad0[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    Source_1403b0e10* source;       // 0x50
    char pad58[0xd8 - 0x58];
    Provider_1403b0e10* provider;   // 0xd8
};

extern float DAT_142c48d60;
float BGSLightingTemplate_GetDataFogClamp(Provider_1403b0e10* p);

float TESObjectCELL_GetDataFogClamp(Owner_1403b0e10* self)
{
    if (self->flags & 1) {
        Source_1403b0e10* src = self->source;
        if (src) {
            if (src->flags & 0x200) {
                Provider_1403b0e10* p = self->provider;
                if (p)
                    return BGSLightingTemplate_GetDataFogClamp(p);
            }
            return src->value;
        }
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1403b0e10

// @f4 0x1403b0e40
// TESObjectCELL::SetDataFogClamp   tesobjectcell.cpp:3610
namespace f4m_1403b0e50 {
struct FUN_1403b0e50_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogClamp(FUN_1403b0e50_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x4c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0e50

// @f4 0x1403b0e70
// TESObjectCELL::GetDataFogHighDensityScale   tesobjectcell.cpp:3625
namespace f4m_1403b0e80 {
struct ScaleSource {
    uint8_t unknown00[0x58];
    uint8_t flags;
    uint8_t unknown59[0x13];
    float scale;
};

struct ScaledObject {
    uint8_t unknown00[0x40];
    uint8_t flags;
    uint8_t unknown41[0xf];
    ScaleSource* source;
    uint8_t unknown58[0x80];
    void* scaleOverride;
};

float BGSLightingTemplate_GetDataFogHighDensityScale(void* scaleOverride);

// src: reasoned name (reads the scale from the object's source, or from its override, else 1.0)
float GetObjectScale(ScaledObject* object)
{
    if (object->flags & 1) {
        ScaleSource* source = object->source;
        if (source) {
            if ((source->flags & 4) && object->scaleOverride) {
                return BGSLightingTemplate_GetDataFogHighDensityScale(object->scaleOverride);
            }
            return source->scale;
        }
    }
    return 1.0f;
}
}   // namespace f4m_1403b0e80

// @f4 0x1403b0eb0
// TESObjectCELL::SetDataFogHighDensityScale   tesobjectcell.cpp:3640
namespace f4m_1403b0ec0 {
struct FUN_1403b0ec0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataFogHighDensityScale(FUN_1403b0ec0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x6c);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0ec0

// @f4 0x1403b0ee0
// TESObjectCELL::GetDataClipDist   tesobjectcell.cpp:3655
namespace f4m_1403b0ef0 {
extern "C" float BGSLightingTemplate_GetDataClipDist(void* self);

struct Obj_1403b0ef0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0ef0 {
    uint8_t unk00[0x20];
    float value20;
    uint8_t unk24[0x34];
    uint8_t flags58;
};

extern "C" float TESObjectCELL_GetDataClipDist(Obj_1403b0ef0* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0ef0* sub = static_cast<Sub_1403b0ef0*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x80) != 0) {
                void* p = self->ptrD8;
                if (p != nullptr) {
                    return BGSLightingTemplate_GetDataClipDist(p);
                }
            }
            return sub->value20;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0ef0

// @f4 0x1403b0f20
// TESObjectCELL::SetDataClipDist   tesobjectcell.cpp:3670
namespace f4m_1403b0f30 {
struct FUN_1403b0f30_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataClipDist(FUN_1403b0f30_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x20);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0f30

// @f4 0x1403b0f50
// TESObjectCELL::GetDataLightFadeStart   tesobjectcell.cpp:3102
namespace f4m_1403b0f60 {
extern "C" float BGSLightingTemplate_GetDataLightFadeStart(void* self);

struct Obj_1403b0f60 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x0F];
    void* ptr50;
    uint8_t unk58[0x80];
    void* ptrD8;
};

struct Sub_1403b0f60 {
    uint8_t unk00[0x50];
    float value50;
    uint8_t unk54[0x04];
    uint32_t flags58;
};

extern "C" float TESObjectCELL_GetDataLightFadeStart(Obj_1403b0f60* self)
{
    if ((self->flags40 & 1) != 0) {
        Sub_1403b0f60* sub = static_cast<Sub_1403b0f60*>(self->ptr50);
        if (sub != nullptr) {
            if ((sub->flags58 & 0x400) != 0) {
                if (self->ptrD8 != nullptr) {
                    return BGSLightingTemplate_GetDataLightFadeStart(self->ptrD8);
                }
            }
            return sub->value50;
        }
    }
    return 0.0f;
}
}   // namespace f4m_1403b0f60

// @f4 0x1403b0f90
// TESObjectCELL::SetDataLightFadeStart   tesobjectcell.cpp:3117
namespace f4m_1403b0fa0 {
struct FUN_1403b0fa0_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataLightFadeStart(FUN_1403b0fa0_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x50);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b0fa0

// @f4 0x1403b0fc0
// TESObjectCELL::GetDataLightFadeEnd   tesobjectcell.cpp:3130
namespace f4m_1403b0fd0 {
extern float BGSLightingTemplate_GetDataLightFadeEnd(const void *owner);
// src: reasoned lookup of a captured value with an optional owner override.
float GetCapturedOverrideWeight(const void *capture) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 1024) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataLightFadeEnd(owner);
      }
      return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(entry) + 0x54);
    }
  }
  return 0;
}
}   // namespace f4m_1403b0fd0

// @f4 0x1403b1000
// TESObjectCELL::SetDataLightFadeEnd   tesobjectcell.cpp:3145
namespace f4m_1403b1010 {
struct FUN_1403b1010_Target
{
    uint8_t unk00[0x40];
    uint8_t flags_40;
    uint8_t flags_41;
    uint8_t unk42[0x0e];
    void* ptr_50;
};

extern "C" void TESObjectCELL_SetDataLightFadeEnd(FUN_1403b1010_Target* self, float xmm1_val)
{
    if ((self->flags_40 & 1) != 0)
    {
        if ((self->flags_41 & 1) == 0)
        {
            void* rax_val = self->ptr_50;
            if (rax_val != nullptr)
            {
                float* target = reinterpret_cast<float*>(static_cast<uint8_t*>(rax_val) + 0x54);
                *target = xmm1_val;
            }
        }
    }
}
}   // namespace f4m_1403b1010

// @f4 0x1403b1030
// TESObjectCELL::GetDataX   tesobjectcell.cpp:3685
namespace f4m_1403b1040 {
struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* unk50;
};

extern "C" int32_t TESObjectCELL_GetDataX(TargetStruct* self)
{
    if (!(self->flag & 1))
    {
        if (self->unk50 != nullptr)
        {
            return *self->unk50;
        }
    }

    return 0;
}
}   // namespace f4m_1403b1040

// @f4 0x1403b1050
// TESObjectCELL::GetDataY   tesobjectcell.cpp:3696
namespace f4m_1403b1060 {
struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    int32_t* unk50;
};

extern "C" int32_t TESObjectCELL_GetDataY(TargetStruct* self)
{
    if (!(self->flag & 1))
    {
        if (self->unk50 != nullptr)
        {
            return self->unk50[1];
        }
    }

    return 0;
}
}   // namespace f4m_1403b1060

// @f4 0x1403b1070
// TESObjectCELL::GetDataXandY   tesobjectcell.cpp:3707
namespace f4m_1403b1080 {
uint32_t TESObjectCELL_GetDataXandY(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x4);
            *reinterpret_cast<uint32_t*>(arg3) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arg2) = 0;
        *reinterpret_cast<uint32_t*>(arg3) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    *reinterpret_cast<uint32_t*>(arg3) = 0;
    return 0;
}
}   // namespace f4m_1403b1080

// @f4 0x1403b10a0
// TESObjectCELL::GetWorldX   tesobjectcell.cpp:3741
namespace f4m_1403b10b0 {
struct Obj_1403b10b0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    void* unk50;
};

struct Data_1403b10b0_Data {
    uint8_t unk00[0x1c];
    float value;
};

extern "C" float FUN_1403b10b0_Data_GetValue(Data_1403b10b0_Data* data)
{
    return data->value;
}

extern "C" float TESObjectCELL_GetWorldX(Obj_1403b10b0* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->unk50;
    if (ptr != nullptr)
    {
        return FUN_1403b10b0_Data_GetValue((Data_1403b10b0_Data*)ptr);
    }

    return 0.0f;
}
}   // namespace f4m_1403b10b0

// @f4 0x1403b10c0
// TESObjectCELL::GetWorldY   tesobjectcell.cpp:3759
namespace f4m_1403b10d0 {
struct Obj_1403b10d0 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0xf];
    void* unk50;
};

struct SubObj_1403b10d0 {
    uint8_t unk00[0x20];
    float value;
};

extern "C" float TESObjectCELL_GetWorldY(Obj_1403b10d0* self)
{
    if (self->flags & 1)
    {
        return 0.0f;
    }

    void* ptr = self->unk50;
    if (ptr != nullptr)
    {
        return ((SubObj_1403b10d0*)ptr)->value;
    }

    return 0.0f;
}
}   // namespace f4m_1403b10d0

// @f4 0x1403b10e0
// TESObjectCELL::GetWorldXandY   tesobjectcell.cpp:3778
namespace f4m_1403b10f0 {
uint32_t TESObjectCELL_GetWorldXandY(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x40);
    if (!((value1 & 1) != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1c);
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0x20);
            *reinterpret_cast<uint32_t*>(arg3) = value5;
            return value5;
        }
        *reinterpret_cast<uint32_t*>(arg2) = 0;
        *reinterpret_cast<uint32_t*>(arg3) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    *reinterpret_cast<uint32_t*>(arg3) = 0;
    return 0;
}
}   // namespace f4m_1403b10f0

// @f4 0x1403b1110
// TESObjectCELL::SetDataCoord   tesobjectcell.cpp:3799
namespace f4m_1403b1120 {
struct CellCoordData_1403b1120
{
    int32_t x;          
    int32_t y;          
    char pad08[0x14];
    float fX;           
    float fY;           
};

struct TESObjectCELL_1403b1120
{
    char pad00[0x40];
    uint8_t flags;      
    char pad41[0xf];
    CellCoordData_1403b1120* pCoord; 
};

void TESObjectCELL_SetDataCoord(TESObjectCELL_1403b1120* pCell, int32_t x, int32_t y)
{
    if ((pCell->flags & 1) != 0)
        return;

    CellCoordData_1403b1120* pCoord = pCell->pCoord;
    if (pCoord == 0)
        return;

    pCoord->x = x;
    pCoord->y = y;
    pCoord->fX = (float)(x << 12);
    pCoord->fY = (float)(y << 12);
}
}   // namespace f4m_1403b1120

// @f4 0x1403b1150
// TESObjectCELL::GetDataDirectionalAmbientColor   tesobjectcell.cpp:2846
namespace f4m_1403b1160 {
extern int32_t BGSLightingTemplate_GetDataDirectionalAmbientColor(const void *owner, int32_t index);
// src: reasoned lookup of a captured value with an optional owner override.
int32_t GetCapturedOverrideComponent(const void *capture, int32_t index) {
  const uint8_t *data = static_cast<const uint8_t *>(capture);
  if (data[0x40] & 1) {
    const void *entry = *reinterpret_cast<void *const *>(data + 0x50);
    if (entry) {
      if (*reinterpret_cast<const uint32_t *>(static_cast<const uint8_t *>(entry) + 0x58) & 1) {
        const void *owner = *reinterpret_cast<void *const *>(data + 0xD8);
        if (owner)
          return BGSLightingTemplate_GetDataDirectionalAmbientColor(owner, index);
      }
      return *reinterpret_cast<const int32_t *>(static_cast<const uint8_t *>(entry) + 0x28 + static_cast<int64_t>(index) * 4);
    }
  }
  return 0;
}
}   // namespace f4m_1403b1160

// @f4 0x1403b1190
// TESObjectCELL::GetDataDirectionalAmbientColors   tesobjectcell.cpp:2885
namespace f4m_1403b11a0 {
struct NiColor {
    float r, g, b;
    void setPacked(unsigned color) {
        const float scale = 1.0f / 255.0f;
        r = static_cast<unsigned char>(color) * scale;
        g = static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8) * scale;
        b = static_cast<unsigned char>(color >> 16) * scale;
    }
};

struct InteriorData {
    unsigned char lighting[0x28];
    unsigned colors[7];
    float fresnelPower;
    unsigned char fogSettings[0x10];
    unsigned inherit;
};
struct BGSLightingTemplate;
struct TESObjectCELL {
    unsigned char formState[0x40];
    unsigned char cellFlags;
    unsigned char cellState[0xf];
    InteriorData* interior;
    unsigned char cellObjects[0x80];
    BGSLightingTemplate* lightingTemplate;
};
struct Sky;
struct World {
    unsigned char worldState[0x98];
    Sky* sky;
};
extern World* tes_f;
extern NiColor NiColor_BLACK;
extern void Sky_GetDirectionalAmbientColorsFromTemplate(Sky*, BGSLightingTemplate*, unsigned, float, NiColor*, NiColor*, float*);

void TESObjectCELL_GetDataDirectionalAmbientColors(const TESObjectCELL* cell, NiColor* ambient, NiColor& specular, float& fresnel) {
    if ((cell->cellFlags & 1) && cell->interior) {
        const InteriorData* data = cell->interior;
        if ((data->inherit & 1) && cell->lightingTemplate) {
            Sky_GetDirectionalAmbientColorsFromTemplate(tes_f->sky, cell->lightingTemplate, 0, 0.0f, ambient, &specular, &fresnel);
            return;
        }
        for (unsigned i = 0; i < 6; ++i)
            ambient[i].setPacked(data->colors[i]);
        specular.setPacked(data->colors[6]);
        fresnel = data->fresnelPower;
    } else {
        ambient[5] = NiColor_BLACK;
        ambient[4] = ambient[5];
        ambient[3] = ambient[5];
        ambient[2] = ambient[5];
        ambient[1] = ambient[5];
        ambient[0] = ambient[5];
        specular = NiColor_BLACK;
        fresnel = 1.0f;
    }
}
}   // namespace f4m_1403b11a0

// @f4 0x1403b14a0
// TESObjectCELL::GetDataAmbientFresnel   tesobjectcell.cpp:2865
namespace f4m_1403b14b0 {
struct LightingTemplate;
struct ExtraDataList;
struct Land;
struct NavMeshArray;
struct ObjectReference;
struct WaterEntry;
struct WaterUpdate;
struct WorldSpace;
struct LoadedCellData;

struct DirectionalAmbientLighting
{
    uint32_t axisColors[6];
    uint32_t specularTint;
    float fresnelPower;
};

struct InteriorLighting
{
    uint32_t ambientColor;
    uint32_t directionalColor;
    uint32_t nearFogColor;
    float nearFogDistance;
    float farFogDistance;
    uint32_t directionalRotationXY;
    uint32_t directionalRotationZ;
    float directionalFade;
    float clipDistance;
    float fogPower;
    DirectionalAmbientLighting ambientLighting;
    uint32_t farFogColor;
    float fogClamp;
    float lightFadeStart;
    float lightFadeEnd;
    uint32_t inheritanceFlags;
};

struct SpinLock
{
    uint32_t threadId;
    uint32_t lockCount;
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorPadding;
    uint32_t count;
};

struct CellWaterSet
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const WaterEntry* chainEnd;
    uint64_t allocatorReserved;
    WaterEntry* entries;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFormFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    SpinLock grassCreateLock;
    SpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    ExtraDataList* extraData;
    InteriorLighting* interior;
    Land* land;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    WaterUpdate* autoWater;
    CellWaterSet waterSet;
    SpinLock waterLock;
    WorldSpace* worldSpace;
    LoadedCellData* loadedData;
    LightingTemplate* lightingTemplate;
};

float BGSLightingTemplate_GetDataAmbientFresnel(const LightingTemplate* lightingTemplate);

static_assert(offsetof(Cell, cellFlags) == 0x40, "cell flags offset");
static_assert(offsetof(Cell, interior) == 0x50, "cell lighting offset");
static_assert(offsetof(Cell, lightingTemplate) == 0xD8, "lighting template offset");
static_assert(offsetof(InteriorLighting, inheritanceFlags) == 0x58, "inheritance flags offset");

float TESObjectCELL_GetDataAmbientFresnel(const Cell* cell)
{
    const uint16_t interiorCell = 1;
    const uint32_t inheritAmbientLighting = 1;
    float fresnelPower = 1.0f;

    if ((cell->cellFlags & interiorCell) && cell->interior)
    {
        const InteriorLighting* interior = cell->interior;
        if ((interior->inheritanceFlags & inheritAmbientLighting) && cell->lightingTemplate)
            return BGSLightingTemplate_GetDataAmbientFresnel(cell->lightingTemplate);

        fresnelPower = interior->ambientLighting.fresnelPower;
    }
    return fresnelPower;
}
}   // namespace f4m_1403b14b0

// @f4 0x1403b14e0
// TESObjectCELL::GetDataDirectionalAmbientColors   tesobjectcell.cpp:2924
namespace f4m_1403b14f0 {
struct SubObject_1403b14f0
{
    uint8_t unk00[0x28];
    uint8_t unk28[0x30];
    uint8_t flags58;                 
};

struct Owner_1403b14f0
{
    uint8_t unk00[0x40];
    uint8_t flags40;                 
    uint8_t unk41[0x0f];
    SubObject_1403b14f0* sub;        
    uint8_t unk58[0x80];
    void* extra;                     
};

void* TESObjectCELL_GetDataDirectionalAmbientColors_2(Owner_1403b14f0* owner)
{
    if ((owner->flags40 & 1) != 0)
    {
        SubObject_1403b14f0* sub = owner->sub;
        if (sub != 0)
        {
            if ((sub->flags58 & 1) != 0 && owner->extra != 0)
                return (uint8_t*)owner->extra + 0xb8;
            return (uint8_t*)sub + 0x28;
        }
    }
    return 0;
}
}   // namespace f4m_1403b14f0

// @f4 0x1403b1520
// TESObjectCELL::GetLand   tesobjectcell.cpp:4882
namespace f4m_1403b1530 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1403b1530
{
    explicit ScopedMemoryContext_1403b1530(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1403b1530() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Child_1403b1530;
void* AllocateDefaultAlignedBytes(size_t size) throw();
Child_1403b1530* TESObjectLAND_ctor(void* memory) throw();

struct Owner_1403b1530
{
    char pad00[0x10];
    uint32_t flags;         // 0x10
    char pad14[0x40 - 0x14];
    uint8_t flags40;        // 0x40
    char pad41[0x58 - 0x41];
    Child_1403b1530* child; // 0x58

    Child_1403b1530* TESObjectCELL_GetLand();
};

void TESObjectLAND_SetCell(Child_1403b1530* child, Owner_1403b1530* owner) throw();

static inline bool Bit13(uint32_t f) { return (f >> 13) & 1; }
Child_1403b1530* Owner_1403b1530::TESObjectCELL_GetLand()
{
    Child_1403b1530* result = 0;
    if (!(flags40 & 1) && !(flags & 0x400) && !Bit13(flags))
    {
        if (!child)
        {
            ScopedMemoryContext_1403b1530 context(0x69);
            void* memory = AllocateDefaultAlignedBytes(0x48);
            Child_1403b1530* created = 0;
            if (memory)
                created = TESObjectLAND_ctor(memory);
            child = created;
            TESObjectLAND_SetCell(created, this);
        }
        result = child;
    }
    return result;
}
}   // namespace f4m_1403b1530

// @f4 0x1403b1680
// TESObjectCELL::GetNavMeshArray   tesobjectcell.cpp:12375
namespace f4m_1403b1690 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* TESObjectCELL_GetNavMeshArray(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_1403b1690

// @f4 0x1403b1690
// TESObjectCELL::SetNavMeshArray   tesobjectcell.cpp:12381
namespace f4m_1403b16a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*);
void NavMeshArray_ClearAllMeshes(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void TESObjectCELL_SetNavMeshArray(Object* apArg1, void* apArg2)
{
    if (apArg1->m68 != 0)
    {
        void* value = apArg1->m68;
        NavMeshArray_ClearAllMeshes(apArg1->m68);
        BSTArray_dtor(value);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        apArg1->m68 = apArg2;
        return;
    }
    apArg1->m68 = apArg2;
}
}   // namespace f4m_1403b16a0

// @f4 0x1403b1720
// TESObjectCELL::AddNavmesh   tesobjectcell.cpp:12391
namespace f4m_1403b1730 {
extern "C" void TESObjectCELL_CellRefLockEnter(void* self);
extern "C" void NavMeshArray_AddNavMesh(void* self, void** item, bool flag);

struct Cls_1403b1730 {
    uint8_t unk00[0x68];
    void* unk68;
    uint8_t unk70[0x50];
    uint32_t unk_c0;
    volatile long unk_c4;
};

struct RefCounted_1403b1730 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool TESObjectCELL_AddNavmesh(Cls_1403b1730* self, void** item)
{
    bool result = false;
    TESObjectCELL_CellRefLockEnter(self);
    if (self->unk68 != nullptr) {
        void* ptr = *item;
        void* local = ptr;
        if (ptr != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1403b1730*>(ptr)->refCount);
        }
        NavMeshArray_AddNavMesh(self->unk68, &local, true);
        result = true;
    }
    long eax = self->unk_c4;
    long ecx = eax - 1;
    if (ecx == 0) {
        self->unk_c0 = ecx;
        _mm_mfence();
        _InterlockedCompareExchange(&self->unk_c4, ecx, eax);
        return result;
    }
    _InterlockedDecrement(&self->unk_c4);
    return result;
}
}   // namespace f4m_1403b1730

// @f4 0x1403b1920
// TESObjectCELL::RemoveNavmesh   tesobjectcell.cpp:12409
namespace f4m_1403b1930 {
class TESFile { public: bool GetMaster() const; };

class TESForm { public:
    TESFile* GetFile(int idx);
};

class NavMesh : public TESForm { public:
    char pad[0x30 - sizeof(void*) * 0];
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public:
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->refCount); }
    ~BSTSmartPointer();
    T* pPtr;
};

class NavMeshArray { public:
    void RemoveNavMesh(BSTSmartPointer<NavMesh> spMesh);
};

class TESObjectCELL {
public:
    bool RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh);
private:
    void CellRefLockEnter();
public:

    char pad0[0x40];
    uint16_t sCellFlags;        // 0x40
    char pad1[0x68 - 0x42];
    NavMeshArray* pNavMeshes;   // 0x68
    char pad2[0xc0 - 0x70];
    BSSpinLock kSpinLock;       // 0xc0
};

// src: PC_PDB_2019 0x1403b1930
bool TESObjectCELL::RemoveNavmesh(const BSTSmartPointer<NavMesh>& arspOldMesh)
{
    bool removed = false;
    CellRefLockEnter();
    if (pNavMeshes) {
        TESFile* file = arspOldMesh.pPtr->GetFile(-1);
        if ((file && !arspOldMesh.pPtr->GetFile(-1)->GetMaster()) || (sCellFlags & 0x10)) {
            pNavMeshes->RemoveNavMesh(arspOldMesh);
            removed = true;
        }
    }
    kSpinLock.Unlock();
    return removed;
}
}   // namespace f4m_1403b1930

// @f4 0x1403b19f0
// TESObjectCELL::ReplaceNavmesh   tesobjectcell.cpp:12457
namespace f4m_1403b1a00 {
struct RefObject
{
    char field_0[0x30];
    long refCount;
};

struct RefObjectPtr
{
    RefObject* object;

    RefObjectPtr(const RefObjectPtr& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~RefObjectPtr();
};

struct LockedOwner
{
    char field_0[0x40];
    uint32_t flags;
    char field_44[0x24];
    void* target;
    char field_70[0x50];
    BSSpinLock lock;
};

void TESObjectCELL_CellRefLockEnter(LockedOwner* owner);
void* TESForm_GetFile(RefObject* object, int index);
bool TESFile_GetMaster(void* data);
void NavMeshArray_AddNavMesh(void* target, RefObjectPtr source, bool flag);
void NavMeshArray_RemoveNavMesh(void* target, RefObjectPtr object);

bool TESObjectCELL_ReplaceNavmesh(LockedOwner* owner, const RefObjectPtr& object, const RefObjectPtr& source)
{
    bool handled = false;
    TESObjectCELL_CellRefLockEnter(owner);
    if (owner->target)
    {
        if ((TESForm_GetFile(object.object, -1) && !TESFile_GetMaster(TESForm_GetFile(object.object, -1))) ||
            (owner->flags & 0x10))
        {
            NavMeshArray_AddNavMesh(owner->target, source, true);
            NavMeshArray_RemoveNavMesh(owner->target, object);
            handled = true;
        }
    }
    uint32_t lockCount = owner->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        owner->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&owner->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&owner->lock.lockCount);
    }
    return handled;
}
}   // namespace f4m_1403b1a00

// @f4 0x1403b1e70
// TESObjectCELL::AttachToPortalGraph   tesobjectcell.cpp:10324
namespace f4m_1403b1e80 {
struct NiNode;
struct NodeMethods {
  void *destructor;
  void (*deleteThis)(NiNode *);
  void *sceneMethods[56];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
struct NiNode {
  NodeMethods *methods;
  long references;
  char sceneData[0x128-12];
  NiNode **children;
  unsigned short capacity, size;
  NiNode *child(unsigned short i) { return i < size ? children[i] : 0; }
};
struct BSPortalGraph { char graphState[0x70]; NiNode *root; };
template <class T> struct ArrayIterator {
  T *cursor;
  ArrayIterator(T *p) : cursor(p) {}
  T &operator*() const { return *cursor; }
  ArrayIterator &operator++() { ++cursor; return *this; }
  bool operator!=(const ArrayIterator &other) const { return cursor != other.cursor; }
};
typedef ArrayIterator<NiNode *> Iterator;
struct LoadedCellData {
  char cellState[0xd8];
  NiNode **attachedTransitionCells;
  size_t capacity;
  unsigned count;
  char sceneState[0x1b8-0xec];
  BSPortalGraph *graph;
  NiNode *root;

  bool empty() const { return count == 0; }
  Iterator begin() const { return empty() ? 0 : attachedTransitionCells; }
  Iterator end() const { return empty() ? 0 : attachedTransitionCells + count; }
};
struct TESWorldSpace { char worldData[0x88]; unsigned char flags; };
extern BSPortalGraph *TESWorldSpace_GetPortalGraph(TESWorldSpace *);
enum CellNode { ActorNode, MarkerNode, LandNode, StaticNode, DynamicNode, OcclusionPlane, PortalNode };
struct TESObjectCELL {
  char form[0x40];
  unsigned char flags;
  char state[0xc8-0x41];
  TESWorldSpace *world;
  LoadedCellData *loaded;
  NiNode *child(unsigned short i) {
    return loaded && loaded->root ? loaded->root->child(i) : 0;
  }
};
extern NiNode *BSShaderManager_St;
extern void BSPortalGraph_AttachQAlwaysRenderChild(BSPortalGraph *, NiNode *);
extern void BSPortalGraph_AddUnboundNode(BSPortalGraph *, NiNode *);
struct VisibilityManager;
extern VisibilityManager *DAT_1458d0aa8;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(VisibilityManager *, NiNode *);
// src: cell node indices, loaded cell data and the portal graph layout.
void TESObjectCELL_AttachToPortalGraph(TESObjectCELL *cell) {
  BSPortalGraph *graph = cell->loaded ? cell->loaded->graph : 0;
  if (!graph)
    graph = !(cell->flags & 1) && cell->world ? TESWorldSpace_GetPortalGraph(cell->world) : 0;
  BSPortalGraph_AttachQAlwaysRenderChild(graph, cell->child(ActorNode));
  BSPortalGraph_AttachQAlwaysRenderChild(graph, BSShaderManager_St->size <= OcclusionPlane ? 0 : BSShaderManager_St->children[OcclusionPlane]);
  if (!(cell->flags & 1) && cell->world && (cell->world->flags & 0x40)) {
    for (unsigned i = 0; i < 4; ++i) {
      NiNode *root = cell->loaded ? cell->loaded->root : 0;
      NiNode *group = root ? root->child(LandNode) : 0;
      BSPortalGraph_AttachQAlwaysRenderChild(graph, group ? group->children[i] : 0);
    }
  }
  BSPortalGraph_AttachQAlwaysRenderChild(graph, cell->child(DynamicNode));
  if (cell->flags & 1) {
    NiNode *node = cell->child(PortalNode);
    node->methods->attachChild(node, graph->root, true);
  }
  BSPortalGraph_AddUnboundNode(graph, cell->child(StaticNode));
  if (LoadedCellData *data = cell->loaded) {
    auto &&it = data->begin();
    auto end = data->end();
    for (; it != end; ++it) {
      NiNode *node = *it;
      if (node) {
        _InterlockedIncrement(&node->references);
        BSPortalGraph_AttachQAlwaysRenderChild(graph, node);
        BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(DAT_1458d0aa8, node);
        long remaining = _InterlockedDecrement(&node->references);
        if (!remaining)
          node->methods->deleteThis(node);
      }
    }
  }
}
}   // namespace f4m_1403b1e80

// @f4 0x1403b2130
// TESObjectCELL::Load3D   tesobjectcell.cpp:4083
namespace f4m_1403b2140 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};
struct NiMatrix3 {
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other) {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};
struct NiTransform { NiMatrix3 rotate; NiPoint3 translate; float scale; };
struct NiBound {
    NiPoint3 center;
    float radius;
    void Set(const NiPoint3& middle, float size) {
        center = middle;
        radius = size;
    }
};
struct FixedString;
struct NiNode;
struct BSMultiBoundAABB;
struct NiRefObject;
struct NiDispatch {
    void* deletingDestructor;
    void (*deleteThis)(NiRefObject*);
    void* objectMethods[43];
    void (*setAppCulled)(NiNode*, bool);
    void* updateMethods[12];
    void (*attachChild)(NiNode*, NiNode*, bool);
};
struct NiRefObject {
    NiDispatch* methods;
    volatile long references;
    unsigned long IncRefCount() { return _InterlockedIncrement(&references); }
    unsigned long DecRefCount() {
        unsigned long remaining = _InterlockedDecrement(&references);
        if (remaining == 0) methods->deleteThis(this);
        return remaining;
    }
};
template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T* object) : ptr(object) { if (object) object->IncRefCount(); }
    NiPointer& operator=(const NiPointer& other) { return *this = other.ptr; }
    void reset() {
        if (ptr) {
            ptr->DecRefCount();
            ptr = 0;
        }
    }
    T* operator->() const { return ptr; }
    NiPointer& operator=(T* object) {
        T* previous = ptr;
        if (previous != object) {
            if (object) object->IncRefCount();
            ptr = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};
struct ChildArray {
    void NiTArray_SetSize(unsigned short size);
    void SetGrowBy(unsigned short growth) { growBy = growth; }
    void* methods;
    NiNode** data;
    unsigned short capacity, freeIndex, size, growBy;
};
struct SceneFlags {
    enum Flag : unsigned __int64 { AlwaysDraw = 1ULL << 11, FixedBound = 1ULL << 13, PickOff = 1ULL << 44 };
    unsigned __int64 value;
    void Set(Flag flag, bool enabled) {
        if (enabled) value |= flag;
        else value &= ~static_cast<unsigned __int64>(flag);
    }
};
struct NiNode : NiRefObject {
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }
    void AttachChild(NiNode* child, bool firstAvailable) { methods->attachChild(this, child, firstAvailable); }
    void NiObjectNET_SetName(const FixedString& name);
    void NiObjectNET_SetName_2(FixedString& name);
    static NiNode* Create(unsigned short childCount = 0);
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    void* collisionObject;
    SceneFlags flags;
    void SetFixedBound(bool fixed) {
        flags.Set(SceneFlags::FixedBound, fixed);
    }
    void SetAlwaysDraw(bool enable) {
        flags.Set(SceneFlags::AlwaysDraw, enable);
        if (enable) {
            worldBound.Set(worldBound.center, 1.0f);
        }
    }
    void* userData;
    float fadeAmount;
    unsigned meshLOD;
    ChildArray children;
    long dirtyState;
    float meshLODFadeAmount;
};
struct __declspec(align(16)) BSMultiBoundAABB : NiRefObject {
    unsigned __int64 shapeState[2];
    NiPoint3 center;
    float centerAlignment;
    NiPoint3 halfExtent;
    float extentAlignment;
};
struct BoundDispatch {
    void* shapeMethods[48];
    void (*setCenter)(BSMultiBoundAABB*, const NiPoint3&);
};
struct BSMultiBound : NiRefObject {
    unsigned visitState;
    NiPointer<BSMultiBoundAABB> shape;
};
struct BSMultiBoundNode : NiNode {
    NiPointer<BSMultiBound> bound;
    unsigned cullMode, lastAccumulatedTime;
};
struct NiUpdateData {
    NiUpdateData() : time(0.0f), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    void* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
};
struct CellExterior {
    unsigned coordinateData[7];
    float worldX, worldY;
};
struct PortalGraph {
    unsigned char graphData[0x70];
    NiPointer<NiNode> sharedGeometry;
};
struct LoadedCellData {
    unsigned char referenceMaps[0xc0], referenceArrays[0xc0], waterAndGeometryData[0x38];
    PortalGraph* portalGraph;
    NiPointer<NiNode> cell3D, lightMarkerNode, soundMarkerNode, multiBoundNode, combinedObjects;
};
enum CellCullMask {
    CullActors = 1u << 0,
    CullMarkers = 1u << 1,
    CullLand = 1u << 2,
    CullStatics = 1u << 3,
    CullMultiBounds = 1u << 5,
    CullWater = 1u << 6,
    CullGroup7 = 1u << 7,
    CullGroup8 = 1u << 8,
    CullLightMarkers = 1u << 9,
    CullSoundMarkers = 1u << 10
};

struct TESObjectCELL {
    enum CellState : unsigned char { Loading = 3, Loaded = 4 };
    void TESObjectCELL_CreateLoadedData();
    void TESObjectCELL_AttachMultiBoundNodes();
    void TESObjectCELL_QueueVisibilityData();
    void TESObjectCELL_InitHavok();
    PortalGraph* TESObjectCELL_CreatePortalGraph();
    NiNode* TESObjectCELL_Load3D();
    unsigned char form[0x20], fullName[0x10];
    unsigned __int64 grassCreateLock, grassTaskLock;
    unsigned short cellFlags, cellGameFlags;
    CellState cellState;
    bool autoWaterLoaded, cellDetached;
    void* extraList;
    CellExterior* exterior;
    void* land;
    float waterHeight;
    void* navMeshes;
    unsigned char references[0x18];
    void* autoWater;
    unsigned char waterSet[0x30];
    unsigned __int64 spinLock;
    void* worldSpace;
    LoadedCellData* loadedData;
};
struct SaveLoadManager {
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
    bool IsSaving() const { return ((flags >> 4) & 1) != 0; }
    unsigned char saveLoadData[0x360];
    unsigned flags;
};
struct FixedString { const char* data; };
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
struct MemoryManager {
    void* MemoryManager_Allocate(size_t size, unsigned alignment, bool aligned);
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return &DAT_1438cc980;
    }
};
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
    unsigned previous;
    explicit AutoMemContext(unsigned current) : previous(etMemContextS) {
        etMemContextS = current;
    }
    void Restore() const { etMemContextS = previous; }
};
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned TESObjectCELL_iNodeCullFlags, DAT_1459d6d90;
extern FixedString dynamicNode_f;
extern SaveLoadManager* pSaveLoadGame;
extern BSMultiBoundNode* BSMultiBoundNode_ctor(void*);
extern BSMultiBound* BSMultiBound_ctor(void*);
extern BSMultiBoundAABB* BSMultiBoundAABB_ctor(void*);
extern NiNode* NiNode_ctor(void*, unsigned short);
inline NiNode* NiNode::Create(unsigned short childCount) {
    void* storage = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(NiNode), 16, true);
    return storage ? NiNode_ctor(storage, childCount) : 0;
}
extern FixedString* BSFixedString_ctor(FixedString*, const char*);
extern void BSFixedString_dtor(FixedString*);
extern void NiAVObject_Update(NiNode*, NiUpdateData&);
extern void BGSSaveLoadGame_InitForms(SaveLoadManager*, bool);
extern void Load3D_7_destroy_dynamicNode();
extern int atexit_f(void (*onExit)());

NiNode* TESObjectCELL::TESObjectCELL_Load3D() {
    AutoMemContext cellContext(103);
    NiNode* existing = 0;
    if (loadedData) {
        existing = loadedData->cell3D.ptr;
    }
    NiNode* root = existing;
    if (!root) {
        cellState = Loading;
        cellDetached = false;
        void* memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBoundNode), 16, true);
        BSMultiBoundNode* cellRoot = memory ? BSMultiBoundNode_ctor(memory) : 0;
        root = cellRoot;
        root->local.translate = NiPoint3_ZERO;
        root->local.rotate = NiMatrix3_IDENTITY;
        memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBound), 0, false);
        BSMultiBound* bound = memory ? BSMultiBound_ctor(memory) : 0;
        memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBoundAABB), 16, true);
        BSMultiBoundAABB* box = memory ? BSMultiBoundAABB_ctor(memory) : 0;
        NiPoint3 center;
        if (!(cellFlags & 1) && exterior) {
            center.x = exterior->worldX;
            center.y = exterior->worldY;
        } else {
            center.x = center.y = 0.0f;
        }
        center.z = 0.0f;
        center.x += 2048.0f;
        center.y += 2048.0f;
        reinterpret_cast<BoundDispatch*>(box->methods)->setCenter(box, center);
        box->halfExtent.x = 3072.0f;
        box->halfExtent.y = 3072.0f;
        box->halfExtent.z = 0.0f;
        bound->shape = box;
        cellRoot->bound = bound;
        root->SetFixedBound(true);
        root->SetAlwaysDraw(true);
        root->children.NiTArray_SetSize(10);

        NiNode* child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullActors) != 0);
        root->AttachChild(child, true);

        NiNode* markers = NiNode::Create();
        markers->SetAlwaysDraw(true);
        markers->SetFixedBound(true);
        markers->children.SetGrowBy(32);
        markers->flags.Set(SceneFlags::PickOff, true);
        markers->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullMarkers) != 0);
        root->AttachChild(markers, true);
        markers->children.NiTArray_SetSize(2);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullLightMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> lightMarker(child);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->children.SetGrowBy(32);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullSoundMarkers) != 0);
        markers->AttachChild(child, true);
        NiPointer<NiNode> soundMarker(child);

        NiNode* landNode = NiNode::Create();
        landNode->SetAlwaysDraw(true);
        landNode->SetFixedBound(true);
        landNode->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullLand) != 0);
        root->AttachChild(landNode, true);
        landNode->children.NiTArray_SetSize(4);

        for (size_t i = 0; i < 4; ++i) {
            memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBoundNode), 16, true);
            BSMultiBoundNode* quadrant = memory ? BSMultiBoundNode_ctor(memory) : 0;
            quadrant->cullMode = 1;
            memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBound), 0, false);
            BSMultiBound* region = memory ? BSMultiBound_ctor(memory) : 0;
            memory = MemoryManager::GetSingleton()->MemoryManager_Allocate(sizeof(BSMultiBoundAABB), 16, true);
            region->shape = memory ? BSMultiBoundAABB_ctor(memory) : 0;
            quadrant->bound = region;
            landNode->AttachChild(quadrant, true);
        }

        NiNode* statics = NiNode::Create();
        statics->SetAlwaysDraw(true);
        statics->SetFixedBound(true);
        statics->children.SetGrowBy(32);
        statics->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullStatics) != 0);
        root->AttachChild(statics, true);

        NiPointer<NiNode> combined(NiNode::Create());
        combined->SetAlwaysDraw(true);
        combined->SetFixedBound(true);
        combined->children.SetGrowBy(32);
        statics->AttachChild(combined.ptr, true);

        if (!(DAT_1459d6d90 & 1)) {
            DAT_1459d6d90 |= 1;
            BSFixedString_ctor(&dynamicNode_f, "DynamicNode");
            atexit_f(Load3D_7_destroy_dynamicNode);
        }

        child = NiNode::Create();
        child->children.SetGrowBy(128);
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->NiObjectNET_SetName(dynamicNode_f);
        child->SetAppCulled(false);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullMultiBounds) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullWater) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullGroup7) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        child->SetAppCulled((TESObjectCELL_iNodeCullFlags & CullGroup8) != 0);
        root->AttachChild(child, true);

        child = NiNode::Create();
        child->SetAlwaysDraw(true);
        child->SetFixedBound(true);
        root->AttachChild(child, true);

        NiUpdateData update;
        NiAVObject_Update(root, update);
        TESObjectCELL_CreateLoadedData();
        loadedData->cell3D = root;
        loadedData->lightMarkerNode = lightMarker;
        loadedData->soundMarkerNode = soundMarker;
        loadedData->combinedObjects = combined;
        TESObjectCELL_AttachMultiBoundNodes();
        TESObjectCELL_QueueVisibilityData();
        TESObjectCELL_InitHavok();
        if (!pSaveLoadGame->IsLoading() && !pSaveLoadGame->IsSaving()) {
            bool startedLoad = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
            bool wasUpdating = (BGSSaveLoadGame_iThreadSpecificFlags & 8) != 0;
            BGSSaveLoadGame_iThreadSpecificFlags |= 8;
            BGSSaveLoadGame_InitForms(pSaveLoadGame, false);
            if (wasUpdating) BGSSaveLoadGame_iThreadSpecificFlags |= 8;
            else BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
            if (!startedLoad) BGSSaveLoadGame_iThreadSpecificFlags |= 1;
            else BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
        }
        cellState = Loaded;
        combined.reset();
        soundMarker.reset();
        lightMarker.reset();
    }
    PortalGraph* graph = TESObjectCELL_CreatePortalGraph();
    if (graph && !graph->sharedGeometry.ptr) {
        NiNode* portal = NiNode::Create();
        FixedString name;
        portal->NiObjectNET_SetName_2(*BSFixedString_ctor(&name, "Shared Portal Geometry"));
        BSFixedString_dtor(&name);
        portal->SetAlwaysDraw(true);
        portal->SetFixedBound(true);
        graph->sharedGeometry = portal;
    }
    cellContext.Restore();
    return root;
}
}   // namespace f4m_1403b2140

// @f4 0x1403b30e0
// TESObjectCELL::Get3D   tesobjectcell.cpp:4061
namespace f4m_1403b30f0 {
// The part's value at +0x1c0.  src: reasoned name
struct Part {
    char unknown000[0x1c0];
    void* value;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void* TESObjectCELL_Get3D() const;
};

// The part's value, or null when there is no part.
void* Owner::TESObjectCELL_Get3D() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_1403b30f0

// @f4 0x1403b3100
// TESObjectCELL::Clear3D   tesobjectcell.cpp:4445
namespace f4m_1403b3110 {
// addr: 0x1403b3110
// src: reasoned; PC_PDB_2019 0x1403b3110 (TESObjectCELL::Clear3D)

class bhkWorld;

struct NiRefObject1403b3110 {
    virtual ~NiRefObject1403b3110();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct NiPointer1403b3110 {
    NiRefObject1403b3110* m_pObject;
};

struct ExtraDataList1403b3110 {
    bhkWorld* ExtraDataList_GetbhkWorld();
    NiRefObject1403b3110* ExtraDataList_GetCellHfCollision();
    void ExtraDataList_SetbhkWorld(bhkWorld* apWorld);
};

struct ListenerIface1403b3110 {
    void BSRagdollContactListenerModifierInterface_ProcessQueue();
};

struct RHandle1403b3110 {
    RHandle1403b3110& BSResource_RHandleType_op_assign(void* apEntry);
};

void FOIslandActivationListener_RemoveFromWorld(bhkWorld* apWorld);
bool NiObjectGarbage_Add(const NiPointer1403b3110& aspObject);
extern ListenerIface1403b3110* DAT_1459d6e08;
extern __declspec(thread) unsigned int etMemContextS;

struct ContextGuard1403b3110 {
    unsigned int saved;
    ContextGuard1403b3110(unsigned int id) : saved(etMemContextS) { etMemContextS = id; }
    void Leave() { etMemContextS = saved; }
};

struct Cell1403b3110 {
    char pad00[0x44];
    unsigned char flag44;
    char pad45;
    unsigned char flag46;
    char pad47[0x48 - 0x47];
    ExtraDataList1403b3110* extraList;
    char pad50[0xd0 - 0x50];
    char* pData;
    char padd8[0xe0 - 0xd8];
    RHandle1403b3110 handle;

    void TESObjectCELL_FreeLoadedData();
    void TESObjectCELL_Clear3D();
};

void Cell1403b3110::TESObjectCELL_Clear3D()
{
    ContextGuard1403b3110 guard(0x67);
    bhkWorld* pWorld = extraList->ExtraDataList_GetbhkWorld();
    if (pWorld)
        FOIslandActivationListener_RemoveFromWorld(pWorld);
    flag44 = 1;
    TESObjectCELL_FreeLoadedData();
    NiRefObject1403b3110* pHf = extraList->ExtraDataList_GetCellHfCollision();
    if (pHf) {
        NiPointer1403b3110 sp;
        sp.m_pObject = pHf;
        _InterlockedIncrement(&pHf->m_uiRefCount);
        NiObjectGarbage_Add(sp);
        if (sp.m_pObject)
            sp.m_pObject->DecRefCount();
    }
    DAT_1459d6e08->BSRagdollContactListenerModifierInterface_ProcessQueue();
    extraList->ExtraDataList_SetbhkWorld(0);
    if (pData)
        *(int*)(pData + 0x204) = 0;
    if (pData)
        *(int*)(pData + 0x200) = 0;
    if (pData)
        *(int*)(pData + 0x208) = 0;
    handle.BSResource_RHandleType_op_assign(0);
    flag44 = 0;
    flag46 = 0;
    guard.Leave();
}
}   // namespace f4m_1403b3110

// @f4 0x1403b3210
// TESObjectCELL::GetOwner   tesobjectcell.cpp:4515
namespace f4m_1403b3220 {
// The owner of a cell: the owner its extra data names, or else the owner of its encounter zone (the loaded cell
// data's zone, or the callee's answer for an unloaded cell) unless that is the zone at BGSEncounterZone_pNoZone.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESForms.h (the fields read here, the
// rest by offset).
class TESForm;         // src: RTTI
class ExtraDataList;   // src: RTTI
class BGSLocation;     // src: RTTI

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;      // 00
    BGSLocation* location;   // 08
};

// src: RTTI (BGSEncounterZone); data after CommonLibF4 TESForms.h
class BGSEncounterZone
{
public:
    uint8_t unknown000[0x20];
    ENCOUNTER_ZONE_DATA data;   // 20
};

// src: CommonLibF4 TESForms.h
struct LOADED_CELL_DATA
{
    uint8_t unknown000[0x1F0];
    BGSEncounterZone* encounterZone;   // 1F0
};

extern BGSEncounterZone* BGSEncounterZone_pNoZone;   // a zone whose owner does not count

// src: RTTI (TESObjectCELL); fields after CommonLibF4 TESForms.h
class TESObjectCELL
{
public:
    TESForm* TESObjectCELL_GetOwner();

    uint8_t unknown000[0x48];
    ExtraDataList* extraList;        // 48 (a BSTSmartPointer in CommonLibF4)
    uint8_t unknown050[0x80];
    LOADED_CELL_DATA* loadedData;    // D0
};

TESForm* ExtraDataList_GetOwner(ExtraDataList* extraList);            // the owner the extra data names
BGSEncounterZone* TESObjectCELL_CalculateEncounterZone(TESObjectCELL* cell);         // the zone of a cell without loaded data

TESForm* TESObjectCELL::TESObjectCELL_GetOwner()
{
    TESForm* owner = ExtraDataList_GetOwner(extraList);
    if (!owner) {
        BGSEncounterZone* zone = loadedData ? loadedData->encounterZone : TESObjectCELL_CalculateEncounterZone(this);
        if (zone && zone != BGSEncounterZone_pNoZone) {
            owner = zone->data.zoneOwner;
        }
    }
    return owner;
}
}   // namespace f4m_1403b3220

// @f4 0x1403b3280
// TESObjectCELL::GetOwnershipGlobal   tesobjectcell.cpp:4531
namespace f4m_1403b3290 {
// TESObjectCELL_GetOwnershipGlobal: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b3290 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetGlobal();
};

struct Object_1403b3290 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b3290* inner;  // 48

    void TESObjectCELL_GetOwnershipGlobal();
};

void Object_1403b3290::TESObjectCELL_GetOwnershipGlobal()
{
    inner->ExtraDataList_GetGlobal();
}
}   // namespace f4m_1403b3290

// @f4 0x1403b3290
// TESObjectCELL::GetOwnershipRank   tesobjectcell.cpp:4538
namespace f4m_1403b32a0 {
struct Part;
int ExtraDataList_GetRank(Part* part);

// src: reasoned name
struct Owner {
    char unknown000[0x48];
    Part* part;

    int TESObjectCELL_GetOwnershipRank();
};

// The part's index, with "none" (-1) read as 0.
int Owner::TESObjectCELL_GetOwnershipRank()
{
    int index = ExtraDataList_GetRank(part);
    return index == -1 ? 0 : index;
}
}   // namespace f4m_1403b32a0

// @f4 0x1403b32b0
// TESObjectCELL::GetDetachTime   tesobjectcell.cpp:4671
namespace f4m_1403b32c0 {
// TESObjectCELL_GetDetachTime: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b32c0 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetDetachTime();
};

struct Object_1403b32c0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b32c0* inner;  // 48

    void TESObjectCELL_GetDetachTime();
};

void Object_1403b32c0::TESObjectCELL_GetDetachTime()
{
    inner->ExtraDataList_GetDetachTime();
}
}   // namespace f4m_1403b32c0

// @f4 0x1403b32c0
// TESObjectCELL::SetDetachTime   tesobjectcell.cpp:4679
namespace f4m_1403b32d0 {
struct LoadedCellData;
int32_t ExtraDataList_GetDetachTime(LoadedCellData* data);
void ExtraDataList_SetDetachTime(LoadedCellData* data, uint32_t flags);

struct GameSettings {
    uint8_t unk00[0x360];
    uint32_t flags;
};

struct GameState {
    uint8_t unk00[0x25];
    bool loading;
};

extern GameSettings* pSaveLoadGame;
extern GameState* appMain;

struct GridPoint {
    __forceinline GridPoint(const GridPoint& other) : x(other.x), y(other.y) {}

    int32_t x;
    int32_t y;
};

__forceinline bool TestBit(uint32_t value, uint32_t bit) {
    return ((value >> bit) & 1) != 0;
}

__forceinline bool FitsInByte(int32_t value) {
    return static_cast<uint32_t>(value + 0x80) <= 0xff;
}

class CellObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void SetFlags(uint32_t flags);
    virtual void ClearFlags(uint32_t flags);

    void TESObjectCELL_SetDetachTime(uint32_t flags, bool force);

    uint8_t unk08[0x38];
    uint8_t stateFlags;
    uint8_t unk41[7];
    LoadedCellData* loadedData;
    GridPoint* grid;
};

// Updates the cell's attachment flags.
void CellObject::TESObjectCELL_SetDetachTime(uint32_t flags, bool force) {
    if (!force && flags == 0xffffffff && !ExtraDataList_GetDetachTime(loadedData)) {
        return;
    }
    if (!((TestBit(pSaveLoadGame->flags, 1) || appMain->loading) && flags && !force)) {
        ExtraDataList_SetDetachTime(loadedData, flags);
    }
    if (flags) {
        SetFlags(0x40000000);
        if (!(stateFlags & 1)) {
            GridPoint* point = grid;
            if (point) {
                GridPoint copy(*point);
                if (!FitsInByte(copy.x) || !FitsInByte(copy.y)) {
                    SetFlags(0x10000000);
                    return;
                }
            }
            SetFlags(0x20000000);
        }
    } else {
        ClearFlags(0x70000000);
    }
}
}   // namespace f4m_1403b32d0

// @f4 0x1403b33c0
// TESObjectCELL::SetCellOwnership   tesobjectcell.cpp:4716
namespace f4m_1403b33d0 {
class Object;

class Object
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
	virtual void V13(unsigned int);
	char pad08[0x40];
	unsigned __int64 u48;
};

void ExtraDataList_SetOwnership(unsigned __int64, unsigned __int64, unsigned int);

void TESObjectCELL_SetCellOwnership(Object* apThis, unsigned __int64 auiArg1)
{
	ExtraDataList_SetOwnership(apThis->u48, auiArg1, 0);
	apThis->V13(8);
}
}   // namespace f4m_1403b33d0

// @f4 0x1403b33f0
// TESObjectCELL::GetEncounterZone   tesobjectcell.cpp:4728
namespace f4m_1403b3400 {
class BGSEncounterZone;
class TESObjectCELL;

BGSEncounterZone* TESObjectCELL_CalculateEncounterZone(TESObjectCELL* cell);

// A loaded cell's data: its encounter zone at 0x1f0.  src: modding community (CommonLibF4 LOADED_CELL_DATA)
struct LOADED_CELL_DATA {
    char unk000[0x1f0];
    BGSEncounterZone* encounterZone;
};

// A cell: its loaded data at 0xd0.  src: modding community (CommonLibF4 TESObjectCELL)
class TESObjectCELL {
public:
    BGSEncounterZone* GetEncounterZone();

    char unk00[0xd0];
    LOADED_CELL_DATA* loadedData;
};

// The cell's encounter zone: from the loaded data when the cell is loaded, else looked up.  src: modding community (CommonLibF4 + Address Library)
BGSEncounterZone* TESObjectCELL::GetEncounterZone()
{
    if (loadedData) {
        return loadedData->encounterZone;
    }
    return TESObjectCELL_CalculateEncounterZone(this);
}
}   // namespace f4m_1403b3400

// @f4 0x1403b3410
// TESObjectCELL::CalculateEncounterZone   tesobjectcell.cpp:4740
namespace f4m_1403b3420 {
class BGSEncounterZone;
class BGSLocation
{
public:
    BGSEncounterZone* GetEncounterZone(bool abWorldspaceFallback) const;
};

class ExtraDataList
{
public:
    BGSEncounterZone* GetEncounterZone() const;
    BGSLocation* GetLocation() const;
};

class TESWorldSpace
{
public:
    BGSEncounterZone* GetEncounterZone() const;
};

class TESObjectCELL
{
public:
    BGSEncounterZone* CalculateEncounterZone() const;

    bool IsFlagBit3() const { return (formFlags >> 3) & 1; }

    char pad00[0x10];
    uint32_t formFlags;             // 0x10
    char pad14[0x40 - 0x14];
    uint16_t sCellFlags;            // 0x40
    char pad42[0x48 - 0x42];
    ExtraDataList* spExtraList;     // 0x48
    char pad50[0xc8 - 0x50];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 0x1403b3420
BGSEncounterZone* TESObjectCELL::CalculateEncounterZone() const
{
    BGSEncounterZone* zone = spExtraList->GetEncounterZone();
    if (!zone)
    {
        if (IsFlagBit3())
        {
            BGSLocation* location = spExtraList->GetLocation();
            if (location)
                zone = location->GetEncounterZone(true);
        }
        if (!zone && !(sCellFlags & 1) && pWorldSpace)
            zone = pWorldSpace->GetEncounterZone();
    }
    return zone;
}
}   // namespace f4m_1403b3420

// @f4 0x1403b34b0
// TESObjectCELL::IsCombinedObjectRef   tesobjectcell.cpp:14238
namespace f4m_1403b34c0 {
extern "C" unsigned char DAT_1436e9c00;

struct BSReadWriteLock1403b34c0 {
    unsigned char data[8];
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock1403b34c0* lock) throw();
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock1403b34c0* lock) throw();
extern "C" void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed) throw();

struct ReadLockGuard1403b34c0 {
    BSReadWriteLock1403b34c0* lock;

    ReadLockGuard1403b34c0(BSReadWriteLock1403b34c0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1403b34c0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct CombinedObjectNode {
    unsigned int formID;
    unsigned int pad;
    CombinedObjectNode* next;
};

struct CombinedObjectTable {
    unsigned char pad00[0x24];
    unsigned int mask;
    unsigned char pad28[8];
    CombinedObjectNode* end;
    unsigned char pad38[8];
    CombinedObjectNode* buckets;
};

struct BaseExtraList1403b34c0 {
    unsigned char data[0x18];
};

struct ExtraDataList1403b34c0 {
    unsigned char pad00[8];
    BaseExtraList1403b34c0 extraData;
    BSReadWriteLock1403b34c0 lock;
};

struct TESObjectREFR1403b34c0 {
    unsigned char pad00[0x14];
    unsigned int iFormID;
};

struct TESObjectCELL {
    unsigned char pad00[0x48];
    ExtraDataList1403b34c0* extraList;

    bool IsCombinedObjectRef(const TESObjectREFR1403b34c0& arRef) const;
};

extern "C" CombinedObjectTable* BaseExtraList_GetExtraData(BaseExtraList1403b34c0* list, unsigned char kind) throw();

// src: PC_PDB_2019 0x1403b34c0
bool TESObjectCELL::IsCombinedObjectRef(const TESObjectREFR1403b34c0& arRef) const
{
    if (DAT_1436e9c00)
    {
        ExtraDataList1403b34c0* pPtr = this->extraList;

        CombinedObjectTable* pTable;
        {
            ReadLockGuard1403b34c0 guard(&pPtr->lock);
            pTable = BaseExtraList_GetExtraData(&pPtr->extraData, 0xC5);
        }

        if (!pTable)
            return false;

        unsigned int iFormID = arRef.iFormID;
        unsigned int aiCRC;
        BSCRC32_GenerateCRC(&aiCRC, iFormID, 0);

        CombinedObjectNode* buckets = pTable->buckets;
        if (!buckets)
            return false;

        CombinedObjectNode* node = buckets + (aiCRC & (pTable->mask - 1));
        if (!node || !node->next)
            return false;

        do
        {
            if (node->formID == iFormID)
                return true;
            node = node->next;
            if (!node)
                return false;
        } while (node != pTable->end);

        return false;
    }
    return false;
}
}   // namespace f4m_1403b34c0

// @f4 0x1403b3580
// TESObjectCELL::IsCombinedObjectRef   tesobjectcell.cpp:14253
namespace f4m_1403b3590 {
class TESObjectREFR;
class TESObjectCELL;

class TESForm {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual TESObjectREFR* AsReference();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60;
    unsigned long long unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    TESObjectCELL* parentCell;
};

class TESObjectCELL {
public:
    static TESObjectREFR* IsCombinedObjectRef(unsigned int auiRefID);
    bool IsCombinedObjectRef(const TESObjectREFR& arRef) const;
};

// src: PC_PDB_2019 0x1403b3590
TESObjectREFR* TESObjectCELL::IsCombinedObjectRef(unsigned int auiRefID)
{
    TESObjectREFR* pRef = nullptr;
    TESForm* pForm = TESForm::GetFormByNumericID(auiRefID);
    if (pForm) {
        pRef = pForm->AsReference();
        if (pRef) {
            TESObjectCELL* pCell = pRef->parentCell;
            if (!pCell || !pCell->IsCombinedObjectRef(*pRef))
                pRef = nullptr;
        }
    }
    return pRef;
}
}   // namespace f4m_1403b3590

// @f4 0x1403b3810
// TESObjectCELL::HasLoadedCombinedObjects   tesobjectcell.cpp:14284
namespace f4m_1403b3820 {
extern "C" int BGSCombinedCellGeometryDB_CheckHandleForCell(void* a1, void* a2);

struct Some
{
    char pad000[0x188];
    char m_sub188[0x88];
    int m_i210;
};

struct Self
{
    char pad000[0xd0];
    Some* m_pD0;
};

bool TESObjectCELL_HasLoadedCombinedObjects(Self* self)
{
    Some* p = self->m_pD0;
    bool result = false;
    if (p != NULL)
    {
        result = p->m_i210 != 0;
        if (result)
            return result;
    }
    else
        result = false;
    Some* q = self->m_pD0;
    if (q != NULL)
        result = BGSCombinedCellGeometryDB_CheckHandleForCell((char*)q + 0x188, self) == 0;
    return result;
}
}   // namespace f4m_1403b3820

// @f4 0x1403b3860
// TESObjectCELL::HasAttachedCombinedObjects   tesobjectcell.cpp:14277
namespace f4m_1403b3870 {
// src: reasoned — tests a count in an optional object state block.
uint32_t HasObjectStateCount(const void *object) {
  const void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0xD0);
  uint32_t result = 0;
  if (state) {
    result = *reinterpret_cast<const uint32_t *>(
                 static_cast<const uint8_t *>(state) + 0x210) != 0;
  }
  return result;
}
}   // namespace f4m_1403b3870

// @f4 0x1403b3880
// TESObjectCELL::GetHasLockList   tesobjectcell.cpp:4556
namespace f4m_1403b3890 {
// The looked-up result with its type byte.  src: reasoned name
struct Result
{
    uint8_t pad000[0x1a];
    uint8_t field1a;   // +0x1a
};

// The object holding the lookup handle.  src: reasoned name
struct Object
{
    uint8_t pad000[0x48];
    void*   field48;   // +0x48
};

// Looks the handle up.  src: reasoned name
extern "C" Result* ExtraDataList_GetLockList(void* p);
// Tests the result.  src: reasoned name
extern "C" int BGSListForm_QSizeOfArray(Result* r);

// Returns true unless the result is missing or the type is the special one.
// src: reasoned name
bool TESObjectCELL_GetHasLockList(Object* self)
{
    Result* r = ExtraDataList_GetLockList(self->field48);
    if (r != NULL)
    {
        if (r->field1a == 0x5e)
            return BGSListForm_QSizeOfArray(r) != 0;
        return true;
    }
    return false;
}
}   // namespace f4m_1403b3890

// @f4 0x1403b38c0
// TESObjectCELL::GetActorInLockList   tesobjectcell.cpp:4603
namespace f4m_1403b38d0 {
__int64 ExtraDataList_GetLockList(__int64);
__int64 Actor_GetActorBase(__int64);

struct Fl_32_48It { __int64* p; Fl_32_48It(__int64* q) : p(q) {} __int64& operator*() const { return *p; } Fl_32_48It& operator++() { ++p; return *this; } bool operator!=(const Fl_32_48It& o) const { return p != o.p; } }; struct Fl_32_48 { char p0[32]; __int64* data; char p1[8]; unsigned int count; bool empty() const { return count == 0; } Fl_32_48It begin() { return Fl_32_48It(empty() ? 0 : data); } Fl_32_48It end() { return Fl_32_48It(empty() ? 0 : data + count); } }; bool TESObjectCELL_GetActorInLockList(__int64 a0, __int64 a1)
{
    __int64 v1004;
    ;
    __int64 v1010;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1026;
    unsigned char v1035;
    __int64 v1038;
    bool v1039;
    __int64 v1044;
    ;
    ;
    __int64 v1055;
    ;
    ;
    ;
    ;
    unsigned char v1066;
    bool vret = false;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    ;
    v1010 = (__int64)ExtraDataList_GetLockList((__int64)(v1004));
    v1019 = (__int64)(v1010);
    if (v1010 != (__int64)0) {
        v1020 = (unsigned int)(*(unsigned char*)((char*)(v1010) + 26));
        if (v1020 == (unsigned int)45) {
            v1021 = (__int64)((a1));
            v1026 = (__int64)Actor_GetActorBase((__int64)(v1021));
            v1035 = (unsigned char)(v1026 == v1019);
            vret = (((unsigned char)(v1035)) != 0); goto L_ret;
        }
        if (v1020 == (unsigned int)94) {
            v1038 = (__int64)((a1));
            v1039 = 0;
            v1044 = (__int64)Actor_GetActorBase((__int64)(v1038));



            v1055 = (__int64)(v1044);







            for (__int64 fl_x53 : *(Fl_32_48*)(v1019)) {

                if (fl_x53 == v1055) {
                v1039 = 1; break;
                }




            }

            vret = v1039; goto L_ret;
        }
    }
    v1066 = (unsigned char)((unsigned char)0);
    L_ret:; return vret;
}
}   // namespace f4m_1403b38d0

// @f4 0x1403b3b30
// TESObjectCELL::SetDetachTime   tesobjectcell.cpp:4773
namespace f4m_1403b3b40 {
extern void* DAT_1458d0ac0;

void TESObjectCELL_SetDetachTime(void*, uint32_t, int);
uint32_t Calendar_GetHoursPassed(void*);

void TESObjectCELL_SetDetachTime_2(void* object)
{
    TESObjectCELL_SetDetachTime(object, Calendar_GetHoursPassed(DAT_1458d0ac0), 0);
}
}   // namespace f4m_1403b3b40

// @f4 0x1403b3b60
// TESObjectCELL::QueueCombinedObjectArt   tesobjectcell.cpp:14297
namespace f4m_1403b3b70 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

extern bool DAT_1436e9c00; // whether the feature is enabled

// src: modding community (Sky singleton)
struct Sky_1403b3b70
{
    uint8_t unk00[0x58];
    void*   unk58; // 0x58
};

extern Sky_1403b3b70* tes_f;

struct Reference_1403b3b70;

struct Data_1403b3b70
{
    uint8_t  unk000[0x188];
    void*    first;  // 0x188
    void*    second; // 0x190
    uint8_t  unk198[0x78];
    uint32_t state;  // 0x210
};

void BGSCombinedCellGeometryDB_UpdateRequest(void** first, void** second, Reference_1403b3b70* reference, uint32_t mode) throw();

struct Reference_1403b3b70
{
    void TESObjectCELL_QueueCombinedObjectArt();

    uint8_t         unk00[0x40];
    uint8_t         flags; // 0x40
    uint8_t         unk41[0x8F];
    Data_1403b3b70* data;  // 0xD0
};

// In memory context 0x67: refreshes the reference's data when enabled, and marks it when it has nothing.
void Reference_1403b3b70::TESObjectCELL_QueueCombinedObjectArt()
{
    MemoryContextScope scope(0x67);
    if (DAT_1436e9c00)
    {
        uint32_t mode = ((flags & 1) || tes_f->unk58) ? 3 : 1;
        BGSCombinedCellGeometryDB_UpdateRequest(&data->first, &data->second, this, mode);
    }
    if (!data->first)
    {
        data->state = 1;
    }
}
}   // namespace f4m_1403b3b70

// @f4 0x1403b4600
// TESObjectCELL::GetAttachedTransitionCell   tesobjectcell.cpp:14630
namespace f4m_1403b4610 {
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    void* pData;   // BSStringPool::Entry*
};

class NiNode : public NiRefObject
{
public:
    BSFixedString m_name;   // +0x10 (NiObjectNET)
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }

private:
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() {
        if (!size) return BSTArrayIterator<T>(nullptr);
        return BSTArrayIterator<T>(static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        // Q14: Select the end pointer before constructing the iterator.
        return BSTArrayIterator<T>(!size ? nullptr : static_cast<T*>(data) + size);
    }
};

struct LOADED_CELL_DATA
{
    char pad000[0xd8];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> TransitionCells;   // +0xd8
};

class TESObjectCELL
{
public:
    NiNode* GetAttachedTransitionCell(const BSFixedString& arName) const;

    char pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b4610
NiNode* TESObjectCELL::GetAttachedTransitionCell(const BSFixedString& arName) const
{
    // Q14: Save the first match and return it after the loop.
    NiNode* found = nullptr;
    if (pLoadedData) {
        for (NiNode* node : pLoadedData->TransitionCells) {
            if (node && node->m_name == arName) {
                found = node;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_1403b4610

// @f4 0x1403b4670
// TESObjectCELL::AddAttachedTransitionCell   tesobjectcell.cpp:14651
namespace f4m_1403b4680 {
extern "C" {
    extern void BSTArray_Add(void* rcx, void* rdx);
}

extern "C" void TESObjectCELL_AddAttachedTransitionCell(void* rcx, void* rdx)
{
    struct TargetObject {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    TargetObject* obj = (TargetObject*)rcx;
    void* rcx_ptr = obj->ptr;

    if (rcx_ptr != nullptr && rdx != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)rcx_ptr + 0xd8;
        BSTArray_Add(adjusted_ptr, rdx);
    }
}
}   // namespace f4m_1403b4680

// @f4 0x1403b46a0
// TESObjectCELL::RegisterCombinedObjectVisibility   tesobjectcell.cpp:15777
namespace f4m_1403b46b0 {
class TESObjectCELL;
class BSFadeNode;

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(uint32_t auiBit) const { return (m_uFlags >> auiBit) & 1; }

    T m_uFlags;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual BSFadeNode* IsFadeNode();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    NiTFlags<uint64_t, NiAVObject> flags;  // +0x108
};

template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
}

class TES {
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

extern TES* tes_f;

// Element storage of the combined-object array (stand-in for the engine's array template).
template <class T>
class CombinedArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : static_cast<T*>(data); }
    T* end() const { return empty() ? 0 : static_cast<T*>(data) + size; }
};

class LOADED_CELL_DATA {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    CombinedArray<NiPointer<NiAVObject> > CombinedObjects;  // +0xc0
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    bool bCombinedObjectVisibilityRegistered;  // +0x216
};

class EXTERIOR_DATA {
public:
    int32_t iCellX;  // +0x00
    int32_t iCellY;  // +0x04
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    uint64_t sFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    int32_t GetDataX() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellX : 0; }
    int32_t GetDataY() const { return (!IsInterior() && pCellDataExterior) ? pCellDataExterior->iCellY : 0; }

    void RegisterCombinedObjectVisibility();

    BSSpinLock GrassCreateLock;      // +0x30
    BSSpinLock GrassTaskLock;        // +0x38
    uint16_t sCellFlags;             // +0x40
    uint16_t sCellGameFlags;         // +0x42
    uint8_t cCellState;              // +0x44
    bool bAutoWaterLoaded;           // +0x45
    bool bCellDetached;              // +0x46
    void* spExtraList;               // +0x48
    EXTERIOR_DATA* pCellDataExterior;  // +0x50
    void* pCellLand;                 // +0x58
    float fWaterHeight;              // +0x60
    void* pNavMeshes;                // +0x68
    void* ReferencesA[3];            // +0x70
    void* spAutoWater;               // +0x88
    void* WaterSet[6];               // +0x90
    BSSpinLock kSpinLock;            // +0xc0
    void* pWorldSpace;               // +0xc8
    LOADED_CELL_DATA* pLoadedData;   // +0xd0
};

// src: PC_PDB_2019 0x1403b46b0
void TESObjectCELL::RegisterCombinedObjectVisibility()
{
    if (!tes_f->IsCellLoaded(this, true))
        return;
    if (pLoadedData->bCombinedObjectVisibilityRegistered || !pLoadedData->CombinedObjects.size)
        return;

    int32_t iX = GetDataX();
    int32_t iY = GetDataY();
    uint32_t uiIndex = 0;
    for (NiPointer<NiAVObject>& spObject : pLoadedData->CombinedObjects) {
        NiAVObject* pObject = spObject.m_pObject;
        if (pObject->flags.GetBit(14) && pObject->IsFadeNode()) {
            uint32_t uiID = 0xfd000000 | (uiIndex & 0x3fff);
            int32_t iCellX = iX % 32;
            int32_t iCellY = iY % 32;
            if (iCellX < 0)
                iCellX += 32;
            if (iCellY < 0)
                iCellY += 32;
            uiID |= ((iCellX << 5) | iCellY) << 14;
            ++uiIndex;
            BSPreCulledObjects::UpdateIDto3DMap(uiID, spObject.m_pObject);
        }
    }
    pLoadedData->bCombinedObjectVisibilityRegistered = true;
}
}   // namespace f4m_1403b46b0

// @f4 0x1403b4820
// TESObjectCELL::UnregisterCombinedObjectVisibility   tesobjectcell.cpp:15804
namespace f4m_1403b4830 {
class Unknown1403b4830Element {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* Unk30();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;

    bool IsFlag14Set() const { return ((unk108 >> 14) & 1) != 0; }
};

// A position in the owner's element list.
struct Unknown1403b4830Iterator {
    Unknown1403b4830Iterator(Unknown1403b4830Element** pos) : pos(pos) {}

    Unknown1403b4830Element** pos;
};

class Unknown1403b4830Owner {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSTArrayHeapAllocator unkC0;
    BSTArrayBase unkD0;
    uint32_t unkD4;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    bool unk216;

    Unknown1403b4830Element** Data() { return static_cast<Unknown1403b4830Element**>(unkC0.data); }
    Unknown1403b4830Iterator begin()
    {
        Unknown1403b4830Element** first = nullptr;
        if (unkD0.size) {
            first = Data();
        }
        return Unknown1403b4830Iterator(first);
    }
    Unknown1403b4830Iterator end()
    {
        Unknown1403b4830Element** last;
        if (unkD0.size == 0) {
            last = nullptr;
        } else {
            last = Data() + unkD0.size;
        }
        return Unknown1403b4830Iterator(last);
    }
};

struct Unknown1403b4830Cell {
    int32_t x;
    int32_t y;
};

void BSPreCulledObjects_UpdateIDto3DMap(uint32_t id, uint32_t arg);


class Unknown1403b4830 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    uint64_t unk48;
    Unknown1403b4830Cell* unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    Unknown1403b4830Owner* unkD0;

    int GetCellX() const { return (!(unk40 & 1) && unk50) ? unk50->x : 0; }
    int GetCellY() const { return (!(unk40 & 1) && unk50) ? unk50->y : 0; }

    void TESObjectCELL_UnregisterCombinedObjectVisibility();
};

void Unknown1403b4830::TESObjectCELL_UnregisterCombinedObjectVisibility()
{
    Unknown1403b4830Owner* owner = unkD0;
    if (!owner || !owner->unk216 || !owner->unkD0.size) {
        return;
    }
    int x = GetCellX();
    int y = GetCellY();
    uint32_t index = 0;
    Unknown1403b4830Owner* list = unkD0;
    Unknown1403b4830Iterator it = list->begin();
    Unknown1403b4830Iterator last = list->end();
    for (; it.pos != last.pos; ++it.pos) {
        Unknown1403b4830Element* element = *it.pos;       if (element->IsFlag14Set() && element->Unk30()) {
            uint32_t id = (index & 0x3fff) | 0xfd000000;
            int cellX = x % 32;
            int cellY = y % 32;
            if (cellX < 0) {
                cellX += 32;
            }
            if (cellY < 0) {
                cellY += 32;
            }
            uint32_t packed = (((cellX << 5) | cellY) << 14) | id;
            ++index;
            BSPreCulledObjects_UpdateIDto3DMap(packed, 0);
        }
    }
    unkD0->unk216 = false;
}
}   // namespace f4m_1403b4830

// @f4 0x1403b4990
// TESObjectCELL::GetbhkWorld   tesobjectcell.cpp:6379
namespace f4m_1403b49a0 {
class bhkWorld;
class ExtraCellData;

extern bhkWorld** DAT_1458d0a90;

bhkWorld* ExtraDataList_GetbhkWorld(ExtraCellData* data);

// A cell: flags at 0x40 (bit 0: interior), its interior data at 0x48.  src: modding community (F4SE TESObjectCELL)
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();

    uint8_t GetFlags() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    ExtraCellData* GetCellData() const { return *reinterpret_cast<ExtraCellData* const*>(reinterpret_cast<const char*>(this) + 0x48); }
};

// The physics world of the cell: an interior's own, or the exterior world.  src: modding community (F4SE 0.6.23)
bhkWorld* TESObjectCELL::GetHavokWorld()
{
    if (GetFlags() & 1) {
        return ExtraDataList_GetbhkWorld(GetCellData());
    }
    return *DAT_1458d0a90;
}
}   // namespace f4m_1403b49a0

// @f4 0x1403b49b0
// TESObjectCELL::SetupCellHfCollision   tesobjectcell.cpp:10757
namespace f4m_1403b49c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* DAT_1458d0a90;
extern __declspec(thread) int etMemContextS;
void* CellHfCollision_Add(void*, void*);
void* ExtraDataList_GetbhkWorld(void*);
void* ExtraDataList_GetCellHfCollision(void*);

void TESObjectCELL_SetupCellHfCollision(Object* apArg1)
{
    void* value3;
    if ((apArg1->m40 & 1) != 0)
    {
        void* result = ExtraDataList_GetbhkWorld(apArg1->m48);
        value3 = result;
    }
    else
    {
        value3 = DAT_1458d0a90->m0;
    }
    void* result2 = ExtraDataList_GetCellHfCollision(apArg1->m48);
    if (value3 != 0 && result2 != 0)
    {
        int value5 = etMemContextS;
        etMemContextS = 0x37;
        CellHfCollision_Add(result2, value3);
        etMemContextS = value5;
    }
}
}   // namespace f4m_1403b49c0

// @f4 0x1403b4a40
// TESObjectCELL::FreeCellHfCollision   tesobjectcell.cpp:4500
namespace f4m_1403b4a50 {
uint64_t ExtraDataList_GetCellHfCollision(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t NiObjectGarbage_Add(uint64_t);
class DispatchInterface1403b4a50_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void TESObjectCELL_FreeCellHfCollision(uint64_t arg1)
{
    uint64_t outputValue1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    const uint64_t callResult81 = ExtraDataList_GetCellHfCollision(value41);
    if (!(callResult81 == 0)) {
        outputValue1 = callResult81;
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult81)->value);
        NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value371 = outputValue1;
        if (!(value371 == 0)) {
            const uint32_t atomicValue471 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
            if (!(atomicValue471 != 0)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value371);
                reinterpret_cast<DispatchInterface1403b4a50_38*>(value371)->Invoke();
            }
        }
    }
}
}   // namespace f4m_1403b4a50

// @f4 0x1403b4a90
// TESObjectCELL::Pick   tesobjectcell.cpp:11078
namespace f4m_1403b4aa0 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class NiAVObject;

// src: PC_PDB_2019 (bhkPickData, reduced: the hit body's collision filter info inside npResult)
class bhkPickData
{
public:
    NiAVObject* GetNiAVObject() const throw();

    char m_unk00[0xac];
    unsigned int uiHitCollisionFilterInfo;   // ac (npResult)
};

// src: PC_PDB_2019
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData) throw();
};

// src: PC_PDB_2019
class ExtraDataList
{
public:
    bhkWorld* GetbhkWorld() const throw();
};

// src: PC_PDB_2019 (ExteriorCellSingleton, reduced: the exterior physics world first)
struct ExteriorCellSingleton
{
    bhkWorld* pWorld;   // 00
};

// ExteriorCellSingleton::pInstanceS
extern ExteriorCellSingleton* DAT_1458d0a90;

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced; the object returned for ground hits, reasoned name)
struct LOADED_CELL_DATA
{
    char m_unk000[0x1c0];
    NiAVObject* pGroundObject;   // 1c0
};

// collision layer of the cell's ground  src: modding community (COL_LAYER 17 = L_GROUND)
enum COL_LAYER
{
    COL_LAYER_GROUND = 17
};

// src: PC_PDB_2019 (TESObjectCELL, reduced to the fields used here)
class TESObjectCELL
{
public:
    enum
    {
        CF_INTERIOR = 1
    };

    NiAVObject* Pick(bhkPickData& arResult);

    char m_unk00[0x40];
    unsigned short sCellFlags;        // 40
    unsigned short sCellGameFlags;    // 42
    char m_unk44[0x4];
    ExtraDataList* spExtraList;       // 48
    char m_unk50[0x80];
    LOADED_CELL_DATA* pLoadedData;    // d0
};

// src: PC_PDB_2019 0x1403b4aa0
NiAVObject* TESObjectCELL::Pick(bhkPickData& arResult)
{
    MemoryContextScope scope(0x32);
    bhkWorld* pWorld;
    if (sCellFlags & CF_INTERIOR)
        pWorld = spExtraList->GetbhkWorld();
    else
        pWorld = DAT_1458d0a90->pWorld;
    if (pWorld && pWorld->PickObject(arResult))
    {
        if ((COL_LAYER)(arResult.uiHitCollisionFilterInfo & 0x7f) == COL_LAYER_GROUND)
        {
            NiAVObject* pGround = 0;
            if (pLoadedData)
                pGround = pLoadedData->pGroundObject;
            return pGround;
        }
        return arResult.GetNiAVObject();
    }
    return 0;
}
}   // namespace f4m_1403b4aa0

// @f4 0x1403b4b50
// TESObjectCELL::GetLandHeight   tesobjectcell.cpp:11276
namespace f4m_1403b4b60 {
extern "C" void* TESObjectCELL_GetLand(void* self);
extern "C" bool TESObjectLAND_GetLandHeight(void* self, void* a, void* b);

extern "C" bool TESObjectCELL_GetLandHeight(void* self, void* a, uint32_t* out)
{
    void* result = TESObjectCELL_GetLand(self);
    if (result != nullptr) {
        return TESObjectLAND_GetLandHeight(result, a, out);
    }
    *out = 0;
    return false;
}
}   // namespace f4m_1403b4b60

// @f4 0x1403b4ba0
// TESObjectCELL::GetRegionList   tesobjectcell.cpp:4937
namespace f4m_1403b4bb0 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~AllocationContextScope() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct CellData;
struct ExtraList;

CellData* ExtraDataList_GetRegionList(ExtraList* list) throw();
void ExtraDataList_SetRegionList(ExtraList* list, CellData* data) throw();
// Builds the data in the given memory and returns it.
CellData* TESRegionList_ctor(void* memory, uint32_t mode) throw();

struct Cell {
    CellData* TESObjectCELL_GetRegionList(bool create) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    ExtraList* extraList;
};

// Returns the cell's data; when there is none yet and it is asked for, makes it (in allocation context 0x62).
// Cells whose first flag is set never have any.
CellData* Cell::TESObjectCELL_GetRegionList(bool create) throw()
{
    AllocationContextScope scope(0x62);
    if (flags & 1) {
        return 0;
    }
    CellData* data = ExtraDataList_GetRegionList(extraList);
    if (!data && create) {
        void* memory = GetMemoryManager()->Allocate(0x20, 0, false);
        data = memory ? TESRegionList_ctor(memory, 0) : 0;
        ExtraDataList_SetRegionList(extraList, data);
    }
    return data;
}
}   // namespace f4m_1403b4bb0

// @f4 0x1403b4d30
// TESObjectCELL::GetExteriorWaterHeight   tesobjectcell.cpp:4987
namespace f4m_1403b4d40 {
// addr: 0x1403b4d40
// src: reasoned

float TESWorldSpace_GetDefaultWaterHeight(void* source);

struct Object_1403b4d40
{
    float TESObjectCELL_GetExteriorWaterHeight() const;

    bool HasWater() const { return ((flags >> 1) & 1) != 0; }
    bool IsInterior() const { return (flags & 1) != 0; }

    uint8_t  unk00[0x40];
    uint16_t flags;       // 0x40
    uint8_t  unk42[0x1e];
    float    value;       // 0x60
    uint8_t  unk64[0x64];
    void*    source;      // 0xc8
};

float Object_1403b4d40::TESObjectCELL_GetExteriorWaterHeight() const
{
    float result = -3.402823466e+38f;
    if (HasWater() && !IsInterior())
    {
        if (!(value >= 2147483648.0f))
        {
            result = value;
        }
        else if (source)
        {
            result = TESWorldSpace_GetDefaultWaterHeight(source);
        }
    }
    return result;
}
}   // namespace f4m_1403b4d40

// @f4 0x1403b5060
// TESObjectCELL::SetWaterHeight   tesobjectcell.cpp:5168
namespace f4m_1403b5070 {
class TESWorldSpace
{
public:
    float GetDefaultWaterHeight();
};

inline bool AreClose(float a, float b, float eps)
{
    if (a > b)
        return !(a - b >= eps);
    return !(b - a >= eps);
}

class TESObjectCELL
{
public:
    char pad0[0x40];
    unsigned short sCellFlags;
    char pad1[0x60 - 0x42];
    float fWaterHeight;
    char pad2[0xc8 - 0x64];
    TESWorldSpace* pWorldSpace;
    void SetWaterHeight(float afWaterHeight);
};

// src: PC_PDB_2019 0x1403b5070
void TESObjectCELL::SetWaterHeight(float afWaterHeight)
{
    if (!(sCellFlags & 1) && pWorldSpace)
    {
        if (AreClose(pWorldSpace->GetDefaultWaterHeight(), afWaterHeight, 0.001f))
        {
            fWaterHeight = 3.402823466e+38f;
            return;
        }
    }
    fWaterHeight = afWaterHeight;
}
}   // namespace f4m_1403b5070

// @f4 0x1403b50e0
// TESObjectCELL::GetMusicType   tesobjectcell.cpp:5180
namespace f4m_1403b50f0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Unk28_3b50f0 {
    uint8_t unk00[0x28];
    void* unk28;
};

struct UnkD0_3b50f0 {
    uint8_t unk00[0x1f0];
    Unk28_3b50f0* unk1f0;
};

struct Global_3b50f0 {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Obj_3b50f0 {
    uint8_t unk00[0x40];
    uint32_t flags40;
    uint32_t unk44;
    void* unk48;
    uint8_t unk50[0xc0 - 0x50];
    BSSpinLock lock;
    void* unkC8;
    UnkD0_3b50f0* unkD0;
};

extern Unk28_3b50f0* BGSEncounterZone_pNoZone;
extern Global_3b50f0* DAT_1458d3300;

extern "C" void* __fastcall ExtraDataList_GetMusicType(void* p);
extern "C" Unk28_3b50f0* __fastcall TESObjectCELL_CalculateEncounterZone(Obj_3b50f0* self);
extern "C" void* __fastcall ExtraDataList_GetLocation(void* p);
extern "C" void* __fastcall TESWorldSpace_GetLocation(void* p);
extern "C" void* __fastcall BGSLocation_GetMusicType(void* p);
extern "C" void* __fastcall TESWorldSpace_GetMusicType(void* p);

void* __fastcall target_1403b50f0(Obj_3b50f0* self) {
    LockGuard guard(&self->lock);
    void* res = ExtraDataList_GetMusicType(self->unk48);
    if (res) {
        return res;
    }
    Unk28_3b50f0* tmp = self->unkD0 ? self->unkD0->unk1f0 : TESObjectCELL_CalculateEncounterZone(self);
    void* p = 0;
    if (tmp && tmp != BGSEncounterZone_pNoZone) {
        p = tmp->unk28;
    }
    if (!p) {
        p = ExtraDataList_GetLocation(self->unk48);
    }
    if (!p) {
        if (!(self->flags40 & 1) && self->unkC8) {
            p = TESWorldSpace_GetLocation(self->unkC8);
        }
    }
    if (p) {
        res = BGSLocation_GetMusicType(p);
        if (res) {
            return res;
        }
    }
    if (!(self->flags40 & 1)) {
        res = DAT_1458d3300->unk50;
        if (res) {
            return res;
        }
        if (self->unkC8) {
            res = TESWorldSpace_GetMusicType(self->unkC8);
        }
    }
    return res;
}
}   // namespace f4m_1403b50f0

// @f4 0x1403b5220
// TESObjectCELL::GetAcousticSpace   tesobjectcell.cpp:5228
namespace f4m_1403b5230 {
// TESObjectCELL_GetAcousticSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5230 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetAcousticSpace();
};

struct Object_1403b5230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5230* inner;  // 48

    void TESObjectCELL_GetAcousticSpace();
};

void Object_1403b5230::TESObjectCELL_GetAcousticSpace()
{
    inner->ExtraDataList_GetAcousticSpace();
}
}   // namespace f4m_1403b5230

// @f4 0x1403b5230
// TESObjectCELL::GetSkyRegion   tesobjectcell.cpp:5235
namespace f4m_1403b5240 {
void* ExtraDataList_GetSkyRegion(void* object);

// Reasoned: ExtraDataList_GetSkyRegion of the object at 0x48 while flag 1 (at 0x40) is set, else NULL.
struct FUN_1403b5240_Object
{
    void* TESObjectCELL_GetSkyRegion() const;

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[7];
    void*   object; // 0x48
};

void* FUN_1403b5240_Object::TESObjectCELL_GetSkyRegion() const
{
    if (flags & 1)
        return ExtraDataList_GetSkyRegion(object);
    return NULL;
}
}   // namespace f4m_1403b5240

// @f4 0x1403b5250
// TESObjectCELL::GetImageSpace   tesobjectcell.cpp:5247
namespace f4m_1403b5260 {
// TESObjectCELL_GetImageSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5260 {
    uint64_t unk00;  // 00

    void ExtraDataList_GetImageSpace();
};

struct Object_1403b5260 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5260* inner;  // 48

    void TESObjectCELL_GetImageSpace();
};

void Object_1403b5260::TESObjectCELL_GetImageSpace()
{
    inner->ExtraDataList_GetImageSpace();
}
}   // namespace f4m_1403b5260

// @f4 0x1403b5260
// TESObjectCELL::SetImageSpace   tesobjectcell.cpp:5313
namespace f4m_1403b5270 {
// TESObjectCELL_SetImageSpace: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403b5270 {
    uint64_t unk00;  // 00

    void ExtraDataList_SetImageSpace();
};

struct Object_1403b5270 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403b5270* inner;  // 48

    void TESObjectCELL_SetImageSpace();
};

void Object_1403b5270::TESObjectCELL_SetImageSpace()
{
    inner->ExtraDataList_SetImageSpace();
}
}   // namespace f4m_1403b5270

// @f4 0x1403b5270
// TESObjectCELL::GetImageSpaceBaseData   tesobjectcell.cpp:5271
namespace f4m_1403b5280 {
class TESForm {
public:
    virtual ~TESForm();
};

struct ImageSpaceData {
    uint64_t unk;
};

class TESImageSpace : public TESForm {
public:
    uint8_t pad[0x18];
    ImageSpaceData data;
};

extern ImageSpaceData TESWeather_kImageSpaceBaseData;

struct Owner {
    uint8_t pad[0x190];
    void* resource;
};

struct Target {
    uint8_t pad0[0x40];
    uint8_t flagsA;
    uint8_t flagsB;
    uint8_t pad1[6];
    void* key;
    uint8_t pad2[0x78];
    Owner* owner;

    ImageSpaceData* TESObjectCELL_GetImageSpaceBaseData();
};

void* ExtraDataList_GetImageSpace(void* key);
TESForm* TESForm_GetFormByNumericID(uint32_t id);

ImageSpaceData* Target::TESObjectCELL_GetImageSpaceBaseData()
{
    if (!(flagsA & 1) || (flagsB & 1)) { if ((flagsA & 1) || !owner || !owner->resource) return &TESWeather_kImageSpaceBaseData; }
    TESImageSpace* space = (TESImageSpace*)ExtraDataList_GetImageSpace(key);
    if (!space)
        space = dynamic_cast<TESImageSpace*>(TESForm_GetFormByNumericID(0x167));
    return &space->data;
}
}   // namespace f4m_1403b5280

// @f4 0x1403b52f0
// TESObjectCELL::GetImageSpaceLUTData   tesobjectcell.cpp:5291
namespace f4m_1403b5300 {
struct TESObjectCELL;
struct Object2;

struct TESObjectCELL
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
    uint8_t pad42[0x6];
    void* m48; // +0x48
    uint8_t pad50[0x78];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x190];
    void* m190; // +0x190
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d1318[];
extern unsigned char TESWeather_kImageSpaceLUTData[];
void* ExtraDataList_GetImageSpace(void*, void*);
void* TESForm_GetFormByNumericID(int);
void* TESImageSpace_GetImageSpaceLUTData(void*, void*);
void* RTDynamicCast(void*, int, void*, void*, int);

void* TESObjectCELL_GetImageSpaceLUTData(TESObjectCELL* apThis, void* apInteriorOut)
{
    void* result;
    void* value4;
    void* result2;
    void* result3;
    void* result4;
    if ((apThis->m40 & 1) == 0 || (apThis->m41 & 1) != 0)
    {
        if (!(((apThis->m40 & 1) == 0 && apThis->mc8 != 0) && apThis->mc8->m190 != 0))
        {
            goto L_7d;
        }
    }
    result = ExtraDataList_GetImageSpace(apThis->m48, apInteriorOut);
    value4 = result;
    if (result == 0)
    {
        result2 = TESForm_GetFormByNumericID(0x167);
        result3 = RTDynamicCast(result2, 0, DAT_1436cb140, DAT_1436d1318, 0);
        value4 = result3;
    }
    result4 = TESImageSpace_GetImageSpaceLUTData(value4, apInteriorOut);
    return apInteriorOut;
    L_7d: ;
    return TESWeather_kImageSpaceLUTData;
}
}   // namespace f4m_1403b5300

// @f4 0x1403b5380
// TESObjectCELL::GetGodRays   tesobjectcell.cpp:5260
namespace f4m_1403b5390 {
struct Object;
struct Type1_d8;

struct Object
{
	char pad00[0x48];
	unsigned __int64 u48;
	char pad50[0x88];
	Type1_d8* pd8;
};

struct Type1_d8
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

unsigned __int64 ExtraDataList_GetGodRays(unsigned __int64);

unsigned __int64 TESObjectCELL_GetGodRays(Object* apThis)
{
	unsigned __int64 r0 = ExtraDataList_GetGodRays(apThis->u48);
	unsigned __int64 v2;
	v2 = r0;
	if (!r0)
	{
	Type1_d8* v0 = apThis->pd8;
	unsigned __int64 v1;
	v1 = r0;
	if (v0)
	{
	v1 = v0->ub0;
	}
	v2 = v1;
	}
	return v2;
}
}   // namespace f4m_1403b5390

// @f4 0x1403b53c0
// TESObjectCELL::GetWaterType   tesobjectcell.cpp:5320
namespace f4m_1403b53d0 {
extern "C" void* ExtraDataList_GetWaterType(void* self);
extern "C" void* TESWorldSpace_GetWaterType(void* self);
extern "C" void* pDefaultWater;

struct Cls_1403b53d0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x7];
    void* ptr48;
    uint8_t unk50[0x78];
    void* ptrc8;
};

extern "C" void* TESObjectCELL_GetWaterType(Cls_1403b53d0* self)
{
    void* result = ExtraDataList_GetWaterType(self->ptr48);
    if (result == nullptr) {
        if ((self->flags40 & 1) == 0) {
            void* p = self->ptrc8;
            if (p != nullptr) {
                result = TESWorldSpace_GetWaterType(p);
                if (result != nullptr) {
                    return result;
                }
            }
        }
        result = pDefaultWater;
    }
    return result;
}
}   // namespace f4m_1403b53d0

// @f4 0x1403b5410
// TESObjectCELL::SetWaterType   tesobjectcell.cpp:5339
namespace f4m_1403b5420 {
// The default target object.  src: reasoned name
extern "C" void* pDefaultWater;

// Resolves the secondary object.  src: traced callee
extern "C" void* TESWorldSpace_GetWaterType(void* object);

// Applies the resulting value to the target.  src: traced callee
extern "C" void ExtraDataList_SetWaterType(void* target, void* value);

// The owner object.  src: reasoned name
struct Owner {
    uint8_t pad00[0x40];  // 0x040
    uint8_t flags;        // 0x040
    uint8_t pad41[0x07];  // 0x041
    void* field48;        // 0x048
    uint8_t pad50[0x78];  // 0x050
    void* fieldC8;        // 0x0c8
};

// Selects the value for the target and applies it.
// src: reasoned name
void TESObjectCELL_SetWaterType(Owner* self, void* value)
{
    void* target = pDefaultWater;
    if (!(self->flags & 1)) {
        void* object = self->fieldC8;
        if (object != NULL)
            target = TESWorldSpace_GetWaterType(object);
    }
    if (value != target) {
        ExtraDataList_SetWaterType(self->field48, value);
        return;
    }
    ExtraDataList_SetWaterType(self->field48, NULL);
}
}   // namespace f4m_1403b5420

// @f4 0x1403b5470
// TESObjectCELL::CheckSkyCellActorsProcessLevel   tesobjectcell.cpp:13296
namespace f4m_1403b5480 {
// addr: 0x1403b5480

// src: PC_PDB_2019 0x1403b5480
// void TESObjectCELL::CheckSkyCellActorsProcessLevel(): lets every actor the loaded
// cell lists check whether its process level should change for the sky cell.

// src: modding community (NiRefObject)
class NiRefObject_1403b5480
{
public:
    virtual ~NiRefObject_1403b5480();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403b5480 : public NiRefObject_1403b5480
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced: only the vtable length matters here)
class TESForm_1403b5480
{
public:
    virtual ~TESForm_1403b5480();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (TESObjectREFR, reduced: BSHandleRefObject base at +0x20)
class TESObjectREFR_1403b5480 : public TESForm_1403b5480, public BSHandleRefObject_1403b5480
{
public:
    virtual bool TryChangeSkyCellActorsProcessLevel();   // slot 186 (Actor overrides it)
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<INDEX_BITS, AGE_BITS>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_1403b5480
{
public:
    unsigned int iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle_1403b5480<21, 5> >
class BSPointerHandle_1403b5480
{
public:
    Handle hUntyped;
};

// NiPointer<TESObjectREFR> as seen by the caller: the strong reference it receives is released by hand.
struct RefSmartPtr_1403b5480
{
    TESObjectREFR_1403b5480* m_pObject;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& arHandle, RefSmartPtr_1403b5480& arSmartPointer) throw();

inline RefSmartPtr_1403b5480 GetSmartPointer_1403b5480(BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& arHandle)
{
    RefSmartPtr_1403b5480 spResult;
    spResult.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(arHandle, spResult);
    return spResult;
}

// src: PC_PDB_2019 (LOADED_CELL_DATA, reduced: the actor handles at +0x150)
struct ActorHandleArray_1403b5480 : BSTArrayHeapAllocator, BSTArrayBase
{
    BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>& operator[](unsigned int uiIndex) const
    {
        return ((BSPointerHandle_1403b5480<TESObjectREFR_1403b5480>*)data)[uiIndex];
    }
};

struct LOADED_CELL_DATA_1403b5480
{
    char unk000[0x150];
    ActorHandleArray_1403b5480 ActorHandles;   // 150
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL_1403b5480
{
public:
    void TESObjectCELL_CheckSkyCellActorsProcessLevel() throw();   // CheckSkyCellActorsProcessLevel

    char unk00[0xD0];
    LOADED_CELL_DATA_1403b5480* pLoadedData;   // D0
};

void TESObjectCELL_1403b5480::TESObjectCELL_CheckSkyCellActorsProcessLevel() throw()
{
    unsigned int uiCount = pLoadedData->ActorHandles.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        RefSmartPtr_1403b5480 spref = GetSmartPointer_1403b5480(pLoadedData->ActorHandles[i]);
        if (spref.m_pObject) {
            spref.m_pObject->TryChangeSkyCellActorsProcessLevel();
            spref.m_pObject->DecRefCount();
        }
    }
}
}   // namespace f4m_1403b5480

// @f4 0x1403b5530
// TESObjectCELL::SetInterior   tesobjectcell.cpp:2489
namespace f4m_1403b5540 {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint16_t bits;

    void TESObjectCELL_SetInterior(bool on);
};

// Turns flag 0x1 on or off.
void Flags::TESObjectCELL_SetInterior(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}
}   // namespace f4m_1403b5540

// @f4 0x1403b5550
// TESObjectCELL::SetPublic   tesobjectcell.cpp:2499
namespace f4m_1403b5560 {
struct ObjectBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int value);
};

struct Object : ObjectBase
{
    uint8_t unknown008[0x38];
    uint16_t flags;
};

void TESObjectCELL_SetPublic(Object* object, bool enable)
{
    if (enable)
        object->flags |= 0x20;
    else
        object->flags &= 0xffdf;
    object->unknown068(2);
}
}   // namespace f4m_1403b5560

// @f4 0x1403b5580
// TESObjectCELL::SetTempPublic   tesobjectcell.cpp:2514
namespace f4m_1403b5590 {
struct Object
{
    uint8_t unknown000[0x40];
    uint16_t flags;
};

struct VirtualTable
{
    uint8_t unknown000[0x68];
    void (*virtual0d0)(Object*, int);
};

void TESObjectCELL_SetTempPublic(Object* object, bool enable)
{
    if (enable)
        object->flags |= 0x40;
    else
        object->flags &= 0xffbf;
    VirtualTable* table = *(VirtualTable**)object;
    table->virtual0d0(object, 2);
}
}   // namespace f4m_1403b5590

// @f4 0x1403b55b0
// TESObjectCELL::GetPublicState   tesobjectcell.cpp:2526
namespace f4m_1403b55c0 {
struct RecordFlags_1403b55c0
{
    bool IsFlag20() const { return flag20; }
    bool IsFlag40() const { return flag40; }
    uint16_t unk0 : 5;
    uint16_t flag20 : 1;
    uint16_t flag40 : 1;
    uint16_t unk7 : 9;
};
struct Record_1403b55c0
{
    bool TESObjectCELL_GetPublicState() const;
    char pad00[0x40];
    RecordFlags_1403b55c0 flags;    // 0x40
};

bool Record_1403b55c0::TESObjectCELL_GetPublicState() const
{
    if (flags.IsFlag20())
        return true;
    return flags.IsFlag40();
}
}   // namespace f4m_1403b55c0

// @f4 0x1403b55e0
// TESObjectCELL::SetWarnToLeave   tesobjectcell.cpp:2539
namespace f4m_1403b55f0 {
class FlagOwner_1403b55f0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(int mode);

    uint8_t field08[56];
    uint16_t flags;
};

void TESObjectCELL_SetWarnToLeave(FlagOwner_1403b55f0* owner, bool state)
{
    if (state)
        owner->flags |= 0x200;
    else
        owner->flags &= 0xfdff;
    owner->unk68(2);
}
}   // namespace f4m_1403b55f0

// @f4 0x1403b5620
// TESObjectCELL::SetFullySeen   tesobjectcell.cpp:2552
namespace f4m_1403b5630 {
struct FUN_1403b5630_Obj {
    void* vtable;
    uint8_t unk08[0x3a];
    uint16_t flags;
};

extern "C" void TESObjectCELL_SetFullySeen(FUN_1403b5630_Obj* self, uint8_t dl)
{
    if (dl != 0)
    {
        self->flags |= 1;
    }
    else
    {
        self->flags &= 0xFFFE;
    }

    void* vtable = self->vtable;
    typedef void (*VFn)(void*, uint32_t);
    VFn fn = *reinterpret_cast<VFn*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}
}   // namespace f4m_1403b5630

// @f4 0x1403b5650
// TESObjectCELL::GetOffLimits   tesobjectcell.cpp:2565
namespace f4m_1403b5660 {
// src: RTTI
class TESObjectCELL {
public:
    bool GetOffLimits();

    uint8_t pad00[0x10];
    uint32_t flags;
};

// Bit 17 of the flags at +0x10.  src: modding community (Buffout 4 PDB)
bool TESObjectCELL::GetOffLimits()
{
    return ((flags >> 17) & 1) ? true : false;
}
}   // namespace f4m_1403b5660

// @f4 0x1403b5660
// TESObjectCELL::SetOffLimits   tesobjectcell.cpp:2577
namespace f4m_1403b5670 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt10Mask20000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[4] |= 0x20000;
    } else {
        fields[4] &= ~0x20000;
    }
}
}   // namespace f4m_1403b5670

// @f4 0x1403b5680
// TESObjectCELL::GetCantWaitHere   tesobjectcell.cpp:2583
namespace f4m_1403b5690 {
struct Source1403b5690;

struct Object1403b5690 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x2c];
    uint8_t ownFlags;
    uint8_t unk41[0x87];
    Source1403b5690* source;
};

bool TESWorldSpace_GetCantWaitHere(Source1403b5690* source);

// Reads flag 0x80000 from the object itself, or asks its source.
bool TESObjectCELL_GetCantWaitHere(Object1403b5690* object)
{
    if (object->ownFlags & 1) {
        if (object->flags & 0x80000)
            return true;
    } else if (object->source) {
        return TESWorldSpace_GetCantWaitHere(object->source);
    }
    return false;
}
}   // namespace f4m_1403b5690

// @f4 0x1403b56b0
// TESObjectCELL::SetCantWaitHere   tesobjectcell.cpp:2605
namespace f4m_1403b56c0 {
extern "C" void TESObjectCELL_SetCantWaitHere(void* rcx, uint8_t r8)
{
    struct TargetStruct {
        uint8_t unk00[0x10];
        uint32_t value;
        uint8_t unk14[0x2c];
        uint32_t flags;
    };

    TargetStruct* target = (TargetStruct*)rcx;

    if ((target->flags & 1) != 0)
    {
        if (r8 != 0)
        {
            target->value |= 0x80000;
        }
        else
        {
            target->value &= 0xfff7ffff;
        }
    }
}
}   // namespace f4m_1403b56c0

// @f4 0x1403b56e0
// TESObjectCELL::CantTravelFrom   tesobjectcell.cpp:2615
namespace f4m_1403b56f0 {
struct ChildNode_1403b56f0;
bool TESWorldSpace_CantTravelFrom(ChildNode_1403b56f0* child);

struct FlaggedNode_1403b56f0
{
    enum { kInverted = 1, kSet = 4 };

    char pad00[0x40];
    uint32_t flags;             // 0x40
    char pad44[0xc8 - 0x44];
    ChildNode_1403b56f0* child; // 0xc8
};

// True when the set flag is on (the inverted flag flips it); otherwise, unless inverted, asks the child.
bool TESObjectCELL_CantTravelFrom(FlaggedNode_1403b56f0* node)
{
    bool result = false;
    if ((node->flags & FlaggedNode_1403b56f0::kSet) != 0)
        result = true;
    bool inverted = (node->flags & FlaggedNode_1403b56f0::kInverted) != 0;
    if (inverted)
        result = !result;
    if (result)
        return true;
    if (!inverted && node->child)
        return TESWorldSpace_CantTravelFrom(node->child);
    return false;
}
}   // namespace f4m_1403b56f0

// @f4 0x1403b5730
// TESObjectCELL::SetCantTravelFrom   tesobjectcell.cpp:2638
namespace f4m_1403b5740 {
struct Self
{
    void**   m_pVt;
    uint8_t  m_auGap08[0x38];
    union
    {
        uint16_t m_wFlags40;
        struct
        {
            uint8_t m_bFlags40;
            uint8_t m_bFlags41;
        };
    };
};

typedef void (*VFunc)(Self* self, int arg);

void TESObjectCELL_SetCantTravelFrom(Self* self, bool arg)
{
    bool b = arg;
    if (self->m_bFlags40 & 1)
        b = !b;
    if (b)
        self->m_wFlags40 |= 4;
    else
        self->m_wFlags40 &= ~4;
    ((VFunc)self->m_pVt[13])(self, 2);
}
}   // namespace f4m_1403b5740

// @f4 0x1403b5770
// TESObjectCELL::PlayerFollowersCantWarpHere   tesobjectcell.cpp:2657
namespace f4m_1403b5780 {
struct CellFlags
{
    uint16_t : 13;
    uint16_t followersCannotTravel : 1;
};

uint8_t TESObjectCELL_PlayerFollowersCantWarpHere(const void* cell)
{
    const char* data = static_cast<const char*>(cell);
    const CellFlags* flags = reinterpret_cast<const CellFlags*>(data + 0x40);
    return flags->followersCannotTravel;
}
}   // namespace f4m_1403b5780

// @f4 0x1403b5790
// TESObjectCELL::SetPlayerFollowersCantWarpHere   tesobjectcell.cpp:2667
namespace f4m_1403b57a0 {
// TESObjectCELL_SetPlayerFollowersCantWarpHere: sets or clears flag 0x2000 of the 16-bit flags at +0x40.
// src: reasoned (name unknown)
struct Object_1403b57a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint16_t flags;  // 40

    void TESObjectCELL_SetPlayerFollowersCantWarpHere(bool a_set);
};

void Object_1403b57a0::TESObjectCELL_SetPlayerFollowersCantWarpHere(bool a_set)
{
    if (a_set) {
        flags |= 0x2000;
    } else {
        flags &= ~0x2000;
    }
}
}   // namespace f4m_1403b57a0

// @f4 0x1403b57b0
// TESObjectCELL::SetHideLand   tesobjectcell.cpp:2724
namespace f4m_1403b57c0 {
// addr: 0x1403b57c0
// src: reasoned

class RefState_1403b57c0 {
public:
    uint8_t gap_00[0x24];
    uint8_t bits;
};

class RefOwner_1403b57c0 {
public:
    uint8_t gap_00[0x40];
    uint8_t locked;
    uint8_t gap_41[0x0F];
    RefState_1403b57c0* state;
};

void TESObjectCELL_SetHideLand(RefOwner_1403b57c0* owner, int index, int state)
{
    if (owner->locked & 1)
        return;

    RefState_1403b57c0* ref = owner->state;
    if (!ref)
        return;

    switch (state) {
    case 0: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits &= (uint8_t)~mask;
        return;
    }
    case 1:
        ref->bits = (uint8_t)((ref->bits & (uint8_t)~(1 << (index + 4))) | (uint8_t)(1 << index));
        return;
    case 2: {
        uint8_t mask = (uint8_t)((1 << (index + 4)) | (1 << index));
        ref->bits |= mask;
        return;
    }
    default:
        return;
    }
}
}   // namespace f4m_1403b57c0

// @f4 0x1403b5830
// TESObjectCELL::GetHideLand   tesobjectcell.cpp:2678
namespace f4m_1403b5840 {
struct CellWorldSpace;
struct CellLandData
{
    char unk00[0x24];
    signed char cHideQuads;
};

bool TESWorldSpace_GetNoLand(CellWorldSpace* world);

struct CellHideLandView
{
    char unk00[0x40];
    unsigned short sCellFlags;
    char unk42[0x0e];
    CellLandData* pCellData;
    char unk58[0x70];
    CellWorldSpace* pWorldSpace;

    // Returns the hide state of one land quad: 0 visible, 1 or 2 hidden.
    int TESObjectCELL_GetHideLand(unsigned int aiQuad) const;
};

int CellHideLandView::TESObjectCELL_GetHideLand(unsigned int aiQuad) const
{
    unsigned int eState = 0;
    if (!(sCellFlags & 1) && pWorldSpace && TESWorldSpace_GetNoLand(pWorldSpace))
        eState += 2;
    else if (!(sCellFlags & 1) && pCellData)
    {
        int iData = pCellData->cHideQuads;
        if (iData & (1 << aiQuad))
        {
            bool bSet = (iData & (1 << (unsigned char)(aiQuad + 4))) != 0;
            eState = bSet + 1;
        }
    }
    return (int)eState;
}
}   // namespace f4m_1403b5840

// @f4 0x1403b5980
// TESObjectCELL::CheckRefWants3D   tesobjectcell.cpp:6389
namespace f4m_1403b5990 {
struct KeywordBase_1403b5990
{
    virtual ~KeywordBase_1403b5990();
    virtual bool unk00(void* apKeyword, void* apInstance) const;
};

struct Ref_1403b5990
{
    void* vtbl;
    char pad08[8];
    uint32_t formFlags;
    uint32_t formID;
    char pad18[2];
    uint8_t formType;
    char pad1b[0x35];
    KeywordBase_1403b5990 keywordBase;
    char pad58[0x88];
    void* objectReference;
    char pade8[0x18];
    void* extraList;

    bool IsDisabled() const { return (formFlags >> 11) & 1; }
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

struct Mobile_1403b5990
{
    char pad0[0x378];
    int32_t lifeState;
};

struct Cell_1403b5990
{
    char pad0[0x10];
    uint32_t formFlags;

    bool IsFlag13() const { return (formFlags >> 13) & 1; }
};

struct DoorTeleport_1403b5990
{
    uint64_t linkedDoor;
};

bool Actor_OutsideSkyCellRange(const Mobile_1403b5990* apActor);
bool TESContainer_ContainerCanHoldForm(const void* apForm);
bool TESObjectCELL_IsCombinedObjectRef(const Cell_1403b5990* apCell, const Ref_1403b5990& arRef);
void* ExtraDataList_GetInstanceData(const void* apExtra);
void* ExtraDataList_GetLinkedRef(const void* apExtra, void* apKeyword, bool abFlag);
DoorTeleport_1403b5990* TESObjectREFR_GetTeleport(const Ref_1403b5990* apRef);

extern uint8_t* pPlayer;
extern void* DAT_1459d6c38;
extern void* DAT_1459d6c70;

// src: PC_PDB_2019 0x1403b5990
bool TESObjectCELL_CheckRefWants3D(const Cell_1403b5990* apCell, const Ref_1403b5990* apRef)
{
    bool bWants = false;
    if (apRef && !apRef->IsDisabled() && !apRef->IsDeleted()) {
        const Mobile_1403b5990* pActor =
            apRef->formType == 0x41 ? (const Mobile_1403b5990*)apRef : 0;
        if (pActor) {
            bWants = !(apCell && apCell->IsFlag13() && Actor_OutsideSkyCellRange(pActor));
            switch (pActor->lifeState) {
            case 2:
            case 4:
                bWants = false;
                break;
            }
        } else if (TESContainer_ContainerCanHoldForm(apRef->objectReference)) {
            bWants = !((pPlayer[0xe00] >> 4) & 1);
        } else {
            bWants = !(apCell && TESObjectCELL_IsCombinedObjectRef(apCell, *apRef));
        }
        if (bWants && (pPlayer[0xe00] & 0x10)) {
            void* pInstance = ExtraDataList_GetInstanceData(apRef->extraList);
            bWants = !(apRef->keywordBase.unk00(DAT_1459d6c38, pInstance)
                || ExtraDataList_GetLinkedRef(apRef->extraList, DAT_1459d6c70, false)
                || (TESObjectREFR_GetTeleport(apRef) && TESObjectREFR_GetTeleport(apRef)->linkedDoor));
        }
    }
    return bWants;
}
}   // namespace f4m_1403b5990

// @f4 0x1403b6150
// TESObjectCELL::UpdateFadeNodes   tesobjectcell.cpp:12248
namespace f4m_1403b6160 {
// NiTFlags<unsigned __int64,NiAVObject>  // src: PDB 1.10.155
union NiFlags
{
    unsigned int Flags;
    unsigned __int64 Flags64;
};

// BSFadeNode (partial)  // src: PDB 1.10.155
struct NiAVObject
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* IsFadeNode() { return nullptr; }

    char pad[0x100];                 // 0x08 .. 0x107
    NiFlags m_uFlags;                // 0x108  // src: PDB 1.10.155
    char padFlags[0x90];             // 0x110 .. 0x19F
    float fCurrentFade;              // 0x1a0  // src: PDB 1.10.155
    float fCurrentDecalFade;         // 0x1a4  // src: PDB 1.10.155
    char padFade[0xC];               // 0x1a8 .. 0x1b3
    float fPreviousMaxA;             // 0x1b4  // src: PDB 1.10.155
};

// BSHandleRefObject  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}
    virtual void DeleteThis() {}
    unsigned int m_uiRefCount;       // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR (partial)  // src: PDB 1.10.155
struct TESObjectREFR
{
    virtual void Reserved0() {}
    virtual void Reserved1() {}
    virtual void Reserved2() {}
    virtual void Reserved3() {}
    virtual void Reserved4() {}
    virtual void Reserved5() {}
    virtual NiAVObject* Get3D() { return nullptr; }

    char pad[0x18];                         // 0x08 .. 0x1f
    BSHandleRefObject handleRefObject;      // 0x20  // src: PDB 1.10.155
    char padFlags[0xD8];                    // 0x30 .. 0x107
    NiFlags m_uFlags;                       // 0x108  // src: PDB 1.10.155
};

struct ReferencesArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESObjectREFR** begin() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data;
    }

    TESObjectREFR** end() const
    {
        return size == 0 ? nullptr : (TESObjectREFR**)data + size;
    }
};

// LOADED_CELL_DATA (partial)  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    char pad[0xc0];
    ReferencesArray PreCombinedA;   // 0xc0  // src: PDB 1.10.155
};

// TESObjectCELL (partial)  // src: PDB 1.10.155
struct TESObjectCELL
{
    char pad[0x70];
    ReferencesArray ReferencesA;    // 0x70  // src: PDB 1.10.155
    char padRefs[0x38];             // 0x88 .. 0xbf
    BSSpinLock kSpinLock;           // 0xc0  // src: PDB 1.10.155
    char padLock[0x8];              // 0xc8 .. 0xcf
    LOADED_CELL_DATA* pLoadedData;  // 0xd0  // src: PDB 1.10.155

    void UpdateFadeNodes();  // src: PDB 1.10.155
};

extern "C" {
void TESObjectCELL_CellRefLockEnter(TESObjectCELL* apCell);       // TESObjectCELL::CellRefLockEnter  // src: PDB 1.10.155
NiAVObject* TESObjectREFR_Get3D(TESObjectREFR* apRef); // TESObjectREFR::Get3D  // src: PDB 1.10.155
}

// TESObjectCELL::UpdateFadeNodes  // src: PDB 1.10.155
void TESObjectCELL::UpdateFadeNodes()
{
    TESObjectCELL_CellRefLockEnter(this);

    int lastIndex = (int)ReferencesA.size - 1;
    for (__int64 i = lastIndex; i >= 0; --i)
    {
        TESObjectREFR* ref = ((TESObjectREFR**)ReferencesA.data)[i];
        if (ref != nullptr)
        {
            ref->handleRefObject.IncRefCount();
            NiAVObject* object3D = TESObjectREFR_Get3D(ref);
            if (object3D != nullptr)
            {
                unsigned __int64 flags = object3D->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = object3D->IsFadeNode();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
            ref->handleRefObject.DecRefCount();
        }
    }

    LOADED_CELL_DATA* loadedData = pLoadedData;
    if (loadedData != nullptr)
    {
        TESObjectREFR** it[1];
        it[0] = loadedData->PreCombinedA.begin();
        TESObjectREFR** endBuffer = loadedData->PreCombinedA.end();
        for (; it[0] != endBuffer; ++it[0])
        {
            TESObjectREFR* ref = *it[0];
            if (ref != nullptr)
            {
                unsigned __int64 flags = ref->m_uFlags.Flags64;
                if ((unsigned char)(flags >> 0xE) & 1)
                {
                    NiAVObject* fadeNode = ref->Get3D();
                    if (fadeNode != nullptr)
                    {
                        unsigned __int64& fadeFlags = fadeNode->m_uFlags.Flags64;
                        fadeNode->fPreviousMaxA = 1.0f;
                        fadeNode->fCurrentDecalFade = 1.0f;
                        fadeNode->fCurrentFade = 1.0f;
                        fadeFlags |= 0x2000000000ULL;
                    }
                }
            }
        }
    }

    long lockCount = (long)kSpinLock.lockCount;
    long last = lockCount - 1;
    if (last == 0)
    {
        kSpinLock.owningThread = (unsigned)last;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&kSpinLock.lockCount, last, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&kSpinLock.lockCount);
    }
}
}   // namespace f4m_1403b6160

// @f4 0x1403b62f0
// TESObjectCELL::GetCombinedRefSet   tesobjectcell.cpp:14264
namespace f4m_1403b6300 {
// When the feature switch DAT_1436e9c00 is on, returns the data block (+0x60) of the owner's extra data of type
// 0xc5 (ExtraDataList at +0x48, looked up under its lock by BaseExtraList_GetExtraData); otherwise or without it, null. Real names unknown.

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock1403b6300
{
    uint32_t writerThread;   // 00
    uint32_t lockCount;      // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock1403b6300* lock) throw();   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockRead(BSReadWriteLock1403b6300* lock) throw();   // BSReadWriteLock::UnlockWrite

// src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock1403b6300
{
    BSAutoWriteLock1403b6300(BSReadWriteLock1403b6300* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoWriteLock1403b6300()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock1403b6300* lock;
};

struct BSExtraData1403b6300
{
    char unk00[0x60];
    char data[8];   // 60
};

extern bool DAT_1436e9c00;

// src: modding community (BaseExtraList: the extra data chain)
struct BaseExtraList1403b6300
{
    BSExtraData1403b6300* BaseExtraList_GetExtraData(uint8_t type) const throw();   // GetByType

    void* head;   // 00
};

// src: modding community (ExtraDataList)
struct ExtraDataList1403b6300
{
    BSExtraData1403b6300* GetByType(uint8_t type)
    {
        BSAutoWriteLock1403b6300 locker(&lock);
        return list.BaseExtraList_GetExtraData(type);
    }

    void* vtable;                        // 00
    BaseExtraList1403b6300 list;         // 08
    char unk10[0x20 - 0x10];
    BSReadWriteLock1403b6300 lock;       // 20
};

struct Reference1403b6300
{
    void* GetExtraData();

    char unk00[0x48];
    ExtraDataList1403b6300* extraList;   // 48
};

void* Reference1403b6300::GetExtraData()
{
    if (DAT_1436e9c00) {
        BSExtraData1403b6300* extra = extraList->GetByType(0xc5);
        if (extra)
            return extra->data;
    }
    return 0;
}
}   // namespace f4m_1403b6300

// @f4 0x1403b6360
// TESObjectCELL::IDecalRefFunctor::~IDecalRefFunctor   tesobjectcell.cpp:14141
namespace f4m_1403b6370 {
// Object whose vtable is installed here (src: RTTI TESObjectCELL::IDecalRefFunctor).
struct TESObjectCELL_IDecalRefFunctor {
    const void* const* vtable;
};

// vtable of TESObjectCELL::IDecalRefFunctor (src: RTTI .?AUIDecalRefFunctor@TESObjectCELL@@)
extern const void* const DAT_142c86b00[];

// src: RTTI (constructor of TESObjectCELL::IDecalRefFunctor with nothing to do but install its vtable)
void ConstructTESObjectCELL_IDecalRefFunctor(TESObjectCELL_IDecalRefFunctor* object)
{
    object->vtable = DAT_142c86b00;
}
}   // namespace f4m_1403b6370

// @f4 0x1403b63f0
// TESObjectCELL::ForEachDecalRef   tesobjectcell.cpp:14126
namespace f4m_1403b6400 {
extern "C" {
    extern void BSTArray_ForEach(void* rcx);
}

extern "C" void TESObjectCELL_ForEachDecalRef(void* rcx)
{
    struct TargetStruct {
        uint8_t unk00[0xd0];
        void* ptr;
    };

    void* unk_ptr = ((TargetStruct*)rcx)->ptr;

    if (unk_ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk_ptr + 0x138;
        BSTArray_ForEach(adjusted_ptr);
    }
}
}   // namespace f4m_1403b6400

// @f4 0x1403b6410
// TESObjectCELL::RemoveReference   tesobjectcell.cpp:6837
namespace f4m_1403b6420 {
class TESObjectREFR;
class TESObjectCELL;
class TESForm;
class Actor;
class BGSEncounterZone;
class BGSLoadedReferenceCollection;
class BGSObjectVisibilityManager;
class TESWorldSpace;
class ExtraDataList;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class OcclusionPlaneLinkedRefData {
public:
  RefHandle linked[4];
};
extern class BGSEncounterZone *TESObjectREFR_GetEncounterZone(TESObjectREFR const *self) throw();
extern class BGSEncounterZone *TESObjectCELL_CalculateEncounterZone(TESObjectCELL const *self) throw();
extern void TESObjectREFR_SetEncounterZone(TESObjectREFR *self,
                          class BGSEncounterZone *apZone) throw();
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self) throw();
extern void BSTArray_Remove(void *self, unsigned int aiIndex,
                          unsigned int aiHowMany) throw();
extern void BGSLoadedReferenceCollection_RemoveReference(BGSLoadedReferenceCollection *self,
                          class TESObjectREFR *apRef) throw();
extern class BGSObjectVisibilityManager &BSTSingletonImplicit_QInstance() throw();
extern void BGSObjectVisibilityManager_RemoveReference(BGSObjectVisibilityManager *self,
                          class TESObjectREFR &arRef) throw();
extern bool TESObjectREFR_IsActivatingChildren(TESObjectREFR *self) throw();
extern void TESObjectCELL_QueueMovingRefOperation(class TESObjectREFR *apRef, bool abAdd) throw();
extern void TESObjectCELL_RemoveSkyActorRef(TESObjectCELL *self, class Actor *apActor) throw();
extern bool TESObjectREFR_IsDecalRef(TESObjectREFR const *self) throw();
extern bool TESForm_IsCreated(TESForm const *self) throw();
extern void ExtraDataList_SetPersistentCell(ExtraDataList *self,
                          class TESObjectCELL *apCell) throw();
extern void TESWorldSpace_RemoveFromPersistentRefData(TESWorldSpace *self,
                          class TESObjectREFR *apRef) throw();
extern class OcclusionPlaneLinkedRefData *
ExtraDataList_GetOcclusionPlaneLinkedRefData(ExtraDataList *self) throw();
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self) throw();
extern void ExtraDataList_ClearIgnoredAttractionKeywords(ExtraDataList *self) throw();

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void **Methods() { return *reinterpret_cast<void ***>(this); }
  void *sourceFiles;
  unsigned flags;
  bool IsSkyCell() const { return ((flags >> 13) & 1) != 0; }
  bool IsPersistent() const { return ((flags >> 14) & 1) != 0; }
  unsigned formID;
  unsigned short version;
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *objectReference;
  char transformData[0x100 - 0xe8];
  ExtraDataList *extraList;
  RefHandle GetHandle() throw();
  void SetParentCell(TESObjectCELL *cell) {
    typedef void (*SetParent)(TESObjectREFR *, TESObjectCELL *);
    reinterpret_cast<SetParent>(Methods()[191])(this, cell);
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct LoadedCellData {
  char loadedState[0x1f0];
  BGSEncounterZone *encounterZone;
};
struct CellReferences : BSTArrayHeapAllocator, BSTArrayBase {
  void Remove(TESObjectREFR *ref) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<TESObjectREFR **>(data)[i] == ref)
        index = i;
    if (index != ~0u)
      BSTArray_Remove(this, index, 1);
  }
};
class TESObjectCELL : public TESForm {
public:
  char nameAndLocks[0x40 - 0x20];
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  char cellData[0x70 - 0x45];
  CellReferences ReferencesA;
  char waterData[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LoadedCellData *pLoadedData;
  BGSEncounterZone *GetZone() const {
    return pLoadedData ? pLoadedData->encounterZone : TESObjectCELL_CalculateEncounterZone(this);
  }
  void RemoveReference(TESObjectREFR *apRef);
};
extern void TESObjectCELL_RemoveActivatingRef(TESObjectCELL *, RefHandle) throw();
extern void TESObjectCELL_RemoveAnimatedRef(TESObjectCELL *, RefHandle, TESObjectREFR &,
                          bool) throw();
extern void TESObjectCELL_RemoveEmittanceRef(TESObjectCELL *, RefHandle) throw();
extern void TESObjectCELL_RemoveDecalRef(TESObjectCELL *, RefHandle) throw();
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern BGSEncounterZone *BGSEncounterZone_pNoZone;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern TESForm *pPlaneMarker;
struct GameState {
  char state[0x100d];
  bool loading;
};
extern GameState *DAT_1458cf080;

// src: PC_PDB_2019 0x1403b6420
void TESObjectCELL::RemoveReference(TESObjectREFR *apRef) {
  if (!apRef)
    return;
  RefHandle href = apRef->GetHandle();
  TESForm *base = apRef->objectReference;
  if (!TESDataHandler_bSaveLoad &&
      (apRef->formType == 65 ? static_cast<Actor *>(apRef) : 0) &&
      !(flags & 0x400) && !TESObjectREFR_GetEncounterZone(apRef)) {
    if (GetZone())
      TESObjectREFR_SetEncounterZone(apRef, GetZone());
    else
      TESObjectREFR_SetEncounterZone(apRef, BGSEncounterZone_pNoZone);
  }

  TESObjectCELL_CellRefLockEnter(this);
  ReferencesA.Remove(apRef);
  kSpinLock.Unlock();
  if (cCellState == 7 || cCellState == 8) {
    BGSLoadedReferenceCollection_RemoveReference(pLoadedReferenceCollection, apRef);
    BGSObjectVisibilityManager_RemoveReference(&BSTSingletonImplicit_QInstance(), *apRef);
  }
  if (pLoadedData) {
    if (TESObjectREFR_IsActivatingChildren(apRef))
      TESObjectCELL_RemoveActivatingRef(this, href);
    TESObjectCELL_RemoveAnimatedRef(this, href, *apRef, true);
    TESObjectCELL_RemoveEmittanceRef(this, href);
    TESObjectCELL_QueueMovingRefOperation(apRef, false);
    Actor *actor = apRef->formType == 65 ? static_cast<Actor *>(apRef) : 0;
    if (actor && IsSkyCell())
      TESObjectCELL_RemoveSkyActorRef(this, actor);
    if (TESObjectREFR_IsDecalRef(apRef) && !TESForm_IsCreated(apRef))
      TESObjectCELL_RemoveDecalRef(this, href);
  }
  if (flags & 0x400) {
    ExtraDataList_SetPersistentCell(apRef->extraList, 0);
    if (!(sCellFlags & 1) && pWorldSpace)
      TESWorldSpace_RemoveFromPersistentRefData(pWorldSpace, apRef);
    return;
  }
  apRef->SetParentCell(0);
  if (base == pPlaneMarker) {
    OcclusionPlaneLinkedRefData *links = ExtraDataList_GetOcclusionPlaneLinkedRefData(apRef->extraList);
    if (links) {
      for (int i = 0; i < 4; ++i) {
        if (!links->linked[i].value)
          continue;
        NiPointer<TESObjectREFR> splinkedRef;
        RefManager::GetSmartPointer(links->linked[i], splinkedRef);
        OcclusionPlaneLinkedRefData *other =
            ExtraDataList_GetOcclusionPlaneLinkedRefData(splinkedRef.ptr->extraList);
        if (other) {
          for (int j = 0; j < 4; ++j) {
            NiPointer<TESObjectREFR> splinkedRef2;
            RefManager::GetSmartPointer(links->linked[j], splinkedRef2);
            if (splinkedRef2.ptr == apRef)
              other->linked[j].value = 0;
          }
        }
      }
    }
  }
  if (!apRef->IsPersistent() && !TESObjectREFR_GetRefPersists(apRef) &&
      !DAT_1458cf080->loading && !TESDataHandler_bSaveLoad) {
    typedef void (*MarkChanged)(TESObjectCELL *, bool);
    reinterpret_cast<MarkChanged>(Methods()[41])(this, true);
  }
  ExtraDataList_ClearIgnoredAttractionKeywords(apRef->extraList);
}
}   // namespace f4m_1403b6420

// @f4 0x1403b6920
// TESObjectCELL::GetMaxHeightAtPoint   tesobjectcell.cpp:13933
namespace f4m_1403b6930 {
// addr: 0x1403b6930

class NiPoint3_1403b6930
{
public:
    float x;
    float y;
    float z;
};

// The coarse height grid of an exterior cell: a base height plus one byte per 128-unit square.
struct MaxHeightData_1403b6930
{
    float fOffset;
    unsigned char cHeightsA[32 * 32];
};

struct EXTERIOR_DATA_1403b6930
{
    int iCellX;
    int iCellY;
    MaxHeightData_1403b6930* pMaxHeightData;
};

class TESObjectCELL_1403b6930
{
public:
    enum
    {
        CF_INTERIOR = 0x1
    };

    bool TESObjectCELL_GetMaxHeightAtPoint(const NiPoint3_1403b6930& aPoint, float& afOutMaxHeight) const;

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    EXTERIOR_DATA_1403b6930* GetExteriorData() const { return IsInterior() ? 0 : pCellDataExterior; }
    bool HasMaxHeightData() const { return !IsInterior() && pCellDataExterior->pMaxHeightData != 0; }
    const MaxHeightData_1403b6930* GetMaxHeightData() const { return GetExteriorData()->pMaxHeightData; }
    float GetMaxHeightOffset() const { return HasMaxHeightData() ? GetMaxHeightData()->fOffset : 0.0f; }
    const unsigned char* GetMaxHeights() const { return HasMaxHeightData() ? GetMaxHeightData()->cHeightsA : 0; }
    void GetCellCoords(int& iX, int& iY) const
    {
        if (!IsInterior() && pCellDataExterior)
        {
            iX = pCellDataExterior->iCellX;
            iY = pCellDataExterior->iCellY;
        }
        else
        {
            iX = 0;
            iY = 0;
        }
    }

    char m_pad00[0x40];
    unsigned short sCellFlags;  // +0x40
    char m_pad42[0x50 - 0x42];
    EXTERIOR_DATA_1403b6930* pCellDataExterior;  // +0x50
};

// src: public symbols PC_PDB_2019 0x1403b6930, TESObjectCELL GetMaxHeightAtPoint
bool TESObjectCELL_1403b6930::TESObjectCELL_GetMaxHeightAtPoint(const NiPoint3_1403b6930& aPoint, float& afOutMaxHeight) const
{
    float fOffset = GetMaxHeightOffset();
    const unsigned char* pHeights = GetMaxHeights();
    bool bFound = pHeights != 0;
    if (bFound)
    {
        int iCellX;
        int iCellY;
        GetCellCoords(iCellX, iCellY);
        int iX = (unsigned int)aPoint.x - (iCellX << 12);
        int iY = (unsigned int)aPoint.y - (iCellY << 12);
        if (iX < 0 || iY < 0 || iX >= 4096 || iY >= 4096)
        {
            bFound = false;
        }
        else
        {
            unsigned int uiIndex = ((unsigned int)iX / 128) * 4096 / 128 + (unsigned int)iY / 128;
            afOutMaxHeight = (float)(unsigned int)(pHeights[uiIndex] << 7) + fOffset;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_1403b6930

// @f4 0x1403b6c70
// TESObjectCELL::GetMaxHeight   tesobjectcell.cpp:13919
namespace f4m_1403b6c80 {
// Reads the value a holder stands for into `out`, and reports whether the value had to come from
// another holder - which is how the callers know the value was not the one they were already holding.
//
// A holder either carries the value itself or names the holder that does, so a holder without the
// value reads it through the holder it names.

// Bit 0 of a holder's flags: this holder carries the value itself rather than naming another one.
const uint8_t holdsValue = 1u;

// A value that is either held here or lives in another holder of the same kind.
struct ValueHolder
{
    uint8_t reserved_00[0x18];
    uint32_t value;                         // 0x18  the value itself
    uint8_t reserved_1C[0x40 - 0x1C];
    uint8_t flags;                          // 0x40  see holdsValue
    uint8_t reserved_41[0x50 - 0x41];
    ValueHolder* other;                     // 0x50  the holder that carries the value, when this one
                                            //       does not
};

bool TESObjectCELL_GetMaxHeight(const ValueHolder* holder, uint32_t* out)
{
    const bool takenFromOther = (holder->flags & holdsValue) == 0;

    if (takenFromOther)
    {
        const ValueHolder* source = (holder->flags & holdsValue) != 0 ? nullptr : holder->other;
        *out = source->value;
    }

    return takenFromOther;
}
}   // namespace f4m_1403b6c80

// @f4 0x1403b7a60
// TESObjectCELL::FillNodeToPortalGraphRefMap   tesobjectcell.cpp:14660
namespace f4m_1403b7a70 {
struct BSAutoLock_1403b7a70
{
    explicit BSAutoLock_1403b7a70(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock_1403b7a70() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item_1403b7a70;
struct Container_1403b7a70;

struct Closure_1403b7a70
{
    Container_1403b7a70* self;
    void* arg;
};

int lambda_e34f493e_op_call(Closure_1403b7a70* closure, Item_1403b7a70* item) throw();

struct Container_1403b7a70
{
    void TESObjectCELL_FillNodeToPortalGraphRefMap(void* arg) throw();

    char pad00[0x70];
    Item_1403b7a70** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void Container_1403b7a70::TESObjectCELL_FillNodeToPortalGraphRefMap(void* arg) throw()
{
    Closure_1403b7a70 closure;
    closure.self = this;
    closure.arg = arg;
    BSAutoLock_1403b7a70 guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item_1403b7a70* item = items[i];
        result = lambda_e34f493e_op_call(&closure, item);
    }
}
}   // namespace f4m_1403b7a70

// @f4 0x1403b7b10
// TESObjectCELL::QNonOccluderCombinedObjectBit   tesobjectcell.cpp:517
namespace f4m_1403b7b20 {
// src: reasoned — constant 0x80000000 (sign bit of a 32-bit mask)
unsigned int TESObjectCELL_QNonOccluderCombinedObjectBit()
{
    return 0x80000000u;
}
}   // namespace f4m_1403b7b20

// @f4 0x1403b81c0
// TESObjectCELL::RemoveAutoWaterFromWaterCollisionManager   tesobjectcell.cpp:14179
namespace f4m_1403b81d0 {
struct Part;
void BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(Part* part);

// An object with an optional part at +0x88.  src: reasoned name
struct Owner {
    char unknown000[0x88];
    Part* part;

    void TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager();
};

// Hands the part on when there is one.
void Owner::TESObjectCELL_RemoveAutoWaterFromWaterCollisionManager()
{
    if (part)
        BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(part);
}
}   // namespace f4m_1403b81d0

// @f4 0x1403b81e0
// TESObjectCELL::SetDecalsQueued   tesobjectcell.cpp:1159
namespace f4m_1403b81f0 {
// The part's byte setting at +0x214.  src: reasoned name
struct Part {
    char unknown000[0x214];
    bool setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void TESObjectCELL_SetDecalsQueued(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::TESObjectCELL_SetDecalsQueued(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_1403b81f0

// @f4 0x1403b8200
// TESObjectCELL::AddObstaclesAndDoors   tesobjectcell.cpp:12282
namespace f4m_1403b8210 {
// src: PC_PDB_2019 0x1403b8210
// TESObjectCELL::AddObstaclesAndDoors

struct NavMeshObstacleManager {};

extern "C" void NavMeshObstacleManager_AddObstacleForReference(NavMeshObstacleManager* manager, void* reference);
extern "C" void NavMeshObstacleManager_OnDoorClose(NavMeshObstacleManager* manager, void* reference);

extern NavMeshObstacleManager* DAT_1458d0af8;

struct ExtraList {
    void** vtable;
    volatile long refCount;  // +8
};

class Ref_1403b8210 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual bool IsObstacleCandidate();  // slot 34 at vtable+0x110

    unsigned char reserved[0x20];        // up to +0x28
    volatile long refCount;              // +0x28
    unsigned char reserved2[0xb0];       // up to +0xe0
    unsigned char* linkedRef;            // +0xe0
    ExtraList* extras;                   // +0xe4? -> use +0x20 separately
};

struct RefArray {
    Ref_1403b8210** data;   // +0x70 from this
    unsigned char reserved[8];
    unsigned int count;     // +0x80 from this
};

struct CellStub {
    unsigned char reserved[0x70];
    RefArray refs;                 // +0x70
    unsigned char reserved2[0x38]; // up to +0xc0
    volatile long owner;           // +0xc0
    volatile long lockCount;       // +0xc4
};

extern "C" void TESObjectCELL_CellRefLockEnter(void* self);
extern "C" int BGSOpenCloseForm_GetOpenState(const void* reference);

void TESObjectCELL_AddObstaclesAndDoors(void* selfRaw)
{
    CellStub* self = reinterpret_cast<CellStub*>(selfRaw);
    TESObjectCELL_CellRefLockEnter(selfRaw);

    int count = static_cast<int>(self->refs.count);
    for (int i = count - 1; i >= 0; --i) {
        Ref_1403b8210* ref = self->refs.data[i];
        if (!ref)
            continue;
        _InterlockedIncrement(&ref->refCount);
        if (ref->IsObstacleCandidate())
            NavMeshObstacleManager_AddObstacleForReference(DAT_1458d0af8, ref);

        if (ref->linkedRef[0x1a] == 0x20) {
            int state = BGSOpenCloseForm_GetOpenState(ref);
            if (state == 1) {
                if (!(ref->linkedRef[0x130] & 0x10))
                    NavMeshObstacleManager_AddObstacleForReference(DAT_1458d0af8, ref);
            } else {
                NavMeshObstacleManager_OnDoorClose(DAT_1458d0af8, ref);
            }
        }

        ExtraList* extras = reinterpret_cast<ExtraList*>(reinterpret_cast<unsigned char*>(ref) + 0x20);
        if ((_InterlockedDecrement(&extras->refCount) & 0x3ff) == 0) {
            void (**vtable)(ExtraList*) = reinterpret_cast<void (**)(ExtraList*)>(extras->vtable);
            vtable[1](extras);
        }
    }

    long lockValue = self->lockCount;
    if (lockValue - 1 == 0) {
        self->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&self->lockCount, 0, lockValue);
    } else {
        _InterlockedDecrement(&self->lockCount);
    }
}
}   // namespace f4m_1403b8210

// @f4 0x1403b85d0
// TESObjectCELL::ChangeProcessLevel   tesobjectcell.cpp:6003
namespace f4m_1403b85e0 {
uint64_t ProcessLists_ChangeProcessLevel(uint64_t, uint64_t, uint32_t, uint32_t);

extern uint64_t DAT_1458cf080;
extern uint64_t DAT_1458cee98;

uint64_t TESObjectCELL_ChangeProcessLevel(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = DAT_1458cf080;
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x100d);
        if (!(value2 != 0)) {
            const uint64_t value3 = DAT_1458cee98;
            return ProcessLists_ChangeProcessLevel(value3, arg1, static_cast<uint32_t>(static_cast<uint8_t>(arg2)), static_cast<uint32_t>(static_cast<uint8_t>(arg3)));
        }
        return value1;
    }
    return value1;
}
}   // namespace f4m_1403b85e0

// @f4 0x1403b8610
// TESObjectCELL::ProcessActorsAnimPose   tesobjectcell.cpp:6014
namespace f4m_1403b8620 {
struct UpdateManager;
struct UpdateQueue;
struct QueueLock
{
    volatile uint32_t owner;
    volatile long depth;
};

extern UpdateManager* DAT_1458cee98;

void TESObjectCELL_CellRefLockEnter(UpdateQueue* queue);
void ProcessLists_ProcessActorsAnimationPose(UpdateManager* manager, UpdateQueue* queue);

inline void ReleaseQueueLock(QueueLock* lock)
{
    const long depth = lock->depth;
    if (depth - 1 == 0)
    {
        lock->owner = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&lock->depth, 0, depth);
    }
    else
    {
        _InterlockedDecrement(&lock->depth);
    }
}

void TESObjectCELL_ProcessActorsAnimPose(UpdateQueue* queue)
{
    TESObjectCELL_CellRefLockEnter(queue);
    ProcessLists_ProcessActorsAnimationPose(DAT_1458cee98, queue);
    ReleaseQueueLock(reinterpret_cast<QueueLock*>(
        reinterpret_cast<unsigned char*>(queue) + 0xc0));
}
}   // namespace f4m_1403b8620

// @f4 0x1403b87f0
// TESObjectCELL::SaveGameTest   tesobjectcell.cpp:6110
namespace f4m_1403b8800 {
struct Actor;
struct ReferenceCount;

typedef void (*ActorMethod)(Actor* actor);
typedef void (*HandleMethod)(ReferenceCount* handle);

struct ReferenceCount
{
    const HandleMethod* methods;
    volatile long count;
};

struct Position
{
    float x;
    float y;
    float z;
};

struct Actor
{
    const ActorMethod* methods;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formState;
    ReferenceCount handle;
    uint8_t referenceComponents[0xa0];
    Position position;

    void Refresh()
    {
        methods[189](this);
    }
};

struct ActorPtr
{
    Actor* object;

    Actor* Get() const
    {
        return object;
    }
};

struct ActorArray
{
    ActorPtr* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    const ActorPtr& At(size_t index) const
    {
        return entries[index];
    }
};

struct ReentrantLock
{
    volatile long owner;
    volatile long depth;

    void Release()
    {
        const long previous = depth;
        const long remaining = previous - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct ReferenceTracker
{
    uint8_t eventSource[0x70];
    ActorArray actors;
    uint8_t trackingState[0x38];
    ReentrantLock lock;
};

extern Actor* TESObjectREFR_pPlayerRefr;

void TESObjectCELL_CellRefLockEnter(ReferenceTracker* tracker);
void TESObjectCELL_UpdateSeenDataForPlayerLoc(const Position* position, ReferenceTracker* tracker);

void TESObjectCELL_SaveGameTest(ReferenceTracker* tracker)
{
    TESObjectCELL_CellRefLockEnter(tracker);
    for (int64_t index = static_cast<int32_t>(tracker->actors.count - 1); index >= 0; --index)
    {
        const ActorPtr& pointer = tracker->actors.At(static_cast<size_t>(index));
        Actor* actor = pointer.Get();
        if (actor)
        {
            _InterlockedIncrement(&actor->handle.count);
            if (actor != TESObjectREFR_pPlayerRefr)
            {
                actor->Refresh();
                TESObjectCELL_UpdateSeenDataForPlayerLoc(&actor->position, tracker);
            }
            ReferenceCount& handle = actor->handle;
            const long count = _InterlockedExchangeAdd(&handle.count, -1) - 1;
            if ((count & 0x3ff) == 0)
                handle.methods[1](&handle);
        }
    }
    tracker->lock.Release();
}
}   // namespace f4m_1403b8800

// @f4 0x1403b8b40
// TESObjectCELL::AddLocationMarker   tesobjectcell.cpp:12555
namespace f4m_1403b8b50 {
extern __declspec(thread) volatile int etMemContextS;

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiAVObject;

class TESObjectCELL
{
public:
    NiAVObject* AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor);
};

// src: PC_PDB_2019 0x1403b8b50
NiAVObject* TESObjectCELL::AddLocationMarker(NiPoint3 const& arLocation, char const* apName, NiColorA const* apColor)
{
    etMemContextS = etMemContextS;
    return nullptr;
}
}   // namespace f4m_1403b8b50

// @f4 0x1403b8b70
// TESObjectCELL::ClearLocationMarkers   tesobjectcell.cpp:12596
namespace f4m_1403b8b80 {
extern __declspec(thread) volatile int etMemContextS;
void TouchThreadMemoryContext_1403b8b80() { etMemContextS = etMemContextS; }
}   // namespace f4m_1403b8b80

// @f4 0x1403b8d30
// TESObjectCELL::RemoveWaterObject   tesobjectcell.cpp:14189
namespace f4m_1403b8d40 {
struct Water_1403b8d40 {
    virtual void unk00(uint32_t flags);
    long iRefCount;
};

struct WaterPtr_1403b8d40 {
    Water_1403b8d40* pPtr;
};

struct AlwaysMatch_1403b8d40 {
};

struct WaterSet_1403b8d40 {
    char pad[0x20];
    void* pEntries;
};

struct Cell_1403b8d40 {
    char pad[0x98];
    WaterSet_1403b8d40 WaterSet;
};

void BSCRC32_GenerateCRC_2(uint32_t*,uint64_t,uint32_t);
bool BSTScatterTableKernel_ConditionalRemoveAt(WaterSet_1403b8d40*, void*, uint32_t, const WaterPtr_1403b8d40*, AlwaysMatch_1403b8d40*);

void TESObjectCELL_RemoveWaterObject(Cell_1403b8d40* cell, Water_1403b8d40& arWater)
{
    Water_1403b8d40* water = &arWater;
    WaterPtr_1403b8d40 spwater = { water };
    if (water) {
        _InterlockedIncrement(&water->iRefCount);
    }
    WaterSet_1403b8d40* set = &cell->WaterSet;
    uint32_t crc;
    BSCRC32_GenerateCRC_2(&crc, reinterpret_cast<uint64_t>(water), 0);
    AlwaysMatch_1403b8d40 functor;
    BSTScatterTableKernel_ConditionalRemoveAt(set, set->pEntries, crc, &spwater, &functor);
    if (water && _InterlockedDecrement(&water->iRefCount) == 0) {
        water->unk00(1);
    }
}
}   // namespace f4m_1403b8d40

// @f4 0x1403b8db0
// TESObjectCELL::SetAutoWater   tesobjectcell.cpp:14208
namespace f4m_1403b8dc0 {
struct RefCounted_1403b8dc0
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_1403b8dc0
{
    uint8_t unk00[0x88];
    RefCounted_1403b8dc0* object; 
};

void TESObjectCELL_SetAutoWater(Holder_1403b8dc0* holder, RefCounted_1403b8dc0* object)
{
    RefCounted_1403b8dc0* previous = holder->object;
    if (object != previous)
    {
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        holder->object = object;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_1403b8dc0

// @f4 0x1403b8df0
// TESObjectCELL::QAutoWater   tesobjectcell.cpp:14216
namespace f4m_1403b8e00 {
void *TESObjectCELL_QAutoWater(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x88);
}
}   // namespace f4m_1403b8e00

// @f4 0x1403b8e00
// TESObjectCELL::SetWaterObjectsDisabled   tesobjectcell.cpp:14164
namespace f4m_1403b8e10 {
struct ToggleableEntry;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(ToggleableEntry* entry, bool enabled);

struct TableSlot
{
    ToggleableEntry* entry;
    TableSlot* next;
};

struct TableIterator
{
    TableSlot* current;
    TableSlot* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    TableSlot* chainEnd;
    void* allocator;
    TableSlot* slots;

    TableIterator Begin() const
    {
        TableIterator iterator = { 0, 0 };
        if (slots)
        {
            iterator.current = slots;
            iterator.end = slots + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    TableSlot* End() const
    {
        return slots ? slots + capacity : 0;
    }
};

struct EntryGroup
{
    uint8_t baseState[0x88];
    ToggleableEntry* primary;
    void* owner;
    EntryTable entries;

    void TESObjectCELL_SetWaterObjectsDisabled(bool enabled);
};

void EntryGroup::TESObjectCELL_SetWaterObjectsDisabled(bool enabled)
{
    if (primary)
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(primary, enabled);

    TableIterator iterator = entries.Begin();
    TableSlot* end = entries.End();
    for (; iterator.current != end; iterator.Advance())
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(iterator.current->entry, enabled);
}
}   // namespace f4m_1403b8e10

// @f4 0x1403b8ed0
// TESObjectCELL::ClearWaterObjects   tesobjectcell.cpp:14224
namespace f4m_1403b8ee0 {
extern "C" void BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(void* self);
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* self, void* other);

struct Cls_1403b8ee0 {
    uint8_t unk00[0x88];
    void* unk88;
    uint8_t unk90[0xc];
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint8_t unka8[0x10];
    void* unkb8;
};

struct RefCounted_1403b8ee0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void TESObjectCELL_ClearWaterObjects(Cls_1403b8ee0* self)
{
    void* p = self->unk88;
    if (p != nullptr) {
        BGSWaterCollisionManager_BGSWaterUpdateI_RemoveFromList(p);
        void* q = self->unk88;
        if (q != nullptr) {
            self->unk88 = nullptr;
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1403b8ee0*>(q)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    }

    void* rbx = self->unkb8;
    if (rbx != nullptr) {
        uint32_t edi = self->unk9c;
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(rbx, rbx);
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1403b8ee0*>(rcx)->refCount) == 0) {
                            void** vtbl = *reinterpret_cast<void***>(rcx);
                            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
                        }
                    }
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        self->unk9c = 0;
    }

    uint32_t eax = self->unk9c;
    self->unka0 = eax;
    self->unka4 = eax;
}
}   // namespace f4m_1403b8ee0

// @f4 0x1403b8fa0
// TESObjectCELL::ClearReference3D   tesobjectcell.cpp:6135
namespace f4m_1403b8fb0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class NiNode;
class NiAVObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode() const;
  virtual NiNode *IsNode();
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char objectNet[0x18];
  NiNode *m_pkParent;
  char transforms[0xd8];
  struct Flags {
    uint64_t flags;
    void Clear(uint64_t bits) { flags &= ~bits; }
  } m_uFlags;
  bool TestFlag(unsigned index) const { return (m_uFlags.flags >> index) & 1; }
};
class NiNode : public NiAVObject {
public:
  struct Methods {
    void *beforeDetach[61];
    void (*DetachChild)(NiNode *, NiAVObject *);
  };
  void DetachChild(NiAVObject *child) {
    (*reinterpret_cast<const Methods *const *>(this))->DetachChild(this, child);
  }
};
class BSFadeNode : public NiNode {
public:
  char fadeProperties[0x90];
  float fCurrentFade, fCurrentDecalFade, fBoundRadius, fTimeSinceUpdate;
  int iFrameCounter;
  float fPreviousMaxA;
};
class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockWrite();
};
class BSAutoWriteLock {
public:
  BSReadWriteLock *pLock;
  BSAutoWriteLock(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForWrite(); }
  ~BSAutoWriteLock() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  bool RemoveExtra(unsigned char);
  char list[0x18];
};
struct ExtraDataList {
  unsigned long long refs;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  bool RemoveExtra(unsigned char type) {
    BSAutoWriteLock guard(ExtraRWLock);
    return ExtraData.RemoveExtra(type);
  }
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *beforeSet3D[136];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool);
  };
  void Set3D(NiAVObject *node, bool queue) {
    (*reinterpret_cast<const Methods *const *>(this))->Set3D(this, node, queue);
  }
  char referenceState[0xc0];
  void *pLoadedData;
  void *pInventoryList;
  ExtraDataList *spExtraList;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
class IOManager;
extern IOManager *pIOManager;
class QueuedFile {
public:
  virtual ~QueuedFile();
  char taskState[0x28];
  long refs;
};
extern void IOManager_CancelTask(IOManager *, QueuedFile *, void *);
extern void *BSResource_RHandleType_op_assign_2(void *, void *);
struct LOADED_CELL_DATA {
  char geometryData[0x188];
  void *hCombinedGeometry;
  QueuedFile *spCombinedGeometryTask;
  char activatingAndWaterRefs[0x28];
  NiNode *spCell3D;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
class TESObjectCELL : public TESForm {
public:
  void ClearPortalGraph();
  void ClearReference3D() throw();
  char cellData[0x50];
  BSTArray<TESObjectREFR *> ReferencesA;
  char waterState[0x38];
  BSSpinLock kSpinLock;
  class TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
};

extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *);

// src: PC_PDB_2019 0x1403b8fb0
void TESObjectCELL::ClearReference3D() throw() {
  MemoryContext context(100);
  TESObjectCELL_CellRefLockEnter(this);
  if (pLoadedData) {
    BSResource_RHandleType_op_assign_2(&pLoadedData->hCombinedGeometry, 0);
    if (pLoadedData->spCombinedGeometryTask) {
      IOManager_CancelTask(pIOManager, pLoadedData->spCombinedGeometryTask, 0);
      QueuedFile *task = pLoadedData->spCombinedGeometryTask;
      if (task) {
        pLoadedData->spCombinedGeometryTask = 0;
        if (!_InterlockedDecrement(&task->refs))
          delete task;
      }
    }
  }
  ClearPortalGraph();
  if (pLoadedData && pLoadedData->spCell3D) {
    NiNode *root = pLoadedData->spCell3D;
    if (root->m_pkParent)
      root->m_pkParent->DetachChild(root);
    root = pLoadedData->spCell3D;
    if (root) {
      pLoadedData->spCell3D = 0;
      root->DecRefCount();
    }
  }
  for (int i = ReferencesA.size - 1; i >= 0; --i) {
    TESObjectREFR *ref = ReferencesA[i];
    if (ref) {
      ref->IncRefCount();
      if (ref->pLoadedData) {
        ref->spExtraList->RemoveExtra(0xba);
      }
      if (ref != TESObjectREFR_pPlayerRefr) {
        NiAVObject *node = TESObjectREFR_Get3D(ref);
        if (node && node->TestFlag(14)) {
          BSFadeNode *fade = node->IsFadeNode();
          if (fade) {
            fade->fCurrentFade = 0;
            fade->fCurrentDecalFade = 0;
            fade->fPreviousMaxA = 1;
            fade->m_uFlags.Clear(uint64_t(1) << 37);
          }
        }
        ref->Set3D(0, true);
      }
      ref->DecRefCount();
    }
  }
  kSpinLock.Unlock();
}
}   // namespace f4m_1403b8fb0

// @f4 0x1403b9520
// TESObjectCELL::AttachLights   tesobjectcell.cpp:6256
namespace f4m_1403b9530 {
struct Counted_1403b9530
{
    virtual void Unk00();
    virtual void Destroy();
    uint32_t refCount;      // 0x08
};

struct Item_1403b9530
{
    char pad00[0x20];
    Counted_1403b9530 counted;      // 0x20
};

void TESObjectCELL_CellRefLockEnter(void* container) throw();
void TESObjectREFR_AddLight(Item_1403b9530* item) throw();
void TESObjectREFR_RemoveLight(Item_1403b9530* item, int arg) throw();

struct Container_1403b9530
{
    void TESObjectCELL_AttachLights(bool flag);

    char pad00[0x70];
    Item_1403b9530** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

void Container_1403b9530::TESObjectCELL_AttachLights(bool flag)
{
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = count - 1; i >= 0; --i)
    {
        Item_1403b9530* item = items[i];
        if (item)
        {
            _InterlockedIncrement((long*)&item->counted.refCount);
            if (flag)
                TESObjectREFR_AddLight(item);
            else
                TESObjectREFR_RemoveLight(item, 0);
            Counted_1403b9530* c = &item->counted;
            if (((_InterlockedExchangeAdd((long*)&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    uint32_t expected = lock.lockCount;
    uint32_t n = expected - 1;
    if (0 == n)
    {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, n, expected);
    }
    else
    {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace f4m_1403b9530

// @f4 0x1403b9ca0
// TESObjectCELL::CalcRefCenterPoint   tesobjectcell.cpp:6572
namespace f4m_1403b9cb0 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& arOther) const
    {
        return NiPoint3(x + arOther.x, y + arOther.y, z + arOther.z);
    }

    NiPoint3 operator*(float afScalar) const
    {
        return NiPoint3(x * afScalar, y * afScalar, z * afScalar);
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct TESObjectCELL;

struct CalcMinMaxFunc
{
    TESObjectCELL* cell;
    uint32_t& processedRefCount;
    NiPoint3& minLocation;
    NiPoint3& maxLocation;

    CalcMinMaxFunc(TESObjectCELL* apCell, uint32_t& arCount, NiPoint3& arMin, NiPoint3& arMax)
        : cell(apCell), processedRefCount(arCount), minLocation(arMin), maxLocation(arMax)
    {
    }
};

extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL* apCell);
extern void lambda_0bbbdb01_op_call(CalcMinMaxFunc* apFunc, bool abPersistent);

struct TESObjectCELL
{
    uint8_t pad00[0xc0];
    BSSpinLock spinLock; // +0xc0

    void CalcRefCenterPoint(NiPoint3& aOutCenter);
};

// src: PC_PDB_2019 0x1403b9cb0
void TESObjectCELL::CalcRefCenterPoint(NiPoint3& aOutCenter)
{
    aOutCenter = NiPoint3_ZERO;
    TESObjectCELL_CellRefLockEnter(this);

    uint32_t processedRefCount = 0;
    NiPoint3 maxLocation;
    NiPoint3 minLocation(FLT_MAX, FLT_MAX, FLT_MAX);
    maxLocation = NiPoint3(FLT_MIN, FLT_MIN, FLT_MIN);

    CalcMinMaxFunc calcMinMaxFunc(this, processedRefCount, minLocation, maxLocation);
    lambda_0bbbdb01_op_call(&calcMinMaxFunc, true);
    lambda_0bbbdb01_op_call(&calcMinMaxFunc, false);

    if (processedRefCount > 0)
    {
        aOutCenter = (maxLocation + minLocation) * 0.5f;
    }

    spinLock.Unlock();
}
}   // namespace f4m_1403b9cb0

// @f4 0x1403bac20
// TESObjectCELL::FindTeleportDoorsForLocation   tesobjectcell.cpp:7448
namespace f4m_1403bac30 {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

class BSReadWriteLock {
public:
  char lockData[8];
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self) throw();

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) throw() : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() throw() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
};

class BaseExtraList {
public:
  char extraData[0x18];
};
extern bool BaseExtraList_HasExtra(const BaseExtraList *self, unsigned char acType) throw();

class ExtraDataList {
public:
  virtual ~ExtraDataList() throw();
  BaseExtraList BaseExtras;
  BSReadWriteLock ExtraRWLock;
  __forceinline bool HasType(unsigned char acType) throw() {
    BSAutoReadLock locker(&ExtraRWLock);
    return BaseExtraList_HasExtra(&BaseExtras, acType);
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x8];
  uint32_t formFlags;
  char formID[6];
  uint8_t formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 11) & 1; }
  bool IsDisabled() const { return (formFlags >> 5) & 1; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xe0 - 0x30];
  TESForm *pObjectReference;
  char referenceData2[0x100 - 0xe8];
  ExtraDataList *pExtraList;
};
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *self, const NiPoint3 &aPt) throw();

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) throw() {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(const NiPointer &rhs) throw() {
    T *p = rhs.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};

class BSTObjectArena {
public:
  char arenaData[0x38];
  uint32_t uiSize;
};
extern unsigned int BSTObjectArena_Add(BSTObjectArena *self, NiPointer<TESObjectREFR> aValue) throw();

extern TESForm *pJailMarker;

class TESObjectCELL {
public:
  char cellData[0x70];
  TESObjectREFR **ReferencesData;
  uint32_t ReferencesCapacity;
  uint32_t ReferencesPad;
  uint32_t ReferencesSize;
  char cellData2[0xc0 - 0x84];
  BSSpinLock kSpinLock;
  unsigned int FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius, BSTObjectArena &arRetDoors);
};
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self) throw();

// src: PC_PDB_2019 0x1403bac30
unsigned int TESObjectCELL::FindTeleportDoorsForLocation(const NiPoint3 &arLocation, float afRadius,
                                                        BSTObjectArena &arRetDoors) {
  ScopedMemoryContext context(0x64);
  float fRadiusSq = afRadius * afRadius;
  TESObjectCELL_CellRefLockEnter(this);
  for (int i = ReferencesSize - 1; i >= 0; --i) {
    NiPointer<TESObjectREFR> spref(ReferencesData[i]);
    if (spref && !spref->IsDeleted() && !spref->IsDisabled() && spref->pObjectReference->formType == 0x20 &&
        spref->pObjectReference != pJailMarker && spref->pExtraList->HasType(0x2b) &&
        !(TESObjectREFR_GetDistanceSqFromPoint(spref, arLocation) > fRadiusSq))
      BSTObjectArena_Add(&arRetDoors, spref);
  }
  kSpinLock.Unlock();
  return arRetDoors.uiSize;
}
}   // namespace f4m_1403bac30

// @f4 0x1403bafa0
// TESObjectCELL::GetCOCPlacementInfo   tesobjectcell.cpp:6966
namespace f4m_1403bafb0 {
// A three-component vector.  src: reasoned name
struct Vector3 {
    float m_x;
    float m_y;
    float m_z;
};

// The sub-object the reference's position is read from.  src: reasoned name
struct PositionSource {
    uint8_t m_pad00[0x1c];
    float m_field1c;  // +0x1c
    float m_field20;  // +0x20
};

// The reference whose world position and rotation are produced.  src: reasoned name
struct Reference {
    uint8_t m_pad00[0x40];
    uint8_t m_flags40;       // +0x40
    uint8_t m_pad41[0x0f];
    PositionSource* m_field50;  // +0x50
};

// The base world position adjustment.  src: reasoned name
extern "C" float DAT_142c4cfe8;
// The default rotation components.  src: reasoned name
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
// The global switch that skips the final update.  src: reasoned name
extern "C" uint8_t DAT_1436e9cf0;

// Returns the world object the reference belongs to.  src: traced callee
extern "C" void* TESObjectCELL_GetLand(Reference* self);
// Applies the position to the world object.  src: traced callee
extern "C" void TESObjectLAND_GetLandHeight(void* world, void* position, void* height);
// Applies a reference's local transform.  src: traced callee
extern "C" void TESObjectCELL_LoadAllTempData(Reference* self);
// Updates the reference's world data with the new position and rotation.
// src: traced callee
extern "C" void TESObjectCELL_DetermineCOCPlacement(Reference* self, Vector3* position, Vector3* rotation);

// Produces the reference's world position and rotation, refreshing the world
// object when the reference is not yet attached.  src: reasoned name
void UpdateWorldPosition(Reference* self, Vector3* position, Vector3* rotation,
                         bool localOnly)
{
    float x;
    float y;

    if ((self->m_flags40 & 1) == 0 && self->m_field50 != 0) {
        x = self->m_field50->m_field1c;
        y = self->m_field50->m_field20;
    } else {
        x = 0.0f;
        y = 0.0f;
    }

    x += DAT_142c4cfe8;
    y += DAT_142c4cfe8;

    position->m_z = 0.0f;
    position->m_x = x;
    position->m_y = y;

    rotation->m_x = NiPoint3_ZERO;
    rotation->m_y = DAT_145c08da4;
    rotation->m_z = DAT_145c08da8;

    if ((self->m_flags40 & 1) == 0) {
        void* world = TESObjectCELL_GetLand(self);
        TESObjectLAND_GetLandHeight(world, position, &position->m_z);
    }

    if (DAT_1436e9cf0 != 0 && (self->m_flags40 & 1) == 0)
        return;

    if (localOnly)
        TESObjectCELL_LoadAllTempData(self);

    TESObjectCELL_DetermineCOCPlacement(self, position, rotation);
}
}   // namespace f4m_1403bafb0

// @f4 0x1403bb600
// TESObjectCELL::AddDecal   tesobjectcell.cpp:13269
namespace f4m_1403bb610 {
struct Arg1;

struct Arg1
{
	char pad00[0x98];
	unsigned __int64 u98;
};

extern unsigned __int64 DAT_1458d4660;
void BGSDecalManager_AddDecal(unsigned __int64, Arg1*, unsigned __int64, unsigned int);

void TESObjectCELL_AddDecal(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	if (!apArg1->u98)
	{
	apArg1->u98 = auiArg0;
	}
	BGSDecalManager_AddDecal(DAT_1458d4660, apArg1, auiArg2, 0);
}
}   // namespace f4m_1403bb610

// @f4 0x1403bb630
// TESObjectCELL::SetWorldSpace   tesobjectcell.cpp:7635
namespace f4m_1403bb640 {
// Reasoned: sets the object at 0xc8 unless flag 1 (at 0x40) is set.
struct FUN_1403bb640_Object
{
    void TESObjectCELL_SetWorldSpace(void* object);

    uint8_t unk00[0x40];
    uint8_t flags;  // 0x40
    uint8_t unk41[0x87];
    void*   object; // 0xc8
};

void FUN_1403bb640_Object::TESObjectCELL_SetWorldSpace(void* value)
{
    if (!(flags & 1))
        object = value;
}
}   // namespace f4m_1403bb640

// @f4 0x1403bb8e0
// TESObjectCELL::GetTempDataOffset   tesobjectcell.cpp:7684
namespace f4m_1403bb8f0 {
// addr: 0x1403bb8f0
// src: public PC_PDB_2019 0x1403bb8f0

class TESObjectCELL_1403bb8f0;

class TESFile_1403bb8f0
{
public:
    TESFile_1403bb8f0* TESFile_GetThreadSafeParent();
    uint32_t TESFile_GetTempOffsetForCell(TESObjectCELL_1403bb8f0* apCell) const;
};

class TESForm_1403bb8f0
{
public:
    TESFile_1403bb8f0* TESForm_GetFile(int32_t aiIndex);
};

class TESObjectCELL_1403bb8f0 : public TESForm_1403bb8f0
{
public:
    uint32_t TESObjectCELL_GetTempDataOffset(TESFile_1403bb8f0* apFile);

    char pad00[0x40];
    uint8_t cellFlags;       // +0x40
    char pad41[0xc8 - 0x41];
    uint32_t tempDataOffset; // +0xc8
};

// TESObjectCELL::GetTempDataOffset
uint32_t TESObjectCELL_1403bb8f0::TESObjectCELL_GetTempDataOffset(TESFile_1403bb8f0* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile_1403bb8f0* parent = apFile->TESFile_GetThreadSafeParent();
        TESFile_1403bb8f0* file = TESForm_GetFile(0);
        if ((parent ? parent : apFile) == file)
        {
            result = tempDataOffset;
        }
        else
        {
            result = apFile->TESFile_GetTempOffsetForCell(this);
        }
    }
    return result;
}
}   // namespace f4m_1403bb8f0

// @f4 0x1403bb960
// TESObjectCELL::SetTempDataOffset   tesobjectcell.cpp:7705
namespace f4m_1403bb970 {
struct TESFile;

struct Target {
    uint8_t data[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    uint32_t value;
};

extern "C" TESFile* TESFile_GetThreadSafeParent(void* p);
extern "C" TESFile* TESForm_GetFile(void* form, int idx);
extern "C" void TESFile_SetTempOffsetForCell(void* a, void* b, uint32_t c);

void TESObjectCELL_SetTempDataOffset(Target* obj, void* file, uint32_t val)
{
    if (obj->flags & 1)
    {
        TESFile* over = TESFile_GetThreadSafeParent(file);
        TESFile* f = TESForm_GetFile(obj, 0);
        TESFile* cmp = over ? over : (TESFile*)file;
        if (cmp == f)
        {
            obj->value = val;
            return;
        }
        TESFile_SetTempOffsetForCell(file, obj, val);
    }
}
}   // namespace f4m_1403bb970

// @f4 0x1403bb9f0
// TESObjectCELL::GetInteriorOffset   tesobjectcell.cpp:7722
namespace f4m_1403bba00 {
// addr: 0x1403bba00
// src: public PC_PDB_2019 0x1403bba00

class TESObjectCELL_1403bba00;

struct InteriorData_1403bba00
{
    char pad00[0x88];
    uint32_t offset;
};

class TESFile_1403bba00
{
public:
    TESFile_1403bba00* TESFile_GetThreadSafeParent();
    uint32_t TESFile_GetInteriorOffsetForCell(TESObjectCELL_1403bba00* apCell) const;
};

class TESForm_1403bba00
{
public:
    TESFile_1403bba00* TESForm_GetFile(int32_t aiIndex);
};

class TESObjectCELL_1403bba00 : public TESForm_1403bba00
{
public:
    uint32_t TESObjectCELL_GetInteriorOffset(TESFile_1403bba00* apFile);

    char pad00[0x40];
    uint8_t cellFlags;
    char pad41[0x50 - 0x41];
    InteriorData_1403bba00* data;
};

uint32_t TESObjectCELL_1403bba00::TESObjectCELL_GetInteriorOffset(TESFile_1403bba00* apFile)
{
    uint32_t result = 0;
    if (cellFlags & 1)
    {
        TESFile_1403bba00* parent = apFile->TESFile_GetThreadSafeParent();
        TESFile_1403bba00* file = TESForm_GetFile(0);
        if ((parent ? parent : apFile) == file)
        {
            if ((cellFlags & 1) && data)
                result = data->offset;
        }
        else
        {
            result = apFile->TESFile_GetInteriorOffsetForCell(this);
        }
    }
    return result;
}
}   // namespace f4m_1403bba00

// @f4 0x1403bba80
// TESObjectCELL::SetInteriorOffset   tesobjectcell.cpp:7747
namespace f4m_1403bba90 {
// When the object is active: if the reference (or its base object) is the object's own owner, stores the value in the
// owner's extra data; otherwise forwards the value to the reference.

struct OwnerExtra
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t unk58;     // 58
	uint64_t unk60;     // 60
	uint64_t unk68;     // 68
	uint64_t unk70;     // 70
	uint64_t unk78;     // 78
	uint64_t unk80;     // 80
	uint32_t value;     // 88
};

struct ValueTarget;

struct ValueOwner
{
	ValueTarget* TESForm_GetFile(uint32_t a_index);  // owner
	void TESObjectCELL_SetInteriorOffset(ValueTarget* a_target, uint32_t a_value);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint8_t flags;        // 40
	uint8_t unk41;        // 41
	uint16_t unk42;       // 42
	uint32_t unk44;       // 44
	uint64_t unk48;       // 48
	OwnerExtra* extra;    // 50
};

struct ValueTarget
{
	ValueTarget* TESFile_GetThreadSafeParent();                               // base object
	void TESFile_SetInteriorOffsetForCell(ValueOwner* a_owner, uint32_t a_value);  // set value
};

void ValueOwner::TESObjectCELL_SetInteriorOffset(ValueTarget* a_target, uint32_t a_value)
{
	if (!(flags & 1))
		return;
	ValueTarget* base = a_target->TESFile_GetThreadSafeParent();
	ValueTarget* owner = TESForm_GetFile(0);
	if ((base ? base : a_target) == owner) {
		if ((flags & 1) && extra)
			extra->value = a_value;
	} else {
		a_target->TESFile_SetInteriorOffsetForCell(this, a_value);
	}
}
}   // namespace f4m_1403bba90

// @f4 0x1403bc420
// TESObjectCELL::GetHoursToClearCorpses   tesobjectcell.cpp:7803
namespace f4m_1403bc430 {
extern uint32_t DAT_1436e9b40;

uint32_t TESObjectCELL_GetHoursToClearCorpses()
{
    return DAT_1436e9b40;
}
}   // namespace f4m_1403bc430

// @f4 0x1403bc430
// TESObjectCELL::GetHoursToRespawnCell   tesobjectcell.cpp:7809
namespace f4m_1403bc440 {
extern uint64_t DAT_1459d6ca8;
extern uint32_t DAT_1436e9b58;

uint32_t TESObjectCELL_GetHoursToRespawnCell()
{
    const uint64_t value1 = DAT_1459d6ca8;
    const uint32_t value2 = DAT_1436e9b58;
    if (value1 == 0) {
        return value2;
    }
    const float value3 = *reinterpret_cast<const float*>(value1 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value3)));
}
}   // namespace f4m_1403bc440

// @f4 0x1403bc460
// TESObjectCELL::GetHoursToRespawnCellCleared   tesobjectcell.cpp:7820
namespace f4m_1403bc470 {
extern uint64_t DAT_1459d6ca8;
extern uint32_t DAT_1436e9b70;
extern uint64_t DAT_1459d6ce0;

uint32_t TESObjectCELL_GetHoursToRespawnCellCleared()
{
    const uint64_t value1 = DAT_1459d6ca8;
    const uint32_t value2 = DAT_1436e9b70;
    if (value1 == 0) {
        return value2;
    }
    const uint64_t value3 = DAT_1459d6ce0;
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x30);
    return static_cast<uint32_t>(static_cast<int64_t>((static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2))) * value4)));
}
}   // namespace f4m_1403bc470

// @f4 0x1403bc4a0
// TESObjectCELL::GetLocationCleared   tesobjectcell.cpp:7768
namespace f4m_1403bc4b0 {
struct UnkStruct_1403af4d0 {
    uint8_t unk00[0x134];
    uint8_t unk134;
};

extern "C" UnkStruct_1403af4d0* TESObjectCELL_GetLocation();

extern "C" uint8_t TESObjectCELL_GetLocationCleared()
{
    UnkStruct_1403af4d0* ptr = TESObjectCELL_GetLocation();

    if (ptr != nullptr)
    {
        return ptr->unk134;
    }

    return 0;
}
}   // namespace f4m_1403bc4b0

// @f4 0x1403bc4d0
// TESObjectCELL::CheckShouldReset   tesobjectcell.cpp:7780
namespace f4m_1403bc4e0 {
struct SettingValue_1403bc4e0
{
    char pad00[0x30];
    float fValue;               // 0x30
};

extern SettingValue_1403bc4e0* DAT_1459d6ca8;
extern SettingValue_1403bc4e0* DAT_1459d6ce0;
extern uint32_t DAT_1436e9b70;
extern uint32_t DAT_1436e9b58;

struct TESObjectCELL
{
    static bool CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared);
};

// src: PC_PDB_2019 0x1403bc4e0
bool TESObjectCELL::CheckShouldReset(uint32_t auiCurrentTime, uint32_t auiLastSeenTime, bool abCleared)
{
    if (auiLastSeenTime - 1 <= 0xfffffffd) {
    uint32_t threshold;
    if (abCleared) {
        threshold = DAT_1436e9b70;
        if (DAT_1459d6ca8)
            threshold = (uint32_t)((float)threshold * DAT_1459d6ce0->fValue);
    } else {
        threshold = DAT_1436e9b58;
        if (DAT_1459d6ca8)
            threshold = (uint32_t)((float)threshold * DAT_1459d6ca8->fValue);
    }
    if (auiCurrentTime > auiLastSeenTime && auiCurrentTime - auiLastSeenTime > threshold)
        return true;
    return false;
    }
    return true;
}
}   // namespace f4m_1403bc4e0

// @f4 0x1403bc540
// TESObjectCELL::GetLocalMapTexturePath   tesobjectcell.cpp:8145
namespace f4m_1403bc550 {
class DynamicMemoryManagementPol {};

template <typename T, int N, typename Allocator>
class BSStringT {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const char* apString, size_t auiSize);
};

class TESFile {
public:
    char pad00[0x70];
    char cFilename[260];
};

class TESForm {
public:
    TESFile* GetFile(int aiIndex);
};

class TESObjectCELL : public TESForm {
public:
    void GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString);
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);
extern const char DAT_142c4bc50[];

// src: PC_PDB_2019 0x1403bc550
void TESObjectCELL::GetLocalMapTexturePath(BSStringT<char, -1, DynamicMemoryManagementPol>& aString) {
    char ppath[260];
    TESFile* pFile = GetFile(0);
    if (pFile) {
        FormatTextBuffer(ppath, 260, "%s%s", ".\\Data\\Textures\\Maps\\", pFile->cFilename);
        ppath[strlen(ppath) - 4] = '\0';
        strcat_s(ppath, 260, DAT_142c4bc50);
    } else {
        FormatTextBuffer(ppath, 260, ".\\Data\\Textures\\Maps\\");
    }
    aString.Set(ppath, 0);
}
}   // namespace f4m_1403bc550

// @f4 0x1403bc5f0
// TESObjectCELL::GetExteriorLocalMapTextureName   tesobjectcell.cpp:8167
namespace f4m_1403bc600 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct Out_FUN_14006e150;

struct Pair_1403bc600
{
    uint32_t first;     // 0x00
    uint32_t second;    // 0x04
};

class Named_1403bc600
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

class Entry_1403bc600
{
public:
    void TESObjectCELL_GetExteriorLocalMapTextureName(Out_FUN_14006e150* out);
    void TESObjectCELL_GetLocalMapTexturePath(Out_FUN_14006e150* out);

    bool IsEmpty() const { return (flags & 1) != 0; }
    uint32_t GetSecond() const { return (!IsEmpty() && indices) ? indices->second : 0; }
    uint32_t GetFirst() const { return (!IsEmpty() && indices) ? indices->first : 0; }

    char pad00[0x40];
    uint8_t flags;                  // 0x40
    char pad41[0x50 - 0x41];
    Pair_1403bc600* indices;        // 0x50
    char pad58[0xc8 - 0x58];
    Named_1403bc600* named;         // 0xC8
};

void BSStringT_op_add(Out_FUN_14006e150* out, const char* text);

extern const char DAT_142c59088[];   // "NONE"
extern const char DAT_142c87288[];   // "%s.%02i.%02i.dds"

void Entry_1403bc600::TESObjectCELL_GetExteriorLocalMapTextureName(Out_FUN_14006e150* out)
{
    if (IsEmpty())
        return;
    TESObjectCELL_GetLocalMapTexturePath(out);
    const char* name = (!IsEmpty() && named) ? named->GetName() : DAT_142c59088;
    char path[0x104];
    FormatTextBuffer(path, sizeof(path), DAT_142c87288, name, GetFirst(), GetSecond());
    BSStringT_op_add(out, path);
}
}   // namespace f4m_1403bc600

// @f4 0x1403bc6b0
// TESObjectCELL::GetInteriorLocalMapTextureName   tesobjectcell.cpp:8188
namespace f4m_1403bc6c0 {
struct TextureName;
struct TextureSource;

struct TextureSourceDispatch {
    void (*inheritedMethods[58])();
    const char* (*GetTextureStem)(TextureSource*);
};

extern void TESObjectCELL_GetLocalMapTexturePath(TextureSource* source);
extern int BSsprintf_f(char* buffer, size_t capacity, const char* format, ...);
extern void BSStringT_op_add(TextureName* name, const char* text);

struct TextureSource {
    TextureSourceDispatch* dispatch;
    uint8_t inheritedState[0x38];
    uint8_t textureFlags;

    void TESObjectCELL_GetInteriorLocalMapTextureName(TextureName* name);
};

void TextureSource::TESObjectCELL_GetInteriorLocalMapTextureName(TextureName* name) {
    if (textureFlags & 1) {
        TESObjectCELL_GetLocalMapTexturePath(this);
        char path[260];
        BSsprintf_f(path, sizeof(path), "%s.dds", dispatch->GetTextureStem(this));
        BSStringT_op_add(name, path);
    }
}
}   // namespace f4m_1403bc6c0

// @f4 0x1403bc9c0
// TESObjectCELL::GetScaleBasedOnLocation   tesobjectcell.cpp:8324
namespace f4m_1403bc9d0 {
namespace region3102 {
struct RegionData;struct RegionQuery;struct RegionDataRecord;
struct RegionBoundary {unsigned TESRegionPointList_GetDistanceInsideAtMax();unsigned GetNext(){return TESRegionPointList_GetDistanceInsideAtMax();}float TESRegionPointList_GetScaleBasedOnLocation(void*,float);};
struct BoundaryNode {RegionBoundary* item;BoundaryNode* next;RegionBoundary* GetItem(){return item;}BoundaryNode* GetNext(){return next;}};
struct DataList {RegionData* TESRegionDataList_Find(int);};
struct RegionEntry{unsigned char prefix[0x10];unsigned flags;unsigned char pad[12];DataList* data;BoundaryNode* boundary;bool IsDisabled(){return (flags>>5)&1;}DataList* GetData(){return data;}BoundaryNode* GetBoundaries(){return boundary;}};
struct RegionNode{RegionEntry* item;RegionNode* next;RegionEntry* GetItem(){return item;}RegionNode* GetNext(){return next;}};
struct RegionData{virtual void v0();virtual void v1();virtual void v2();virtual int GetType();virtual void v4();virtual void v5();virtual void v6();virtual bool IsValid();bool overrideFlag;unsigned char unk,priority,last;bool IsOverride(){return overrideFlag;}unsigned char GetPriority(){return priority;}};
struct RegionQueryForm{unsigned char prefix[0x14];unsigned id;unsigned GetId(){return id;}};
struct RegionQuery{virtual void v0();virtual int GetType();virtual RegionQueryForm* GetForm();virtual RegionQueryForm* GetSecondary();};
struct QueryHandler{bool TESRegionObjectList_IsInListTOL(RegionQuery*,bool,bool);};struct PairHandler{void* TESRegionGrassObjectList_Find(unsigned,unsigned);};
struct RegionDataRecord{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual PairHandler* GetPairs();virtual QueryHandler* GetQueries();};
struct RegionDataManager{virtual void v0();virtual void v1();virtual void v2();virtual RegionDataRecord* GetRecord2(RegionData*);virtual void v4();virtual void v5();virtual void v6();virtual RegionDataRecord* GetRecord6(RegionData*);};
struct RegionLoadHandler{unsigned char prefix[0x1018];RegionDataManager* manager;RegionDataManager* GetRegionDataManager(){return manager;}};extern RegionLoadHandler* DAT_1458cf080;
struct RegionListHeader{void* header;};struct RegionList:RegionListHeader,RegionNode{};
struct RegionCell{unsigned char prefix[0x40];unsigned char flags;RegionList* TESObjectCELL_GetRegionList(bool);RegionList* GetRegionList(bool b){return TESObjectCELL_GetRegionList(b);}bool IsInterior(){return flags&1;}float TESObjectCELL_GetScaleBasedOnLocation(void*,int,RegionQuery*);};
inline float MaximumWeight(float a,float b){return a>b?a:b;}
inline float MinimumWeight(float a,float b){return a<b?a:b;}
float RegionCell::TESObjectCELL_GetScaleBasedOnLocation(void* point, int kind, RegionQuery* query)
{
    RegionNode* a = GetRegionList(true);
    if (IsInterior() || !a)
        return 0.0f;
    int eb = -1;
    float f = 3.402823466e+38F;
    float s;
    float h;
    RegionData* i;
    BoundaryNode* p;
    RegionDataRecord* cf;
    RegionDataRecord* b;
    RegionQuery* q;
    while (a && a->GetItem())
    {
        if (a->GetItem()->IsDisabled())
        {
            a = a->GetNext();
            continue;
        }
        s = 0.0f;
        i = a->GetItem()->GetData()->TESRegionDataList_Find(kind);
        if (!i || !i->IsValid())
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            if (i->GetPriority() <= eb)
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (eb >= 0)
        {
            a = a->GetNext();
            continue;
        }
        p = a->GetItem()->GetBoundaries();
        while (p && p->GetItem())
        {
            if (s > 0.0)
                break;
            h = p->GetItem()->TESRegionPointList_GetScaleBasedOnLocation(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if (!(s > 0.0f))
        {
            a = a->GetNext();
            continue;
        }
        if (i->IsOverride())
        {
            f = 3.402823466e+38F;
            eb = i->GetPriority();
        }
        if (i->GetType() == 2 && query && query->GetForm() && query->GetType() == 0)
        {
            cf = ((RegionLoadHandler*)DAT_1458cf080)->GetRegionDataManager()->GetRecord2(i);
            if (!cf->GetQueries()->TESRegionObjectList_IsInListTOL(query, true, false))
            {
                a = a->GetNext();
                continue;
            }
        }
        else if (i->GetType() == 6 && query && query->GetForm() && query->GetType() == 1)
        {
            b = ((RegionLoadHandler*)DAT_1458cf080)->GetRegionDataManager()->GetRecord6(i);
            q = query;
            if (!b->GetPairs()->TESRegionGrassObjectList_Find(q->GetForm()->GetId(), q->GetSecondary() ? q->GetSecondary()->GetId() : -1))
            {
                a = a->GetNext();
                continue;
            }
        }
        while (p && p->GetItem())
        {
            h = p->GetItem()->TESRegionPointList_GetScaleBasedOnLocation(point, (float)p->GetItem()->GetNext());
            if (h > 1.0)
                h = 1.0f;
            s = MaximumWeight(s, h);
            p = p->GetNext();
        }
        if(f >= s) f=s;
        a = a->GetNext();
    }
    if (!(f >= 0.0f))
        f = 0.0f;
    if (f > 1.0)
        f = 0.0f;
    return f;
}

}
}   // namespace f4m_1403bc9d0

// @f4 0x1403bce20
// TESObjectCELL::IsPointInCellExterior   tesobjectcell.cpp:8438
namespace f4m_1403bce30 {
// Cell-grid coordinates of a map cell (4096 world units per cell).
// src: reasoned name (the grid PackCellBlockCoordinates in this unit uses)
struct CellGridCoordinates
{
    int32_t x;
    int32_t y;
};

// The object that tests a world position against a cell-grid coordinate pair.
struct CellCoordinateVolume
{
    uint64_t vtable;                  // +0x00
    uint64_t unk08;                   // +0x08
    uint32_t flags;                   // +0x10
    uint32_t unk14;                   // +0x14
    uint32_t unk18;                   // +0x18
    uint32_t unk1c;                   // +0x1c
    uint32_t unk20;                   // +0x20
    uint32_t unk24;                   // +0x24
    uint32_t unk28;                   // +0x28
    uint32_t unk2c;                   // +0x2c
    uint32_t unk30;                   // +0x30
    uint32_t unk34;                   // +0x34
    uint32_t unk38;                   // +0x38
    uint32_t unk3c;                   // +0x3c
    uint8_t byte40;                   // +0x40
    uint8_t unk41;                    // +0x41
    uint16_t unk42;                   // +0x42
    uint32_t unk44;                   // +0x44
    uint32_t unk48;                   // +0x48
    uint32_t unk4c;                   // +0x4c
    CellGridCoordinates* coordinates; // +0x50

    // src: reasoned name (the callers reject references outside the cell grid)
    bool ContainsPosition(const float* position);
};

// Rounds a value down to the nearest integer.
static inline int32_t FloorToInt(float value)
{
    float base = (float)(int32_t)value;
    if (value - base >= 0.0f)
        return (int32_t)base;
    return (int32_t)(base - 1.0f);
}

// True when the world position lies in the cell grid position the object records.
static __forceinline bool IsPositionInCellGrid(CellCoordinateVolume* self, const float* position)
{
    if (self->byte40 & 1)
        return false;

    unsigned char inRange = (unsigned char)(self->flags >> 13);
    if (inRange & 1)
        return true;

    int32_t cellX;
    int32_t cellY;
    CellGridCoordinates* coordinates = self->coordinates;
    if (coordinates != nullptr)
    {
        cellX = coordinates->x;
        cellY = coordinates->y;
    }
    else
    {
        cellX = cellY = 0;
    }

    if ((FloorToInt(position[0]) >> 12) != cellX)
        return false;
    return (FloorToInt(position[1]) >> 12) == cellY;
}

bool CellCoordinateVolume::ContainsPosition(const float* position)
{
    return IsPositionInCellGrid(this, position);
}
}   // namespace f4m_1403bce30

// @f4 0x1403bcec0
// TESObjectCELL::IsParentForm   tesobjectcell.cpp:11322
namespace f4m_1403bced0 {
// Always true (a trivial override).
bool TESObjectCELL_IsParentForm()
{
    return true;
}
}   // namespace f4m_1403bced0

// @f4 0x1403bced0
// TESObjectCELL::IsFormTypeChild   tesobjectcell.cpp:11331
namespace f4m_1403bcee0 {
// Whether a form type is one a cell holds as a child: the reference types (REFR to PHZD), LAND and NAVM.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Form types after CommonLibF4 TESForms.h (ENUM_FORM_ID).
enum ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR = 0x41,
    kPMIS = 0x42,
    kPARW = 0x43,
    kPGRE = 0x44,
    kPBEA = 0x45,
    kPFLA = 0x46,
    kPCON = 0x47,
    kPBAR = 0x48,
    kPHZD = 0x49,
    kWRLD = 0x4A,
    kLAND = 0x4B,
    kNAVM = 0x4C
};

// src: RTTI (TESObjectCELL)
class TESObjectCELL
{
public:
    virtual ~TESObjectCELL();
    bool TESObjectCELL_IsFormTypeChild(uint8_t formType);
};

bool TESObjectCELL::TESObjectCELL_IsFormTypeChild(uint8_t formType)
{
    switch (formType)
    {
    case kREFR:
    case kACHR:
    case kPMIS:
    case kPARW:
    case kPGRE:
    case kPBEA:
    case kPFLA:
    case kPCON:
    case kPBAR:
    case kPHZD:
    case kLAND:
    case kNAVM:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_1403bcee0

// @f4 0x1403bcef0
// TESObjectCELL::IsFormTypeCellChild   tesobjectcell.cpp:11340
namespace f4m_1403bcf00 {
// src: reasoned from TESWorldSpace::IsFormTypeChild and the cell record ranges.
bool IsCellChildFormType(unsigned char type)
{
    return (type >= 0x40 && type <= 0x49) || (type >= 0x4b && type <= 0x4c);
}
}   // namespace f4m_1403bcf00

// @f4 0x1403bcf10
// TESObjectCELL::IsFormCellChild   tesobjectcell.cpp:11294
namespace f4m_1403bcf20 {
// Maps the form type.  src: reasoned name
extern "C" int TESForm_GetFormTypeFromFormString(int aType);

// The form type of the base.  src: reasoned name
extern "C" int DAT_1436d6810;

// The object.  src: reasoned name
struct Self
{
    int m_i0;    // 0x00
    char pad004[8];
    int m_i0c;   // 0x0c
};

// Tests whether the object is one of the accepted forms.
// src: reasoned name
bool TESObjectCELL_IsFormCellChild(Self* self)
{
    if (self == NULL)
        return false;

    if (self->m_i0 == DAT_1436d6810)
    {
        int v = self->m_i0c;
        if (v == 6 || v == 8 || v == 9)
            return true;
        return false;
    }

    int t = TESForm_GetFormTypeFromFormString(self->m_i0);
    if ((unsigned char)(t - 0x40) <= 9 || (unsigned char)(t - 0x4b) <= 1)
        return true;

    return false;
}
}   // namespace f4m_1403bcf20

// @f4 0x1403bcf60
// TESObjectCELL::SetAltered   tesobjectcell.cpp:9991
namespace f4m_1403bcf70 {
struct Object;
class Type1_c8;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x2c];
	unsigned char u40;
	char pad41[0x87];
	Type1_c8* pc8;
};

class Type1_c8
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
	virtual unsigned int V41(unsigned char);
};

void TESForm_SetAltered();

unsigned int TESObjectCELL_SetAltered(Object* apThis)
{
	TESForm_SetAltered();
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xe) & 1))
	{
	if (((unsigned char)(v0 >> 1) & 1))
	{
	if (!(apThis->u40 & 1))
	{
	Type1_c8* v1 = apThis->pc8;
	if (v1)
	{
	return v1->V41(1);

	}
	}
	}
	}
	return v0 >> 0xe;
}
}   // namespace f4m_1403bcf70

// @f4 0x1403bd020
// TESObjectCELL::FindReferenceInFile   tesobjectcell.cpp:8995
namespace f4m_1403bd030 {
// addr: 0x1403bd030
// src: PC_PDB_2019 0x1403bd030
// src: public symbol name, PC_PDB_2019 0x1403bd030

// group record type tag
extern unsigned int DAT_1436d6dc8;
// child group record type tag
extern unsigned int DAT_1436d6810;

// FORM
struct FORM_1403bd030
{
    unsigned int type;
    unsigned int size;
    unsigned int flags;
    unsigned int id;
};

// TESFile
struct TESFile_1403bd030
{
    // NextForm
    bool TESFile_NextForm(bool abSkipIgnored);

    char pad000[0x29c];
    FORM_1403bd030 CurrentForm;
};

// TESObjectCELL::IsFormCellChild
bool TESObjectCELL_IsFormCellChild(FORM_1403bd030* apForm);

// TESObjectCELL::FindReferenceInFile
bool TESObjectCELL_FindReferenceInFile(TESFile_1403bd030* apFile, unsigned int aiRefID)
{
    if (!apFile) return false;
    FORM_1403bd030* pForm = &apFile->CurrentForm;
    if (pForm->type == DAT_1436d6dc8) {
        if (!apFile->TESFile_NextForm(true)) return false;
    } else if (pForm->type != DAT_1436d6810 || !TESObjectCELL_IsFormCellChild(pForm)) {
        return false;
    }
    if (pForm->type != DAT_1436d6810) return false;
    unsigned int uiRemaining = pForm->size - 0x18;
    bool bOk = apFile->TESFile_NextForm(true);
    if (!bOk) return false;
    aiRefID &= 0xffffff;
    bool bFound = false;
    unsigned int uiOffset = 0;
    FORM_1403bd030* pCur = &apFile->CurrentForm;
    do {
        if (uiOffset >= uiRemaining) break;
        if (pCur->type != DAT_1436d6810) {
            if ((apFile->CurrentForm.id & 0xffffff) == aiRefID) {
                bFound = true;
                break;
            }
            uiOffset += 0x18;
            uiOffset += pCur->size;
        } else {
            uiOffset += 0x18;
        }
        bOk = apFile->TESFile_NextForm(true);
        if (bOk) pCur = &apFile->CurrentForm;
    } while (bOk);
    if (!bOk) return false;
    return bFound;
}
}   // namespace f4m_1403bd030

// @f4 0x1403bd130
// TESObjectCELL::FindLandDataInFile   tesobjectcell.cpp:9074
namespace f4m_1403bd140 {
// src: PC_PDB_2019 0x1403bd140

class BSFile;
class TESBitArrayFile;
class TESObjectCELL;

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iForm;
    uint32_t iVersionControlID1;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

struct FORM_GROUP {
    uint32_t form;
    uint32_t iGroupSize;
    uint32_t iLabel;
    uint32_t iGroupType;
    uint32_t iVersionControlID1;
    uint32_t iVersionControlID2;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap {
public:
    uint64_t aTableData[6];
};

class TESFile {
public:
    ENUM_FORM_ID GetTESForm();
    bool NextForm(bool abSkipGroup);
    bool NextGroup();

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<uint32_t, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
    uint32_t m_filesize;
    uint32_t m_fileoffset;
    uint32_t m_formoffset;
    uint32_t m_chunkoffset;
    FORM m_saveform;
    uint32_t m_saveformoffset;
    uint32_t m_savechunkoffset;
    BSSimpleList<FORM_GROUP*> m_grouplist;
    bool bHasGroups;
    uint64_t m_FileInfo[4];
    uint32_t fileHeaderInfo[3];
    uint32_t m_Flags;
    BSSimpleList<char*> listMasters;
    BSSimpleList<void*> listMastersData;
    uint32_t iMasterCount;
    TESFile** m_pMasterPtrs;
    uint64_t DeletedFormTime;
    uint8_t cCompileIndex;
    uint16_t sSmallFileCompileIndex;
    uint64_t cCreatedBy[2];
    uint64_t cSummary[2];
    char* pDecompressedFormBuffer;
    uint32_t iDecompressedFormBufferSize;
    void* pReservedDecompressionBuffer;
    uint32_t iReservedDecompressionBufferSize;
    void* pInteriorCellOffsetData;
};

extern "C" {
    extern uint32_t DAT_1436d6810;
    extern uint32_t DAT_1436d6dc8;
}

class TESObjectCELL : public TESForm {
public:
    static bool IsFormCellChild(FORM* apForm);
    static bool FindLandDataInFile(TESFile* apFile);

private:
    static inline bool IsCellChildFormType(uint8_t acFormType) {
        switch (acFormType) {
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4B:
        case 0x4C:
            return true;
        default:
            return false;
        }
    }
};

// src: PC_PDB_2019 0x1403bd140
bool TESObjectCELL::FindLandDataInFile(TESFile* apFile) {
    if (!apFile) {
        return false;
    }

    FORM* pForm = &apFile->m_currentform;
    if (pForm->form != DAT_1436d6dc8) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (!apFile->NextForm(true)) {
        return false;
    }
    if (!IsFormCellChild(pForm)) {
        return false;
    }
    if (pForm->form != DAT_1436d6810) {
        return false;
    }

    FORM_GROUP* pGroup = reinterpret_cast<FORM_GROUP*>(pForm);
    if (pGroup->iGroupType == 8) {
        apFile->NextGroup();
        if (!IsFormCellChild(pForm)) {
            return false;
        }
    }
    if (pGroup->iGroupType != 9) {
        return false;
    }

    apFile->NextForm(true);
    bool bFound = false;
    while (IsCellChildFormType(static_cast<uint8_t>(apFile->GetTESForm()))) {
        if (apFile->GetTESForm() == static_cast<ENUM_FORM_ID>(0x4B)) {
            bFound = true;
            break;
        }
        apFile->NextForm(true);
    }
    return bFound;
}
}   // namespace f4m_1403bd140

// @f4 0x1403bd260
// TESObjectCELL::GetLootBag   tesobjectcell.cpp:9190
namespace f4m_1403bd270 {
// addr: 0x1403bd270
// src: PC_PDB_2019 0x1403bd270 (TESObjectCELL::GetLootBag)
// Under the cell's reference lock, walks the cell's references from the back and returns the
// first one whose base object is the loot bag container.

// src: modding community (NiRefObject)
class NiRefObject_1403bd270
{
public:
    virtual ~NiRefObject_1403bd270();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403bd270 : public NiRefObject_1403bd270
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESBoundObject_1403bd270;

// src: PC_PDB_2019 (OBJ_REFR, only the base object is used)
struct OBJ_REFR_1403bd270
{
    float fAngle[4];                    // 00
    float fLocation[4];                 // 10
    TESBoundObject_1403bd270* pObjectReference;   // 20
};

// src: PC_PDB_2019 (TESForm, 0x20 bytes; its fields are not used here)
class TESForm_1403bd270
{
public:
    virtual ~TESForm_1403bd270();

    void* pSourceFiles;         // 08
    unsigned int iFormFlags;    // 10
    unsigned int iFormID;       // 14
    unsigned short sFormFlags;  // 18
    unsigned char cFormType;    // 1a
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 0x20)
class TESObjectREFR_1403bd270 : public TESForm_1403bd270, public BSHandleRefObject_1403bd270
{
public:
    void* pEventSinks[(0xb8 - 0x30) / 8];   // 30 event sink and interface bases
    class TESObjectCELL_1403bd270* pParentCell;       // b8
    OBJ_REFR_1403bd270 data;                          // c0
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer_1403bd270
{
public:
    NiPointer_1403bd270(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->IncRefCount();
    }
    NiPointer_1403bd270(const NiPointer_1403bd270& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->IncRefCount();
    }
    ~NiPointer_1403bd270()
    {
        if (m_pObject)
            static_cast<BSHandleRefObject_1403bd270*>(m_pObject)->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTArray_1403bd270 : BSTArrayHeapAllocator, BSTArrayBase
{
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

// the loot bag container base object
extern TESBoundObject_1403bd270* pDefLootBag;

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL_1403bd270
{
public:
    TESObjectREFR_1403bd270* TESObjectCELL_GetLootBag() throw();

private:
    void CellRefLockLeave() { kSpinLock.Unlock(); }

    char formBase[0x70];                                 // 00 TESForm, TESFullName, cell data
    BSTArray_1403bd270<NiPointer_1403bd270<TESObjectREFR_1403bd270> > ReferencesA;     // 70
    char waterData[0xc0 - 0x88];                         // 88
    BSSpinLock kSpinLock;                                // c0
};

// src: PC_PDB_2019 (the out-of-line entry to the cell's reference lock)
void TESObjectCELL_CellRefLockEnter(TESObjectCELL_1403bd270* cell);

TESObjectREFR_1403bd270* TESObjectCELL_1403bd270::TESObjectCELL_GetLootBag() throw()
{
    TESObjectREFR_1403bd270* pLootBag = 0;
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR_1403bd270* pRef = ReferencesA[i].m_pObject;
        if (!pRef) continue;
        pRef->IncRefCount();
        if (pRef->data.pObjectReference == pDefLootBag) { pLootBag = pRef; pRef->DecRefCount(); break; }
        pRef->DecRefCount();
    }

    CellRefLockLeave();
    return pLootBag;
}
}   // namespace f4m_1403bd270

// @f4 0x1403bd4a0
// TESObjectCELL::FillLootBag   tesobjectcell.cpp:9251
namespace f4m_1403bd4b0 {
// TESObjectCELL::FillLootBag  // src: PC_PDB_2019 0x1403bd4b0

extern "C" unsigned __int64 pDefLootBag;

extern "C" {
    extern short ExtraDataList_GetCount(void* extraList);
    extern bool TESContainer_ContainerCanHoldType(uint8_t formType);
    extern void TESObjectCELL_CellRefLockEnter(void* cell);
    extern void TESObjectREFR_AddReferenceItem(void* bagRef, void* itemRef, int count);
    extern void TESObjectREFR_MarkAsPickedUp(void* itemRef);
}

struct BSHandleRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESBoundObject {
    char pad[0x1a];
    uint8_t cFormType;
    char pad2[0x139];
    uint32_t flags;
};

struct TESObjectREFR {
    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xc];
    BSHandleRefObject handleRefObject;
    char pad30[0xb0];
    TESBoundObject* pObjectReference;
    char padE8[0x18];
    void* spExtraList;
};

struct TESObjectCELL {
    char pad0[0x70];
    TESObjectREFR** references;
    char pad78[8];
    uint32_t referenceCount;
    char pad84[0x3c];
    BSSpinLock kSpinLock;

    void FillLootBag(TESObjectREFR* apBagRef);
};

void TESObjectCELL::FillLootBag(TESObjectREFR* apBagRef)
{
    if (apBagRef == nullptr)
        return;
    if (apBagRef->pObjectReference != (TESBoundObject*)pDefLootBag)
        return;

    TESObjectCELL_CellRefLockEnter(this);

    for (int index = (int)referenceCount - 1; index >= 0; --index) {
        TESObjectREFR* itemRef = references[index];
        if (itemRef != nullptr) {
            _InterlockedIncrement(&itemRef->handleRefObject.m_uiRefCount);

            uint32_t formFlags = itemRef->iFormFlags;
            uint8_t flagA = (uint8_t)(formFlags >> 5);
            uint8_t flagB = (uint8_t)(formFlags >> 0xb);
            if ((flagA & 1) == 0 && (flagB & 1) == 0) {
                TESBoundObject* object = itemRef->pObjectReference;
                int formType = object->cFormType;
                bool canHold;
                if (formType != 0x22) {
                    canHold = TESContainer_ContainerCanHoldType(formType);
                    if (!canHold)
                        goto release_ref;
                } else {
                    canHold = ((object->flags >> 1) & 1) != 0;
                    if (!canHold)
                        goto release_ref;
                }
                short count = ExtraDataList_GetCount(itemRef->spExtraList);
                TESObjectREFR_AddReferenceItem(apBagRef, itemRef, count);
                TESObjectREFR_MarkAsPickedUp(itemRef);
            }

        release_ref:
            BSHandleRefObject* handle = &itemRef->handleRefObject;
            if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                handle->DeleteThis();
        }
    }

    kSpinLock.Unlock();
}
}   // namespace f4m_1403bd4b0

// @f4 0x1403bd5d0
// TESObjectCELL::CheckNeedLootBag   tesobjectcell.cpp:9294
namespace f4m_1403bd5e0 {
// Always false (a trivial override).
bool TESObjectCELL_CheckNeedLootBag()
{
    return false;
}
}   // namespace f4m_1403bd5e0

// @f4 0x1403bd5e0
// TESObjectCELL::FindInFileFast   tesobjectcell.cpp:8469
namespace f4m_1403bd5f0 {
struct Object;
struct Type1_50;
struct Arg1;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x28];
	unsigned char u40;
	char pad41[0xf];
	Type1_50* p50;
	char pad58[0x70];
	unsigned __int64 uc8;
};

struct Type1_50
{
	unsigned int u0;
	unsigned int u4;
};

struct Arg1
{
	char pad00[0x2a8];
	unsigned int u2a8;
};

unsigned char TESFile_GetMaster(Arg1*);
unsigned int TESObjectCELL_GetInteriorOffset(Object*, Arg1*);
unsigned __int64 TESFile_SetOffset(Arg1*, unsigned int);
void TESWorldSpace_FindCellInFile(unsigned __int64, Arg1*, unsigned int, unsigned int);
unsigned int TESFile_GetTESForm(Arg1*);

unsigned char TESObjectCELL_FindInFileFast(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned char r0 = TESFile_GetMaster(apArg1);
	if ((unsigned char)r0)
	{
	if ((apThis->u40 & 1))
	{
	unsigned int r1 = TESObjectCELL_GetInteriorOffset(apThis, apArg1);
	unsigned __int64 v0;
	v0 = r1;
	if ((unsigned int)r1)
	{
	unsigned __int64 r2 = TESFile_SetOffset(apArg1, (unsigned int)r1);
	v0 = r2;
	}
	}
	else
	{
	unsigned __int64 v1 = apThis->uc8;
	if (v1)
	{
	Type1_50* v2 = apThis->p50;
	unsigned int v4;
	unsigned int v3;
	if (v2)
	{
	v3 = v2->u0;
	v4 = v2->u4;
	}
	else
	{
	v3 = 0;
	v4 = 0;
	}
	TESWorldSpace_FindCellInFile(v1, apArg1, v3, v4);
	}
	}
	unsigned int r4 = TESFile_GetTESForm(apArg1);
	if ((unsigned int)r4 == 0x3f)
	{
	unsigned int v5 = apThis->u14;
	if (apArg1->u2a8 == v5)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403bd5f0

// @f4 0x1403be450
// TESObjectCELL::GetHasTempData   tesobjectcell.cpp:9301
namespace f4m_1403be460 {
struct Flags
{
	char pad00[0x40];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool TESObjectCELL_GetHasTempData(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1403be460

// @f4 0x1403be460
// TESObjectCELL::SetHasTempData   tesobjectcell.cpp:9311
namespace f4m_1403be470 {
// An object with 16-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint16_t bits;

    void TESObjectCELL_SetHasTempData(bool on);
};

// Turns flag 0x10 on or off.
void Flags::TESObjectCELL_SetHasTempData(bool on)
{
    if (on)
        bits |= 0x10;
    else
        bits &= ~0x10;
}
}   // namespace f4m_1403be470

// @f4 0x1403be480
// TESObjectCELL::GetVisibilityFilename   tesobjectcell.cpp:8933
namespace f4m_1403be490 {
class TESFile;
class TESForm;
class TESObjectCELL;
int BSsprintf(char *, unsigned __int64, char const *, ...);
class TESForm {
public:
    TESFile * GetFile(int);
};
class TESObjectCELL {
public:
    void GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const;
};

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

// src: PC_PDB_2019 0x1403be490
void TESObjectCELL::GetVisibilityFilename(char * apOutBuffer, unsigned int auiBufferSize) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint32_t v2;

    if ((apOutBuffer != (char *)0x0) && (auiBufferSize != 0)) {
        v1 = ((uint8_t *)(((TESForm *)((uint8_t *)self))->GetFile(0)));
        if ((v1 != (uint8_t *)0x0) && (!bit_7(*(uint32_t *)(self + 0x10)))) {
            v2 = *(uint32_t *)(self + 0xe8);
            if (v2 == 0xffffffff) {
                v2 = *(uint32_t *)(self + 0x14);
            }
            BSsprintf(apOutBuffer, auiBufferSize, (char const *)("Data\\Vis\\%s\\%08X.uvd"), v1 + 0x70, v2 & 0xffffff);
            return;
        }
        *apOutBuffer = '\0';
    }
    return;
}
}   // namespace f4m_1403be490

// @f4 0x1403be520
// TESObjectCELL::QueueVisibilityData   tesobjectcell.cpp:8945
namespace f4m_1403be530 {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry_1403be530
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

int BSPrecomputedVisibility_BSVisDB_Request(const char* path, ResourceEntry_1403be530** entry, uint32_t flag);

class VisibilityOwner_1403be530 : public TESForm
{
public:
    void TESObjectCELL_QueueVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry_1403be530* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8
    uint16_t field_ec;                      // 0xEC
};

void VisibilityOwner_1403be530::TESObjectCELL_QueueVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0] && BSPrecomputedVisibility_BSVisDB_Request(path, &visibility, 1) != 1)
                return;
        }
        field_ec = 0;
    }
}
}   // namespace f4m_1403be530

// @f4 0x1403be5e0
// TESObjectCELL::LoadAndAttachVisibilityData   tesobjectcell.cpp:8961
namespace f4m_1403be5f0 {
class TESFile
{
public:
    char pad00[0x70];
    char filename[0x104];       // 0x70
};

class TESForm
{
public:
    TESFile* GetFile(int index);

    bool IsFlag80() const { return (flags >> 7) & 1; }

    void* vtable;               // 0x00
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Streamed resource entry; bits 28-30 of the flags are its state.
struct ResourceEntry_1403be5f0
{
    char pad00[0xC];
    volatile uint32_t flags;    // 0x0C: updated by the loader threads
    char pad10[0x20 - 0x10];
    void* data;                 // 0x20

    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

void BSPrecomputedVisibility_BSVisDB_Demand(const char* path, ResourceEntry_1403be5f0** entry);
void BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(void* manager, uint32_t formID, void** data);

extern void* DAT_1458d0aa8;

class VisibilityOwner_1403be5f0 : public TESForm
{
public:
    void TESObjectCELL_LoadAndAttachVisibilityData();

    char pad18[0xE0 - 0x18];
    ResourceEntry_1403be5f0* visibility;    // 0xE0
    uint32_t visibilityID;                  // 0xE8: -1 = use the form ID
};

// Requests the form's precomputed visibility file (Data\Vis\<plugin>\<id>.uvd) and registers it once loaded.
void VisibilityOwner_1403be5f0::TESObjectCELL_LoadAndAttachVisibilityData()
{
    if (!visibility || !visibility->IsLoaded())
    {
        TESFile* file = GetFile(0);
        if (file && !IsFlag80())
        {
            uint32_t id = visibilityID;
            if (id == 0xFFFFFFFF)
                id = formID;
            char path[0x104];
            FormatTextBuffer(path, sizeof(path), "Data\\Vis\\%s\\%08X.uvd", file->filename, id & 0xFFFFFF);
            if (path[0])
                BSPrecomputedVisibility_BSVisDB_Demand(path, &visibility);
        }
    }
    if (visibility && visibility->IsLoaded() && visibility->data)
        BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData(DAT_1458d0aa8, formID, &visibility->data);
}
}   // namespace f4m_1403be5f0

// @f4 0x1403be6f0
// TESObjectCELL::LoadedVisibleDistantRef   tesobjectcell.cpp:13975
namespace f4m_1403be700 {
struct Target_1403be700
{
    uint8_t  unk000[0x1b8];
    uint32_t unk1B8; // 0x1b8
};

struct Data_1403be700
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual Target_1403be700* GetTarget(); // slot 6

    uint8_t  unk008[0x100];
    uint64_t flags; // 0x108
};

struct Source_1403be700
{
    Data_1403be700* GetData() { return ((Data_1403be700* (*)(Source_1403be700*))(*(void***)this)[140])(this); }
};

struct Object_1403be700
{
    void TESObjectCELL_LoadedVisibleDistantRef(Source_1403be700* source);
};

void Object_1403be700::TESObjectCELL_LoadedVisibleDistantRef(Source_1403be700* source)
{
    Data_1403be700* data = source->GetData();
    if ((uint8_t)(data->flags >> 14) & 1)
    {
        Target_1403be700* target = data->GetTarget();
        if (target)
        {
            target->unk1B8 = 0;
        }
    }
}
}   // namespace f4m_1403be700

// @f4 0x1403be740
// TESObjectCELL::QReadyToHideLOD   tesobjectcell.cpp:13987
namespace f4m_1403be750 {
struct Object;
struct Type1_d0;

struct Object
{
	char pad00[0xd0];
	Type1_d0* pd0;
};

struct Type1_d0
{
	char pad00[0x1f8];
	unsigned __int64 u1f8;
	char pad200[0x10];
	unsigned int u210;
};

extern unsigned __int64 DAT_145b5b6d8;

unsigned char TESObjectCELL_QReadyToHideLOD(Object* apThis)
{
	Type1_d0* v0 = apThis->pd0;
	if (v0)
	{
	unsigned __int64 v1 = v0->u1f8;
	if (DAT_145b5b6d8 > v1)
	{
	if (v0->u210)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1403be750

// @f4 0x1403be910
// TESObjectCELL::GetLoadingTempData   tesobjectcell.cpp:9395
namespace f4m_1403be920 {
// Thread-local byte holding the cell's temporary loading data.  // src: PDB 1.10.155
extern __declspec(thread) unsigned char TESObjectCELL_bLoadingTempData;

// TESObjectCELL::GetLoadingTempData  // src: PDB 1.10.155
unsigned char TESObjectCELL_GetLoadingTempData()
{
    return TESObjectCELL_bLoadingTempData;
}
}   // namespace f4m_1403be920

// @f4 0x1403be940
// TESObjectCELL::SetLoadingTempData   tesobjectcell.cpp:9402
namespace f4m_1403be950 {
extern __declspec(thread) uint8_t TESObjectCELL_bLoadingTempData;
// src: reasoned — assigns the thread-local processing flag.
void SetThreadProcessingFlag(uint8_t value) { TESObjectCELL_bLoadingTempData = value; }
}   // namespace f4m_1403be950

// @f4 0x1403be970
// TESObjectCELL::RENDER_DATA::RENDER_DATA   tesobjectcell.cpp:12751
namespace f4m_1403be980 {
// src: reasoned name
struct Limits {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    int64_t last;
    uint32_t count;

    Limits* TESObjectCELL_RENDER_DATA_ctor();
};

// Starts with the default limits.
Limits* Limits::TESObjectCELL_RENDER_DATA_ctor()
{
    first = 1200;
    second = 800000;
    third = 100;
    fourth = 15;
    last = -1;
    count = 8;
    return this;
}
}   // namespace f4m_1403be980

// @f4 0x1403be9b0
// TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA   tesobjectcell.cpp:12762
namespace f4m_1403be9c0 {
void TESObjectCELL_DefaultRenderTestCallback();

class TESObjectCELL {
public:
    struct RENDER_DATA {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        int32_t unk0C;
        int64_t unk10;
        int32_t unk18;
        int32_t unk1C;

        RENDER_DATA()
            : unk00(0x4B0)
            , unk04(0xC3500)
            , unk08(0x64)
            , unk0C(0x0F)
            , unk10(-1)
            , unk18(8)
        {}
    };

    struct RENDER_TEST_DATA {
        RENDER_DATA Thresholds;
        void (*pFailureCallbackFunc)();
        void* pFailureCallbackData;

        RENDER_TEST_DATA();
    };
};

// src: PC_PDB_2019 0x1403be9c0
TESObjectCELL::RENDER_TEST_DATA::RENDER_TEST_DATA()
    : Thresholds()
    , pFailureCallbackFunc(&TESObjectCELL_DefaultRenderTestCallback)
    , pFailureCallbackData(0)
{}
}   // namespace f4m_1403be9c0

// @f4 0x1403bef20
// TESObjectCELL::RenderTestPos   tesobjectcell.cpp:12905
namespace f4m_1403bef30 {
namespace DirectX {
void XMScalarSinCos(float *sine, float *cosine, float radians);
}
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;

static inline void makeZRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 x = _mm_unpacklo_ps(c, s);
    _mm_store_ps(rot.m_pEntry[0].m_pt, x);
    _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX));
    _mm_store_ps(rot.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
}

static inline void makeXRotation(NiMatrix3 &rot, float angle) {
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    const __m128 &c = _mm_set_ss(cosAngle);
    const __m128 &s = _mm_set_ss(sinAngle);
    const __m128 &y = _mm_shuffle_ps(c, s, 0xc3);
    _mm_store_ps(rot.m_pEntry[0].m_pt, DirectX_g_XMIdentityR0);
    _mm_store_ps(rot.m_pEntry[1].m_pt, y);
    _mm_store_ps(rot.m_pEntry[2].m_pt, _mm_mul_ps(_mm_shuffle_ps(y, y, 0xd8), DirectX_g_XMNegateY));
}

static inline __m128 rotateRow(__m128 row, const __m128 &xAxis, const __m128 &yAxis, const __m128 &zAxis) {
    const __m128 &xLane = _mm_shuffle_ps(row, row, 0);
    const __m128 &yLane = _mm_shuffle_ps(row, row, 0x55);
    const __m128 &zLane = _mm_shuffle_ps(row, row, 0xaa);
    __m128 x = _mm_mul_ps(xLane, xAxis);
    __m128 y = _mm_mul_ps(yLane, yAxis);
    __m128 z = _mm_mul_ps(zLane, zAxis);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(src.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(src.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(src.m_pEntry[2].m_pt));
}

extern float DEG_TO_RAD;
class TESObjectCELL : public TESForm {
public:
  struct RENDER_TEST_DATA;
  static bool RenderTestPosRot(TESObjectCELL *, const NiPoint3 &,
                               const NiMatrix3 &, RENDER_TEST_DATA *);
  static bool RenderTestPos(TESObjectCELL *, const NiPoint3 &,
                            RENDER_TEST_DATA *);
};

// src: PC_PDB_2019 0x1403bef30
bool TESObjectCELL::RenderTestPos(TESObjectCELL *apCell,
                                  const NiPoint3 &aTestPos,
                                  RENDER_TEST_DATA *apTestData) {
  bool passed = true;
  int pitch = 45;
  for (size_t elevations = 3; elevations; --elevations) {
    float radiansPerDegree = DEG_TO_RAD;
    NiMatrix3 pitchRotation;
    const float &pitchRadians = -(pitch * radiansPerDegree);
    makeXRotation(pitchRotation, pitchRadians);
    pitch -= 45;

    int yaw = 0;
    size_t directions = 8;
    for (;;) {
      NiMatrix3 yawRotation;
      makeZRotation(yawRotation, -(yaw * radiansPerDegree));
      NiMatrix3 testrot;
      copyRotation(testrot, pitchRotation);

      yaw += 45;

      NiMatrix3 product;
      const __m128 xAxis = _mm_load_ps(yawRotation.m_pEntry[0].m_pt);
      const __m128 yAxis = _mm_load_ps(yawRotation.m_pEntry[1].m_pt);
      const __m128 zAxis = _mm_load_ps(yawRotation.m_pEntry[2].m_pt);
      _mm_store_ps(product.m_pEntry[0].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[0].m_pt), xAxis, yAxis, zAxis));
      _mm_store_ps(product.m_pEntry[1].m_pt,
                   rotateRow(_mm_load_ps(testrot.m_pEntry[1].m_pt), xAxis, yAxis, zAxis));
      {
        const __m128 row = _mm_load_ps(testrot.m_pEntry[2].m_pt);
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), xAxis);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), yAxis);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), zAxis);
        _mm_store_ps(product.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
      }
      copyRotation(testrot, product);

      if (!RenderTestPosRot(apCell, aTestPos, testrot, apTestData))
        passed = false;
      if (!--directions)
        break;
      radiansPerDegree = DEG_TO_RAD;
    }
  }
  return passed;
}
}   // namespace f4m_1403bef30

// @f4 0x1403bf420
// TESObjectCELL::DefaultRenderTestCallback   tesobjectcell.cpp:13024
namespace f4m_1403bf430 {
// Same code as 0x14019c020 (matched). Original name unknown.
void TESObjectCELL_SaveRenderFailureData();

void TESObjectCELL_DefaultRenderTestCallback(void)
{
    TESObjectCELL_SaveRenderFailureData();
    return;
}
}   // namespace f4m_1403bf430

// @f4 0x1403bf430
// TESObjectCELL::SaveRenderFailureData   tesobjectcell.cpp:13031
namespace f4m_1403bf440 {
struct ReportForm;
struct ReportFormMethods {
  void *baseMethods[58];
  const char *(*editorID)(ReportForm *);
};
struct ReportForm {
  ReportFormMethods *methods;
  char formHeader[12];
  unsigned formID;
  const char *name() { return methods->editorID(this); }
};
struct CellCoordinates {
  int x, y;
};
struct ReportCell : ReportForm {
  char cellHeader[0x40 - 0x18];
  unsigned char flags;
  char cellData[0x50 - 0x41];
  CellCoordinates *coords;
  char cellState[0xc8 - 0x58];
  ReportForm *world;
  bool interior() const { return (flags & 1) != 0; }
  ReportForm *worldspace() const { return interior() ? 0 : world; }
  int gridX() const { return !interior() && coords ? coords->x : 0; }
  int gridY() const { return !interior() && coords ? coords->y : 0; }
};
struct SceneReport {
  unsigned geometry, triangles, passes, lights;
  unsigned __int64 total;
  char timing[8];
  ReportCell *cell;
  float x, y, z;
  char cameraState[12];
  float orientation[3][3];
};
struct ReportFile;
struct ReportFileMethods {
  void (*destroy)(ReportFile *, unsigned);
  void *streamMethods[5];
  size_t (*write)(ReportFile *, const void *, size_t);
  void (*configure)(ReportFile *, unsigned, unsigned);
  void *ioMethod;
  void (*seek)(ReportFile *, int, int);
};
struct ReportFile {
  ReportFileMethods *methods;
  size_t position;
  void writeBytes(const char *data, size_t bytes) {
    position += methods->write(this, data, bytes);
  }
};
struct ReportHeap;
extern ReportHeap DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned etMemContextS;
extern ReportCell *pLastFailedCell;
extern unsigned NiFile_ms_iSeekSet;
extern float RAD_TO_DEG;
extern void BSSystemDir_MakeDir(const char *);
extern void BSSystemFile_DeleteFileA(const char *);
extern void MemoryManager_UpdateInitState(ReportHeap *, unsigned *);
extern void *MemoryManager_Allocate(ReportHeap *, size_t, unsigned, bool);
extern ReportFile *BSFile_ctor(void *, const char *, unsigned, unsigned,
                                 bool);
extern void NiMatrix3_ToEulerAnglesXYZ(const float (*)[3], float &, float &, float &);
extern int FormatTextBuffer(char *, size_t, const char *, ...);

static inline ReportFile *openReport(const char *path, unsigned mode) {
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
  void *memory = MemoryManager_Allocate(&DAT_1438cc980, 0x1b0, 0, false);
  return memory ? BSFile_ctor(memory, path, mode, 0x2800, false) : 0;
}

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  void restore() const { etMemContextS = previous; }
};
void TESObjectCELL_SaveRenderFailureData(SceneReport *report) {
  MemoryContext context(103);
  if (!report) {
    pLastFailedCell = 0;
  } else {
    BSSystemDir_MakeDir("RTF");
    char path[260], line[260];
    if (report->cell->interior())
      FormatTextBuffer(path, sizeof(path), "%sINT-%s.txt", ".\\RTF\\",
                       report->cell->name());
    else {
      ReportForm *world = report->cell->worldspace();
      int y = report->cell->gridY();
      int x = report->cell->gridX();
      FormatTextBuffer(path, sizeof(path), "%sEXT-%s-(%i, %i).txt", ".\\RTF\\",
                       world->name(), x, y);
    }
    ReportFile *file;
    if (pLastFailedCell != report->cell) {
      BSSystemFile_DeleteFileA(path);
      file = openReport(path, 1);
      file->methods->seek(file, 0, 0);
      file->methods->configure(file, 0, NiFile_ms_iSeekSet);
      FormatTextBuffer(line, sizeof(line),
                       "cell ID\tcamera pos\tcamera rot\tgeom count\ttri "
                       "count\tnew pass count\tactive lights\r\n");
      file->writeBytes(line, (unsigned)strlen(line));
      pLastFailedCell = report->cell;
    } else {
      file = openReport(path, 2);
      file->methods->seek(file, 0, 0);
    }
    float rx, ry, rz;
    NiMatrix3_ToEulerAnglesXYZ(report->orientation, rx, ry, rz);
    FormatTextBuffer(line, sizeof(line),
                     "(%08X)\t(%.2f, %.2f, %.2f)\t(%.2f, %.2f, "
                     "%.2f)\t%I64u\t%u\t%u\t%u\t%u\r\n",
                     report->cell->formID, report->x, report->y, report->z,
                     rx * RAD_TO_DEG, ry * RAD_TO_DEG, rz * RAD_TO_DEG,
                     report->total, report->geometry, report->triangles,
                     report->passes, report->lights);
    file->writeBytes(line, (unsigned)strlen(line));
    file->methods->destroy(file, 1);
  }
  context.restore();
}
}   // namespace f4m_1403bf440

// @f4 0x1403c0950
// TESObjectCELL::GetNorthRotation   tesobjectcell.cpp:11662
namespace f4m_1403c0960 {
struct FUN_1403c0960_Data;
float ExtraDataList_GetNorthRotation(FUN_1403c0960_Data* data);

struct FUN_1403c0960_Base
{
    uint8_t unk00[0x2b8];
    float   value; // 0x2b8
};

// Reasoned: the value from the data (0x48) when flag 0 (0x40) is set, else the base's value.
struct FUN_1403c0960_Object
{
    float TESObjectCELL_GetNorthRotation() const;

    uint8_t              unk00[0x40];
    uint8_t              flags; // 0x40
    uint8_t              unk41[7];
    FUN_1403c0960_Data*  data;  // 0x48
    uint8_t              unk50[0x78];
    FUN_1403c0960_Base*  base;  // 0xc8
};

float FUN_1403c0960_Object::TESObjectCELL_GetNorthRotation() const
{
    if (flags & 1)
        return ExtraDataList_GetNorthRotation(data);
    return base->value;
}
}   // namespace f4m_1403c0960

// @f4 0x1403c0980
// TESObjectCELL::CheckSaveGame   tesobjectcell.cpp:11539
namespace f4m_1403c0990 {
struct Obj {
    uint8_t unk00[0x48];
    void* p48;
};

#pragma pack(push, 1)
struct Arg {
    uint8_t unk00[0x1B];
    uint32_t flags;
};
#pragma pack(pop)

extern bool TESForm_CheckSaveGame(Obj* obj, Arg* arg);
extern void* ExtraDataList_GetSeenData(void* p48);

// src: reasoned from disassembly
bool TESObjectCELL_CheckSaveGame(Obj* obj, Arg* arg) {
    bool ok = TESForm_CheckSaveGame(obj, arg);
    if ((arg->flags & 0x80000000) != 0) {
        if (!ExtraDataList_GetSeenData(obj->p48)) {
            arg->flags &= 0x7fffffff;
        }
    }
    return ok;
}
}   // namespace f4m_1403c0990

// @f4 0x1403c09f0
// TESObjectCELL::SaveGame   tesobjectcell.cpp:11552
namespace f4m_1403c0a00 {
// src: PC_PDB_2019 0x1403c0a00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, slots, bases, layouts, the save helpers'
// layering)

class BGSLoadFormBuffer;
class SeenData;
class TESForm;

// src: PDB 1.10.155 (the four change flags this function tests, with their values)
enum CHANGE_TYPE
{
    CHANGE_CELL_FLAGS = 2,
    CHANGE_CELL_FULLNAME = 4,
    CHANGE_CELL_OWNERSHIP = 8,
    CHANGE_CELL_SEENDATA = 0x80000000
};

// src: PDB 1.10.155 (member, CheckFlags and its parameter)
class BGSChangeFlags
{
public:
    bool CheckFlags(int aiFlags) const { return (iFlags & aiFlags) != 0; }

    int iFlags;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (9 bytes, the change flags at 3)
struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x3];
    BGSChangeFlags iChangeFlags;
    uint8_t unknown007[0x2];
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here,
// SaveSimpleData, SaveString and SaveFormID, with their parameters); SaveData writes a value of its own size directly
// and hands any other size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own
// copies of them do (SaveData for unsigned short 0x140043f70, SaveSimpleData<unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, GetChangeFlags)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSChangeFlags GetChangeFlags() { return Header.iChangeFlags; }

private:
    BGSSaveLoadFormHeader Header;
};

// src: PDB 1.10.155 (the virtual destructor, slot 1, CheckSaveGame, SaveGame and LoadGame in slots 16 to 18; the size,
// 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (the virtual destructor and slots 1 to 8, GetFullName; the size, 0x10)
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual const char* GetFullName() const;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor, SaveGame in slot 1)
class SeenData
{
public:
    virtual ~SeenData();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PDB 1.10.155 (GetSeenData)
class ExtraDataList
{
public:
    SeenData* GetSeenData() const;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (bases, members, SaveGame, GetOwner; the size, 0xF0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    TESForm* GetOwner() const;

private:
    uint8_t unknown030[0x10];
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    uint8_t unknown044[0x4];
    BSTSmartPointer<ExtraDataList> spExtraList;
    uint8_t unknown050[0xA0];
};

// Saves the form, then each part of the cell whose change flag is set: its flags (only the ones a save keeps, mask
// 0x2264, with the game flags), what was seen of it, its full name and its owner. The metadata argument is unused by
// these writes and the game's code shows no value for it: written 0.
void TESObjectCELL::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FLAGS))
    {
        unsigned short stempCellFlags = (sCellFlags & 0x2264) | sCellGameFlags;
        apSaveGameBuffer->SaveData(&stempCellFlags, sizeof(stempCellFlags), 0);
    }
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_SEENDATA))
        spExtraList->GetSeenData()->SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_FULLNAME))
        apSaveGameBuffer->SaveString(GetFullName(), 0);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_CELL_OWNERSHIP))
        apSaveGameBuffer->SaveFormID(GetOwner(), 0);
}
}   // namespace f4m_1403c0a00

// @f4 0x1403c0ad0
// TESObjectCELL::LoadGame   tesobjectcell.cpp:11581
namespace f4m_1403c0ae0 {
extern unsigned int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern __declspec(thread) int32_t etMemContextS;  // .tls + 0x9c0: load marker

struct TESForm;
class BGSLoadFormBuffer
{
public:
    uint8_t unk00[0x40];
    uint32_t flags;  // iChangeFlags.iFlags  // src: PC_PDB_2019 0x1403c0ae0
};

struct SeenData
{
    virtual void Fn00() = 0;
    virtual void Fn08(BGSLoadFormBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadFormBuffer* buffer) = 0;
};

class TESObjectCELL
{
public:
    virtual void Fn00() = 0;
    virtual void Fn08() = 0;
    virtual void Fn10() = 0;
    virtual void Fn18() = 0;
    virtual void Fn20() = 0;
    virtual void Fn28() = 0;
    virtual void Fn30() = 0;
    virtual void Fn38() = 0;
    virtual void Fn40() = 0;
    virtual void Fn48() = 0;
    virtual void Fn50() = 0;
    virtual void Fn58() = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);  // src: PC_PDB_2019 0x1403c0ae0
    virtual void AddChange(uint32_t code) = 0;

    uint8_t unk08Bytes[0x20];
    uint8_t localizedString[0x18];
    uint16_t flags;
    uint16_t flags2;
    uint8_t unk44Bytes[4];
    void* extraData;
};

void TESForm_LoadGame(TESObjectCELL* cell, BGSLoadFormBuffer* buffer);  // TESForm::LoadGame
void MemoryManager_UpdateInitState(uint64_t* heap, unsigned int* state);  // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate
void* ExtraDataList_GetSeenData(void* extraData);  // ExtraDataList::GetSeenData
void ExtraDataList_SetSeenData(void* extraData, SeenData* seenData);  // ExtraDataList::SetSeenData
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t count);  // LoadDataEndian
SeenData* IntSeenData_ctor(void* object, char a, char b);  // IntSeenData::IntSeenData
SeenData* SeenData_ctor(void* object);  // SeenData::SeenData
char* BGSLoadGameBuffer_LoadStringA(BGSLoadFormBuffer* buffer, char* dest);  // LoadStringA
bool BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t& formId);  // LoadFormID
TESForm* TESForm_GetFormByNumericID(uint32_t formId);  // TESForm::GetFormByNumericID
void ExtraDataList_SetOwnership(void* extraData, TESForm* form, bool flag);  // SetOwnership
void BGSLocalizedString_SetString(void* localizedString, const char* text);  // BGSLocalizedString::SetString

static inline void EnsureMemory()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context) { previous = etMemContextS; etMemContextS = context; }
    void Leave() { etMemContextS = previous; }
};

void TESObjectCELL::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)  // src: PC_PDB_2019 0x1403c0ae0
{
    uintptr_t zero = 0;
    AllocationContextScope outer;
    outer.Enter(0x67);
    TESForm_LoadGame(this, apLoadGameBuffer);

    if (((uint8_t)(apLoadGameBuffer->flags >> 1) & 1) != 0)
    {
        uint16_t loadedFlags = static_cast<uint16_t>(zero);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &loadedFlags, 2, 2);
        flags &= 0xdd9b;
        flags |= static_cast<uint16_t>(loadedFlags & 0x2264);
        flags2 = static_cast<uint16_t>(loadedFlags & 0xdd9b);
    }

    if (apLoadGameBuffer->flags & 0x80000000)
    {
        SeenData* seen = static_cast<SeenData*>(ExtraDataList_GetSeenData(extraData));
        if (!seen)
        {
            if (flags & 1)
            {
                EnsureMemory();
                void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, false);
                seen = memory ? IntSeenData_ctor(memory, 0, 0) : reinterpret_cast<SeenData*>(zero);
            }
            else
            {
                EnsureMemory();
                void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x28, 0, false);
                seen = memory ? SeenData_ctor(memory) : reinterpret_cast<SeenData*>(zero);
            }
            ExtraDataList_SetSeenData(extraData, seen);
        }
        seen->LoadGame(apLoadGameBuffer);
    }

    char text[0x110];
    if (((uint8_t)(apLoadGameBuffer->flags >> 2) & 1) != 0)
    {
        BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, text);
        AllocationContextScope inner;
        inner.Enter(0x62);
        BGSLocalizedString_SetString(&localizedString, text);
        inner.Leave();
    }

    if (((uint8_t)(apLoadGameBuffer->flags >> 3) & 1) != 0)
    {
        uint32_t formId = static_cast<uint32_t>(zero);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, formId);
        TESForm* form = TESForm_GetFormByNumericID(formId);
        ExtraDataList_SetOwnership(extraData, form, false);
        AddChange(8);
    }

    outer.Leave();
}
}   // namespace f4m_1403c0ae0

// @f4 0x1403c0dc0
// TESObjectCELL::ClearPersistentRef3D   tesobjectcell.cpp:11645
namespace f4m_1403c0dd0 {
// addr: 0x1403c0dd0
// src: PC_PDB_2019 0x1403c0dd0 (TESObjectCELL::ClearPersistentRef3D)

// The engine thread keeps its allocation context in a slot of its TLS block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS;

// Sets the thread allocation context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope_1403c0dd0
{
public:
    explicit ThreadMemoryContextScope_1403c0dd0(unsigned int aContext)
        : m_savedContext(etMemContextS) { etMemContextS = aContext; }
    void Leave() { etMemContextS = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// src: modding community (NiRefObject)
class NiRefObject_1403c0dd0
{
public:
    virtual ~NiRefObject_1403c0dd0();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403c0dd0 : public NiRefObject_1403c0dd0
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced to the vtable size this function needs)
class TESForm_1403c0dd0
{
public:
    virtual ~TESForm_1403c0dd0();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void ClearPersistent3D(unsigned int aValue, bool aFlag);

    char pad[0x20 - sizeof(void*)];
};

// src: PC_PDB_2019 (TESObjectREFR: the handle-ref base starts at 0x20)
class TESObjectREFR_1403c0dd0 : public TESForm_1403c0dd0, public BSHandleRefObject_1403c0dd0
{
};

// The reference smart pointer is just the object pointer in the cell array.
struct NiPointer_1403c0dd0
{
    TESObjectREFR_1403c0dd0* m_pObject;
};

struct RefArray_1403c0dd0 : BSTArrayHeapAllocator, BSTArrayBase
{
    NiPointer_1403c0dd0& operator[](uint32_t i) const
    { return ((NiPointer_1403c0dd0*)data)[i]; }
};

// src: PC_PDB_2019 (the form compared before the virtual call)
extern TESObjectREFR_1403c0dd0* TESObjectREFR_pPlayerRefr;
bool TESObjectREFR_GetRefPersists(TESObjectREFR_1403c0dd0* apRef);
class TESObjectCELL_1403c0dd0;
void TESObjectCELL_CellRefLockEnter(TESObjectCELL_1403c0dd0* apCell);

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL_1403c0dd0
{
public:
    void TESObjectCELL_ClearPersistentRef3D();

private:
    char formBase[0x70];                                  // 00
    RefArray_1403c0dd0 ReferencesA;                       // 70
    char waterData[0xc0 - 0x88];                          // 88
    BSSpinLock kSpinLock;                                 // c0
};

void TESObjectCELL_1403c0dd0::TESObjectCELL_ClearPersistentRef3D()
{
    ThreadMemoryContextScope_1403c0dd0 contextScope(0x67);
    TESObjectCELL_CellRefLockEnter(this);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR_1403c0dd0* pRef = ReferencesA[i].m_pObject;
        if (!pRef)
            continue;
        pRef->IncRefCount();
        if (pRef != TESObjectREFR_pPlayerRefr && TESObjectREFR_GetRefPersists(pRef))
            pRef->ClearPersistent3D(0, true);
        pRef->DecRefCount();
    }
    kSpinLock.Unlock();
    contextScope.Leave();
}
}   // namespace f4m_1403c0dd0

// @f4 0x1403c10a0
// TESObjectCELL::ClearSeenData   tesobjectcell.cpp:11703
namespace f4m_1403c10b0 {
class Object;

class Object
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
	virtual void V14(unsigned int);
	char pad08[0x3a];
	unsigned short u42;
	char pad44[0x4];
	unsigned __int64 u48;
};

void ExtraDataList_SetSeenData(unsigned __int64, unsigned int);

void TESObjectCELL_ClearSeenData(Object* apThis)
{
	ExtraDataList_SetSeenData(apThis->u48, 0);
	apThis->u42 = apThis->u42 & 0xfffe;
	apThis->V14(0x80000000);
}
}   // namespace f4m_1403c10b0

// @f4 0x1403c1b10
// TESObjectCELL::GetSeenValue   tesobjectcell.cpp:11932
namespace f4m_1403c1b20 {
struct Point { float x, y, z; };
struct VisibilityMask;
struct Grid;
struct CellTable;
struct ExtraData;
struct World {
    char worldState[0x58];
    Grid* grid;
};
struct Cell {
    char formData[0x40];
    unsigned char flags;
    ExtraData* extra;
};
extern World* tes_f;
extern CellTable* TES_GetWorldSpace(World*);
extern VisibilityMask* TESObjectCELL_GetIntSeenSection(Grid*, unsigned char, unsigned char, bool);
extern void SeenData_GetPosForCoord(const Point*, bool, unsigned*, unsigned*);
extern Cell* TESWorldSpace_GetCellFromKey(CellTable*, unsigned);
extern VisibilityMask* ExtraDataList_GetSeenData(ExtraData*);
extern bool SeenData_IsSeenBitTrue(VisibilityMask*, unsigned, unsigned);

static inline int CellCoordinate(float value) {
    float whole = static_cast<float>(static_cast<int>(value));
    if (!(value - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<int>(whole) >> 12;
}
unsigned TESObjectCELL_GetSeenValue(const Point* position) {
    unsigned count = 0;
    Grid* grid = tes_f->grid;
    if (grid) {
        int cellX = (static_cast<int>(position->x) - 2048) >> 12;
        int cellY = (static_cast<int>(position->y) - 2048) >> 12;
        unsigned x = 0, y = 0;
        SeenData_GetPosForCoord(position, true, &x, &y);
        VisibilityMask* centerMask = TESObjectCELL_GetIntSeenSection(grid, cellX, cellY, false);
        if (centerMask && SeenData_IsSeenBitTrue(centerMask, x, y))
            ++count;
        VisibilityMask* northMask = 0;
        bool crossesNorth = false;
        if (y == 15) {
            crossesNorth = true;
            northMask = TESObjectCELL_GetIntSeenSection(grid, cellX, cellY + 1, false);
            if (northMask && SeenData_IsSeenBitTrue(northMask, x, 0))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x, y + 1))
            ++count;
        VisibilityMask* eastMask = 0;
        bool crossesEast = false;
        if (x == 15) {
            crossesEast = true;
            eastMask = TESObjectCELL_GetIntSeenSection(grid, cellX + 1, cellY, false);
            if (eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y))
            ++count;
        if (crossesNorth) {
            if (crossesEast) {
                VisibilityMask* cornerMask = TESObjectCELL_GetIntSeenSection(grid, cellX + 1, cellY + 1, false);
                if (cornerMask && SeenData_IsSeenBitTrue(cornerMask, 0, 0))
                    ++count;
            } else if (northMask && SeenData_IsSeenBitTrue(northMask, x + 1, 0))
                ++count;
        } else if (crossesEast) {
            if (eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y + 1))
                ++count;
        } else if (centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y + 1))
            ++count;
    } else {
        CellTable* table = TES_GetWorldSpace(tes_f);
        if (table) {
            int cellX = CellCoordinate(position->x);
            int cellY = CellCoordinate(position->y);
            unsigned x = 0, y = 0;
            SeenData_GetPosForCoord(position, false, &x, &y);
            unsigned column = static_cast<unsigned>(static_cast<short>(cellX)) << 16;
            unsigned row = static_cast<unsigned short>(cellY);
            Cell* centerCell = TESWorldSpace_GetCellFromKey(table, (column | row));
            VisibilityMask* centerMask = centerCell ? ExtraDataList_GetSeenData(centerCell->extra) : 0;
            if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* northMask = 0;
            Cell* northCell = 0;
            bool crossesNorth = false;
            if (y == 15) {
                crossesNorth = true;
                northCell = TESWorldSpace_GetCellFromKey(table, (column | static_cast<unsigned short>(cellY + 1)));
                northMask = northCell ? ExtraDataList_GetSeenData(northCell->extra) : 0;
                if ((northMask && SeenData_IsSeenBitTrue(northMask, x, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            VisibilityMask* eastMask = 0;
            Cell* eastCell = 0;
            bool crossesEast = false;
            if (x == 15) {
                crossesEast = true;
                eastCell = TESWorldSpace_GetCellFromKey(table, ((column + 0x10000u) | row));
                eastMask = eastCell ? ExtraDataList_GetSeenData(eastCell->extra) : 0;
                if ((eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y)) || (centerCell && (centerCell->flags & 1)))
                ++count;
            if (crossesNorth) {
                if (crossesEast) {
                    Cell* cornerCell = TESWorldSpace_GetCellFromKey(table, ((column + 0x10000u) | static_cast<unsigned short>(cellY + 1)));
                    VisibilityMask* cornerMask = cornerCell ? ExtraDataList_GetSeenData(cornerCell->extra) : 0;
                    if ((cornerMask && SeenData_IsSeenBitTrue(cornerMask, 0, 0)) || (cornerCell && (cornerCell->flags & 1)))
                        ++count;
                } else if ((northMask && SeenData_IsSeenBitTrue(northMask, x + 1, 0)) || (northCell && (northCell->flags & 1)))
                    ++count;
            } else if (crossesEast) {
                if ((eastMask && SeenData_IsSeenBitTrue(eastMask, 0, y + 1)) || (eastCell && (eastCell->flags & 1)))
                    ++count;
            } else if ((centerMask && SeenData_IsSeenBitTrue(centerMask, x + 1, y + 1)) || (centerCell && (centerCell->flags & 1)))
                ++count;
        }
    }
    return count;
}
}   // namespace f4m_1403c1b20

// @f4 0x1403c1fe0
// TESObjectCELL::IsRefListLocked   tesobjectcell.cpp:12144
namespace f4m_1403c1ff0 {
// Reasoned: whether the count at 0xc4 is nonzero.
struct FUN_1403c1ff0_Object
{
    bool TESObjectCELL_IsRefListLocked() const;

    uint8_t  unk00[0xc4];
    volatile uint32_t count; // 0xc4, updated by other threads
};

bool FUN_1403c1ff0_Object::TESObjectCELL_IsRefListLocked() const
{
    return count != 0;
}
}   // namespace f4m_1403c1ff0

// @f4 0x1403c2000
// TESObjectCELL::UpdateAllRefsLoaded   tesobjectcell.cpp:9529
namespace f4m_1403c2010 {
void TESObjectREFR_Events_SendCellFullyLoaded();
void TESObjectREFR_Events_SendCellReadyToApplyDecals(uint64_t);

void TESObjectCELL_UpdateAllRefsLoaded(int64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)(argument1 + 0xd0);

  if ((value1 != 0) && ((*(char *)(value1 + 0x215) == '\0' || (*(char *)(value1 + 0x214) != '\0')))) {

    if ((*(int *)(value1 + 0x204) == 0) &&

       (((*(int *)(value1 + 0x200) == 0 && (*(int *)(value1 + 0x210) != 0)) &&

        (*(int *)(value1 + 0x20c) == 0)))) {

      if (*(char *)(value1 + 0x215) == '\0') {

        TESObjectREFR_Events_SendCellFullyLoaded();

      }

      if (*(char *)(*(int64_t *)(argument1 + 0xd0) + 0x214) != '\0') {

        TESObjectREFR_Events_SendCellReadyToApplyDecals((uint64_t)(argument1));

      }

      *(uint8_t *)(*(int64_t *)(argument1 + 0xd0) + 0x215) = 1;

      *(uint8_t *)(*(int64_t *)(argument1 + 0xd0) + 0x214) = 0;

      return;

    }

    if (*(int *)(value1 + 0x20c) != 0) {

      *(int *)(value1 + 0x20c) = *(int *)(value1 + 0x20c) + -1;

    }

  }

  return;

}
}   // namespace f4m_1403c2010

// @f4 0x1403c20e0
// TESObjectCELL::SetAllRefsLoaded   tesobjectcell.cpp:9566
namespace f4m_1403c20f0 {
// A loaded-cell record: flags byte at 0x215 marks the cell's references as fully loaded.
struct CellLoadedData
{
    char pad00[0x215];
    bool bRefsFullyLoaded; // src: reasoned name (set once every reference has loaded)
};

struct TESObjectCELL
{
    char pad00[0xd0];
    CellLoadedData* pLoadedData;
};

// src: reasoned name (marks every reference of a cell as loaded)
void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* pCell)
{
    CellLoadedData* pLoadedData = pCell->pLoadedData;
    if (pLoadedData != NULL)
        pLoadedData->bRefsFullyLoaded = true;
}
}   // namespace f4m_1403c20f0

// @f4 0x1403c2100
// TESObjectCELL::GetQueuedRefCount   tesobjectcell.cpp:9573
namespace f4m_1403c2110 {
struct FUN_1403c2110_Struct {
    uint8_t unk00[0xd0];
    void* unk0d0;
};

struct TargetStruct {
    uint8_t unk00[0x204];
    uint32_t unk204;
};

extern "C" uint32_t TESObjectCELL_GetQueuedRefCount(FUN_1403c2110_Struct* self)
{
    void* target = self->unk0d0;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk204;
    }

    return 0;
}
}   // namespace f4m_1403c2110

// @f4 0x1403c2120
// TESObjectCELL::ClearQueuedRefCount   tesobjectcell.cpp:9576
namespace f4m_1403c2130 {
// The part's setting at +0x204.  src: reasoned name
struct Part {
    char unknown000[0x204];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void TESObjectCELL_ClearQueuedRefCount();
};

// Sets the part's setting to 0, if there is a part.
void Owner::TESObjectCELL_ClearQueuedRefCount()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_1403c2130

// @f4 0x1403c2140
// TESObjectCELL::IncQueuedRefCount   tesobjectcell.cpp:9579
namespace f4m_1403c2150 {
struct FUN_1403c2150_Shared
{
    uint8_t       unk000[0x204];
    volatile long counter; // 0x204
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct FUN_1403c2150_Owner
{
    void TESObjectCELL_IncQueuedRefCount();

    uint8_t         unk00[0xd0];
    FUN_1403c2150_Shared* shared; // 0xd0
};

void FUN_1403c2150_Owner::TESObjectCELL_IncQueuedRefCount()
{
    _InterlockedIncrement(&shared->counter);
}
}   // namespace f4m_1403c2150

// @f4 0x1403c2160
// TESObjectCELL::DecQueuedRefCount   tesobjectcell.cpp:9582
namespace f4m_1403c2170 {
// Shared runtime data with a use counter at 0x204.
struct SharedRuntime
{
    uint8_t headerData[0x204];
    long useCount;  // 0x204
};

// Object holding the shared runtime data.
struct RuntimeUser
{
    uint8_t headerData[0xd0];
    SharedRuntime* runtime;  // 0xd0

    void TESObjectCELL_DecQueuedRefCount();
};

// Drops one use of the shared data, clamping the counter at zero.
void RuntimeUser::TESObjectCELL_DecQueuedRefCount()
{
    if (runtime)
    {
        _InterlockedDecrement(&runtime->useCount);
        if (runtime->useCount < 0)
            runtime->useCount = 0;
    }
}
}   // namespace f4m_1403c2170

// @f4 0x1403c21a0
// TESObjectCELL::GetCriticalQueuedRefCount   tesobjectcell.cpp:9656
namespace f4m_1403c21b0 {
struct FUN_1403c21b0_Struct {
    uint8_t unk00[0xd0];
    void* unk0d0;
};

struct DataStruct {
    uint8_t unk00[0x200];
    uint32_t unk200;
};

extern "C" uint32_t TESObjectCELL_GetCriticalQueuedRefCount(FUN_1403c21b0_Struct* self)
{
    void* data = self->unk0d0;

    if (data != nullptr)
    {
        DataStruct* d = (DataStruct*)data;
        return d->unk200;
    }

    return 0;
}
}   // namespace f4m_1403c21b0

// @f4 0x1403c21c0
// TESObjectCELL::ClearCriticalQueuedRefCount   tesobjectcell.cpp:9658
namespace f4m_1403c21d0 {
// The part's setting at +0x200.  src: reasoned name
struct Part {
    char unknown000[0x200];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void TESObjectCELL_ClearCriticalQueuedRefCount();
};

// Sets the part's setting to 0, if there is a part.
void Owner::TESObjectCELL_ClearCriticalQueuedRefCount()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_1403c21d0

// @f4 0x1403c21e0
// TESObjectCELL::IncCriticalQueuedRefCount   tesobjectcell.cpp:9660
namespace f4m_1403c21f0 {
struct FUN_1403c21f0_Shared
{
    uint8_t       unk000[0x200];
    volatile long counter; // 0x200
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct FUN_1403c21f0_Owner
{
    void TESObjectCELL_IncCriticalQueuedRefCount();

    uint8_t         unk00[0xd0];
    FUN_1403c21f0_Shared* shared; // 0xd0
};

void FUN_1403c21f0_Owner::TESObjectCELL_IncCriticalQueuedRefCount()
{
    _InterlockedIncrement(&shared->counter);
}
}   // namespace f4m_1403c21f0

// @f4 0x1403c2200
// TESObjectCELL::DecCriticalQueuedRefCount   tesobjectcell.cpp:9662
namespace f4m_1403c2210 {
// Shared state whose use count sits at 0x200.
struct SharedState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    long useCount;
};

struct StateOwner {
    void TESObjectCELL_DecCriticalQueuedRefCount();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    SharedState* state;
};

// Drops one use of the shared state, never letting the count go below zero.
void StateOwner::TESObjectCELL_DecCriticalQueuedRefCount()
{
    if (state) {
        _InterlockedDecrement(&state->useCount);
        if (state->useCount < 0) {
            state->useCount = 0;
        }
    }
}
}   // namespace f4m_1403c2210

// @f4 0x1403c2240
// TESObjectCELL::GetQueuedDistantRefCount   tesobjectcell.cpp:9593
namespace f4m_1403c2250 {
struct FUN_1403c2250_Struct {
    uint8_t unk00[0xd0];
    void* unk_d0;
};

struct TargetStruct {
    uint8_t unk00[0x208];
    uint32_t unk208;
};

extern "C" uint32_t TESObjectCELL_GetQueuedDistantRefCount(FUN_1403c2250_Struct* self)
{
    void* target = self->unk_d0;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk208;
    }

    return 0;
}
}   // namespace f4m_1403c2250

// @f4 0x1403c2260
// TESObjectCELL::ClearQueuedDistantRefCount   tesobjectcell.cpp:9597
namespace f4m_1403c2270 {
struct Inner_1403c2270
{
    char pad00[0x208];
    uint32_t value;             // 0x208
};

class Owner_1403c2270
{
public:
    void TESObjectCELL_ClearQueuedDistantRefCount();

    char pad00[0xD0];
    Inner_1403c2270* inner;     // 0xD0
};

void Owner_1403c2270::TESObjectCELL_ClearQueuedDistantRefCount()
{
    if (inner)
        inner->value = 0;
}
}   // namespace f4m_1403c2270

// @f4 0x1403c2280
// TESObjectCELL::IncQueuedDistantRefCount   tesobjectcell.cpp:9602
namespace f4m_1403c2290 {
// Follows the chain of objects that defer to a parent (flag bit 13 of +0x10): each step looks the parent up in the
// object's parent list (+0xc8, none when bit 0 of +0x40 is set) by the key at +0xd0 of the argument (TESWorldSpace_GetCellFromWorldCoord);
// the walk stops silently if a step fails or isn't of type 8 (+0x44). The final object's data (+0xd0) gets its
// counter (+0x208) bumped and its slot (+0x1f8) reset. Real names unknown.

struct Data1403c2290
{
    char unk000[0x1f8];
    uint64_t slot;         // 1f8
    char unk200[0x208 - 0x200];
    volatile long counter; // 208
};

struct ParentList1403c2290;

struct Object1403c2290
{
    bool DefersToParent() const { return (flags >> 13) & 1; }
    void Touch();

    char unk00[0x10];
    uint32_t flags;               // 10
    char unk14[0x40 - 0x14];
    uint8_t listFlags;            // 40
    char unk41[0x44 - 0x41];
    uint8_t type;                 // 44
    char unk45[0xc8 - 0x45];
    ParentList1403c2290* parents; // c8
    Data1403c2290* data;          // d0
};

Object1403c2290* TESWorldSpace_GetCellFromWorldCoord(ParentList1403c2290* parents, void* key);

struct Argument1403c2290
{
    char unk00[0xd0];
    char key[8];   // d0
};

void Touch1403c2290(Object1403c2290* object, Argument1403c2290* argument)
{
    while (object->DefersToParent()) {
        object = TESWorldSpace_GetCellFromWorldCoord((object->listFlags & 1) ? 0 : object->parents, argument->key);
        if (!object || object->type != 8)
            return;
    }
    _InterlockedIncrement(&object->data->counter);
    object->data->slot = 0xffffffff;
}
}   // namespace f4m_1403c2290

// @f4 0x1403c2300
// TESObjectCELL::DecQueuedDistantRefCount   tesobjectcell.cpp:9625
namespace f4m_1403c2310 {
// What a node counts its activity on.
struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t deadline;
    uint64_t unk200;
    long activeCount;
};

struct Node {
    bool IsActive() const throw() { return (flags >> 13) & 1; }

    void TESObjectCELL_DecQueuedDistantRefCount(Node* other) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t detached;
    uint8_t unk41;
    uint16_t unk42;
    uint8_t kind;
    uint8_t unk45;
    uint16_t unk46;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Node* parent;
    Owner* owner;
};

Node* TESWorldSpace_GetCellFromWorldCoord(Node* parent, Owner** owner) throw();

extern float BSFadeNode_fFadeInTime;
extern const float DAT_142c54438;
extern uint64_t DAT_145b5b6d8;

// Walks up through active nodes to the first one that stops being active, then counts one activity off its owner.
void Node::TESObjectCELL_DecQueuedDistantRefCount(Node* other) throw()
{
    Node* node = this;
    while (node->owner) {
        if (node->IsActive()) {
            Node* parent = (node->detached & 1) ? 0 : node->parent;
            node = TESWorldSpace_GetCellFromWorldCoord(parent, &other->owner);
            if (!node || node->kind != 8) {
                return;
            }
        } else {
            _InterlockedDecrement(&node->owner->activeCount);
            if (node->owner->activeCount < 0) {
                node->owner->activeCount = 0;
            }
            if (node->owner->activeCount == 0) {
                node->owner->deadline = static_cast<uint32_t>(DAT_142c54438 * BSFadeNode_fFadeInTime) + DAT_145b5b6d8;
            }
            return;
        }
    }
}
}   // namespace f4m_1403c2310

// @f4 0x1403c2720
// TESObjectCELL::CullChildrenOfMultibounds   tesobjectcell.cpp:12621
namespace f4m_1403c2730 {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155

struct NiNode;

// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >  // src: PDB 1.10.155
struct NiNodeChildrenArray
{
    void* m_vftable;            // 0x00
    NiNode** m_pBase;           // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiAVObject vtable prefix  // src: CommonLibF4
struct NiAVObject
{
    virtual ~NiAVObject();                     // 0x00
    virtual void DeleteThis();                 // 0x08
    virtual const void* GetRTTI() const;       // 0x10
    virtual const NiNode* IsNodeConst() const; // 0x18  IsNode() const
    virtual NiNode* IsNode();                  // 0x20
};

// NiNode  // src: PDB 1.10.155
struct NiNode : NiAVObject
{
    unsigned char m_pad00[0x118];    // 0x00 .. 0x11F
    NiNodeChildrenArray m_kChildren; // 0x120  // src: PDB 1.10.155
};

// BSHandleRefObject : NiRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject(); // 0x00
    virtual void DeleteThis();    // 0x08
    unsigned int m_uiRefCount;    // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

// LOADED_CELL_DATA  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    unsigned char m_pad00[0x1c0];
    NiNode* spCell3D; // 0x1c0  // src: PDB 1.10.155
};

// TESObjectCELL  // src: PDB 1.10.155
struct TESObjectCELL
{
    unsigned char m_pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData; // 0xd0  // src: PDB 1.10.155
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

// BSPortalGraph  // src: PDB 1.10.155
struct BSPortalGraph
{
    unsigned char m_pad00[0x58];
    AlwaysRenderChildrenArray m_kAlwaysRenderChildren; // 0x58  // src: PDB 1.10.155
};

// ShadowSceneNode  // src: PDB 1.10.155
struct ShadowSceneNode
{
    unsigned char m_pad00[0x238];
    BSPortalGraph* pBSPortalGraph; // 0x238  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

void lambda_4406c6e1_op_call(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
void NiNode_ForEachChild(NiNode* apNode, CullChildFunctor* apFunctor);        // NiNode::ForEachChild<...>
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

extern ShadowSceneNode* BSShaderManager_St; // BSShaderManager::St.pShadowSceneNode[0]  // src: PDB 1.10.155

void TESObjectCELL_CullChildrenOfMultibounds(TESObjectCELL* apCell, bool abCull, CELL_CULL_NODE aeAsProxyForNode)
{
    ShowHideRefFunctor fnShowHideRef;
    fnShowHideRef.aeAsProxyForNode = &aeAsProxyForNode;
    fnShowHideRef.abCull = &abCull;

    LOADED_CELL_DATA* pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 7 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pMultiBound = pCell3D->m_kChildren.m_pBase[7];
            if (pMultiBound != nullptr) {
                for (unsigned int i = 0; i < pMultiBound->m_kChildren.m_usSize; ++i) {
                    NiNode* pRoom = pMultiBound->m_kChildren.m_pBase[i];
                    if (pRoom != nullptr) {
                        for (unsigned int j = 0; j < pRoom->m_kChildren.m_usSize; ++j) {
                            NiNode* pChild = pRoom->m_kChildren.m_pBase[j];
                            if (pChild != nullptr) {
                                TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(pChild);
                                if (pRef != nullptr) {
                                    pRef->BSHandleRefObject.IncRefCount();
                                    lambda_4406c6e1_op_call(&fnShowHideRef, pRef);
                                    pRef->BSHandleRefObject.DecRefCount();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 6 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pNode = pCell3D->m_kChildren.m_pBase[6];
            if (pNode != nullptr && pNode->m_kChildren.m_usESize != 0 && pNode->m_kChildren.m_usSize > 0) {
                NiAVObject* pFirstChild = pNode->m_kChildren.m_pBase[0];
                if (pFirstChild != nullptr) {
                    NiNode* pFirstNode = pFirstChild->IsNode();
                    if (pFirstNode != nullptr) {
                        CullChildFunctor aFunctor;
                        aFunctor.fnShowHideRef = &fnShowHideRef;
                        NiNode_ForEachChild(pFirstNode, &aFunctor);
                    }
                }
            }
        }
    }

    BSPortalGraph* pPortalGraph = BSShaderManager_St->pBSPortalGraph;
    if (pPortalGraph != nullptr) {
        AlwaysRenderChildrenArray* pChildren = &pPortalGraph->m_kAlwaysRenderChildren;
        AlwaysRenderChildrenIterator it[1];
        it[0] = pChildren->begin();
        NiAVObject** itEnd = pChildren->end();
        for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
            TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(*it[0].pCurrent);
            if (pRef != nullptr) {
                pRef->BSHandleRefObject.IncRefCount();
                lambda_4406c6e1_op_call(&fnShowHideRef, pRef);
                pRef->BSHandleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace f4m_1403c2730

// @f4 0x1403c2970
// TESObjectCELL::GetPortalGraph   tesobjectcell.cpp:3976
namespace f4m_1403c2980 {
extern "C" void* TESWorldSpace_GetPortalGraph(void* self);

struct Obj_1403c2980 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* unkC8;
    void* unkD0;
};

extern "C" void* TESObjectCELL_GetPortalGraph(Obj_1403c2980* self)
{
    void* result = self->unkD0;
    if (result != nullptr) {
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x1B8);
        if (result != nullptr) {
            return result;
        }
    }
    if ((self->flags40 & 1) != 0) {
        return nullptr;
    }
    void* p = self->unkC8;
    if (p != nullptr) {
        return TESWorldSpace_GetPortalGraph(p);
    }
    return nullptr;
}
}   // namespace f4m_1403c2980

// @f4 0x1403c29b0
// TESObjectCELL::SetPortalGraph   tesobjectcell.cpp:3987
namespace f4m_1403c29c0 {
struct RefCounted_1403c29c0
{
    virtual void Unk00();
    virtual void Release();
    long refCount;                  
};

struct Holder_1403c29c0
{
    uint8_t unk00[0x1B8];
    RefCounted_1403c29c0* target;   
};

struct Owner_1403c29c0
{
    uint8_t unk00[0xD0];
    Holder_1403c29c0* holder;       
};

void TESObjectCELL_SetPortalGraph(Owner_1403c29c0* owner, RefCounted_1403c29c0* object)
{
    Holder_1403c29c0* holder = owner->holder;
    RefCounted_1403c29c0* previous = holder->target;

    if (previous != object)
    {
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        holder->target = object;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_1403c29c0

// @f4 0x1403c2c00
// TESObjectCELL::GetMultiboundRefMap   tesobjectcell.cpp:4044
namespace f4m_1403c2c10 {
// src: reasoned name
struct Data {
    char unknown000[0x60];
    char block[1];
};

struct Other {
    char unknown000[0x168];
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[0x40];
    uint8_t flags;
    char unknown041[0x87];
    Other* other;
    Data* data;

    void* TESObjectCELL_GetMultiboundRefMap() const;
};

// The data block when flag 1 is set, else the other object's value.
void* Object::TESObjectCELL_GetMultiboundRefMap() const
{
    if (flags & 1)
        return data->block;
    return other->value;
}
}   // namespace f4m_1403c2c10

// @f4 0x1403c2c30
// TESObjectCELL::GetRefMultiboundMap   tesobjectcell.cpp:4051
namespace f4m_1403c2c40 {
struct Settings1403c2c40 {
    void* unk00;
};

struct OwnData1403c2c40 {
    uint8_t unk00[0x90];
    Settings1403c2c40 settings;
};

struct Source1403c2c40 {
    uint8_t unk000[0x170];
    Settings1403c2c40* settings;
};

struct Object1403c2c40 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    Source1403c2c40* source;
    OwnData1403c2c40* ownData;
};

// The object's own settings when flag bit 0 is set, otherwise the settings of its source.
Settings1403c2c40* TESObjectCELL_GetRefMultiboundMap(Object1403c2c40* object)
{
    if (object->flags & 1)
        return &object->ownData->settings;
    return object->source->settings;
}
}   // namespace f4m_1403c2c40

// @f4 0x1403c2c60
// TESObjectCELL::SetLightingTemplate   tesobjectcell.cpp:13218
namespace f4m_1403c2c70 {
struct Obj {
    char m_pad_0x0[0xd8];
    void* m_value;
};

void TESObjectCELL_SetLightingTemplate(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1403c2c70

// @f4 0x1403c2c70
// TESObjectCELL::GetLightingTemplate   tesobjectcell.cpp:13212
namespace f4m_1403c2c80 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* TESObjectCELL_GetLightingTemplate(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1403c2c80

// @f4 0x1403c2c80
// TESObjectCELL::GetLightingTemplateInheritanceFlags   tesobjectcell.cpp:13258
namespace f4m_1403c2c90 {
struct DataStruct
{
    uint8_t unk00[0x58];
    int32_t value;
};

struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    DataStruct* unk50;
};

extern "C" int32_t TESObjectCELL_GetLightingTemplateInheritanceFlags(TargetStruct* self)
{
    if (self->flag & 1)
    {
        if (self->unk50 != nullptr)
        {
            return self->unk50->value;
        }
    }

    return 0;
}
}   // namespace f4m_1403c2c90

// @f4 0x1403c2ca0
// TESObjectCELL::GetLightingTemplateInheritanceFlag   tesobjectcell.cpp:13251
namespace f4m_1403c2cb0 {
struct SubData
{
    uint8_t unk00[0x58];
    uint32_t mask;
};

struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xF];
    SubData* subData;
};

extern "C" bool TESObjectCELL_GetLightingTemplateInheritanceFlag(TargetStruct* self, uint32_t mask)
{
    if (self->flag & 1)
    {
        if (self->subData != nullptr)
        {
            if ((self->subData->mask & mask) != 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1403c2cb0

// @f4 0x1403c2cc0
// TESObjectCELL::SetLightingTemplateInheritanceFlag   tesobjectcell.cpp:13234
namespace f4m_1403c2cd0 {
// Object owned through the +0x50 pointer; a bit mask lives at +0x58.
struct FlaggedData {
    uint8_t unk00[0x58];
    uint32_t flags; // +0x58
};

// Owner: status byte at +0x40, object pointer at +0x50.
struct FlagOwner {
    uint8_t unk00[0x40];
    uint8_t status;      // +0x40
    uint8_t unk41[0x0F]; // +0x41..+0x4F
    FlaggedData* data;   // +0x50

    // src: reasoned name from byte pattern (set/clear a bit on the owned object)
    void TESObjectCELL_SetLightingTemplateInheritanceFlag(uint32_t mask, bool set);
};

void FlagOwner::TESObjectCELL_SetLightingTemplateInheritanceFlag(uint32_t mask, bool set) {
    if ((status & 1) != 0 && data != nullptr) {
        if (set)
            data->flags |= mask;
        else
            data->flags &= ~mask;
    }
}
}   // namespace f4m_1403c2cd0

// @f4 0x1403c2cf0
// TESObjectCELL::GetVisibilityData   tesobjectcell.cpp:13893
namespace f4m_1403c2d00 {
struct FUN_1403c2d00_Data
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};

// Reasoned: the value of the data at 0x50, or NULL while flag 1 (at 0x40) is set.
struct FUN_1403c2d00_Object
{
    void* TESObjectCELL_GetVisibilityData() const;

    uint8_t             unk00[0x40];
    uint8_t             flags; // 0x40
    uint8_t             unk41[0xf];
    FUN_1403c2d00_Data* data;  // 0x50
};

void* FUN_1403c2d00_Object::TESObjectCELL_GetVisibilityData() const
{
    if (!(flags & 1))
        return data->value;
    return NULL;
}
}   // namespace f4m_1403c2d00

// @f4 0x1403c2d10
// TESObjectCELL::GetPrecomputedVisibilityData   tesobjectcell.cpp:15752
namespace f4m_1403c2d20 {
// A form whose type sits in bits 28-30 of its flags.
struct Form_1403c2d20
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    uint8_t  data[8]; // 0x20

    bool IsType3or4() const
    {
        uint32_t type = flags & 0x70000000;
        return type == 0x30000000 || type == 0x40000000;
    }
};

void BSTSmartPointer_op_assign(void* target, void* data);

struct Object_1403c2d20
{
    void TESObjectCELL_GetPrecomputedVisibilityData(void* target);
    bool HasType3or4Form() const { return form && form->IsType3or4(); }

    uint8_t         unk00[0xe0];
    Form_1403c2d20* form; // 0xe0
};

// Passes the form's data on when the form is of type 3 or 4.
void Object_1403c2d20::TESObjectCELL_GetPrecomputedVisibilityData(void* target)
{
    if (HasType3or4Form())
    {
        BSTSmartPointer_op_assign(target, form->data);
    }
}
}   // namespace f4m_1403c2d20

// @f4 0x1403c2d50
// TESObjectCELL::HasPrecomputedVisibilityData   tesobjectcell.cpp:15770
namespace f4m_1403c2d60 {
struct T
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;
    uint8_t  m_auGap10[0x10];
    void*    m_pField20;
};

struct Self
{
    uint8_t  m_auGap00[0xe0];
    volatile T* m_pFieldE0;
};

bool TESObjectCELL_HasPrecomputedVisibilityData(Self* self)
{
    if (self->m_pFieldE0)
    {
        switch (self->m_pFieldE0->m_uField0c & 0x70000000)
        {
        case 0x30000000:
        case 0x40000000:
            T* p = (T*)self->m_pFieldE0;
            if (p->m_pField20)
                return true;
            break;
        }
    }
    return false;
}
}   // namespace f4m_1403c2d60

// @f4 0x1403c2d90
// TESObjectCELL::ActivateAllSubmergedReferencesIslands   tesobjectcell.cpp:13279
namespace f4m_1403c2da0 {
// src: modding community
class NiAVObject;
class Actor;
class TESObjectREFR;
class TESObjectLAND;
class NavMeshArray;
class hknpBSWorld;
class bhkWorld;

// src: PC_PDB_2019 0x140094f80
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

// src: modding community
enum FormType : uint8_t {
    kDoor = 0x20,
    kActor = 0x41
};

// src: modding community
class TESForm {
public:
    const void* const* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        // src: reasoned name for the count bits in the reference handle.
        enum { kRefCountMask = 0x3ff };
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm {
public:
    NiAVObject* Get3D() const {
        // src: PC_PDB_2019 0x140405e50
        enum { kGet3DSlot = 140 };
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[kGet3DSlot])(this);
    }

    Actor* AsActor() {
        return formType == kActor ? reinterpret_cast<Actor*>(this) : nullptr;
    }

    // src: reasoned name for the reference flag that selects island activation.
    bool IsSubmerged() const { return (formFlags >> 6) & 1; }

    BSHandleRefObject handleRef;

    // Intervening reference fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    TESForm* baseObject;
};

// src: modding community
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x141d710f0
class bhkWorld {
public:
    static bool Activate(NiAVObject*, bool, bool, bool);

    // Intervening wrapper fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    hknpBSWorld* world;
};

// src: PC_PDB_2019 0x1403c2da0
struct ExteriorCellSingleton {
    bhkWorld* world;
};
extern ExteriorCellSingleton* DAT_1458d0a90; // src: PC_PDB_2019, pInstanceS

// src: reasoned name for the thread-local flag that defers physics commands.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// src: reasoned roles for the world mark and its corresponding releases.
void hknpBSWorld_markForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

// src: reasoned name for the scoped physics world lock
class PhysicsWorldLock {
public:
    enum Mode { kRead, kWrite, kUnlocked };

    PhysicsWorldLock() : world(nullptr), mode(kUnlocked) {}

    explicit PhysicsWorldLock(bhkWorld* wrapper) : mode(kWrite) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (wrapper) {
                world = wrapper->world;
                if (world) {
                    hknpBSWorld_markForWrite(world);
                }
            } else {
                world = nullptr;
            }
            return;
        }
        mode = kUnlocked;
        world = nullptr;
    }

    void Release() {
        if (world) {
            if (mode == kRead) {
                hknpBSWorld_unmarkForRead(world);
            } else {
                hknpBSWorld_unmarkForWrite(world);
            }
        }
    }

    void Replace(PhysicsWorldLock other) {
        if (world != other.world) {
            if (world) {
                if (mode == kRead) {
                    hknpBSWorld_unmarkForRead(world);
                } else {
                    hknpBSWorld_unmarkForWrite(world);
                }
            }
            world = other.world;
            mode = other.mode;
        } else {
            // The current lock already covers this world. Drop the extra mark.
            other.Release();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: modding community
class TESFullName {
    const void* virtualFunctions;
    const char* fullName;
};

// src: PC_PDB_2019 0x1403c2da0
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void ActivateAllSubmergedReferencesIslands();

private:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;

    // src: PC_PDB_2019, element type and allocator for ReferencesA.
    struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
        const NiPointer<TESObjectREFR>& operator[](ptrdiff_t index) const {
            return static_cast<const NiPointer<TESObjectREFR>*>(data)[index];
        }
    } ReferencesA;
};

// src: PC_PDB_2019 0x1403c2da0
void TESObjectCELL::ActivateAllSubmergedReferencesIslands() {
    PhysicsWorldLock lock;
    // src: modding community
    enum { kInterior = 1 };
    bhkWorld* world =
        (sCellFlags & kInterior) ? spExtraList->GetbhkWorld() : DAT_1458d0a90->world;

    for (ptrdiff_t index = static_cast<int>(ReferencesA.size - 1); index >= 0; --index) {
        TESObjectREFR* reference = ReferencesA[index];
        if (reference) {
            reference->handleRef.IncRefCount();
            if (reference->Get3D() && !reference->AsActor() &&
                reference->baseObject->formType != kDoor && reference->IsSubmerged()) {
                lock.Replace(PhysicsWorldLock(world));
                bhkWorld::Activate(reference->Get3D(), true, true, true);
            }
            reference->handleRef.DecRefCount();
        }
    }
    lock.Release();
}
}   // namespace f4m_1403c2da0

// @f4 0x1403c2f60
// TESObjectCELL::QueueGrassData   tesobjectcell.cpp:13313
namespace f4m_1403c2f70 {
// TESObjectCELL_QueueGrassData: when the object has both of its parts, hands it to the manager while the
// manager is active, otherwise to the fallback handler.

struct QueuedObject
{
    unsigned char pad00[0x58];
    void* part58;
    unsigned char pad60[0x70];
    void* partD0;
};

struct ObjectManager
{
    bool unk00;
    bool active;
};

extern ObjectManager* DAT_1458d0a98;

void BGSGrassManager_AddCellGrass(ObjectManager* a_manager, QueuedObject* a_object, bool* a_result);
void AddCellGrassTask_CreateGrassLoadTaskForCell(QueuedObject* a_object);

void TESObjectCELL_QueueGrassData(QueuedObject* a_object)
{
    if (a_object->part58 && a_object->partD0) {
        ObjectManager* manager = DAT_1458d0a98;
        if (manager->active) {
            bool result = false;
            BGSGrassManager_AddCellGrass(manager, a_object, &result);
        } else {
            AddCellGrassTask_CreateGrassLoadTaskForCell(a_object);
        }
    }
}
}   // namespace f4m_1403c2f70

// @f4 0x1403c2fb0
// TESObjectCELL::LoadGrassData   tesobjectcell.cpp:13337
namespace f4m_1403c2fc0 {
struct ExtraDataList
{
    void* records;
    void* presenceBits;
    uint32_t count;
};

struct ExtraDataLock
{
    uint32_t ownerThread;
    uint32_t recursionDepth;
};

struct ReferenceExtraData
{
    uint64_t unknown00;
    ExtraDataList extraData;
    ExtraDataLock lock;
};

struct Reference
{
    void* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    ReferenceExtraData* data;
};

void BSReadWriteLock_LockForRead(ExtraDataLock* lock);
void BSReadWriteLock_UnlockRead(ExtraDataLock* lock);
bool BaseExtraList_HasExtra(ExtraDataList* list, uint8_t type);

struct ExtraDataLockScope
{
    ExtraDataLock* lock;

    void Enter(ExtraDataLock* acquired)
    {
        lock = acquired;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

bool TESObjectCELL_LoadGrassData(Reference* reference)
{
    ReferenceExtraData* data = reference->data;
    ExtraDataLockScope scope;
    scope.Enter(&data->lock);
    bool hasRecord = BaseExtraList_HasExtra(&data->extraData, 0xb2);
    scope.Leave();
    return hasRecord;
}
}   // namespace f4m_1403c2fc0

// @f4 0x1403c3000
// TESObjectCELL::GetGrassData   tesobjectcell.cpp:13394
namespace f4m_1403c3010 {
struct Entry
{
    uint8_t unknown000[0x10];
    void* key;
};

struct Table
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x48];
    void* unknown048;
};

Table* ExtraDataList_GetGrassHandleArray(void* source, uint32_t index);

Entry* TESObjectCELL_GetGrassData(Object* object, void* key)
{
    Table* table = ExtraDataList_GetGrassHandleArray(object->unknown048, 0);
    if (table != NULL)
    {
        uint32_t count = table->count;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (table->entries[index]->key == key)
                return table->entries[index];
        }
    }
    return NULL;
}
}   // namespace f4m_1403c3010

// @f4 0x1403c3060
// TESObjectCELL::ShowGrass   tesobjectcell.cpp:13415
namespace f4m_1403c3070 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1403c3070;
struct Object2_1403c3070;

struct Object_1403c3070
{
    uint8_t pad0[0xd0];
    Object2_1403c3070* md0; // +0xd0
};

struct Object2_1403c3070
{
    uint8_t pad0[0x217];
    unsigned char m217; // +0x217
};

extern void* DAT_1458d0a98;
void* BGSGrassManager_ShowCellGrass(void*, Object_1403c3070*, int);

void* TESObjectCELL_ShowGrass(Object_1403c3070* apArg1, unsigned char apArg2)
{
    if (apArg1->md0 != 0 && apArg1->md0->m217 != apArg2)
    {
        apArg1->md0->m217 = apArg2;
        return BGSGrassManager_ShowCellGrass(DAT_1458d0a98, apArg1, apArg2);
    }
    return apArg1->md0;
}
}   // namespace f4m_1403c3070

// @f4 0x1403c30a0
// TESObjectCELL::SetAddGrassTask   tesobjectcell.cpp:14134
namespace f4m_1403c30b0 {
// TESObjectCELL_SetAddGrassTask: passes the call on to the object held at +0x48.
// src: reasoned (name unknown)
struct Inner_1403c30b0 {
    uint64_t unk00;  // 00

    void ExtraDataList_SetAddGrassTask();
};

struct Object_1403c30b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_1403c30b0* inner;  // 48

    void TESObjectCELL_SetAddGrassTask();
};

void Object_1403c30b0::TESObjectCELL_SetAddGrassTask()
{
    inner->ExtraDataList_SetAddGrassTask();
}
}   // namespace f4m_1403c30b0

// @f4 0x1403c30b0
// TESObjectCELL::GetAutoWaterLinearVelocity   tesobjectcell.cpp:14145
namespace f4m_1403c30c0 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void ExtraDataList_GetWaterCurrentLinearVelocity(void* p);

struct Self1403c30c0 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
};

struct Out1403c30c0 { float a; float b; float c; };

Out1403c30c0* TESObjectCELL_GetAutoWaterLinearVelocity(Self1403c30c0* self, Out1403c30c0* out)
{
    out->a = NiPoint3_ZERO;
    out->b = DAT_145c08da4;
    out->c = DAT_145c08da8;
    ExtraDataList_GetWaterCurrentLinearVelocity(self->f48);
    return out;
}
}   // namespace f4m_1403c30c0

// @f4 0x1403c3100
// TESObjectCELL::GetAutoWaterRotationalVelocity   tesobjectcell.cpp:14153
namespace f4m_1403c3110 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void ExtraDataList_GetWaterCurrentAngularVelocity(void* p);

struct Self1403c3110 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
};

struct Out1403c3110 { float a; float b; float c; };

Out1403c3110* TESObjectCELL_GetAutoWaterRotationalVelocity(Self1403c3110* self, Out1403c3110* out)
{
    out->a = NiPoint3_ZERO;
    out->b = DAT_145c08da4;
    out->c = DAT_145c08da8;
    ExtraDataList_GetWaterCurrentAngularVelocity(self->f48);
    return out;
}
}   // namespace f4m_1403c3110

// @f4 0x1403c3150
// TESObjectCELL::KillSDM   tesobjectcell.cpp:15870
namespace f4m_1403c3160 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1459d6d38;
extern void* CELLJobs_AnimatedRefJobDataA;
void TESObjectCELL_KillQueuedAttachSystem();
void BSTArrayHeapAllocator_Deallocate(void*);

void TESObjectCELL_KillSDM()
{
    Object* value9 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (DAT_1459d6d38 != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = DAT_1459d6d38;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        DAT_1459d6d38 = 0;
        value9 = value7;
    }
    TESObjectCELL_KillQueuedAttachSystem();
}
}   // namespace f4m_1403c3160

// @f4 0x1403c31c0
// TESObjectCELL::DetachHavokForReferences   tesobjectcell.cpp:10404
namespace f4m_1403c31d0 {
// Callees at 0x1403c4720 and 0x140093a10, declared by their addresses.
void TESObjectCELL_CellRefLockEnter(void* self);
void* ExtraDataList_GetPrimitive(void* item);

// Walks the pointer array at offset 0x70 (element count at 0x80), releasing each live entry,
// then drops the spin lock stored at offset 0xc0.
void TESObjectCELL_DetachHavokForReferences(void* self)
{
    uint8_t* base = (uint8_t*)self;
    TESObjectCELL_CellRefLockEnter(self);

    for (uint32_t i = 0; i < ((BSTArrayBase*)(base + 0x80))->size; ++i) {
        uint8_t* item = (uint8_t*)((void**)((BSTArrayHeapAllocator*)(base + 0x70))->data)[i];
        if (item == NULL) {
            continue;
        }

        _InterlockedIncrement((long*)(item + 0x28));

        uint8_t* pending = (item[0x1a] == 0x41) ? item : NULL;
        if (pending == NULL) {
            bool invoke = true;
            if (base[0x40] & 1) {
                invoke = false;
                if (ExtraDataList_GetPrimitive(*(void**)(item + 0x100)) != NULL) {
                    uint8_t* linked = *(uint8_t**)(item + 0xe0);
                    if (linked != NULL && linked[0x1a] == 0x1b) {
                        invoke = true;
                    }
                }
            }
            if (invoke) {
                void** vtbl = *(void***)item;
                ((void (*)(void*, uint32_t))vtbl[0x420 / sizeof(void*)])(item, 0);
            }
        }

        uint8_t* inner = item + 0x20;
        long previous = _InterlockedExchangeAdd((long*)(inner + 8), -1);
        if (((previous - 1) & 0x3ff) == 0) {
            void** vtbl = *(void***)inner;
            ((void (*)(void*))vtbl[1])(inner);
        }
    }

    BSSpinLock* lock = (BSSpinLock*)(base + 0xc0);
    lock->Unlock();
}
}   // namespace f4m_1403c31d0

// @f4 0x1403c32c0
// TESObjectCELL::DetachHavokForActors   tesobjectcell.cpp:10422
namespace f4m_1403c32d0 {
// The intrusive reference count base at +0x20 of an entry.  src: reasoned name
class RefCount
{
public:
    virtual void Slot0();      // 0x00
    virtual void DeleteThis(); // 0x08

    uint32_t m_uiRefCount;     // 0x08

    void AddRef()
    {
        _InterlockedIncrement((long*)&m_uiRefCount);
    }

    void DecRef()
    {
        uint32_t uiNew = (uint32_t)_InterlockedExchangeAdd((long*)&m_uiRefCount, -1) - 1;
        if ((uiNew & 0x3FF) == 0)
            DeleteThis();
    }
};

// One entry in the array.  src: reasoned name
struct Entry
{
    void* m_pVtable;           // 0x00
    uint8_t m_auUnk008[0x12];
    uint8_t m_uiType;          // 0x1a
    uint8_t m_auUnk01B[0x05];
    RefCount m_kRef;           // 0x20
    uint8_t m_auUnk030[0xb0];
    void* m_pE0;               // 0xe0
    uint8_t m_auUnk0E8[0x18];
    void* m_p100;              // 0x100
};

// The owner of the array and its recursive lock.  src: reasoned name
struct Owner
{
    uint8_t m_auUnk000[0x40];
    uint8_t m_uiFlags;         // 0x40
    uint8_t m_auUnk041[0x2f];
    Entry** m_apData;          // 0x70
    uint8_t m_auUnk078[0x08];
    uint32_t m_uiCount;        // 0x80
    uint8_t m_auUnk084[0x3c];
    uint32_t m_uiLockThread;   // 0xc0
    uint32_t m_uiLockCount;    // 0xc4
};

extern "C" void TESObjectCELL_CellRefLockEnter(void* pOwner);
extern "C" void* ExtraDataList_GetPrimitive(void* pObject);

// Processes the entries of type 0x41.  src: reasoned name
void TESObjectCELL_DetachHavokForActors(Owner* pOwner)
{
    TESObjectCELL_CellRefLockEnter(pOwner);
    for (uint32_t i = 0; i < pOwner->m_uiCount; ++i)
    {
        Entry* pEntry = pOwner->m_apData[i];
        if (pEntry == NULL)
            continue;
        pEntry->m_kRef.AddRef();
        Entry* pMatch = (pEntry->m_uiType == 0x41) ? pEntry : NULL;
        if (pMatch == NULL)
        {
            pEntry->m_kRef.DecRef();
            continue;
        }
        if ((pOwner->m_uiFlags & 1) != 0)
        {
            if (ExtraDataList_GetPrimitive(pEntry->m_p100) == NULL)
            {
                pEntry->m_kRef.DecRef();
                continue;
            }
            Entry* pE0 = (Entry*)pEntry->m_pE0;
            if (pE0 == NULL || pE0->m_uiType != 0x1b)
            {
                pEntry->m_kRef.DecRef();
                continue;
            }
        }
        (*(void (**)(void*, uint32_t))((char*)*(void***)pEntry + 0x420))(pEntry, 0);
        pEntry->m_kRef.DecRef();
    }
    // Release the recursive lock.
    uint32_t uiOldCount = pOwner->m_uiLockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pOwner->m_uiLockThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pOwner->m_uiLockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pOwner->m_uiLockCount);
    }
}
}   // namespace f4m_1403c32d0

// @f4 0x1403c4450
// TESObjectCELL::AttemptNearbyRoomAttach   tesobjectcell.cpp:5787
namespace f4m_1403c4460 {
// src: PC_PDB_2019 0x1403c4460

class NiAVObject;
class HandleManager;
class TESObjectREFR;

template <int A, int B> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
public:
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class ExtraDataList {
public:
    TESObjectREFR* GetMultiBoundRef() const;
    BSSimpleList<RefHandle>* GetRoomLinkedPortalRefList();
    RefHandle GetPortalLinkedRoomRef(int aiIndex);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad08[0x20 - 8];
    BSHandleRefObject kHandle;      // 0x20
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;      // 0x100
    RefHandle GetHandle();
};

template <class T> class NiPointer {
public:
    void Release()
    {
        if (pObject)
            pObject->kHandle.DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr);
};

struct BSTObjectArenaScrapAlloc;

template <class K, class V, class E, class A, int N, int F> class BSTBTreePolicy {
public:
    bool SetAtImpl(const K& arKey, const V& arValue);
};

template <class T> class BSTScrapSet {
public:
    struct Entry;
    class Tree : public BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> {
    public:
        char pad[32];
    };
    bool SetAt(const T& arKey) { return Map.SetAtImpl(arKey, arKey); }
    Tree Map;
};

template <class T> __forceinline bool GetRefSmartPointer(const RefHandle& arHandle, NiPointer<T>& arPtr)
{
    arPtr.pObject = 0;
    return BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, arPtr);
}

class TESObjectCELL {
public:
    bool AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom);
private:
    bool AttachObjectToRoom(TESObjectREFR* apRef, NiAVObject* apRef3D, TESObjectREFR* apRoom, bool& arFoundRoom, bool abFlag);
};

bool TESObjectCELL::AttemptNearbyRoomAttach(TESObjectREFR* apRef, NiAVObject* apRef3D, BSTScrapSet<RefHandle>& arMultiboundsExamined, bool& arFoundRoom)
{
    bool bAttached = false;
    TESObjectREFR* pMultiBound = apRef->pExtraList->GetMultiBoundRef();
    if (pMultiBound) {
        arMultiboundsExamined.SetAt(pMultiBound->GetHandle());
        bAttached = AttachObjectToRoom(apRef, apRef3D, pMultiBound, arFoundRoom, false);
        if (!bAttached) {
            BSSimpleList<RefHandle>* pList = pMultiBound->pExtraList->GetRoomLinkedPortalRefList();
            while (pList) {
                NiPointer<TESObjectREFR> spportalRef;
                GetRefSmartPointer(pList->m_item, spportalRef);
                if (spportalRef) {
                    for (unsigned int i = 0; i < 2 && !bAttached; ++i) {
                        NiPointer<TESObjectREFR> sptestRef;
                        GetRefSmartPointer(spportalRef->pExtraList->GetPortalLinkedRoomRef(i), sptestRef);
                        TESObjectREFR* pTest = sptestRef.pObject;
                        if (pTest) {
                            arMultiboundsExamined.SetAt(pTest->GetHandle());
                            bAttached = AttachObjectToRoom(apRef, apRef3D, pTest, arFoundRoom, bAttached);
                            pTest->kHandle.DecRefCount();
                        }
                    }
                }
                pList = pList->m_pkNext;
                spportalRef.Release();
            }
        }
    }
    return bAttached;
}
}   // namespace f4m_1403c4460

// @f4 0x1403c4660
// TESObjectCELL::AttemptMultiboundRefMapAttach   tesobjectcell.cpp:5834
namespace f4m_1403c4670 {
// src: reasoned (lambda closure passed to the multibound table ForEach)
struct RefMapClosure {
    void* pExamined;
    bool* pForceRoomTest;
    bool* pFindMultibound;
    void** pRef;
    void** pRef3D;
    void* pCell;
    bool* pFound;
    bool* pFoundRoom;
    bool* pMultipleRoomTest;
};

struct CellStub {
    char pad0[0x40];
    unsigned short flags;
    char pad1[0xc8 - 0x42];
    char* pExterior;
    char* pInterior;
};

void BSTScatterTableBase_ForEachImpl(void* table, RefMapClosure* fn);

bool TESObjectCELL_AttemptMultiboundRefMapAttach(CellStub* cell, void* apRef, void* apRef3D, bool aFindMultibound, bool aForceRoomTest, bool aMultipleRoomTest, void* arMultiboundsExamined, bool& arFoundRoom) {
    bool foundAttach = false;
    RefMapClosure c;
    c.pExamined = arMultiboundsExamined;
    c.pForceRoomTest = &aForceRoomTest;
    c.pFindMultibound = &aFindMultibound;
    c.pRef = &apRef;
    c.pRef3D = &apRef3D;
    c.pCell = cell;
    c.pFound = &foundAttach;
    c.pFoundRoom = &arFoundRoom;
    c.pMultipleRoomTest = &aMultipleRoomTest;
    char* table;
    if (cell->flags & 1)
        table = cell->pInterior + 0x60;
    else
        table = *(char**)(cell->pExterior + 0x168);
    BSTScatterTableBase_ForEachImpl(table + 8, &c);
    return foundAttach;
}
}   // namespace f4m_1403c4670

// @f4 0x1403c4710
// TESObjectCELL::CellRefLockEnter   tesobjectcell.cpp:1166
namespace f4m_1403c4720 {
extern unsigned long (__stdcall *imp_GetCurrentThreadId)();
extern void (__stdcall *imp_Sleep)(unsigned long ms);

class Locker {
public:
    uint8_t pad[0xc0];
    uint32_t owner;
    long count;

    void Lock();
};

void Locker::Lock()
{
    uint32_t tid = imp_GetCurrentThreadId();
    if (owner == tid) {
        _InterlockedIncrement(&count);
        return;
    }
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&count, 1, 0) != 0) {
        unsigned long ms;
        if (spins < 10000) {
            ++spins;
            ms = 0;
        } else {
            ms = 1;
        }
        imp_Sleep(ms);
    }
    owner = tid;
    _mm_mfence();
}
}   // namespace f4m_1403c4720

// @f4 0x1403c47b0
// TESObjectCELL::CellRefLockLeave   tesobjectcell.cpp:1172
namespace f4m_1403c47c0 {
class RecursiveLockOwner {
public:
    void ReleaseLock();

    uint8_t pad0[0xc0];
    uint32_t threadID;
    long lockValue;
};

void RecursiveLockOwner::ReleaseLock()
{
    long current = lockValue;
    long next = current - 1;
    if (next == 0) {
        threadID = (uint32_t)next;
        _mm_mfence();
        _InterlockedCompareExchange(&lockValue, next, current);
        return;
    }
    _InterlockedDecrement(&lockValue);
}
}   // namespace f4m_1403c47c0

// @f4 0x1403c5070
// TESObjectCELL::InitStatics   tesobjectcell.cpp:15832
namespace f4m_1403c5080 {
// src: PC_PDB_2019 0x1403c5080
// Shared/TESForms/World/TESObjectCELL.cpp

class bhkWorld
{
public:
    virtual void Unused(); // vtable slot 0

    long m_refCount; // +0x08

    void IncRef() { _InterlockedIncrement(&m_refCount); }
};

class MemoryContext
{
public:
    explicit MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

extern "C"
{
    void CELLJobs_Init(); // CELLJobs::Init
    void BGSCombinedCellGeometryDB_InitSDM(); // BGSCombinedCellGeometryDB::InitSDM
    void TESObjectCELL_InitQueuedAttachSystem(); // TESObjectCELL::InitQueuedAttachSystem
    bhkWorld* TESObjectCELL_CreateWorld(NiPoint3* apCenter, void* apCell); // CreateWorld
    void SettingHandlerMap_SettingUpdated(void* apSetting);                       // SettingUpdated
    void* MemoryManager_Allocate(void* apManager, uint64_t aSize, unsigned int aAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern float NiPoint3_ZERO;
    extern float DAT_145c08da4;
    extern float DAT_145c08da8;
    extern unsigned int TESObjectCELL_iNodeCullFlags;
    extern void* DAT_1458d0a90;
    extern void* DAT_1459d6bf0;
    extern float DAT_142c4cfe8;
    extern char TESObjectCELL_fSeenDataUpdateRadius[]; // TESObjectCELL::fSeenDataUpdateRadius
}

inline void* AllocateMemory(uint64_t aSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, aSize, 0, false);
}

class TESObjectCELL
{
private:
    static void InitStatics();
};

void TESObjectCELL::InitStatics()
{
    MemoryContext context(0x67);

    CELLJobs_Init();
    BGSCombinedCellGeometryDB_InitSDM();
    TESObjectCELL_InitQueuedAttachSystem();

    NiPoint3 center;
    center.x = NiPoint3_ZERO;
    center.y = DAT_145c08da4;
    center.z = DAT_145c08da8;
    TESObjectCELL_iNodeCullFlags = 0;

    void* pMemory = AllocateMemory(8);
    if (pMemory)
    {
        bhkWorld* pWorld = (bhkWorld*)TESObjectCELL_CreateWorld(&center, 0);
        DAT_1458d0a90 = pMemory;
        *(bhkWorld**)pMemory = pWorld;
        if (pWorld)
            pWorld->IncRef();
        DAT_1459d6bf0 = pMemory;
    }
    else
    {
        DAT_1459d6bf0 = 0;
    }

    if (*(float*)(TESObjectCELL_fSeenDataUpdateRadius + 8) > DAT_142c4cfe8)
    {
        *(unsigned int*)(TESObjectCELL_fSeenDataUpdateRadius + 8) = 0x45000000;
        SettingHandlerMap_SettingUpdated(TESObjectCELL_fSeenDataUpdateRadius);
    }
}
}   // namespace f4m_1403c5080

// @f4 0x1403c51a0
// TESObjectCELL::KillStatics   tesobjectcell.cpp:15857
namespace f4m_1403c51b0 {
// addr: 0x1403c51b0
// src: reasoned; PC_PDB_2019 0x1403c51b0 (TESObjectCELL::KillStatics)

class bhkWorld;

struct NiRefObject1403c51b0 {
    virtual ~NiRefObject1403c51b0();
    virtual void DeleteThis();
    unsigned int DecRefCount() {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }
    long m_uiRefCount;
};

struct WorldHolder1403c51b0;
extern WorldHolder1403c51b0* DAT_1458d0a90;

struct MemoryManager1403c51b0;
void MemoryManager_Deallocate(MemoryManager1403c51b0* apManager, void* apMem, bool abAligned);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(MemoryManager1403c51b0* apManager, int* apState);

struct StaticsHolder1403c51b0 {
    NiRefObject1403c51b0* m_pObject;
    ~StaticsHolder1403c51b0()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        DAT_1458d0a90 = 0;
    }
    void operator delete(void* apMem)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState((MemoryManager1403c51b0*)&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate((MemoryManager1403c51b0*)&DAT_1438cc980, apMem, false);
    }
};

struct WorldHolder1403c51b0 {
    bhkWorld* pWorld;
};

extern __declspec(thread) unsigned int etMemContextS;
extern StaticsHolder1403c51b0* DAT_1459d6bf0;

void FOIslandActivationListener_RemoveFromWorld(bhkWorld* apWorld);
void BGSCombinedCellGeometryDB_KillSDM();

struct ContextGuard1403c51b0 {
    unsigned int saved;
    ContextGuard1403c51b0(unsigned int id) : saved(etMemContextS) { etMemContextS = id; }
    void Leave() { etMemContextS = saved; }
};

struct Unit1403c51b0 {
    static void TESObjectCELL_KillStatics();
};

void Unit1403c51b0::TESObjectCELL_KillStatics()
{
    ContextGuard1403c51b0 guard(0x67);
    FOIslandActivationListener_RemoveFromWorld(DAT_1458d0a90->pWorld);
    BGSCombinedCellGeometryDB_KillSDM();
    delete DAT_1459d6bf0;
    guard.Leave();
    DAT_1459d6bf0 = 0;
}
}   // namespace f4m_1403c51b0

// @f4 0x1403c57d0
// TESObjectCELL::DetachHavok   tesobjectcell.cpp:10385
namespace f4m_1403c57e0 {
extern "C" void* ExtraDataList_GetPrimitive(void* self);

struct Cls_1403c57e0 {
    uint8_t unk00[0x40];
    uint8_t flags40;
};

struct Cls_1403c57e0_arg {
    void* vtable;
};

extern "C" void TESObjectCELL_DetachHavok(Cls_1403c57e0* self, Cls_1403c57e0_arg* arg)
{
    if (self->flags40 & 1) {
        void* vtable = arg->vtable;
        void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x100);
        void* r = ExtraDataList_GetPrimitive(p);
        if (r == nullptr) {
            return;
        }
        void* vtable2 = arg->vtable;
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(vtable2) + 0xe0);
        if (q == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(q) + 0x1a) != 0x1b) {
            return;
        }
    }
    void* vtable3 = arg->vtable;
    void** fn = *reinterpret_cast<void***>(vtable3);
    reinterpret_cast<void(*)(void*, int)>(fn[0x420 / 8])(vtable3, 0);
}
}   // namespace f4m_1403c57e0

// @f4 0x1403c5830
// TESObjectCELL::ProcessAddonNodesForRefs   tesobjectcell.cpp:12512
namespace f4m_1403c5840 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual NiNode* IsNode();
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct ObjectRefLoadedData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t bit0 : 1;
    bool hasAddonNodes : 1;
};

class TESObjectREFR
{
public:
    virtual void VFunc000(); virtual void VFunc001(); virtual void VFunc002(); virtual void VFunc003();
    virtual void VFunc004(); virtual void VFunc005(); virtual void VFunc006(); virtual void VFunc007();
    virtual void VFunc008(); virtual void VFunc009(); virtual void VFunc010(); virtual void VFunc011();
    virtual void VFunc012(); virtual void VFunc013(); virtual void VFunc014(); virtual void VFunc015();
    virtual void VFunc016(); virtual void VFunc017(); virtual void VFunc018(); virtual void VFunc019();
    virtual void VFunc020(); virtual void VFunc021(); virtual void VFunc022(); virtual void VFunc023();
    virtual void VFunc024(); virtual void VFunc025(); virtual void VFunc026(); virtual void VFunc027();
    virtual void VFunc028(); virtual void VFunc029(); virtual void VFunc030(); virtual void VFunc031();
    virtual void VFunc032(); virtual void VFunc033(); virtual void VFunc034(); virtual void VFunc035();
    virtual void VFunc036(); virtual void VFunc037(); virtual void VFunc038(); virtual void VFunc039();
    virtual void VFunc040(); virtual void VFunc041(); virtual void VFunc042(); virtual void VFunc043();
    virtual void VFunc044(); virtual void VFunc045(); virtual void VFunc046(); virtual void VFunc047();
    virtual void VFunc048(); virtual void VFunc049(); virtual void VFunc050(); virtual void VFunc051();
    virtual void VFunc052(); virtual void VFunc053(); virtual void VFunc054(); virtual void VFunc055();
    virtual void VFunc056(); virtual void VFunc057(); virtual void VFunc058(); virtual void VFunc059();
    virtual void VFunc060(); virtual void VFunc061(); virtual void VFunc062(); virtual void VFunc063();
    virtual void VFunc064(); virtual void VFunc065(); virtual void VFunc066(); virtual void VFunc067();
    virtual void VFunc068(); virtual void VFunc069(); virtual void VFunc070(); virtual void VFunc071();
    virtual void VFunc072(); virtual void VFunc073(); virtual void VFunc074(); virtual void VFunc075();
    virtual void VFunc076(); virtual void VFunc077(); virtual void VFunc078(); virtual void VFunc079();
    virtual void VFunc080(); virtual void VFunc081(); virtual void VFunc082(); virtual void VFunc083();
    virtual void VFunc084(); virtual void VFunc085(); virtual void VFunc086(); virtual void VFunc087();
    virtual void VFunc088(); virtual void VFunc089(); virtual void VFunc090(); virtual void VFunc091();
    virtual void VFunc092(); virtual void VFunc093(); virtual void VFunc094(); virtual void VFunc095();
    virtual void VFunc096(); virtual void VFunc097(); virtual void VFunc098(); virtual void VFunc099();
    virtual void VFunc100(); virtual void VFunc101(); virtual void VFunc102(); virtual void VFunc103();
    virtual void VFunc104(); virtual void VFunc105(); virtual void VFunc106(); virtual void VFunc107();
    virtual void VFunc108(); virtual void VFunc109(); virtual void VFunc110(); virtual void VFunc111();
    virtual void VFunc112(); virtual void VFunc113(); virtual void VFunc114(); virtual void VFunc115();
    virtual void VFunc116(); virtual void VFunc117(); virtual void VFunc118(); virtual void VFunc119();
    virtual void VFunc120(); virtual void VFunc121(); virtual void VFunc122(); virtual void VFunc123();
    virtual void VFunc124(); virtual void VFunc125(); virtual void VFunc126(); virtual void VFunc127();
    virtual void VFunc128(); virtual void VFunc129(); virtual void VFunc130(); virtual void VFunc131();
    virtual void VFunc132(); virtual void VFunc133(); virtual void VFunc134(); virtual void VFunc135();
    virtual void VFunc136(); virtual void VFunc137(); virtual void VFunc138(); virtual void VFunc139();
    virtual NiAVObject* Get3D(); // +0x460

    static bool AddMasterParticleAddonNodes(NiNode* node, bool flag);
    static bool RemoveMasterParticleAddonNodes(NiNode* node);

    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    BSHandleRefObject refHandle; // +0x20
    uint64_t ref30;
    uint64_t ref38;
    uint64_t ref40;
    uint64_t ref48;
    uint64_t ref50;
    uint64_t ref58;
    uint64_t ref60;
    uint64_t ref68;
    uint64_t ref70;
    uint64_t ref78;
    uint64_t ref80;
    uint64_t ref88;
    uint64_t ref90;
    uint64_t ref98;
    uint64_t refA0;
    uint64_t refA8;
    uint64_t refB0;
    uint64_t refB8;
    uint64_t refC0;
    uint64_t refC8;
    uint64_t refD0;
    uint64_t refD8;
    uint64_t refE0;
    uint64_t refE8;
    ObjectRefLoadedData* loadedData; // +0xF0
};

struct RefArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    TESObjectREFR* operator[](int32_t index) const
    {
        return static_cast<TESObjectREFR**>(allocator.data)[index];
    }
};

class TESObjectCELL
{
    uint64_t form00;
    uint64_t form08;
    uint64_t form10;
    uint64_t form18;
    uint64_t fullName20;
    uint64_t fullName28;
    BSSpinLock GrassCreateLock;   // 0x30
    BSSpinLock GrassTaskLock;     // 0x38
    uint16_t sCellFlags;          // 0x40
    uint16_t sCellGameFlags;      // 0x42
    uint8_t cCellState;           // 0x44
    bool bAutoWaterLoaded;        // 0x45
    bool bCellDetached;           // 0x46
    void* spExtraList;            // 0x48
    void* pCellData;              // 0x50
    void* pCellLand;              // 0x58
    float fWaterHeight;           // 0x60
    void* pNavMeshes;             // 0x68
    RefArray ReferencesA;         // 0x70
    void* spAutoWater;            // 0x88
    uint64_t waterSet90;
    uint64_t waterSet98;
    uint64_t waterSetA0;
    uint64_t waterSetA8;
    uint64_t waterSetB0;
    uint64_t waterSetB8;
    BSSpinLock kSpinLock;         // 0xC0

    void CellRefLockEnter();
    void ProcessAddonNodesForRefs(bool abAttach);
};

// src: PC_PDB_2019 0x1403c5840
void TESObjectCELL::ProcessAddonNodesForRefs(bool abAttach)
{
    CellRefLockEnter();
    if (abAttach)
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::AddMasterParticleAddonNodes(ref->Get3D()->IsNode(), false);
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    else
    {
        for (int32_t i = static_cast<int32_t>(ReferencesA.base.size) - 1; i >= 0; --i)
        {
            TESObjectREFR* ref = ReferencesA[i];
            if (ref)
            {
                ref->refHandle.IncRefCount();
                if (ref->loadedData ? ref->loadedData->hasAddonNodes : false)
                {
                    if (ref->Get3D())
                    {
                        TESObjectREFR::RemoveMasterParticleAddonNodes(ref->Get3D()->IsNode());
                    }
                }
                ref->refHandle.DecRefCount();
            }
        }
    }
    kSpinLock.Unlock();
}
}   // namespace f4m_1403c5840

// @f4 0x1403c5a10
// LOADED_CELL_DATA::LOADED_CELL_DATA   tesobjectcell.cpp:279
namespace f4m_1403c5a20 {
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <const uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the four maps (0xDEADBEEF).  src: PC_PDB_2019 (deadbeef)
extern const uint32_t DAT_1436e9e18;
extern const uint32_t DAT_1436e9e1c;
extern const uint32_t DAT_1436e9e20;
extern const uint32_t DAT_1436e9e24;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A list of handles.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class BSSimpleList {
public:
    BSSimpleList() : kItem(0), pNext(0) {}
    T kItem;
    BSSimpleList* pNext;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    T* pObject;
};
// A resource handle.  src: PC_PDB_2019 (class name RHandleType); layout src: reasoned
class CombinedGeometryHandle {
public:
    CombinedGeometryHandle() : pEntry(0) {}
    void* pEntry;
};
// A value changed with atomic operations.  src: PC_PDB_2019 (class name)
template <class T>
class BSTAtomicValue {
public:
    BSTAtomicValue() : value(0) {}
    T value;
};
class NiNode;
class QueuedFile;
class BSPortalGraph;
class BGSEncounterZone;

// What a loaded cell keeps while it is loaded.  src: PC_PDB_2019 (struct, field names and types); the map and
// array element types are left out (src: reasoned)
struct LOADED_CELL_DATA {
    // src: PC_PDB_2019 (bound name)
    LOADED_CELL_DATA();

    BSTHashMap<&DAT_1436e9e18> EmittanceSourceRefMap;     // +00
    BSTHashMap<&DAT_1436e9e1c> EmittanceLightRefMap;      // +30
    BSTHashMap<&DAT_1436e9e20> MultiboundRefMap;          // +60
    BSTHashMap<&DAT_1436e9e24> RefMultiboundMap;          // +90
    BSTArray<NiPointer<NiNode> > PreCombinedA;            // +C0
    BSTArray<NiPointer<NiNode> > AttachedTransitionCellA; // +D8
    BSTArray<void*> AnimatedRefA;                         // +F0
    BSTArray<uint32_t> FlickeringLightA;                  // +108
    BSTArray<uint32_t> MovingRefs;                        // +120
    BSTArray<uint32_t> DecalRefsA;                        // +138
    BSTArray<uint32_t> SkyActorsA;                        // +150
    BSTArray<uint32_t> FlightAvoidAreasA;                 // +168
    BSReadWriteLock kWaterLock;                           // +180
    CombinedGeometryHandle hCombinedGeometry;             // +188
    NiPointer<QueuedFile> spCombinedGeometryTask;         // +190
    BSSimpleList<uint32_t> ActivatingRefs;                // +198
    BSSimpleList<uint32_t> WaterRefs;                     // +1A8
    NiPointer<BSPortalGraph> spPortalGraph;               // +1B8
    NiPointer<NiNode> spCell3D;                           // +1C0
    NiPointer<NiNode> spLightMarkerNode;                  // +1C8
    NiPointer<NiNode> spSoundMarkerNode;                  // +1D0
    NiPointer<NiNode> spMultiBoundNode;                   // +1D8
    NiPointer<NiNode> spCombinedObjects;                  // +1E0
    NiPointer<NiNode> spCombinedStaticCollision;          // +1E8
    BGSEncounterZone* pEncounterZone;                     // +1F0
    unsigned __int64 uiVisibleDistantFadeInTime;          // +1F8
    int iCriticalQueuedRefCount;                          // +200
    int iQueuedRefCount;                                  // +204
    int iQueuedDistantRefCount;                           // +208
    unsigned int RefsAttachedDelay;                       // +20C
    BSTAtomicValue<unsigned int> CombinedObjectsAttached; // +210
    bool bDecalsQueued;                                   // +214
    bool bRefsFullyLoaded;                                // +215
    bool bCombinedObjectsRegistered;                      // +216
    bool bGrassIsShown;                                   // +217
};

// Starts empty: no references, nothing loaded, grass shown.  src: PC_PDB_2019 0x1403c5a20
LOADED_CELL_DATA::LOADED_CELL_DATA() : pEncounterZone(0), uiVisibleDistantFadeInTime(0xffffffffffffffff),
    iCriticalQueuedRefCount(0), iQueuedRefCount(0), iQueuedDistantRefCount(0), bDecalsQueued(false),
    bRefsFullyLoaded(false), bCombinedObjectsRegistered(false), bGrassIsShown(true)
{
}
}   // namespace f4m_1403c5a20

// @f4 0x1403c5cc0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1403c5cd0 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1403c5cd0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1403c5cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1403c5cd0
}   // namespace f4m_1403c5cd0

// @f4 0x1403c6720
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1403c6730 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1403c6730
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1403c6730
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1403c6730
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1403c6730* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1403c6730
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1403c6730
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1403c6730
{
    Context_1403c6730(const Context_1403c6730& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1403c6730 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1403c6730
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1403c6730
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1403c6730* shape,
                         unsigned int key, ChildShape_1403c6730* child, void** queryData);
};

struct Walker_1403c6730
{
    void* dispatcher;                       // 0x00
    ChildListener_1403c6730* listener;      // 0x08
    ChildShape_1403c6730* childShape;       // 0x10
};

struct ChildData_1403c6730
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1403c6730
{
    ChildData_1403c6730 lower;
    ChildData_1403c6730 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1403c6730* child, ChildData_1403c6730* data, ChildData_1403c6730* out0,
                   ChildData_1403c6730* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1403c6730* walker, Query_1403c6730* query, Context_1403c6730* context,
                   const Filter_1403c6730* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1403c6730* walker, const Query_1403c6730* query, const Context_1403c6730* context,
                   const Filter_1403c6730* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1403c6730* shape = (Shape_1403c6730*)query->shape;
    ChildCollection_1403c6730* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1403c6730 data;
        children->GetChild(i, &data);
        ChildShape_1403c6730* child = walker->childShape;
        ChildBounds_1403c6730 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1403c6730 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1403c6730 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1403c6730

// @f4 0x1403c6960
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_1403c6970 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_1403c6970

// @f4 0x1403c6ca0
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_1403c6cb0 {
struct CollisionContext;
struct ShapeInfo;
struct ShapeTransform;
struct ClosestPointsCollector;

struct CollisionShape
{
    void* vtable;
    uint32_t referenceState;
    uint32_t flags;
    uint16_t dispatchFlags;
    uint8_t dispatchType;
};

struct ClosestPointsQuery
{
    unsigned char queryFilter[0x20];
    CollisionShape* shape;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionContext* context, const ClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const CollisionShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsShape(CollisionContext* context, const ClosestPointsQuery& query,
                   const ShapeInfo& queryInfo, const CollisionShape* target,
                   const void* targetFilter, const ShapeInfo& targetInfo,
                   const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector);

void hknpClosestPointFuncs_compoundVsCompound(CollisionContext* context, const ClosestPointsQuery& query,
                  const ShapeInfo& queryInfo, const CollisionShape* target,
                  const void* targetFilter, const ShapeInfo& targetInfo,
                  const ShapeTransform& queryToTarget, bool swapped, ClosestPointsCollector* collector)
{
    if (query.shape->dispatchType > target->dispatchType)
        hknpClosestPointFuncs_getClosestPointsFlipped(context, query, queryInfo, target, targetFilter, targetInfo, queryToTarget, swapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape(context, query, queryInfo, target, targetFilter, targetInfo, queryToTarget, swapped, collector);
}
}   // namespace f4m_1403c6cb0

// @f4 0x1403c78e0
// `anonymous namespace'::ShouldUpdateFadeNode   tesobjectcell.cpp:426
namespace f4m_1403c78f0 {
class NiNode;
class NiRTTI;
class NiTimeController;
class BSFadeNode;
class TESObjectREFR;

class NiObjectNET
{
public:
    NiTimeController* GetController(const NiRTTI* apRTTI) const;
};

class Main
{
public:
    bool IsRoomVisible(NiNode* apRoom);
};

class BSFadeNode : public NiObjectNET
{
public:
    uint8_t pad00[0x28];
    NiNode* pParent;                 // +0x28
    uint8_t pad30[0x108 - 0x30];
    uint64_t uiFlags;                // +0x108
    uint8_t pad110[0x1b0 - 0x110];
    int32_t iLastVisibleFrame;       // +0x1b0
    bool GetBit(unsigned int n) const { return ((uiFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((uiFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((uiFlags >> n) & 1); }

};

struct LoadedData_1403c78f0
{
    uint8_t pad00[0x20];
    uint16_t usFlags;                // +0x20
    bool GetBit(unsigned int n) const { return ((usFlags >> n) & 1) != 0; }
    bool GetBitU(unsigned int n) const { return static_cast<bool>((usFlags >> n) & 1); }
    uint8_t GetBitB(unsigned int n) const { return static_cast<uint8_t>((usFlags >> n) & 1); }
};

class TESObjectREFR
{
public:
    virtual void unk000(); virtual void unk008(); virtual void unk010(); virtual void unk018(); virtual void unk020();
    virtual void unk028(); virtual void unk030(); virtual void unk038(); virtual void unk040(); virtual void unk048();
    virtual void unk050(); virtual void unk058(); virtual void unk060(); virtual void unk068(); virtual void unk070();
    virtual void unk078(); virtual void unk080(); virtual void unk088(); virtual void unk090(); virtual void unk098();
    virtual void unk0a0(); virtual void unk0a8(); virtual void unk0b0(); virtual void unk0b8(); virtual void unk0c0();
    virtual void unk0c8(); virtual void unk0d0(); virtual void unk0d8(); virtual void unk0e0(); virtual void unk0e8();
    virtual void unk0f0(); virtual void unk0f8(); virtual void unk100(); virtual void unk108(); virtual void unk110();
    virtual void unk118(); virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158(); virtual void unk160();
    virtual void unk168(); virtual void unk170(); virtual void unk178(); virtual void unk180(); virtual void unk188();
    virtual void unk190(); virtual void unk198(); virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0();
    virtual void unk1b8(); virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8(); virtual void unk200();
    virtual void unk208(); virtual void unk210(); virtual void unk218(); virtual void unk220(); virtual void unk228();
    virtual void unk230(); virtual void unk238(); virtual void unk240(); virtual void unk248(); virtual void unk250();
    virtual void unk258(); virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298(); virtual void unk2a0();
    virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8(); virtual void unk2c0(); virtual void unk2c8();
    virtual void unk2d0(); virtual void unk2d8(); virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0();
    virtual void unk2f8(); virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338(); virtual void unk340();
    virtual void unk348(); virtual void unk350(); virtual void unk358(); virtual void unk360(); virtual void unk368();
    virtual void unk370(); virtual void unk378(); virtual void unk380(); virtual void unk388(); virtual void unk390();
    virtual void unk398(); virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8(); virtual void unk3e0();
    virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8(); virtual void unk400(); virtual void unk408();
    virtual void unk410(); virtual void unk418(); virtual void unk420(); virtual void unk428(); virtual void unk430();
    virtual void unk438(); virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual BSFadeNode* GetFadeNode_1403c78f0() const;   // slot 0x460
    uint8_t pad08[0xf0 - 0x08];
    LoadedData_1403c78f0* pLoadedData;   // +0xf0
    bool Has13A() const { return pLoadedData && pLoadedData->GetBit(13); }
    bool Has13B() const { return pLoadedData ? pLoadedData->GetBitU(13) : false; }
    bool Has13C() const { if (pLoadedData) return pLoadedData->GetBitB(13) != 0; return false; }
    bool Has13D() const { LoadedData_1403c78f0* p = pLoadedData; return p != 0 && ((p->usFlags >> 13) & 1); }
};

class NiTimeController
{
public:
    uint8_t pad00[0x90];
    TESObjectREFR* pTarget;          // +0x90
};

extern int32_t BSFadeNode_iFadeCounter;
extern Main* appMain;
extern bool DAT_1436d9990;
extern NiRTTI BSAttachRefController_ms_RTTI;

// Q14: the game's last step re-enters this function through its full entry (a tail jump, prologue run again), not
// the loop the compiler makes from a call it can see is to itself; the same function declared once more under
// another scope gives that call. It is ShouldUpdateFadeNode, at this address.
namespace reenter { bool ShouldUpdateFadeNode_f(TESObjectREFR const& arRef, BSFadeNode& arFadeNode); }

namespace {

// src: PC_PDB_2019 0x1403c78f0
bool ShouldUpdateFadeNode(TESObjectREFR const& arRef, BSFadeNode& arFadeNode)
{
    if (arFadeNode.GetBit(25) || arFadeNode.GetBit(28) || arFadeNode.iLastVisibleFrame >= BSFadeNode_iFadeCounter - 1
        || appMain->IsRoomVisible(arFadeNode.pParent))
        return true;

    if (arRef.Has13B() && DAT_1436d9990)
    {
        if (NiTimeController* controller = arFadeNode.GetController(&BSAttachRefController_ms_RTTI))
        {
            if (BSFadeNode* fadeNode = controller->pTarget->GetFadeNode_1403c78f0())
                return reenter::ShouldUpdateFadeNode_f(*controller->pTarget, *fadeNode);
        }
    }
    return false;
}

}
}   // namespace f4m_1403c78f0

// @f4 0x1403c79d0
// `anonymous namespace'::UpdateKeyframedPhysicsVelocities   tesobjectcell.cpp:462
namespace f4m_1403c79e0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class TESObjectREFR;
class BSFadeNode;
class NiObjectNET;
class bhkNPCollisionObject;
class bhkAutoWorldMark;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (NiAVObject: its flags at 0x108; slot 6 is IsFadeNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void* GetRTTI() const;
    virtual void* IsNode() const;
    virtual void* IsNode();
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // slot 6

    bool GetKeyframed() const { return ((uiFlags >> 14) & 1) != 0; }   // name assumed

    char cData08[0x108 - 8];
    uint64_t uiFlags;   // 0x108
};

// src: PC_PDB_2019 (BSXFlags: the flags at 0x18)
class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject) throw();

    char cExtraData[0x18];
    unsigned int uiFlags;   // 0x18
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject) throw();
    void UpdateBodyVelocities(NiAVObject* apObject, bhkAutoWorldMark* apWorldMark) throw();
}

// src: PC_PDB_2019 (LOADED_REF_DATA: its flags at 0x20)
struct LOADED_REF_DATA
{
    char cData00[0x20];
    unsigned short usFlags;   // 0x20

    bool GetFlag13() const { return ((usFlags >> 13) & 1) != 0; }   // name assumed
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20, the loaded data at 0xf0)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cReferenceData[0xf0 - 0x30];
    LOADED_REF_DATA* pLoadedData;         // 0xf0
};

extern bool DAT_1436d9990;   // a physics setting that turns on velocity updates for flagged references

namespace
{
    // Updates the physics body velocities of a keyframed fade node when its flags (or its reference) ask for it.
    // src: PC_PDB_2019 0x1403c79e0
    void UpdateKeyframedPhysicsVelocities(BSPointerHandle<TESObjectREFR> aHandle, NiAVObject* apNode)
    {
        if (apNode->GetKeyframed() && apNode->IsFadeNode())
        {
            NiPointer<TESObjectREFR> sphRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, sphRef);
            const bool bRefWants = sphRef && (sphRef->pLoadedData ? sphRef->pLoadedData->GetFlag13() : false) && DAT_1436d9990;
            BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apNode));
            const unsigned int uiFlags = pFlags ? pFlags->uiFlags & 3 : 0;
            if ((uiFlags & 1) || bRefWants)
            {
                if ((uiFlags & 2) || bhkUtilFunctions::FindFirstCollisionObject(apNode))
                    bhkUtilFunctions::UpdateBodyVelocities(apNode, 0);
            }
        }
    }
}
}   // namespace f4m_1403c79e0

// @f4 0x1403c7ad0
// `anonymous namespace'::QueueCellReference   tesobjectcell.cpp:492
namespace f4m_1403c7ae0 {
extern "C" bool TESObjectREFR_HasTemp3D(void* self);
extern "C" bool TESObjectCELL_CheckRefWants3D(void* self, void* refr);
extern "C" bool TESObjectREFR_Is3DHighPriority(void* refr);
extern "C" void ModelLoader_QueueReference(void* self, void* refr, uint32_t a, uint8_t b);
extern "C" void* DAT_1458cee90;

extern "C" void QueueCellReference_f(void* self, void** refrPtr, uint32_t a, uint8_t b)
{
    void* refr = *refrPtr;
    void** vtbl = *reinterpret_cast<void***>(refr);
    void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(refr);
    if (rax == nullptr || TESObjectREFR_HasTemp3D(*refrPtr)) {
        if (TESObjectCELL_CheckRefWants3D(self, *refrPtr)) {
            if (b != 0) {
                if (!TESObjectREFR_Is3DHighPriority(*refrPtr)) {
                    return;
                }
            }
            ModelLoader_QueueReference(DAT_1458cee90, *refrPtr, a, 1);
        }
    } else {
        if (!TESObjectCELL_CheckRefWants3D(self, *refrPtr)) {
            void* r = *refrPtr;
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*, uint32_t, uint8_t)>(vt[0x88])(r, 0, 1);
        }
    }
}
}   // namespace f4m_1403c7ae0

// @f4 0x1403c7b80
// CELLJobs::RunMPS   tesobjectcell.cpp:560
namespace f4m_1403c7b90 {
extern "C" float Main_fFrameAnimTime;
extern "C" void* BSParticleSystemManager_spInstance;
extern "C" void BSParticleSystemManager_UpdateChild(void* a, void* b, uint32_t c);

extern "C" void CELLJobs_RunMPS(uint32_t flags)
{
    struct {
        float f00;
        uint32_t pad04;
        void* p08;
        uint64_t q10;
        uint32_t d18;
        uint32_t pad1c;
    } local;
    local.f00 = Main_fFrameAnimTime;
    local.p08 = nullptr;
    local.q10 = 1;
    local.d18 = 0;
    BSParticleSystemManager_UpdateChild(BSParticleSystemManager_spInstance, &local, flags);
}
}   // namespace f4m_1403c7b90

// @f4 0x1403c7cf0
// CELLJobs::SceneGraphUpdateJob   tesobjectcell.cpp:716
namespace f4m_1403c7d00 {
struct Target_1403c7d00;

struct Entry_1403c7d00
{
    Target_1403c7d00* target;   // 0x00
    uint32_t id;                // 0x08
    float value;                // 0x0C
    uint32_t flags;             // 0x10
    uint32_t pad14;
};

struct Request_1403c7d00
{
    float value;                // 0x00
    uint64_t unknown08;         // 0x08
    uint64_t flags;             // 0x10
    uint32_t unknown18;         // 0x18
};

struct Handle_1403c7d00
{
    void UpdateKeyframedPhysicsVelocities_f(Target_1403c7d00* target);

    uint32_t id;
};

extern Entry_1403c7d00* CELLJobs_AnimatedRefJobDataA;

void NiAVObject_UpdateSelected(Target_1403c7d00* target, Request_1403c7d00* request);
void hknpBSWorld_DeferPhysicsCommands(bool enable);

void CELLJobs_SceneGraphUpdateJob(uint32_t index)
{
    Entry_1403c7d00* entries = CELLJobs_AnimatedRefJobDataA;
    Entry_1403c7d00& entry = entries[index];
    Target_1403c7d00* target = entry.target;
    if (target)
    {
        Request_1403c7d00 request;
        request.value = entry.value;
        request.unknown08 = 0;
        request.flags = 0x202;
        request.unknown18 = 0;
        NiAVObject_UpdateSelected(target, &request);
        entry.flags = (uint32_t)request.flags & 0x30000;
        hknpBSWorld_DeferPhysicsCommands(true);
        Handle_1403c7d00 handle;
        handle.id = entry.id;
        handle.UpdateKeyframedPhysicsVelocities_f(target);
        hknpBSWorld_DeferPhysicsCommands(false);
    }
}
}   // namespace f4m_1403c7d00

// @f4 0x1403c7d90
// CELLJobs::UpdateAnimationJob   tesobjectcell.cpp:746
namespace f4m_1403c7da0 {
struct AnimJobEntry
{
    void* pSceneGraphJob;
    uint32_t uiRefHandle;
    uint32_t uiPad0C;
    uint64_t uiPad10;
};

extern "C" AnimJobEntry* CELLJobs_AnimatedRefJobDataA;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t& arHandle, TESObjectREFR*& arRef);
extern "C" void TESObjectREFR_UpdateAnimation(TESObjectREFR* apRef);
extern "C" void CELLJobs_SceneGraphUpdateJob(void* apData);

namespace CELLJobs
{
    // src: PC_PDB_2019 0x1403c7da0
    void UpdateAnimationJob(void* apData)
    {
        uint32_t uiIndex = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
        AnimJobEntry& rEntry = CELLJobs_AnimatedRefJobDataA[uiIndex];
        TESObjectREFR* pRaw = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(rEntry.uiRefHandle, pRaw);
        TESObjectREFR* pRef = pRaw;
        if (pRef)
        {
            TESObjectREFR_UpdateAnimation(pRef);
            if (rEntry.pSceneGraphJob)
            {
                CELLJobs_SceneGraphUpdateJob(apData);
            }
            pRef->DecRefCount();
        }
    }
}
}   // namespace f4m_1403c7da0

// @f4 0x1403c80a0
// CELLJobs::QueuePostRenderUpdate   tesobjectcell.cpp:954
namespace f4m_1403c80b0 {
struct Local10;
struct Arg1;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Arg1
{
	char pad00[0x4];
	float f4;
	char pad08[0x8];
	unsigned __int64 u10;
};

extern unsigned int BSUntypedPointerHandle_hNull;
extern __declspec(thread) unsigned int etMemContextS;
unsigned int CELLJobs_AddJobData(float, void*, unsigned __int64, unsigned int);
void CELLJobs_PostRenderUpdateJob();
void BSJobs_JobList_AddJob(unsigned __int64, void*, unsigned int, unsigned int);

void CELLJobs_QueuePostRenderUpdate(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned int v0 = BSUntypedPointerHandle_hNull;
	unsigned int v1 = etMemContextS;
	etMemContextS = 0x67;
	float v2 = apArg1->f4;
	kLocal10.u0 = v0;
	unsigned int r0 = CELLJobs_AddJobData(v2, &kLocal10, auiArg0, 0);
	BSJobs_JobList_AddJob(apArg1->u10, CELLJobs_PostRenderUpdateJob, (unsigned int)r0, 0);
	etMemContextS = v1;
}
}   // namespace f4m_1403c80b0

// @f4 0x1403c8320
// CELLJobs::Init   tesobjectcell.cpp:999
namespace f4m_1403c8330 {
// addr: 0x1403c8330
// src: reasoned from BSTArray layout and TLS memory context save/restore

extern __declspec(thread) unsigned int etMemContextS;
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
extern BSTArrayHeapAllocator CELLJobs_AnimatedRefJobDataA;
extern BSTArrayBase DAT_1459d6d38;

void CELLJobs_Init()
{
    unsigned int saved = etMemContextS;
    etMemContextS = 0x3e;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&CELLJobs_AnimatedRefJobDataA);
    BSTArrayBase_SetAllocSize(&DAT_1459d6d38, functor, CELLJobs_AnimatedRefJobDataA.capacity, 0x400, 0x18);
    etMemContextS = saved;
}
}   // namespace f4m_1403c8330

// @f4 0x1403c83a0
// <lambda_e690760692bbf7265b44fc24dfeec642>::operator()   tesobjectcell.cpp:1643
namespace f4m_1403c83b0 {
uint64_t TESForm_InitItem(uint64_t);

uint32_t lambda_e6907606_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return 1;
    }
    TESForm_InitItem(arg2);
    *reinterpret_cast<uint32_t*>(arg2 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403c83b0

// @f4 0x1403c83e0
// <lambda_e690760692bbf7265b44fc24dfeec642>::<helper_func_cdecl>   tesobjectcell.cpp:1652
namespace f4m_1403c83f0 {
uint64_t TESForm_InitItem();

uint32_t lambda_e6907606(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return 1;
    }
    TESForm_InitItem();
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403c83f0

// @f4 0x1403c8420
// <lambda_5848695de550a773a4b09fb3df422d3c>::operator()   tesobjectcell.cpp:3949
namespace f4m_1403c8430 {
uint64_t BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(uint64_t, uint64_t);

extern uint64_t DAT_1458d0aa8;

uint32_t lambda_5848695d_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0aa8;
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(value2, value1);
    return 1;
}
}   // namespace f4m_1403c8430

// @f4 0x1403c8450
// <lambda_5848695de550a773a4b09fb3df422d3c>::<helper_func_cdecl>   tesobjectcell.cpp:3955
namespace f4m_1403c8460 {
uint64_t BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(uint64_t, uint64_t);

extern uint64_t DAT_1458d0aa8;

uint32_t lambda_5848695d(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = DAT_1458d0aa8;
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(value2, value1);
    return 1;
}
}   // namespace f4m_1403c8460

// @f4 0x1403c84a0
// <lambda_5939b18cff3e9c84ea1e648bfff6cde8>::operator()   tesobjectcell.cpp:5034
namespace f4m_1403c84b0 {
extern "C" bool bhkNPCollisionObject_HasInstance(void* self);
extern "C" void* bhkNPCollisionObject_GetBody(void* self);

extern "C" int lambda_5939b18c_op_call(void** out, void* obj)
{
    if (obj != nullptr &&
        bhkNPCollisionObject_HasInstance(obj) &&
        bhkNPCollisionObject_GetBody(obj) != nullptr)
    {
        void* rax = bhkNPCollisionObject_GetBody(obj);
        uint32_t ecx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x44) & 0x7f;
        if (ecx == 0xb) {
            *reinterpret_cast<void**>(*out) = obj;
            return static_cast<int>(ecx - 0xa);
        }
    }
    return 0;
}
}   // namespace f4m_1403c84b0

// @f4 0x1403c8540
// <lambda_9d229b4f7325ee38c0398078a47c0bd9>::operator()   tesobjectcell.cpp:5147
namespace f4m_1403c8550 {
struct Target_1403c8550
{
    char pad00[0x40];
    uint32_t flags;         // 0x40
    uint32_t pad44;
    void* owner;            // 0x48
    char pad50[0xd0 - 0x50];
    void* handle;           // 0xd0
};

void* ExtraDataList_GetbhkWorld(void* owner);
extern void** DAT_1458d0a90;
bool TESObjectCELL_GetWaterHeightForLoadedData(void* a, void* handle, void* name, void* c, void* d, void* e);

class Closure_1403c8550
{
public:
    bool lambda_9d229b4f_op_call(Target_1403c8550* target);

    void* first;        // 0x00
    bool* result;       // 0x08
    void* third;        // 0x10
    void* fourth;       // 0x18
    void** fifth;       // 0x20
};

bool Closure_1403c8550::lambda_9d229b4f_op_call(Target_1403c8550* target)
{
    if (target != first && target->handle)
    {
        void* name;
        if (target->flags & 1)
            name = ExtraDataList_GetbhkWorld(target->owner);
        else
            name = *DAT_1458d0a90;
        *result = TESObjectCELL_GetWaterHeightForLoadedData(first, target->handle, name, third, fourth, *fifth);
    }
    return !*result;
}
}   // namespace f4m_1403c8550

// @f4 0x1403c85f0
// `anonymous namespace'::AttachTo   tesobjectcell.cpp:5374
namespace f4m_1403c8600 {
extern "C" void BSPortalGraph_DetachAlwaysRenderChild(void* a, void* b, void* c);
extern "C" void TESObjectCELL_QueueAttachChild(void* a, void* b, void* c);

extern "C" void AttachTo_f(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a4) + 0x28) != a3) {
        BSPortalGraph_DetachAlwaysRenderChild(a5, a4, a3);
        TESObjectCELL_QueueAttachChild(a2, a3, nullptr);
    }
}
}   // namespace f4m_1403c8600

// @f4 0x1403c8640
// `anonymous namespace'::MoveToAlwaysRender   tesobjectcell.cpp:5406
namespace f4m_1403c8650 {
struct Ref {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Arg {
    uint8_t pad0[0x28];
    void* field;
};

struct Inner {
    uint8_t pad0[0x128];
    void** items;
    uint8_t pad130[0x2];
    uint16_t count;
};

struct Mid {
    uint8_t pad0[0x1c0];
    Inner* inner;
};

struct Holder {
    uint8_t pad0[0xd0];
    Mid* mid;
    void MoveToAlwaysRender_f(Ref* ref, Arg* arg, void* other);
};

void BSPortalGraph_AttachAlwaysRenderChild(void* a, void* b);
void TESObjectCELL_QueueAttachChild(void* a, void* b, int c);

void Holder::MoveToAlwaysRender_f(Ref* ref, Arg* arg, void* other)
{
    Ref* checked = (ref->type == 0x41) ? ref : nullptr;
    if (!checked)
    {
        void* f = arg->field;
        BSPortalGraph_AttachAlwaysRenderChild(other, arg);
        if (f)
        {
            TESObjectCELL_QueueAttachChild(ref, nullptr, 0);
        }
        return;
    }
    if (mid)
    {
        Inner* inner = mid->inner;
        if (inner)
        {
            if (0 < inner->count)
            {
                void* first = inner->items[0];
                if (first)
                {
                    TESObjectCELL_QueueAttachChild(ref, first, 0);
                }
            }
        }
    }
}
}   // namespace f4m_1403c8650

// @f4 0x1403c86e0
// `anonymous namespace'::AttachToPortalInRoom   tesobjectcell.cpp:5456
namespace f4m_1403c86f0 {
class NiBound {
public:
  NiPoint3 m_kCenter;
  float m_fRadius;
};

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
  NiPlane();
};

class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};

template <class T> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  T &GetAt(unsigned short usIndex) const { return m_pBase[usIndex]; }
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  char m_objectNET[0x20];
  NiNode *m_pkParent;      // 0x28
  char m_transforms[0x80]; // 0x30 m_kLocal, m_kWorld
  NiBound m_kWorldBound;   // 0xb0
  char m_rest[0x60];
  NiNode *GetParent() const { return m_pkParent; }
};

class NiNode : public NiAVObject {
public:
  NiTArray<NiAVObject *> m_kChildren; // 0x120
  NiAVObject *GetAt(unsigned int i) const {
    if (i < m_kChildren.GetSize())
      return m_kChildren.GetAt(i);
    return 0;
  }
};

template <class T> class NiTListItem {
public:
  NiTListItem *m_pkNext;
  NiTListItem *m_pkPrev;
  T m_element;
};
typedef void *NiTListIterator;

template <class T> class NiTPointerList {
public:
  NiTListItem<T> *m_pkHead;
  NiTListItem<T> *m_pkTail;
  unsigned int m_uiCount;
  unsigned int GetSize() const { return m_uiCount; }
  NiTListIterator GetHeadPos() const { return m_pkHead; }
  T GetNext(NiTListIterator &kPos) const {
    const T &element = static_cast<NiTListItem<T> *>(kPos)->m_element;
    kPos = static_cast<NiTListItem<T> *>(kPos)->m_pkNext;
    return element;
  }
};

class BSOcclusionPlane {
public:
  char m_occlusionPlane[0x130];
  bool TestIntersection(const NiBound &aBound);
};

class BSPortal : public BSOcclusionPlane {
public:
  class BSMultiBoundRoom *pMultiBoundRoom[2]; // 0x130
  NiNode *spSharedGeometry;                   // 0x140 (NiPointer<BSPortalSharedNode>)
};

class BSMultiBoundRoom;
class BSMultiBoundNode : public NiNode {
public:
  struct Methods {
    void *inherited[67];
    BSMultiBoundRoom *(*GetMultiBoundRoom)(BSMultiBoundNode *); // slot 67 (+0x218)
  };
  char m_multiBound[0x150 - sizeof(NiNode)];
  BSMultiBoundRoom *GetMultiBoundRoom() { return (*reinterpret_cast<Methods **>(this))->GetMultiBoundRoom(this); }
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
  NiTPointerList<BSPortal *> lPortalList; // 0x150
};

class BSPortalGraph {
public:
  void AttachAlwaysRenderChild(NiAVObject *pkChild);
  void DetachAlwaysRenderChild(NiAVObject *pkChild);
};

struct LOADED_CELL_DATA {
  char m_maps[0x1c0];
  NiNode *spCell3D; // 0x1c0 (NiPointer<NiNode>)
};

class TESObjectCELL : public TESForm {
public:
  char m_cellData[0xd0 - sizeof(TESForm)];
  LOADED_CELL_DATA *pLoadedData; // 0xd0
  NiNode *ActorNode() const;
  NiNode *DynamicNode() const;
  static void QueueAttachChild(TESObjectREFR *apRef, NiNode *apParent, bool aMultiboundTest);
};

// Clears the reference's multibound before choosing its new parent.
extern void TESObjectREFR_SetMultiBoundRef(TESObjectREFR *self, TESObjectREFR *apRef);

static inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; // ACHR
}

// src: PC_PDB_2019 0x1403c86f0
bool AttachToPortalInRoom(TESObjectCELL *const apCell, BSMultiBoundNode *const apRoomNode,
                          TESObjectREFR *const apRef, NiAVObject *const apChild,
                          BSPortalGraph *const apPortalGraph) {
  bool bAttached = false;
  bool bFoundPortal = false;
  BSMultiBoundRoom *pRoom = apRoomNode->GetMultiBoundRoom();
  NiTPointerList<BSPortal *> &portals = pRoom->lPortalList;
  if (portals.GetSize() > 0) {
    NiFrustumPlanes boxPlanes;
    NiTListIterator kPos = portals.GetHeadPos();
    BSPortal *pFirstPortal = 0;
    bool bIsActor = AsActor(apRef) != 0;
    while (kPos && !bAttached) {
      BSPortal *pPortal = portals.GetNext(kPos);
      if (pPortal && pPortal->TestIntersection(apChild->m_kWorldBound)) {
        TESObjectREFR_SetMultiBoundRef(apRef, 0);
        if (!bFoundPortal) {
          pFirstPortal = pPortal;
          bFoundPortal = true;
        } else {
          NiNode *pParent = apChild->GetParent();
          bAttached = true;
          if ((!bIsActor && pParent != apCell->DynamicNode()) || (bIsActor && pParent != apCell->ActorNode())) {
            if (!AsActor(apRef)) {
              apPortalGraph->AttachAlwaysRenderChild(apChild);
              if (pParent)
                TESObjectCELL::QueueAttachChild(apRef, 0, false);
            } else {
              NiNode *pCell3D = apCell->pLoadedData ? apCell->pLoadedData->spCell3D : 0;
              if (pCell3D) {
                NiNode *pNode = static_cast<NiNode *>(pCell3D->GetAt(0));
                if (pNode)
                  TESObjectCELL::QueueAttachChild(apRef, pNode, false);
              }
            }
          }
        }
      }
    }
    if (bFoundPortal && !bAttached) {
      NiNode *pPortalNode = pFirstPortal->spSharedGeometry;
      if (apChild->GetParent() != pPortalNode) {
        apPortalGraph->DetachAlwaysRenderChild(apChild);
        TESObjectCELL::QueueAttachChild(apRef, pPortalNode, false);
      }
    }
  }
  if (!bFoundPortal && apChild->GetParent() != apRoomNode) {
    apPortalGraph->DetachAlwaysRenderChild(apChild);
    TESObjectCELL::QueueAttachChild(apRef, apRoomNode, false);
  }
  return bAttached;
}
}   // namespace f4m_1403c86f0

// @f4 0x1403c88e0
// `anonymous namespace'::CheckRefAgainstBound   tesobjectcell.cpp:5546
namespace f4m_1403c88f0 {
uint64_t TESObjectREFR_QBoundInsideMultibound(uint64_t, uint64_t);

bool CheckRefAgainstBound_f(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x140);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = TESObjectREFR_QBoundInsideMultibound(arg1, value2);
        return static_cast<uint8_t>(callResult1) != 0;
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_1403c88f0

// @f4 0x1403c8910
// `anonymous namespace'::AttemptPortalListAttach   tesobjectcell.cpp:5599
namespace f4m_1403c8920 {
class NiNode;
class TESObjectCELL;
class TESWorldSpace;
class BSPortal;
class BSPortalGraph;
class BSMultiBoundRoom;
struct LOADED_CELL_DATA;
class NiCollisionObject;

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();

    unsigned char unk010[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();

    void* m_kChildrenVftable;
    NiAVObject** m_pChildrenBase;
    unsigned short m_usChildrenMaxSize;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenGrowBy;
    unsigned char unk138[0x8];

    unsigned int GetArrayCount() const { return m_usChildrenSize; }
    NiAVObject* GetAt(unsigned int auiIndex) const { return m_pChildrenBase[auiIndex]; }
};

typedef void* NiTListIterator;

template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerList
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T GetNext(NiTListIterator& kPos) const
    {
        // Q14: binding m_element by reference before advancing kPos matches the dead lea [rbx+0x10]
        // and argument-move order emitted by the original NiTPointerListBase::GetNext.
        const T& element = static_cast<NiTListItem<T>*>(kPos)->m_element;
        kPos = static_cast<NiTListItem<T>*>(kPos)->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

class BSOcclusionPlane : public NiRefObject
{
public:
    virtual ~BSOcclusionPlane();

    bool TestIntersection(const NiBound& aBound);

private:
    unsigned char unk010[0x120];
};

class BSPortal : public BSOcclusionPlane
{
public:
    BSMultiBoundRoom* pMultiBoundRoom[2];
    NiNode* spSharedGeometry;
};

class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    void DetachAlwaysRenderChild(NiAVObject* pkChild);

    unsigned char unk010[0x18];
    NiTPointerList<BSPortal*> lPortalList;
    unsigned char unk040[0x88];
};

struct LOADED_CELL_DATA
{
    unsigned char unk000[0x1b8];
    BSPortalGraph* spPortalGraph;
    NiNode* spCell3D;
    unsigned char unk1c8[0x50];
};

class TESWorldSpace
{
public:
    BSPortalGraph* GetPortalGraph();
};

class TESObjectCELL : public TESForm
{
public:
    enum CELL_CULL_NODE
    {
        CCN_ACTOR = 0,
        CCN_MARKER = 1,
        CCN_LAND = 2,
        CCN_STATIC = 3,
        CCN_DYNAMIC = 4,
        CCN_OCCLUSION_PLANE = 5,
        CCN_PORTAL = 6,
        CCN_MULTIBOUND = 7,
        CCN_COLLISION = 8,
        CCN_LIGHT_MARKER = 9,
        CCN_SOUND_MARKER = 10,
        CCN_WATER = 11,
        NUM_CCN = 12
    };

    unsigned char unk020[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unk042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unk0d8[0x18];

    static void QueueAttachChild(TESObjectREFR* apRef, NiNode* apParent, bool aMultiboundTest);
};

namespace
{
void MoveToAlwaysRender(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild,
                        BSPortalGraph* const apPortalGraph);

// src: PC_PDB_2019 0x1403c8920
bool AttemptPortalListAttach(TESObjectCELL* const apCell, TESObjectREFR* const apRef, NiAVObject* const apChild)
{
    BSPortalGraph* apPortalGraph;
    if (apCell->pLoadedData && apCell->pLoadedData->spPortalGraph)
        apPortalGraph = apCell->pLoadedData->spPortalGraph;
    else if ((apCell->sCellFlags & 1) == 0 && apCell->pWorldSpace)
        apPortalGraph = apCell->pWorldSpace->GetPortalGraph();
    else
        apPortalGraph = 0;

    NiTListIterator kPos = apPortalGraph->lPortalList.GetHeadPos();
    bool bFoundSecond = false;
    // Q14: taking the world bound reference before the loop hoists lea [r12+0xb0] and matches register allocation.
    const NiBound& kWorldBound = apChild->m_kWorldBound;
    BSPortal* apFirstPortal = 0;
    if (kPos)
    {
        do
        {
            if (bFoundSecond)
                break;
            BSPortal* apPortal = apPortalGraph->lPortalList.GetNext(kPos);
            if (apPortal->TestIntersection(kWorldBound))
            {
                if (!apFirstPortal)
                    apFirstPortal = apPortal;
                else
                    bFoundSecond = true;
            }
        } while (kPos);
    }

    bool bAttached = false;
    if (bFoundSecond)
    {
        NiAVObject* apCellNode;
        if (apCell->pLoadedData && apCell->pLoadedData->spCell3D &&
            TESObjectCELL::CCN_DYNAMIC < apCell->pLoadedData->spCell3D->GetArrayCount())
            apCellNode = apCell->pLoadedData->spCell3D->GetAt(TESObjectCELL::CCN_DYNAMIC);
        else
            apCellNode = 0;

        if (apChild->m_pkParent == apCellNode)
            bAttached = true;
        else
        {
            // Q14: ternary null-check mirrors inline AsActor() (kFormType_ACHR = 0x41) to produce cmove+test.
            TESObjectREFR* apActorRef = apRef->cFormType == 0x41 ? apRef : 0;
            if (!apActorRef)
                MoveToAlwaysRender(apCell, apRef, apChild, apPortalGraph);
            bAttached = true;
        }
    }
    else if (apFirstPortal)
    {
        NiNode* apPortalNode = apFirstPortal->spSharedGeometry;
        if (apChild->m_pkParent == apPortalNode)
            bAttached = true;
        else
        {
            apPortalGraph->DetachAlwaysRenderChild(apChild);
            TESObjectCELL::QueueAttachChild(apRef, apPortalNode, false);
            bAttached = true;
        }
    }
    return bAttached;
}
}
}   // namespace f4m_1403c8920

// @f4 0x1403c8de0
// <lambda_d93f6496e6a40c22deeaa00a2d85fa79>::operator()   tesobjectcell.cpp:6551
namespace f4m_1403c8df0 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(void*);

int lambda_d93f6496_op_call()
{
    DynamicNavmesh_ApplyActivePrecutsToNavmesh(DAT_1458e0ae8);
    return 1;
}
}   // namespace f4m_1403c8df0

// @f4 0x1403c8e00
// <lambda_d93f6496e6a40c22deeaa00a2d85fa79>::<helper_func_cdecl>   tesobjectcell.cpp:6554
namespace f4m_1403c8e10 {
extern void* DAT_1458e0ae8;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(void*, void*);

int lambda_d93f6496(void* apArg1)
{
    DynamicNavmesh_ApplyActivePrecutsToNavmesh(DAT_1458e0ae8, apArg1);
    return 1;
}
}   // namespace f4m_1403c8e10

// @f4 0x1403c9290
// <lambda_a53cbaf1416361b0d5d89f7982571e9c>::operator()   tesobjectcell.cpp:7840
namespace f4m_1403c92a0 {
// src: reasoned name (unknown) - element activation dispatch

struct Obj;

struct VTable
{
    void* slots[0xB1];                      // +0x000 .. +0x587
    void (*fn588)(Obj* self, bool flag);    // +0x588
};

struct Obj
{
    VTable* vtbl;                 // +0x000
    uint8_t pad1[0x1A - 8];
    uint8_t type;                 // +0x01A
    uint8_t pad2[0xE0 - 0x1B];
    Obj*    other;                // +0x0E0
    uint8_t pad3[0x478 - 0x0E8];
    int32_t field478;             // +0x478
};

void TESObjectREFR_InitFromLeveledItemBase(Obj* a1, uint32_t a2);
bool TESObjectREFR_GetRefRespawns(Obj* self);
bool TESObjectREFR_HasNonStartsEnabledAlias(Obj* self);
bool Actor_ShouldActorReset(Obj* self, int32_t which, bool flag);
void Actor_RecalcLeveledActor(Obj* self, int32_t idx);

void lambda_a53cbaf1_op_call(int32_t* a1, Obj* a2)
{
    int32_t kind = a2->other->type;

    if (kind == 0x1F || kind == 0x2A)
    {
        a2->vtbl->fn588(a2, TESObjectREFR_GetRefRespawns(a2) == 0);
        return;
    }
    if (kind != 0x2D)
    {
        TESObjectREFR_InitFromLeveledItemBase(a2, kind);
        return;
    }

    Obj* target = (a2->type == 0x41) ? a2 : 0;
    if (target->field478 != 0)
    {
        if (!Actor_ShouldActorReset(target, *a1, true))
            return;
    }
    if (TESObjectREFR_HasNonStartsEnabledAlias(target))
        return;

    Actor_RecalcLeveledActor(target, -1);
    target->vtbl->fn588(target, TESObjectREFR_GetRefRespawns(target) == 0);
}
}   // namespace f4m_1403c92a0

// @f4 0x1403c93a0
// `anonymous namespace'::RefUnloadHelper   tesobjectcell.cpp:8769
namespace f4m_1403c93b0 {
class Object_1403c93b0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Notify();                  // 0x5e0 (index 188)
    virtual void Slot189();
    virtual void Slot190();
    virtual void Detach(uint32_t flags);     // 0x5f8 (index 191)
};

struct World_1403c93b0
{
    char pad00[0x360];
    uint32_t flags;
};

bool BGSSaveLoadGame_GetOldChange(World_1403c93b0* world, Object_1403c93b0* object, uint32_t mode);
void BGSSaveLoadGame_UnloadForm(World_1403c93b0* world, Object_1403c93b0* object, uint32_t mode);
bool TESObjectREFR_MoveToEditorLocation(Object_1403c93b0* object, void* arg, uint32_t mode);
void* TESObjectREFR_GetHandle(Object_1403c93b0* object, void* out);
void DeferredDeleter_Add(void* value);

extern World_1403c93b0* pSaveLoadGame;
extern Object_1403c93b0* TESObjectREFR_pPlayerRefr;

void RefUnloadHelper_f(Object_1403c93b0* object, void* arg)
{
    object->Notify();
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, object, 0);
    bool handled = false;
    if (bool(pSaveLoadGame->flags >> 1 & 1))
    {
        if (BGSSaveLoadGame_GetOldChange(pSaveLoadGame, object, 8))
            handled = TESObjectREFR_MoveToEditorLocation(object, arg, 0);
    }
    if (!handled && object != TESObjectREFR_pPlayerRefr)
    {
        object->Detach(0);
        char buffer[8];
        DeferredDeleter_Add(TESObjectREFR_GetHandle(object, buffer));
    }
}
}   // namespace f4m_1403c93b0

// @f4 0x1403c9450
// <lambda_b592087fabf639964ec924c70b8d2c28>::operator()   tesobjectcell.cpp:8832
namespace f4m_1403c9460 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct FUN_1403c9460_Struct {
    void* unk00;
};

struct FUN_1403c9460_Ref {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
};

extern "C" int lambda_b592087f_op_call(FUN_1403c9460_Struct* self, void* value)
{
    void* result = BSTObjectArena_Reserve(self->unk00);
    if (result != nullptr) {
        *reinterpret_cast<void**>(result) = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_1403c9460_Ref*>(value)->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_1403c9460

// @f4 0x1403c94a0
// <lambda_0a52b60d259b96c7ed2f6c50156a8cdb>::operator()   tesobjectcell.cpp:8845
namespace f4m_1403c94b0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t tag;
    uint8_t unk1B;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    volatile long refCount;
    uint8_t unk2C[0x2D4];
    void* linked;
};

struct Settings
{
    uint8_t unk000[0x360];
    uint32_t flags;
};

struct GameConfig
{
    uint8_t unk000[0x100D];
    uint8_t allowAttach;
};

struct Owner
{
    void* item;
};

struct RefPtr
{
    RefObject* object;
};

extern Settings* pSaveLoadGame;
extern GameConfig* DAT_1458cf080;

bool TESObjectREFR_GetRefPersists(RefObject* object);
RefObject* TESForm_GetFile(RefObject* object, int32_t index);
bool TESFile_GetMaster(RefObject* object);
RefPtr* BSTObjectArena_Reserve(void* item);
void Actor_MovetoLow(RefObject* object, bool enable);

int32_t lambda_0a52b60d_op_call(Owner* owner, RefObject** slot, uint8_t* out)
{
    int32_t value = (*slot != 0 && !TESObjectREFR_GetRefPersists(*slot)
        && (TESForm_GetFile(*slot, -1) == 0
            || TESFile_GetMaster(TESForm_GetFile(*slot, -1)))) ? 1 : 0;
    *out = (uint8_t)value;
    if (*out)
    {
        RefObject* found = *slot;
        RefObject* form = found->tag == 0x41 ? found : 0;
        bool blocked = (pSaveLoadGame->flags >> 1) & 1;
        if (form != 0 && form->linked != 0
            && !blocked
            && DAT_1458cf080->allowAttach == 0)
        {
            Actor_MovetoLow(form, true);
            *out = TESObjectREFR_GetRefPersists(form) ? 0 : 1;
        }
        if (*out)
        {
            RefPtr* target = BSTObjectArena_Reserve(owner->item);
            if (target != 0)
            {
                target->object = *slot;
                RefObject* object = *slot;
                if (object != 0)
                    _InterlockedIncrement(&object->refCount);
                target->object = object;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403c94b0

// @f4 0x1403c95b0
// ResetParticleUpdates   tesobjectcell.cpp:9973
namespace f4m_1403c95c0 {
// addr: 0x1403c95c0
// src: reasoned from disassembly
extern "C" void BSParticleSystemManager_FlushAddQueue(void* mgr);
struct ParticleEvent_1403c95c0 { float f; unsigned long long a; unsigned long long b; unsigned int c; };
struct Saved_1403c95c0 { unsigned int old; };
extern void* BSParticleSystemManager_spInstance;
extern __declspec(thread) unsigned int etMemContextS;
void ResetParticleUpdates_f() {
    Saved_1403c95c0 s; s.old = etMemContextS;
    etMemContextS = 0x3e;
    if (BSParticleSystemManager_spInstance) {
        BSParticleSystemManager_FlushAddQueue(BSParticleSystemManager_spInstance);
        ParticleEvent_1403c95c0 ev;
        ev.a = 0; ev.b = 0; ev.c = 0; ev.f = 0.0f;
        (*(void(***)(void*, void*))BSParticleSystemManager_spInstance)[0x210/8](BSParticleSystemManager_spInstance, &ev);
    }
    etMemContextS = s.old;
}
}   // namespace f4m_1403c95c0

// @f4 0x1403c9650
// <lambda_6fc55f352085a2bc2c2c198bb7ccd94e>::operator()   tesobjectcell.cpp:10368
namespace f4m_1403c9660 {
extern "C" void BSPortalGraph_AttachQAlwaysRenderChild(void* a, void* b);
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* a, void* b);
extern "C" void* DAT_1458d0aa8;

struct RefCounted_1403c9660 {
    void** vtable;
    long refCount;
};

extern "C" int lambda_6fc55f35_op_call(void** self, RefCounted_1403c9660** other)
{
    RefCounted_1403c9660* obj = *other;
    if (obj != nullptr) {
        BSPortalGraph_AttachQAlwaysRenderChild(*self, obj);
        BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(DAT_1458d0aa8, *other);
    }
    RefCounted_1403c9660* p = *other;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted_1403c9660*)>(vt[1])(p);
        }
    }
    return 1;
}
}   // namespace f4m_1403c9660

// @f4 0x1403c96b0
// <lambda_f046df7c4d8e9849bcb830b31e49eb81>::operator()   tesobjectcell.cpp:10661
namespace f4m_1403c96c0 {
extern "C" void BSPortalGraph_DetachQAlwaysRenderChild(void* a, void* b);
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* a, void* b);
extern "C" void* DAT_1458d0aa8;

struct RefCounted_1403c9660 {
    void** vtable;
    long refCount;
};

extern "C" int lambda_f046df7c_op_call(void** self, RefCounted_1403c9660** other)
{
    RefCounted_1403c9660* obj = *other;
    if (obj != nullptr) {
        BSPortalGraph_DetachQAlwaysRenderChild(*self, obj);
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, *other);
    }
    RefCounted_1403c9660* p = *other;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted_1403c9660*)>(vt[1])(p);
        }
    }
    return 1;
}
}   // namespace f4m_1403c96c0

// @f4 0x1403c9a50
// <lambda_7da93d17d9a3556dcfb12dc1e7f2361e>::operator()   tesobjectcell.cpp:10885
namespace f4m_1403c9a60 {
extern unsigned char DAT_143828470[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int lambda_7da93d17_op_call(void* apArg1, void* apArg2)
{
    bhkNPCollisionObject_SetVelocity(apArg2, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_1403c9a60

// @f4 0x1403c9a80
// <lambda_7da93d17d9a3556dcfb12dc1e7f2361e>::<helper_func_cdecl>   tesobjectcell.cpp:10885
namespace f4m_1403c9a90 {
extern unsigned char DAT_143828470[];
void bhkNPCollisionObject_SetVelocity(void*, void*, void*);

int lambda_7da93d17(void* apArg1)
{
    bhkNPCollisionObject_SetVelocity(apArg1, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_1403c9a90

// @f4 0x1403c9c80
// <lambda_756b4062f9d7512a02caedf2ff50dee9>::operator()   tesobjectcell.cpp:10993
namespace f4m_1403c9c90 {
extern "C" void CELLJobs_Queue3D(void* self, void* a, bool flag);

struct Cls_1403c9c90 {
    uint8_t unk00[0x110];
    void* ptr110;
};

extern "C" int lambda_756b4062_op_call(void* self, Cls_1403c9c90* obj)
{
    void* p = obj->ptr110;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* r = reinterpret_cast<Fn>(vt[0x5b0 / 8])(p);
        if (r != nullptr) {
            return 1;
        }
    }
    CELLJobs_Queue3D(obj, *reinterpret_cast<void**>(self), true);
    return 1;
}
}   // namespace f4m_1403c9c90

// @f4 0x1403c9ce0
// <lambda_acd994bccfedbe3d06206534d32cd6ba>::operator()   tesobjectcell.cpp:11017
namespace f4m_1403c9cf0 {
// addr: 0x1403c9cf0
// src: reasoned

struct NiRTTI_1403c9cf0;
struct NiObjectNET_1403c9cf0;
struct RunAnimationsParams_1403c9cf0;

struct BSPointerHandle_1403c9cf0 {
    uint32_t handle;
    BSPointerHandle_1403c9cf0() : handle(0) {}
    BSPointerHandle_1403c9cf0(const BSPointerHandle_1403c9cf0& other) : handle(other.handle) {}
};

extern NiRTTI_1403c9cf0 BSAttachRefController_ms_RTTI;
extern "C" void* NiObjectNET_GetController(const NiObjectNET_1403c9cf0* self, const NiRTTI_1403c9cf0* rtti);
extern "C" int32_t CELLJobs_QueueRef(BSPointerHandle_1403c9cf0 refHandle, const RunAnimationsParams_1403c9cf0& params);

struct NiTimeController_1403c9cf0 {
    uint8_t unk00[0x90];
    struct NiAVObject_1403c9cf0* targetObject;
};

struct NiObjectNET_1403c9cf0 {
    uint8_t unk00[0x10];
};

struct CollisionObject_1403c9cf0 {
    uint8_t unk00[0x20];
    uint16_t flags;

    bool HasFlagBit13() const {
        return ((uint8_t)(flags >> 13) & 1) != 0;
    }
};

struct NiAVObjectVtable_1403c9cf0 {
    uint8_t pad[0x460];
    NiObjectNET_1403c9cf0* (*getControllerTarget)(NiAVObject_1403c9cf0*);
};

struct NiAVObject_1403c9cf0 {
    NiAVObjectVtable_1403c9cf0* vtable;
    uint8_t unk08[0xe8];
    CollisionObject_1403c9cf0* collisionObject;
};

struct RefHandleData_1403c9cf0 {
    BSPointerHandle_1403c9cf0 handle;
    int32_t queuedResult;
};

struct AttachedRefData_1403c9cf0 {
    RefHandleData_1403c9cf0* refData;
    NiAVObject_1403c9cf0* object;
};

struct RunAnimVisitor_1403c9cf0 {
    const RunAnimationsParams_1403c9cf0* params;

    int32_t lambda_acd994bc_op_call(AttachedRefData_1403c9cf0* data, uint8_t* outFlag) const;
};

int32_t RunAnimVisitor_1403c9cf0::lambda_acd994bc_op_call(AttachedRefData_1403c9cf0* data, uint8_t* outFlag) const {
    *outFlag = 1;
    NiAVObject_1403c9cf0* obj = data->object;
    bool useController = false;
    if (obj->collisionObject) {
        useController = obj->collisionObject->HasFlagBit13();
    }
    if (useController) {
        NiObjectNET_1403c9cf0* target = obj->vtable->getControllerTarget(obj);
        NiTimeController_1403c9cf0* controller = static_cast<NiTimeController_1403c9cf0*>(NiObjectNET_GetController(target, &BSAttachRefController_ms_RTTI));
        if (controller) {
            data->object = controller->targetObject;
            *outFlag = 0;
            return 1;
        }
    } else {
        data->refData->queuedResult = CELLJobs_QueueRef(data->refData->handle, *params);
    }
    return 1;
}
}   // namespace f4m_1403c9cf0

// @f4 0x1403c9da0
// <lambda_30017407497bf15ca7e5e31523d82336>::operator()   tesobjectcell.cpp:11051
namespace f4m_1403c9db0 {
// Flickering-light filter of TESObjectCELL::RunAnimations.  // src: PC_PDB_2019 0x1403c9db0

struct NiPoint3_1403c9db0 {
    float x;
    float y;
    float z;
};

class NiPoint3A_1403c9db0 {
public:
    NiPoint3A_1403c9db0() {}
    NiPoint3A_1403c9db0(const NiPoint3_1403c9db0& pt) { x = pt.x; y = pt.y; z = pt.z; }

    NiPoint3A_1403c9db0 operator-(const NiPoint3A_1403c9db0& pt) const
    {
        NiPoint3A_1403c9db0 r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
        return r;
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    union {
        __m128 m_quad;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSHandleRefObject_1403c9db0 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            ((void(__fastcall*)(BSHandleRefObject_1403c9db0*))m_vtable[1])(this);
    }

    void** m_vtable;
    volatile long m_uiRefCount;
};

class TESObjectREFR_1403c9db0 {
public:
    char pad00[0x20];
    BSHandleRefObject_1403c9db0 handleRef;
    char pad30[0xd0 - 0x30];
    NiPoint3A_1403c9db0 location;
};

struct BSPointerHandle_1403c9db0 {
    unsigned int iBits;
};

struct RunAnimationsParams_1403c9db0;

struct SmartPtr_14000ac90 {
    TESObjectREFR_1403c9db0* m_pObject;
};

class NiPointer_1403c9db0 {
public:
    NiPointer_1403c9db0() : m_pObject(nullptr) {}
    ~NiPointer_1403c9db0()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator TESObjectREFR_1403c9db0*() const { return m_pObject; }
    TESObjectREFR_1403c9db0* operator->() const { return m_pObject; }

    TESObjectREFR_1403c9db0* m_pObject;
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle_1403c9db0* handle, SmartPtr_14000ac90* out);
void CELLJobs_QueueFlickeringLight(BSPointerHandle_1403c9db0* handle, const RunAnimationsParams_1403c9db0* params);
}

struct FlickerFunctor_1403c9db0 {
    const NiPoint3_1403c9db0& cameraPos;
    const float& maxDistanceSq;
    const RunAnimationsParams_1403c9db0& params;
};

int lambda_30017407_op_call(const FlickerFunctor_1403c9db0* self,
    const BSPointerHandle_1403c9db0* arLight, bool* abRemove)
{
    SmartPtr_14000ac90 resolved;
    resolved.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(arLight, &resolved);
    NiPointer_1403c9db0 spref;
    spref.m_pObject = resolved.m_pObject;
    bool missing = (spref.m_pObject == nullptr);
    TESObjectREFR_1403c9db0* object = spref.m_pObject;
    *abRemove = missing;

    if (!missing)
    {
        NiPoint3A_1403c9db0 delta = object->location - NiPoint3A_1403c9db0(self->cameraPos);
        if (!(delta.SqrLength() >= self->maxDistanceSq))
        {
            BSPointerHandle_1403c9db0 handle = *arLight;
            CELLJobs_QueueFlickeringLight(&handle, &self->params);
        }
    }

    return 1;
}
}   // namespace f4m_1403c9db0

// @f4 0x1403c9e90
// <lambda_bda5cc1b620be606e72fa6f86110162e>::operator()   tesobjectcell.cpp:12269
namespace f4m_1403c9ea0 {
struct ObjectFlagBits
{
    uint64_t lowFlags : 32;
    uint64_t middleFlags : 5;
    uint64_t hasUnitWeights : 1;
};

struct WeightedObject;

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const void* GetType() const;
    virtual void* AsGeometry();
    virtual void* AsNode();
    virtual void* AsSwitchNode();
    virtual WeightedObject* AsWeightedObject();

    ObjectFlagBits& Flags()
    {
        return *reinterpret_cast<ObjectFlagBits*>(reinterpret_cast<char*>(this) + 0x108);
    }
};

struct ObjectWeights
{
    float primary;
    float secondary;
    float animationWeight;
    float animationRate;
    float blendTime;
    float blendWeight;
};

struct WeightedObject : SceneObject
{
    ObjectWeights& Weights()
    {
        return *reinterpret_cast<ObjectWeights*>(reinterpret_cast<char*>(this) + 0x1a0);
    }
};

int lambda_bda5cc1b_op_call(void*, SceneObject* object)
{
    const unsigned enabledBit = 14;
    if (object && static_cast<uint8_t>((object->Flags().lowFlags >> enabledBit) & 1))
    {
        WeightedObject* weighted = object->AsWeightedObject();
        if (weighted)
        {
            weighted->Weights().blendWeight = 1.0f;
            weighted->Weights().secondary = 1.0f;
            weighted->Weights().primary = 1.0f;
            weighted->Flags().hasUnitWeights = 1;
        }
    }
    return 1;
}
}   // namespace f4m_1403c9ea0

// @f4 0x1403c9f00
// <lambda_bda5cc1b620be606e72fa6f86110162e>::<helper_func_cdecl>   tesobjectcell.cpp:12274
namespace f4m_1403c9f10 {
struct SceneNode;

struct SceneNodeBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual SceneNode* GetNodeObject();
};

struct SceneNode : SceneNodeBase {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    float    scaleA0;
    float    unk1A4_f;
    float    unk1A8;
    float    unk1AC;
    float    unk1B0;
    float    unk1B4_f;
};

int lambda_bda5cc1b(SceneNode* node)
{
    if (node == 0)
        return 1;

    uint32_t flags = (uint32_t)(node->flags108 >> 14);
    if ((flags & 1) == 0)
        return 1;

    SceneNode* target = node->GetNodeObject();
    if (target == 0)
        return 1;

    uint64_t bit37 = 0x2000000000ULL;
    target->unk1B4_f = 1.0f;
    target->unk1A4_f = 1.0f;
    (&target->scaleA0)[0] = 1.0f;
    target->flags108 |= bit37;
    return 1;
}
}   // namespace f4m_1403c9f10

// @f4 0x1403c9fa0
// <lambda_4406c6e1b5988c7d8ebe5959ac5ba5ff>::operator()   tesobjectcell.cpp:12622
namespace f4m_1403c9fb0 {
// src: PC_PDB_2019 0x1403c9fb0

extern "C" bool TESObjectREFR_IsMarker(void* apRef);
extern "C" void* ExtraDataList_GetPrimitive(void* apList);
extern const void* pPlaneMarker;

typedef void* (__fastcall* PFN_460)(void*);
typedef void (__fastcall* PFN_168)(void*, unsigned char);

void ProcessReference(void* aThis, void* apRef)
{
    int kind = ((int*)((void**)aThis)[0])[0];
    if (kind != 0)
    {
        if (kind != 4)
            return;
        void* base = ((void**)apRef)[0xe0 / 8];
        if (((unsigned char*)base)[0x1a] == 0x22)
            return;
        if (TESObjectREFR_IsMarker(apRef))
            return;
        if (ExtraDataList_GetPrimitive(((void**)apRef)[0x100 / 8]))
            return;
        if (base == pPlaneMarker)
            return;
        void** vt = *(void***)apRef;
        void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
        void** ovt = *(void***)obj;
        ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
        return;
    }
    void* match = ((unsigned char*)apRef)[0x1a] == 0x41 ? apRef : 0;
    if (!match)
        return;
    void** vt = *(void***)apRef;
    void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
    void** ovt = *(void***)obj;
    ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
}
}   // namespace f4m_1403c9fb0

// @f4 0x1403ca080
// <lambda_838016aff36c66bc8d94084289796761>::operator()   tesobjectcell.cpp:12719
namespace f4m_1403ca090 {
extern "C" void NiNode_ForEachChild_2(void* self, void* value);

struct Cls_1403ca090 {
    void* vtable;
};

extern "C" int lambda_838016af_op_call(Cls_1403ca090* self, Cls_1403ca090* other)
{
    if (other != nullptr) {
        void* vtable = *reinterpret_cast<void**>(other);
        void* result = reinterpret_cast<void*(*)(Cls_1403ca090*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x20))(other);
        if (result != nullptr) {
            void* value = self->vtable;
            void* vtable2 = *reinterpret_cast<void**>(other);
            void* result2 = reinterpret_cast<void*(*)(Cls_1403ca090*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable2) + 0x20))(other);
            NiNode_ForEachChild_2(result2, &value);
        }
    }
    return 1;
}
}   // namespace f4m_1403ca090

// @f4 0x1403ca0f0
// <lambda_6544b12fb997c579fb9ef39c92c9386d>::operator()   tesobjectcell.cpp:12739
namespace f4m_1403ca100 {
// A reference-counted engine object: the vtable, then the shared count.  src: reasoned name
class NiRefObject {
public:
    virtual void Unknown0();
    virtual void DeleteThis();
    void IncRef();
    void DecRef();

    volatile long refCount;   // 0x08
};

inline void NiRefObject::IncRef()
{
    _InterlockedIncrement(&refCount);
}

inline void NiRefObject::DecRef()
{
    if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
        DeleteThis();
}

class TESForm {
public:
    uint8_t unknown00[0x20];
    NiRefObject ref;
};

struct FormList {
    void* owner;
};

void* TESObjectREFR_FindReferenceFor3D(uint64_t formID);
void lambda_4406c6e1_op_call(void* owner, TESForm* form);

// Looks a form up by id, hands it to the list's owner and drops the temporary reference.  src: reasoned name
int32_t AddForm(FormList* list, uint64_t formID)
{
    TESForm* form = (TESForm*)TESObjectREFR_FindReferenceFor3D(formID);
    if (form) {
        form->ref.IncRef();
        lambda_4406c6e1_op_call(list->owner, form);
        form->ref.DecRef();
    }
    return 1;
}
}   // namespace f4m_1403ca100

// @f4 0x1403ca160
// <lambda_2d4453cd76f123c175bf7590ea924d6b>::operator()   tesobjectcell.cpp:12722
namespace f4m_1403ca170 {
struct Object_1403ca170;
struct Object2_1403ca170;
struct Object3_1403ca170;

struct Object_1403ca170
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object2_1403ca170
{
    void* m0; // +0x0
};

struct Object3_1403ca170
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* lambda_4406c6e1_op_call(void*, Object_1403ca170*);
Object_1403ca170* TESObjectREFR_FindReferenceFor3D(void*);

int lambda_2d4453cd_op_call(Object2_1403ca170* apArg1, void* apArg2)
{
    Object_1403ca170* result = (Object_1403ca170*)TESObjectREFR_FindReferenceFor3D(apArg2);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m28);
        lambda_4406c6e1_op_call(apArg1->m0, result);
        Object3_1403ca170* sub = (Object3_1403ca170*)&result->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    return 1;
}
}   // namespace f4m_1403ca170

// @f4 0x1403ca1c0
// `anonymous namespace'::SkipVisibleDistantFadeFunc   tesobjectcell.cpp:14005
namespace f4m_1403ca1d0 {
class TESObjectREFR;
class BSFadeNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual const NiAVObject* IsNode() const;
    virtual NiAVObject* IsNode();
    virtual NiAVObject* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();

    bool HasFadeNodeFlag() const
    {
        const uint8_t fadeFlags = static_cast<uint8_t>(flags >> 14);
        return (fadeFlags & 1) ? true : false;
    }

    uint8_t unk008[0x100];  // 008
    uint64_t flags;         // 108
};

class BSFadeNode : public NiAVObject
{
public:
    uint8_t unk110[0x90];     // 110
    float currentFade;        // 1A0
    float currentDecalFade;   // 1A4
    float unk1A8;             // 1A8
    float unk1AC;             // 1AC
    float unk1B0;             // 1B0
    float previousMaxAlpha;   // 1B4
};

struct ReferenceVisit
{
    TESObjectREFR* reference;
};

bool TESObjectREFR_GetVisibleDistant(const TESObjectREFR* reference);
NiAVObject* TESObjectREFR_Get3D(const TESObjectREFR* reference);

// Resets the fade of the reference's loaded fade node to fully visible and marks it for a fade update.
uint32_t SkipVisibleDistantFadeFunc_f(const ReferenceVisit* visit)
{
    if (visit->reference && TESObjectREFR_GetVisibleDistant(visit->reference))
    {
        NiAVObject* model = TESObjectREFR_Get3D(visit->reference);
        if (model && model->HasFadeNodeFlag())
        {
            if (BSFadeNode* node = model->IsFadeNode())
            {
                node->previousMaxAlpha = 1.0f;
                node->currentDecalFade = 1.0f;
                node->currentFade = 1.0f;
                uint64_t& nodeFlags = node->flags;
                nodeFlags |= uint64_t(1) << 37;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403ca1d0

// @f4 0x1403ca260
// <lambda_2057632d83a8d870780b913146ec995c>::operator()   tesobjectcell.cpp:14170
namespace f4m_1403ca270 {
struct Target;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(Target* target, uint8_t key);

// Hands the target the captured key; always continues.
int lambda_2057632d_op_call(const uint8_t* key, Target* const* target)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(*target, *key);
    return 1;
}
}   // namespace f4m_1403ca270

// @f4 0x1403ca480
// <lambda_b622a7c2fb977a7e13787eca75aeddb6>::operator()   tesobjectcell.cpp:14492
namespace f4m_1403ca490 {
void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t lambda_b622a7c2_op_call(void*, void* object)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_QInstance(), object);
    return 1;
}
}   // namespace f4m_1403ca490

// @f4 0x1403ca4b0
// <lambda_b622a7c2fb977a7e13787eca75aeddb6>::<helper_func_cdecl>   tesobjectcell.cpp:14492
namespace f4m_1403ca4c0 {
void* BSTSingletonImplicit_QInstance(void*);
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t lambda_b622a7c2(void* object)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_QInstance(object), object);
    return 1;
}
}   // namespace f4m_1403ca4c0

// @f4 0x1403ca4f0
// <lambda_d5143600663ed2a56124d84ff7d3fd66>::operator()   tesobjectcell.cpp:14525
namespace f4m_1403ca500 {
void bhkNPCollisionObject_ReleaseSystemInstance(void*, void*);

int lambda_d5143600_op_call(void* apArg1, void* apArg2)
{
    bhkNPCollisionObject_ReleaseSystemInstance(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1403ca500

// @f4 0x1403ca510
// <lambda_d5143600663ed2a56124d84ff7d3fd66>::<helper_func_cdecl>   tesobjectcell.cpp:14525
namespace f4m_1403ca520 {
void bhkNPCollisionObject_ReleaseSystemInstance();

int lambda_d5143600()
{
    bhkNPCollisionObject_ReleaseSystemInstance();
    return 0;
}
}   // namespace f4m_1403ca520

// @f4 0x1403ca540
// <lambda_8234332350d775d1ebd6ca421175ec4b>::operator()   tesobjectcell.cpp:14540
namespace f4m_1403ca550 {
void bhkNPCollisionObject_ReleaseSystemInstance(void*, void*);

int lambda_82343323_op_call(void* apArg1, void* apArg2)
{
    bhkNPCollisionObject_ReleaseSystemInstance(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1403ca550

// @f4 0x1403ca560
// <lambda_8234332350d775d1ebd6ca421175ec4b>::<helper_func_cdecl>   tesobjectcell.cpp:14543
namespace f4m_1403ca570 {
void bhkNPCollisionObject_ReleaseSystemInstance();

int lambda_82343323()
{
    bhkNPCollisionObject_ReleaseSystemInstance();
    return 0;
}
}   // namespace f4m_1403ca570

// @f4 0x1403ca590
// <lambda_30bdec808092caaa37e907644cd89280>::operator()   tesobjectcell.cpp:14553
namespace f4m_1403ca5a0 {
void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t lambda_30bdec80_op_call(void*, void* object)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_QInstance(), object);
    return 1;
}
}   // namespace f4m_1403ca5a0

// @f4 0x1403ca5c0
// <lambda_30bdec808092caaa37e907644cd89280>::<helper_func_cdecl>   tesobjectcell.cpp:14553
namespace f4m_1403ca5d0 {
void* BSTSingletonImplicit_QInstance(void*);
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t lambda_30bdec80(void* object)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_QInstance(object), object);
    return 1;
}
}   // namespace f4m_1403ca5d0

// @f4 0x1403ca600
// <lambda_2f03e60bd840cd64ca8da24f58fb71d0>::operator()   tesobjectcell.cpp:14572
namespace f4m_1403ca610 {
uint64_t TESObjectCELL_AddReference(uint64_t, uint64_t, uint32_t);

uint32_t lambda_2f03e60b_op_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb8);
    if (value1 == 0) {
        return 1;
    }
    TESObjectCELL_AddReference(value1, arg2, 0);
    return 1;
}
}   // namespace f4m_1403ca610

// @f4 0x1403ca630
// <lambda_2f03e60bd840cd64ca8da24f58fb71d0>::<helper_func_cdecl>   tesobjectcell.cpp:14578
namespace f4m_1403ca640 {
uint64_t TESObjectCELL_AddReference(uint64_t, uint64_t, uint32_t);

uint32_t lambda_2f03e60b(uint64_t arg1)
{
    if (arg1 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb8);
    if (value1 == 0) {
        return 1;
    }
    TESObjectCELL_AddReference(value1, arg1, 0);
    return 1;
}
}   // namespace f4m_1403ca640

// @f4 0x1403ca6a0
// <lambda_e34f493e14e947691d8305b3f5562f5b>::operator()   tesobjectcell.cpp:14662
namespace f4m_1403ca6b0 {
class NiNode : public NiRefObject {};
struct NodeRef {
    NiNode* ptr;
    NodeRef(NiNode* p) : ptr(p) { if (p) p->IncRefCount(); }
    ~NodeRef() { if(ptr) ptr->DecRefCount(); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
extern RefHandle* TESObjectREFR_GetHandle(TESObjectREFR*, RefHandle*);
struct BSPortal {
    char shape[0x140];
    NiNode* node;
};
extern BSPortal* ExtraDataList_GetPortal(ExtraDataList*);
extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pRoomMarker;
extern TESBoundObject* pPortalMarker;
extern void BSCRC32_GenerateCRC_2(unsigned&, uint64_t, unsigned) throw();
extern void BSCRC32_GenerateCRC(unsigned&, unsigned, unsigned) throw();
struct NodeToRef;
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt(NodeToRef*, void*, unsigned, NiNode* const&, TESObjectREFR* const&, NoOpPreviousValueFunctor&) throw();
extern void BSTScatterTableBase_Rehash(NodeToRef*) throw();
struct NodeToRef {
    char tableState[0x20];
    void* entries;
    static unsigned Hash(NiNode* key) {
        unsigned crc;
        BSCRC32_GenerateCRC_2(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
    __forceinline void Insert(NiNode* const& key, TESObjectREFR* const& value) {
        unsigned hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, previous))
            BSTScatterTableBase_Rehash(this);
    }
};
struct NodeMap { void* traits; NodeToRef kernel; };
struct MultiboundMap {
    struct Entry { RefHandle handle; NiNode* node; Entry* next; };
    char traits[12];
    unsigned capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const RefHandle& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, key.iBits, 0);
        Entry* found = 0;
        if (entries) {
            Entry* slot = entries + (hash & (capacity - 1));
            if (slot && slot->next) {
                do {
                    if (slot->handle.iBits == key.iBits) { found = slot; break; }
                    slot = slot->next;
                } while (slot && slot != sentinel);
            }
        }
        return found;
    }
};
struct LoadedCellData { char nodes[0x60]; MultiboundMap multibounds; };
class TESWorldSpace {
public:
    char worldData[0x168];
    MultiboundMap* pMultiboundRefMap;
};
class TESObjectCELL : public TESForm {
public:
    char cellComponents[0x20];
    unsigned short sCellFlags;
    char references[0x86];
    TESWorldSpace* pWorldSpace;
    LoadedCellData* pLoadedData;
};
struct RefMethods {
    void* inherited[0x8c];
    NiNode* (*Get3D)(TESObjectREFR*);
};
struct lambda_e34f493e14e947691d8305b3f5562f5b {
    TESObjectCELL* cell;
    NodeMap* map;
    int operator()(TESObjectREFR* apRef) const;
};
// src: PC_PDB_2019 0x1403ca6b0
int lambda_e34f493e14e947691d8305b3f5562f5b::operator()(TESObjectREFR* apRef) const {
    TESObjectREFR* reference = apRef;
    if ((*reinterpret_cast<RefMethods**>(reference))->Get3D(reference)) {
        TESBoundObject* base = reference->data.pObjectReference;
        if (base == pBoundMarker || base == pRoomMarker) {
            MultiboundMap* multibounds = (cell->sCellFlags & 1) ? &cell->pLoadedData->multibounds : cell->pWorldSpace->pMultiboundRefMap;
            RefHandle handle;
            const MultiboundMap::Entry* entry = multibounds->Find(*TESObjectREFR_GetHandle(reference, &handle));
            if (entry) {
                NodeRef node(entry->node);
                if(node.ptr) { NiNode* key = node.ptr; map->kernel.Insert(key, apRef); }
            }
        } else if (base == pPortalMarker) {
            NiNode* node = ExtraDataList_GetPortal(reference->spExtraList.pPtr)->node;
            if (node) { NiNode* key = node; map->kernel.Insert(key, apRef); }
        }
    }
    return 1;
}
}   // namespace f4m_1403ca6b0

// @f4 0x1403cad00
// <lambda_47e2fdd8333c67c157fc3f37063e8e0a>::operator()   tesobjectcell.cpp:15269
namespace f4m_1403cad10 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

extern const float DAT_142c48d60;   // 1.0f

class TESObjectREFR
{
public:
	char pad000[0xd0];
	float locationX;   // data.location
	float locationY;
};

struct EXTERIOR_DATA
{
	int cellX;
	int cellY;
};

class TESObjectCELL
{
public:
	enum
	{
		CF_INTERIOR = 1
	};

	bool IsInterior() const { return (cellFlags & CF_INTERIOR) != 0; }

	int GetDataX() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellX;
		return 0;
	}

	int GetDataY() const
	{
		if (!IsInterior() && pCellDataExterior)
			return pCellDataExterior->cellY;
		return 0;
	}

	char pad000[0x40];
	unsigned char cellFlags;
	char pad041[0xf];
	EXTERIOR_DATA* pCellDataExterior;
};

inline int FloorToInt(float v)
{
	float r = (float)(int)v;
	if (!(v - r >= 0.0f))
		r -= DAT_142c48d60;
	return (int)r;
}

struct InnerLambda1403ca960;
BSContainer::ForEachResult lambda_40eac6fc_op_call(const InnerLambda1403ca960* lambda, TESObjectREFR* apRef);

// Captures of the lambda: the cell and the per-reference lambda it forwards to.
struct CellRefLambda1403cad10
{
	TESObjectCELL* pCell;
	const InnerLambda1403ca960* pFunc;
};

// src: PC_PDB_2019 0x1403cad10 (<lambda_47e2fdd8333c67c157fc3f37063e8e0a>::operator(), TESObjectCELL.cpp)
BSContainer::ForEachResult lambda_47e2fdd8_op_call(const CellRefLambda1403cad10* captures, TESObjectREFR* apRef)
{
	if (apRef)
	{
		int x = FloorToInt(apRef->locationX) >> 12;
		int y = FloorToInt(apRef->locationY) >> 12;
		if (x == captures->pCell->GetDataX() && y == captures->pCell->GetDataY())
			lambda_40eac6fc_op_call(captures->pFunc, apRef);
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_1403cad10

// @f4 0x1403cc0c0
// <lambda_dd194855c58ab7dd252817ac9369bf16>::operator()   tesobjectcell.cpp:15564
namespace f4m_1403cc0d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CollectedObjectData;
struct AttachData;

struct ObjectDataMap;
struct FormIDSet;
struct InnerLambda;

bool BSTBTreePolicy_GetAtImpl(const ObjectDataMap* apMap, const unsigned int& arKey, CollectedObjectData*& arOut);
bool BSTBTreePolicy_SetAtImpl(FormIDSet* apSet, const unsigned int& arKey, const unsigned int& arValue);
BSContainer::ForEachResult lambda_d9f67374_op_call(const InnerLambda* apLambda, unsigned int auiFormID, CollectedObjectData* apData, AttachData* apAttach);

inline bool LookupObjectData(const ObjectDataMap* apMap, unsigned int auiKey, CollectedObjectData*& arOut)
{
    return BSTBTreePolicy_GetAtImpl(apMap, auiKey, arOut);
}

inline bool InsertFormID(FormIDSet* apSet, unsigned int auiKey)
{
    return BSTBTreePolicy_SetAtImpl(apSet, auiKey, auiKey);
}

struct CollectRefLambda
{
    const ObjectDataMap* pObjectDataMap;
    CollectedObjectData** ppCollectedData;
    FormIDSet* pVisitedIDs;
    const InnerLambda* pInnerLambda;

    // src: PC_PDB_2019 0x1403cc0d0
    BSContainer::ForEachResult operator()(AttachData* apAttach, TESObjectREFR* apRef) const;
};

BSContainer::ForEachResult CollectRefLambda::operator()(AttachData* apAttach, TESObjectREFR* apRef) const
{
    if (LookupObjectData(pObjectDataMap, apRef->iFormID, *ppCollectedData))
    {
        InsertFormID(pVisitedIDs, apRef->iFormID);
        return lambda_d9f67374_op_call(pInnerLambda, apRef->iFormID, *ppCollectedData, apAttach);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403cc0d0

// @f4 0x1403cc170
// <lambda_cf5dae61d3609b09902aea2664c088d3>::operator()   tesobjectcell.cpp:15576
namespace f4m_1403cc180 {
class NiNode;
struct TESObjectCELL;

// One node of the second key tree the visitor consults: the sorted keys, one child pointer more than there are
// keys, then the key count (the layout the game's own B-tree code walks).
struct CombinedObjectKeyNode {
    uint32_t keys[8];
    CombinedObjectKeyNode* children[9];
    uint32_t count;
};

// The second tree the visitor consults, keyed like the collected objects; its root node lives at +0x10.
struct CombinedObjectKeyTree {
    uint64_t unk00;
    uint64_t unk08;
    CombinedObjectKeyNode* root;

    bool QContainsKeyImpl(const uint32_t& key) const;
};

// The visitor the cell's collected-object tree is walked with. Captures, in order: that second key tree, the
// functor that adds one object, and the cell.
struct lambda_cf5dae61d3609b09902aea2664c088d3 {
    CombinedObjectKeyTree* knownKeys;
    void* addFunctor;
    TESObjectCELL* cell;

    uint32_t operator()(uint32_t auiKey, const void* apData) const;
};

NiNode* TESObjectCELL_CombinedObjectNode(const TESObjectCELL* cell);
void lambda_d9f67374_op_call(void* functor, uint32_t key, const void* data, NiNode* node);

// Whether the tree holds a key: top down, a lower bound among each node's keys, a hit ends the walk, otherwise the
// child at that index. The empty tree answers before the flag is initialised, as in the helper's out-of-line copies.
inline bool CombinedObjectKeyTree::QContainsKeyImpl(const uint32_t& key) const
{
    if (!root)
        return false;
    const CombinedObjectKeyNode* node = root;
    bool result = false;
    while (node) {
        // Q14: count, low and high are declared in this order on purpose; it is what gives the walk its registers
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t high = count;
        while (low < high) {
            uint32_t mid = (high + low) >> 1;
            if (key <= node->keys[mid])
                high = mid;
            else
                low = mid + 1;
        }
        if (high < count && node->keys[high] == key) {
            result = true;
            break;
        }
        node = node->children[high];
    }
    return result;
}

// Adds one collected object unless its key is already in the second tree: under the cell's combined object node,
// or straight to the functor when bit 30 of the key is set. Always answers "continue" (1).
// src: PC_PDB_2019 0x1403cc180
uint32_t lambda_cf5dae61d3609b09902aea2664c088d3::operator()(uint32_t auiKey, const void* apData) const
{
    if (!knownKeys->QContainsKeyImpl(auiKey)) {
        NiNode* objectNode;
        if ((auiKey & 0x40000000u) == 0) {
            objectNode = TESObjectCELL_CombinedObjectNode(cell);
            lambda_d9f67374_op_call(addFunctor, auiKey, apData, objectNode);
        } else {
            lambda_d9f67374_op_call(addFunctor, auiKey, apData, 0);
        }
    }
    return 1;
}
}   // namespace f4m_1403cc180

// @f4 0x1403cc250
// <lambda_e42659673cec1ce316f6396c08019070>::operator()   tesobjectcell.cpp:15591
namespace f4m_1403cc260 {
extern "C" void* TESObjectCELL_CombinedObjectNode(void* self);
extern "C" void lambda_d9f67374_op_call(void* self, uint32_t flags, void* a, void* b);

struct Cls_1403cc260 {
    void* vtable;
    void* unk08;
};

extern "C" void lambda_e4265967_op_call(Cls_1403cc260* self, uint32_t flags, void* r8)
{
    void* r9;
    if ((flags & 0x40000000U) != 0) {
        void* q = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->unk08) + 0xd0);
        if (q != nullptr) {
            void* r = *reinterpret_cast<void**>(static_cast<uint8_t*>(q) + 0x1c0);
            if (r != nullptr && static_cast<uint16_t>(9) < *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(r) + 0x132)) {
                void* s = *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 0x128);
                r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(s) + 0x48);
            } else {
                r9 = nullptr;
            }
        } else {
            r9 = nullptr;
        }
    } else {
        r9 = TESObjectCELL_CombinedObjectNode(self->unk08);
    }
    lambda_d9f67374_op_call(self->vtable, flags, r8, r9);
}
}   // namespace f4m_1403cc260

// @f4 0x1403cc2f0
// <lambda_c8770e554950e95bda078162919711e2>::operator()   tesobjectcell.cpp:15218
namespace f4m_1403cc300 {
struct SourceObject;
struct ObjectForm;
struct LinkedForm;
struct Destination;
struct PendingObjects;
struct VisitorState;

struct LinkedForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x220 / sizeof(void*)])();
        Destination* (*GetDestination)(LinkedForm* form);
    };
    const Dispatch* dispatch;
    Destination* GetDestination() { return dispatch->GetDestination(this); }
};

struct ObjectForm
{
    struct Dispatch
    {
        void (*precedingMethods[0x30 / sizeof(void*)])();
        LinkedForm* (*GetLinkedForm)(ObjectForm* form);
    };
    const Dispatch* dispatch;
    LinkedForm* GetLinkedForm() { return dispatch->GetLinkedForm(this); }
};

struct SourceObject
{
    struct Dispatch
    {
        void (*precedingMethods[4])();
        ObjectForm* (*GetForm)(SourceObject* source);
        void (*otherMethods[5])();
        void* (*GetPendingData)(SourceObject* source);
    };
    const Dispatch* dispatch;
    long references;

    ObjectForm* GetForm() { return dispatch->GetForm(this); }
    void* GetPendingData() { return dispatch->GetPendingData(this); }
};

struct ObjectCollector
{
    uint8_t collectorState[0x80];
    PendingObjects& Destinations()
    {
        return *reinterpret_cast<PendingObjects*>(reinterpret_cast<char*>(this) + sizeof(collectorState));
    }
};

SourceObject** BSTObjectArena_Reserve_2(ObjectCollector* collector);
void BSTObjectArena_Add_2(PendingObjects* destinations, Destination* destination);

struct ObjectVisitor
{
    ObjectCollector** collector;
    uint32_t lambda_c8770e55_op_call(SourceObject* source);
};

uint32_t ObjectVisitor::lambda_c8770e55_op_call(SourceObject* source)
{
    if (source->GetPendingData())
    {
        SourceObject** slot = BSTObjectArena_Reserve_2(*collector);
        if (slot)
        {
            *slot = source;
            _InterlockedIncrement(&source->references);
        }
        return 0;
    }
    if (source->GetForm() && source->GetForm()->GetLinkedForm())
    {
        Destination* destination = source->GetForm()->GetLinkedForm()->GetDestination();
        if (destination)
        {
            BSTObjectArena_Add_2(&(*collector)->Destinations(), destination);
            return 2;
        }
    }
    return 0;
}
}   // namespace f4m_1403cc300

// @f4 0x1403cc3d0
// <lambda_9ff6a16c6e9c3d9c98895c881e594324>::operator()   tesobjectcell.cpp:15333
namespace f4m_1403cc3e0 {
class DispatchInterface1403cc3e0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSMeshCombiner_AddTriShape(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, uint32_t, uint64_t, uint64_t);
uint64_t BSMeshCombiner_AddLODTriShape(uint64_t, uint64_t, uint32_t, uint64_t);

uint32_t lambda_9ff6a16c_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1403cc3e0_f*>(arg2)->Invoke();
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x158);
        if (!(value3 != 5)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult2 = BSMeshCombiner_AddLODTriShape(value5, callResult1, 0, value6);
            return 0;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x160);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult2 = BSMeshCombiner_AddTriShape(value7, callResult1, 0, 0, value6, 0, value5, static_cast<uint64_t>(0));
        return 0;
    }
    return 0;
}
}   // namespace f4m_1403cc3e0

// @f4 0x1403cc470
// <lambda_afb794824db76778007dbd7d6e857e6c>::operator()   tesobjectcell.cpp:15375
namespace f4m_1403cc480 {
struct PhysicsSystem_1403cc480;
struct Shape_1403cc480;
struct CollisionObject_1403cc480;
struct FilterInfo_1403cc480;
struct InfoResult_1403cc480;
struct TaggedData_1403cc480;
struct LambdaState_1403cc480;

CollisionObject_1403cc480** BSTObjectArena_Reserve_3(void* arena);
InfoResult_1403cc480* bhkPhysicsSystem_GetBodyCinfo(PhysicsSystem_1403cc480* physics, uint32_t info);
FilterInfo_1403cc480* bhkNPCollisionObject_GetCollisionFilterInfo(CollisionObject_1403cc480* self, FilterInfo_1403cc480* result);
bool bhkNPCollisionObject_IsTrigger(CollisionObject_1403cc480* self);
uint32_t bhkPhysicsSystem_GetNumMotionCinfo(PhysicsSystem_1403cc480* physics);
TaggedData_1403cc480* bhkPhysicsSystem_GetMaterialCinfo(PhysicsSystem_1403cc480* physics, uint16_t index);
int hkString_strCmp(const char* left, const char* right);
int hkString_memCmp(const void* left, const void* right, int count);
Shape_1403cc480* bhkNPCollisionObject_GetShape(CollisionObject_1403cc480* self);
bool bhkUtilFunctions_CanAddToCombinedShape(Shape_1403cc480* shape);

struct FilterInfo_1403cc480 {
    uint32_t flags;                    
};

struct InfoResult_1403cc480 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint16_t unk10;                    
    uint16_t index;                    
};

struct TaggedData_1403cc480 {
    void* name;                        
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    uint64_t unk20;                    
    uint64_t unk28;                    
    uint64_t unk30;                    
    uint64_t unk38;                    
    uint64_t unk40;                    
};

struct CollisionObject_1403cc480 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    uint64_t unk10;                    
    uint64_t unk18;                    
    PhysicsSystem_1403cc480* physics;  
    uint32_t info;                     
};

struct LambdaState_1403cc480 {
    uint8_t* result;                   
    void* arena;                       
    TaggedData_1403cc480* expected;    
};

static inline int compareNames_1403cc480(const char* left, const char* right)
{
    if (left != 0)
    {
        if (right == 0)
            return 1;
        return hkString_strCmp(left, right);
    }
    return right != 0 ? -1 : 0;
}


// src: PC_PDB_2019 0x1403cc480
int lambda_afb79482_op_call(LambdaState_1403cc480* self, CollisionObject_1403cc480* apColObj)
{
    CollisionObject_1403cc480** slot = BSTObjectArena_Reserve_3(self->arena);
    if (slot != 0)
        *slot = apColObj;

    InfoResult_1403cc480* info = bhkPhysicsSystem_GetBodyCinfo(apColObj->physics, apColObj->info);

    int accepted;
    if (*self->result)
    {
        FilterInfo_1403cc480 filter;
        if ((bhkNPCollisionObject_GetCollisionFilterInfo(apColObj, &filter)->flags & 0x7f) == 1)
        {
            if (!bhkNPCollisionObject_IsTrigger(apColObj))
            {
                if (bhkPhysicsSystem_GetNumMotionCinfo(apColObj->physics) == 0)
                {
                    TaggedData_1403cc480* actual = bhkPhysicsSystem_GetMaterialCinfo(apColObj->physics, info->index);
                    TaggedData_1403cc480* expected = self->expected;
                    const char* left = (const char*)((uintptr_t)expected->name & ~(uintptr_t)1);
                    const char* right = (const char*)((uintptr_t)actual->name & ~(uintptr_t)1);
                    if (compareNames_1403cc480(left, right) == 0)
                    {
                        if (hkString_memCmp(&expected->unk08, &actual->unk08, 64) == 0)
                        {
                            Shape_1403cc480* shape = bhkNPCollisionObject_GetShape(apColObj);
                            if (bhkUtilFunctions_CanAddToCombinedShape(shape))
                            {
                                accepted = 1;
                                goto done_1403cc480;
                            }
                        }
                    }
                }
            }
        }
    }
    accepted = 0;
done_1403cc480:
    *self->result = accepted;
    return 0;
}
}   // namespace f4m_1403cc480

// @f4 0x1403cc920
// <lambda_ae3f7c927d75787a5c8af5d9f0f56393>::operator()   tesobjectcell.cpp:15787
namespace f4m_1403cc930 {
// src: PC_PDB_2019 0x1403cc930

class BSFadeNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual BSFadeNode* IsFadeNode();

    bool GetFlagBit(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char pUnknown008[0x108 - 0x8];
    unsigned __int64 uiFlags;
};

namespace BSPreCulledObjects {
void UpdateIDto3DMap(unsigned int auiID, NiAVObject* apObject);
}

namespace BSVisit {
enum BSVisitControl {
    kStop = 0,
    kContinue = 1,
};
}

// The lambda in TESObjectCELL.cpp that gives each pre-culled fade node of a cell an ID: 0xFD000000, the cell's
// grid X and Y (mod 32) and a running counter.
struct FUN_1403cc930_Lambda {
    BSVisit::BSVisitControl lambda_ae3f7c92_op_call(NiAVObject*& arNode) const;

    const int* piCellX;
    const int* piCellY;
    unsigned int* puiCounter;
};

BSVisit::BSVisitControl FUN_1403cc930_Lambda::lambda_ae3f7c92_op_call(NiAVObject*& arNode) const
{
    if (arNode->GetFlagBit(14) && arNode->IsFadeNode()) {
        const unsigned int uiCounter = *puiCounter;
        const unsigned int uiBase = (uiCounter & 0x3FFF) | 0xFD000000;
        int iX = *piCellX % 32;
        int iY = *piCellY % 32;
        if (iX < 0) iX += 32;
        if (iY < 0) iY += 32;
        *puiCounter = uiCounter + 1;
        BSPreCulledObjects::UpdateIDto3DMap((((iX << 5) | iY) << 14) | uiBase, arNode);
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1403cc930

// @f4 0x1403cc9f0
// <lambda_51433d86e0ddbec6246f4d88a4553331>::operator()   tesobjectcell.cpp:15812
namespace f4m_1403cca00 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
};

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(unsigned int, NiAVObject*);
}

// Capture names inferred from the cell coordinates and object index.
struct lambda_51433d86e0ddbec6246f4d88a4553331
{
    int& cellX;
    int& cellY;
    unsigned int& index;
    int operator()(NiAVObject* const& arNode) const;
};

// src: PC_PDB_2019 0x1403cca00
int lambda_51433d86e0ddbec6246f4d88a4553331::operator()(NiAVObject* const& arNode) const
{
    if (static_cast<bool>((arNode->m_uFlags >> 14) & 1) && arNode->IsFadeNode()) {
        unsigned int id = (index & 0x3fff) | 0xfd000000;
        int x = cellX % 32;
        int y = cellY % 32;
        if (x < 0) x += 32;
        if (y < 0) y += 32;
        id |= ((x << 5) | y) << 14;
        ++index;
        BSPreCulledObjects::UpdateIDto3DMap(id, 0);
    }
    return 1;
}
}   // namespace f4m_1403cca00

// @f4 0x1403ccaa0
// <lambda_59306e80583516c659189474861a9262>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403ccab0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_59306e80_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccab0

// @f4 0x1403ccc20
// <lambda_42d163eac6f184953197950174818476>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403ccc30 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_42d163ea_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403ccc30

// @f4 0x1403cccf0
// <lambda_879e4fc764a717f741c018fa00ddcd44>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403ccd00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_879e4fc7_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403ccd00

// @f4 0x1403ccd10
// <lambda_879e4fc764a717f741c018fa00ddcd44>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403ccd20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_879e4fc7(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1403ccd20

// @f4 0x1403ccf20
// <lambda_c78ea2bf053a33010f5c66493be55bf1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403ccf30 {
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

bool lambda_c78ea2bf_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403ccf30

// @f4 0x1403ccfe0
// <lambda_bb39035f80370dd9bc4a628a96084238>::operator()   tesobjectcell.h:833
namespace f4m_1403ccff0 {
void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_AddReference(void*, void*);

uint32_t lambda_bb39035f_op_call(void*, void* object)
{
    BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_QInstance(), object);
    return 1;
}
}   // namespace f4m_1403ccff0

// @f4 0x1403cd020
// <lambda_27a055d12f660b1e4fab961db4ce5fd2>::operator()   tesobjectcell.h:833
namespace f4m_1403cd030 {
void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void*, void*);

uint32_t lambda_27a055d1_op_call(void*, void* object)
{
    BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_QInstance(), object);
    return 1;
}
}   // namespace f4m_1403cd030

// @f4 0x1403cd050
// <lambda_d3d174a356bcda56c563f7e787dfc086>::operator()   niobjectnet.h:127
namespace f4m_1403cd060 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_d3d174a3_op_call()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403cd060

// @f4 0x1403cd0b0
// <lambda_d3d174a356bcda56c563f7e787dfc086>::<helper_func_cdecl>   niobjectnet.h:127
namespace f4m_1403cd0c0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_d3d174a3()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403cd0c0

// @f4 0x1403cd6b0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::ClearEachImpl<BSTBTreePolicy<unsigned int,`anonymous namespa   bstbtree.h:359
namespace f4m_1403cd6c0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1403cd6c0

// @f4 0x1403cd710
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::ClearNode<BSTBTreePolicy<unsigned int,`anonymous namespace':   bstbtree.h:1145
namespace f4m_1403cd720 {
struct Node_1403cd720 {
    uint8_t unk00[0xa0];
    union {
        Node_1403cd720* children[11];
        Node_1403cd720* next;
    };
    uint32_t count;
};

struct Tree_1403cd720;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1403cd720* self, void* node);

struct Tree_1403cd720 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1403cd720* root;
    Node_1403cd720* freeList;

    void BSTBTreePolicy_ClearNode(Node_1403cd720*& nodeRef, void* scratch, bool releaseMem);
};

void Tree_1403cd720::BSTBTreePolicy_ClearNode(Node_1403cd720*& nodeRef, void* scratch, bool releaseMem) {
    Node_1403cd720* node = nodeRef;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node_1403cd720** p = node->children;
            do {
                BSTBTreePolicy_ClearNode(*p, scratch, releaseMem);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(*p, scratch, releaseMem);
        }
        if (releaseMem) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            cap -= 10;
            nodeRef = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        nodeRef = nullptr;
        return;
    }
    nodeRef = nullptr;
}
}   // namespace f4m_1403cd720

// @f4 0x1403cd900
// BSTArray<LOADED_CELL_DATA::AnimatedRefObject,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_1aedf1d03d8338c274d172aa31ce80ee> >   bstarray.h:614
namespace f4m_1403cd910 {
extern "C" int lambda_1aedf1d0_op_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_1403cd910 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_1403cd910 {
    uint64_t* ptr;
    UInt64EndIter_1403cd910(const UInt64Array_1403cd910* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_1403cd910() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_1403cd910::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_1403cd910(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_1aedf1d0_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cd910

// @f4 0x1403cda70
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_30017407497bf15ca7e5e31523d82336> >   bstarray.h:614
namespace f4m_1403cda80 {
extern "C" int lambda_30017407_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1403cda80 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1403cda80 {
    uint32_t* ptr;
    UInt32EndIter_1403cda80(const UInt32Array_1403cda80* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1403cda80() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1403cda80::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1403cda80(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_30017407_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cda80

// @f4 0x1403cdbe0
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::ConditionalRemove<<lambda_acd994bccfedbe3d06206534d32cd6ba> >   bstarray.h:614
namespace f4m_1403cdbf0 {
// src: PC_PDB_2019 0x1403cdbf0
struct RunAnimationsParams;
class TESObjectREFR;

// src: PC_PDB_2019 0x1403c7e30
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    BSUntypedPointerHandle(uint32_t handleValue) : value(0) { value = handleValue; }
    ~BSUntypedPointerHandle() { value = 0; }

    uint32_t value;
};

template <class Object, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle.value) {}
    Handle handle;
};

namespace CELLJobs {
int QueueRef(BSPointerHandle<TESObjectREFR> ref, const RunAnimationsParams& params);  // src: PC_PDB_2019 0x1403c7e30
}

class NiRTTI;
extern "C" const NiRTTI BSAttachRefController_ms_RTTI;

// src: reasoned names for the fields read when selecting and retrieving the animation controller.
class NiTimeController {
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    void* animationData;
};

class NiObjectNET {
public:
    NiTimeController* GetController(const NiRTTI* type) const;  // src: PC_PDB_2019 0x141b97e00
};

struct RefAnimationState {
    uint64_t : 64, : 64, : 64, : 64;

    uint16_t flags;

    bool UsesSceneController() const { return ((flags >> 13) & 1) == 1; }
};

class TESObjectREFR {
    typedef NiObjectNET* (*Get3DFunction)(const TESObjectREFR*);

    const void* const* virtualFunctions;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64;

public:
    uint64_t : 64;
    RefAnimationState* animationState;

    NiObjectNET* Get3D() const {
        return reinterpret_cast<Get3DFunction>(virtualFunctions[140])(this);
    }
};

// src: PC_PDB_2019 0x1403cdbf0 (local type and array allocator).
struct AttachedRefData {
    struct AnimationJob {
        BSPointerHandle<TESObjectREFR> ref;
        int queueIndex;
    };

    AnimationJob* job;
    union {
        TESObjectREFR* ref;
        void* animationData;
    };
};

struct SelectAnimationJob {
    const RunAnimationsParams& params;

    bool operator()(AttachedRefData& entry) const {
        TESObjectREFR* ref = entry.ref;
        RefAnimationState* state = ref->animationState;
        const bool useSceneController = state ? state->UsesSceneController() : false;
        if (useSceneController) {
            NiTimeController* controller = ref->Get3D()->GetController(&BSAttachRefController_ms_RTTI);
            if (controller) {
                entry.animationData = controller->animationData;
                return false;
            }
        } else {
            entry.job->queueIndex = CELLJobs::QueueRef(entry.job->ref, params);
        }

        return true;
    }
};

class BSScrapArrayAllocator {
    class ScrapHeap* heap;

protected:
    AttachedRefData* data;

private:
    uint32_t capacity;
};

class BSTArrayIterator {
public:
    BSTArrayIterator(AttachedRefData* item = nullptr) : item(item) {}
    BSTArrayIterator(AttachedRefData* const& items, uint32_t count, uint32_t index)
        : item(count == 0 ? nullptr : items + index) {}

    ~BSTArrayIterator() {}

    bool operator!=(BSTArrayIterator other) const { return item != other.item; }
    AttachedRefData& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    AttachedRefData* item;
};

class AttachedRefArray : BSScrapArrayAllocator, BSTArrayBase {
    AttachedRefData* FirstItem() const {
        return size == 0 ? nullptr : data;
    }

    bool HasMoreBefore(const BSTArrayIterator& pos, uint32_t stopIndex) const {
        return pos != (stopIndex <= size ? BSTArrayIterator(data, size, stopIndex).item : nullptr);
    }

public:
    void BSTArray_ConditionalRemove(const SelectAnimationJob& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1403cdbf0
void AttachedRefArray::BSTArray_ConditionalRemove(const SelectAnimationJob& aFunctor, bool abRemoveFast) {
    BSTArrayIterator pos(FirstItem());
    while (HasMoreBefore(pos, size)) {
        if (!aFunctor(*pos)) {
            ++pos;
            continue;
        }

        AttachedRefData* items = data;
        const uint32_t index = static_cast<uint32_t>(pos.item - items);
        if (abRemoveFast) {
            const uint32_t tailCount = size - index - 1;
            const uint32_t moveCount = tailCount < 1 ? tailCount : 1;
            MoveItems(items, index, size - moveCount, moveCount, sizeof(AttachedRefData));
            if (--size == 0) {
                pos.item = nullptr;
                continue;
            }
        } else if (size == 1) {
            if (items) {
                size = 0;
                pos.item = nullptr;
                continue;
            }
        } else {
            MoveItems(items, index, index + 1, size - index - 1, sizeof(AttachedRefData));
            --size;
        }
        if (!abRemoveFast && size == 0) {
            pos.item = nullptr;
            continue;
        }
        pos.item = data + index;
    }
}
}   // namespace f4m_1403cdbf0

// @f4 0x1403cdd80
// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ecfda5c3102a05b11775d84485693087> >   bstarray.h:614
namespace f4m_1403cdd90 {
extern "C" int lambda_ecfda5c3_op_call(void* ctx, uint32_t* item, bool* removeFlag);

struct UInt32Array_1403cdd90 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint32_t* Data() const { return static_cast<uint32_t*>(data); }

    uint32_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint32_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint32_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint32_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt32EndIter_1403cdd90 {
    uint32_t* ptr;
    UInt32EndIter_1403cdd90(const UInt32Array_1403cdd90* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt32EndIter_1403cdd90() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt32Array_1403cdd90::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint32_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt32EndIter_1403cdd90(this).ptr && result == 1) {
        removeItem = false;
        result = lambda_ecfda5c3_op_call(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403cdd90

// @f4 0x1403ce600
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_20   bstset.h:102
namespace f4m_1403ce610 {
// BSTScatterTableEntry of the water-update set: item pointer, next pointer. // src: PDB 1.10.155
struct WaterUpdateEntry
{
    void* item;
    WaterUpdateEntry* pNext;
};

// BSTSetBase of water-update callbacks: uiSize at 0x0C, table at 0x28. // src: PDB 1.10.155
struct WaterUpdateSet
{
    char gap0[0x0C];
    uint32_t uiSize;
    char gap10[0x18];
    WaterUpdateEntry* pTable;

    WaterUpdateEntry* end() const { return pTable != nullptr ? pTable + uiSize : nullptr; }
};

// The disabled flag captured by TESObjectCELL::SetWaterObjectsDisabled's lambda. // src: PDB 1.10.155
struct SetDisabledFunctor
{
    unsigned char abDisabled;
};

// BGSWaterCollisionManager::BGSWaterUpdateI::SetDisabled. // src: PDB 1.10.155
extern "C" void __fastcall BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(void* apObject, unsigned char aDisabled);

// An unused slot stops the scan; used ones are handed to the functor. // src: PDB 1.10.155
static bool IsEmpty(const WaterUpdateEntry* cur, const WaterUpdateEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
extern "C" void __fastcall BSTSetBase_ForEach(WaterUpdateSet* aSet, const SetDisabledFunctor* arFunctor)
{
    WaterUpdateEntry* pTable = aSet->pTable;
    WaterUpdateEntry* entry = nullptr;
    WaterUpdateEntry* last = nullptr;
    WaterUpdateEntry* scanEnd = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        scanEnd = aSet->end();
        while (IsEmpty(entry, scanEnd))
            ++entry;
    }
    last = aSet->end();

    while (entry != last)
    {
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(entry->item, arFunctor->abDisabled);
        do
            ++entry;
        while (entry < scanEnd && entry->pNext == nullptr);
    }
}
}   // namespace f4m_1403ce610

// @f4 0x1403ce6a0
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_27a055d12f660b1e4fab961db4ce5fd2> >   bstset.h:102
namespace f4m_1403ce6b0 {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_RemoveReference(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void BSTSetBase_ForEach_2(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        BGSObjectVisibilityManager_RemoveReference(BSTSingletonImplicit_QInstance(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1403ce6b0

// @f4 0x1403ce750
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_2f03e60bd840cd64ca8da24f58fb71d0> >   bstset.h:102
namespace f4m_1403ce760 {
class TESObjectREFR;


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};



class TESObjectCELL
{
public:
    void AddReference(TESObjectREFR* apRef, bool abSkipList);
};
// src: reasoned names (only the parent cell at +0xb8 is used here)
class TESObjectREFR
{
public:
    char cRefData[0xb8];
    TESObjectCELL* pParentCell;
};

// The lambda passed to ForEach: add every reference back to its parent cell.
struct AddToParentCellFunctor
{
    BSContainer::ForEachResult operator()(TESObjectREFR* const& arpRef) const
    {
        if (arpRef && arpRef->pParentCell)
            arpRef->pParentCell->AddReference(arpRef, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<TESObjectREFR*, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<AddToParentCellFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1403ce760
void BSTSetBase_ForEach_3(const TargetSet* apSet, const AddToParentCellFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace f4m_1403ce760

// @f4 0x1403ce7f0
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach<<lambda_51433d86e0ddbec6246f4d88a4553331> >   bstarray.h:700
namespace f4m_1403ce800 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_51433d86_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_2(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_51433d86_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403ce800

// @f4 0x1403ce860
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach<<lambda_5848695de550a773a4b09fb3df422d3c> >   bstarray.h:700
namespace f4m_1403ce870 {
// Hands every non-null pointer in the array to BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject on the global manager DAT_1458d0aa8; returns 1.
// Real name unknown.

struct GlobalManager1458d0aa8;
extern GlobalManager1458d0aa8* DAT_1458d0aa8;

struct ArrayEntry1403ce870;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(GlobalManager1458d0aa8* manager, ArrayEntry1403ce870* entry);

struct EntryArray1403ce870 : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayEntry1403ce870** begin() { ArrayEntry1403ce870** p = 0; if (size) p = (ArrayEntry1403ce870**)data; return p; }
    ArrayEntry1403ce870** end() { ArrayEntry1403ce870** p = 0; if (size) p = (ArrayEntry1403ce870**)data + size; return p; }
};

int BSTArray_ForEach_3(EntryArray1403ce870& entries)
{
    for (ArrayEntry1403ce870** it = entries.begin(), **last = entries.end(); it != last; ++it) {
        if (*it)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, *it);
    }
    return 1;
}
}   // namespace f4m_1403ce870

// @f4 0x1403ce8c0
// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::ForEach<<lambda_6544b12fb997c579fb9ef39c92c9386d> >   bstarray.h:700
namespace f4m_1403ce8d0 {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155

struct NiAVObject;

// NiAVObject vtable prefix  // src: CommonLibF4
struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis();
};

// BSHandleRefObject : NiRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject(); // 0x00
    virtual void DeleteThis();    // 0x08
    unsigned int m_uiRefCount;    // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

void lambda_4406c6e1_op_call(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::ForEach<cull lambda>  // src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_4(AlwaysRenderChildrenArray* apChildren, const CullChildFunctor* apFunctor)
{
    AlwaysRenderChildrenIterator it[1];
    it[0] = apChildren->begin();
    NiAVObject** itEnd = apChildren->end();
    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
        TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(*it[0].pCurrent);
        if (pRef != nullptr) {
            pRef->BSHandleRefObject.IncRefCount();
            lambda_4406c6e1_op_call(apFunctor->fnShowHideRef, pRef);
            pRef->BSHandleRefObject.DecRefCount();
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403ce8d0

// @f4 0x1403cea10
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach<<lambda_ae3f7c927d75787a5c8af5d9f0f56393> >   bstarray.h:700
namespace f4m_1403cea20 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_ae3f7c92_op_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_5(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_ae3f7c92_op_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1403cea20

// @f4 0x1403cea80
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_b592087fabf639964ec924c70b8d2c28> >   bstset.h:102
namespace f4m_1403cea90 {
void BSTScatterTableBase_ForEachImpl_2(void* self, void** value);

void BSTSetBase_ForEach_4(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1403cea90

// @f4 0x1403ceaa0
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_bb39035f80370dd9bc4a628a96084238> >   bstset.h:102
namespace f4m_1403ceab0 {
// Walks a table of 16-byte reference entries and drops the manager's reference
// to each live entry.  src: reasoned from the disassembly

struct RefEntry {
    void* object;
    uint64_t count;
};

struct RefTable {
    uint8_t unknown0[0xc];
    uint32_t capacity;
    uint8_t unknown1[0x18];
    RefEntry* entries;
};

void* BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_AddReference(void* manager, void* object);

static bool IsEmpty(const RefEntry* cur, const RefEntry* end) {
    return cur < end && cur->count == 0;
}

void BSTSetBase_ForEach_5(RefTable* table) {
    RefEntry* last = 0;
    RefEntry* it = 0;
    RefEntry* end = 0;
    if (table->entries) {
        it = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(it, end)) {
            ++it;
        }
    }
    if (table->entries) {
        last = table->entries + table->capacity;
    }
    while (it != last) {
        void* object = it->object;
        BGSObjectVisibilityManager_AddReference(BSTSingletonImplicit_QInstance(), object);
        do {
            ++it;
        } while (IsEmpty(it, end));
    }
}
}   // namespace f4m_1403ceab0

// @f4 0x1403ceb40
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach<<lambda_bda5cc1b620be606e72fa6f86110162e> >   bstarray.h:700
namespace f4m_1403ceb50 {
// addr: 0x1403ceb50
// src: public symbols PC_PDB_2019 0x1403ceb50
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::ForEach instantiated for a lambda in TESObjectCELL.cpp

class BSFadeNode_1403ceb50;

struct Flags_1403ceb50
{
    unsigned __int64 uFlags;
    bool GetBit(unsigned __int64 auiMask) const { return (uFlags & auiMask) != 0; }
    void SetBit(bool abSet, unsigned __int64 auiMask) { if (abSet) uFlags |= auiMask; else uFlags &= ~auiMask; }
};

class NiAVObject_1403ceb50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual BSFadeNode_1403ceb50* IsFadeNode();

    bool GetFlag14() const { return kFlags.GetBit(0x4000); }


    char pad008[0x100];
    Flags_1403ceb50 kFlags;   // 0x108
};

class BSFadeNode_1403ceb50 : public NiAVObject_1403ceb50
{
public:
    char pad110[0x90];
    float fCurrentFade;      // 0x1A0
    float fCurrentDecalFade; // 0x1A4
    char pad1A8[0xC];
    float fFadeScale;        // 0x1B4
};

struct NiPointer_1403ceb50
{
    NiAVObject_1403ceb50* _ptr;
    operator NiAVObject_1403ceb50*() const { return _ptr; }
};

namespace BSContainer
{
    enum ForEachResult_1403ceb50
    {
        kStop = 0,
        kContinue = 1
    };
}

struct FadeLambda_1403ceb50
{
    void operator()(const NiPointer_1403ceb50& aspNode) const
    {
        NiAVObject_1403ceb50* pNode = aspNode;
        if (pNode && pNode->GetFlag14())
        {
            BSFadeNode_1403ceb50* pFade = pNode->IsFadeNode();
            if (pFade)
            {
                pFade->fFadeScale = 1.0f;
                pFade->fCurrentDecalFade = 1.0f;
                pFade->fCurrentFade = 1.0f;
                pFade->kFlags.SetBit(true, 0x2000000000ui64);
            }
        }
    }
};

class NodeArray_1403ceb50
{
public:
    NiPointer_1403ceb50* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;

    bool empty() const { return uiSize == 0; }
    NiPointer_1403ceb50* begin() { return empty() ? 0 : pData; }
    NiPointer_1403ceb50* end() { return empty() ? 0 : pData + uiSize; }

    BSContainer::ForEachResult_1403ceb50 BSTArray_ForEach_6(const FadeLambda_1403ceb50& aFunc);
};

BSContainer::ForEachResult_1403ceb50 NodeArray_1403ceb50::BSTArray_ForEach_6(const FadeLambda_1403ceb50& aFunc)
{
    NiPointer_1403ceb50* pIt = begin();
    NiPointer_1403ceb50* pEnd = end();
    for (; pIt != pEnd; ++pIt)
        aFunc(*pIt);
    return BSContainer::kContinue;
}
}   // namespace f4m_1403ceb50

// @f4 0x1403cebf0
// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_d93f6496e6a40c22deeaa00a2d85fa79> >   bstarray.h:700
namespace f4m_1403cec00 {
// Hands every entry of the array (by address) to the manager in DAT_1458e0ae8 (DynamicNavmesh_ApplyActivePrecutsToNavmesh); returns 1. Real
// names unknown.

struct Manager1403cec00;
extern Manager1403cec00* DAT_1458e0ae8;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(Manager1403cec00* manager, void** entry);

struct EntryArray1403cec00 : BSTArrayHeapAllocator, BSTArrayBase
{
    void** begin() { void** p = 0; if (size) p = (void**)data; return p; }
    void** end() { void** p = 0; if (size) p = (void**)data + size; return p; }
};

int BSTArray_ForEach_7(EntryArray1403cec00& entries)
{
    for (void** it = entries.begin(), **last = entries.end(); it != last; ++it)
        DynamicNavmesh_ApplyActivePrecutsToNavmesh(DAT_1458e0ae8, it);
    return 1;
}
}   // namespace f4m_1403cec00

// @f4 0x1403cec50
// NavMeshArray::ForEach<<lambda_d93f6496e6a40c22deeaa00a2d85fa79> >   navmesharray.h:108
namespace f4m_1403cec60 {
extern BSSpinLock NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

struct Entry;
struct EntryProcessor;
extern EntryProcessor* DAT_1458e0ae8;
void DynamicNavmesh_ApplyActivePrecutsToNavmesh(EntryProcessor* processor, Entry*& entry);

// Walks the items of an EntryArray.
class EntryIterator {
public:
    EntryIterator() : position(0) {}
    Entry*& operator*() const { return *position; }
    EntryIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const EntryIterator& other) const { return position != other.position; }

    Entry** position;
};

// A BSTArray of entries on the heap.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator begin() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data);
        }
        return it;
    }
    EntryIterator end() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry**>(data) + size;
        }
        return it;
    }
};

// Hands every entry to the global processor under the global lock.
void NavMeshArray_ForEach(EntryArray* entries) {
    BSReadWriteLock_LockForRead(&NavMeshArray_ArrayAccessLock);
    for (Entry*& entry : *entries) {
        DynamicNavmesh_ApplyActivePrecutsToNavmesh(DAT_1458e0ae8, entry);
    }
    BSReadWriteLock_UnlockRead(&NavMeshArray_ArrayAccessLock);
}
}   // namespace f4m_1403cec60

// @f4 0x1403cecf0
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_e690760692bbf7265b44fc24dfeec642> >   bstset.h:102
namespace f4m_1403ced00 {
void BSTScatterTableBase_ForEachImpl_3(void* self, void** value);

void BSTSetBase_ForEach_6(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1403ced00

// @f4 0x1403cedc0
// GridCellArray::ForEachAttachedCell<<lambda_9d229b4f7325ee38c0398078a47c0bd9> >   gridcell.h:118
namespace f4m_1403cedd0 {
// An entry stored in a grid cell; the byte at 0x44 holds its kind.
struct GridEntry
{
    uint8_t pad00[0x44];
    uint8_t kind;  // 0x44
};

// A square grid of entries, size cells on each side.
struct EntryGrid
{
    uint8_t pad00[0x10];
    uint32_t size;  // 0x10
};

struct EntryVisitor;

GridEntry** GridCellArray_Get(EntryGrid* grid, uint32_t x, uint32_t y);
int lambda_9d229b4f_op_call(EntryVisitor* visitor, GridEntry* entry);

// Visits every grid entry of kind 8, starting at startEntry when one is given, until the visitor stops returning 1.
int GridCellArray_ForEachAttachedCell(EntryGrid* grid, EntryVisitor* visitor, GridEntry* startEntry)
{
    int result = 1;
    for (uint32_t x = 0; x < grid->size && result == 1; ++x)
    {
        for (uint32_t y = 0; y < grid->size && result == 1; ++y)
        {
            GridEntry* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind == 8)
            {
                if (startEntry)
                {
                    if (startEntry != entry)
                    {
                        continue;
                    }
                    startEntry = 0;
                }
                result = lambda_9d229b4f_op_call(visitor, entry);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403cedd0

// @f4 0x1403cee70
// TESObjectCELL::ForEachAttachedTransitionCell<<lambda_5848695de550a773a4b09fb3df422d3c> >   tesobjectcell.h:640
namespace f4m_1403cee80 {
struct ItemArray_1403cee80
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Holder_1403cee80
{
    char pad00[0xd8];
    ItemArray_1403cee80 items;  // 0xd8
};

struct Owner_1403cee80
{
    char pad00[0xd0];
    Holder_1403cee80* holder;   // 0xd0

    void TESObjectCELL_ForEachAttachedTransitionCell();
};

extern void* DAT_1458d0aa8;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* manager, void* item);

void Owner_1403cee80::TESObjectCELL_ForEachAttachedTransitionCell()
{
    Holder_1403cee80* h = holder;
    if (h)
    {
        ItemArray_1403cee80& a = h->items;
        void** it = a.begin();
        void** last = a.end();
        for (; it != last; ++it)
            if (*it) BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(DAT_1458d0aa8, *it);
    }
}
}   // namespace f4m_1403cee80

// @f4 0x1403cf4d0
// NiNode::ForEachChild<CELLJobs::TransUpdateFunctor>   ninode.inl:64
namespace f4m_1403cf4e0 {
uint32_t CELLJobs_TransUpdateFunctor_op_call(void* context, void* entry);

struct EntryContainer_1403cf4e0
{
    uint8_t unk000[0x128];
    void** entries;
    uint8_t unk130[0x2];
    uint16_t entryCount;
};

uint32_t NiNode_ForEachChild_3(EntryContainer_1403cf4e0* container, void* context)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->entryCount)
            break;
        void* entry = container->entries[index];
        if (entry != 0)
            result = CELLJobs_TransUpdateFunctor_op_call(context, entry);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1403cf4e0

// @f4 0x1403cf740
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,NiPointer<BSMultiBoundNode>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSPo   bstscattertable.h:1505
namespace f4m_1403cf750 {
struct VisitEntry {
    int value;
    uint32_t unk04;
    void* payload;
    void* target;
};

struct VisitList {
    uint32_t unk00;
    uint32_t count;
    uint8_t unk08[0x18];
    VisitEntry* data;
};

int lambda_2c43fc5d_op_call(void* context, int* value, void* payload);

static int VisitOne(void* context, int value, void* payload) {
    return lambda_2c43fc5d_op_call(context, &value, payload);
}

static bool IsEmpty(const VisitEntry* current, const VisitEntry* end) {
    return current < end && current->target == 0;
}

int BSTScatterTableBase_ForEachImpl(VisitList* self, void* context) {
    VisitEntry* limit = 0;
    VisitEntry* it = 0;
    VisitEntry* end = 0;
    if (self->data) {
        it = self->data;
        end = self->data + self->count;
        while (IsEmpty(it, end))
            ++it;
    }
    if (self->data)
        limit = self->data + self->count;
    int result = 1;
    while (it != limit && result == 1) {
        result = VisitOne(context, it->value, &it->payload);
        do {
            ++it;
        } while (it < end && it->target == 0);
    }
    return result;
}
}   // namespace f4m_1403cf750

// @f4 0x1403cf800
// BSTScatterTableBase<BSTScatterTableTraits<NiNode *,TESObjectREFR *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<NiNode *>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<NiNode    bstscattertable.h:1505
namespace f4m_1403cf810 {
struct NiNode;
class CollectedObjectData;

namespace BSContainer
{
enum ForEachResult : int
{
    kStop = 0,
    kContinue = 1
};
}

// The set of form IDs already handed on (BSTScrapSet<unsigned int>, a B-tree policy).
struct BSTObjectArenaScrapAlloc;

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int PAGE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& aKey, const Value& aValue);
};

typedef BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FormIDSet;

// Where a successful map lookup writes the value it found.
struct ObjectDataOut
{
    CollectedObjectData** ppData;
};

// The collected geometry map: a B-tree from form ID to collected object data.
struct CollectedGeomEntry
{
    unsigned int uiKey;
    CollectedObjectData* pValue;
};

struct CollectedGeomNode
{
    CollectedGeomEntry Entries[10];
    CollectedGeomNode* pChildren[11];
    unsigned int uiUsedEntries;
};

struct CollectedGeomMap
{
    void* pAllocator;        // roles of the first two fields are not known
    unsigned __int64 uiSize;
    CollectedGeomNode* pRoot;

    bool GetAt(unsigned int aKey, ObjectDataOut aOut) const
    {
        CollectedGeomNode* pNode = pRoot;
        while (pNode) {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiUsed;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (aKey <= pNode->Entries[uiMid].uiKey)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiUsed && pNode->Entries[uiHigh].uiKey == aKey) {
                *aOut.ppData = pNode->Entries[uiHigh].pValue;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
};

// The array-processing lambda the cell passes in; its body is its own function.
struct lambda_d9f67374fabd858d6f53c7d65ae3d1a3;
BSContainer::ForEachResult lambda_d9f67374_op_call(const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* aClosure, unsigned int aFormID, CollectedObjectData* apData, NiNode* apNode);

// The node-to-reference lambda: its captures, all by reference.
struct lambda_dd194855c58ab7dd252817ac9369bf16
{
    const CollectedGeomMap& collectedgeommap;
    CollectedObjectData*& pobjdata;
    FormIDSet& addedset;
    const lambda_d9f67374fabd858d6f53c7d65ae3d1a3& processarrayfunc;

    BSContainer::ForEachResult operator()(NiNode* apNode, TESObjectREFR* apRef) const;
};

inline BSContainer::ForEachResult lambda_dd194855c58ab7dd252817ac9369bf16::operator()(NiNode* apNode, TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int uiFormID = apRef->GetFormID();
    ObjectDataOut out = { &pobjdata };
    if (collectedgeommap.GetAt(uiFormID, out)) {
        unsigned int uiAdded = apRef->GetFormID();
        addedset.SetAtImpl(uiAdded, uiAdded);
        eResult = lambda_d9f67374_op_call(&processarrayfunc, apRef->GetFormID(), pobjdata, apNode);
    }
    return eResult;
}

// The cell's scatter table from 3D node to reference.
struct BSTScatterTableEntry
{
    NiNode* pKey;
    TESObjectREFR* pValue;
    BSTScatterTableEntry* pNext;   // null for an empty slot
};

struct BSTScatterTableIterator
{
    BSTScatterTableEntry* pEntry;
    BSTScatterTableEntry* pEnd;

    bool AtEmptySlot() const { return pEntry < pEnd && pEntry->pNext == nullptr; }
};

class BSTScatterTableBase
{
public:
    void ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BSTScatterTableEntry* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry* pTable;
};

// src: PC_PDB_2019 0x1403cf810
void BSTScatterTableBase::ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const
{
    BSTScatterTableEntry* pIter = nullptr;
    BSTScatterTableEntry* pIterEnd = nullptr;
    if (pTable) {
        BSTScatterTableIterator begin;
        begin.pEntry = pTable;
        begin.pEnd = begin.pEntry + uiCapacity;
        while (begin.AtEmptySlot())
            ++begin.pEntry;
        pIter = begin.pEntry;
        pIterEnd = begin.pEnd;
    }

    BSTScatterTableEntry* pStop;
    if (pTable)
        pStop = pTable + uiCapacity;
    else
        pStop = nullptr;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pIter != pStop) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(pIter->pKey, pIter->pValue);
        do {
            ++pIter;
        } while (pIter < pIterEnd && pIter->pNext == nullptr);
    }
}
}   // namespace f4m_1403cf810

// @f4 0x1403cf980
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmart   bstscattertable.h:1505
namespace f4m_1403cf990 {
// addr: 0x1403cf990
// src: reasoned from PC_PDB_2019 0x1403cf990
// BSTScatterTableBase::ForEachImpl over a set of water update objects:
// visits every used slot and applies the functor, which sets the disabled
// state on each update.

struct BGSWaterUpdateI_1403cf990;

void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(BGSWaterUpdateI_1403cf990* apUpdate, bool abDisabled);

struct WaterUpdateEntry_1403cf990
{
    static bool IsSlotUnused(const WaterUpdateEntry_1403cf990* apEntry, const WaterUpdateEntry_1403cf990* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    BGSWaterUpdateI_1403cf990* Value; // +0x00
    WaterUpdateEntry_1403cf990* pNext;                          // +0x08
};

struct WaterUpdateFunctor_1403cf990
{
    const bool* pDisabled;
};

struct WaterUpdateTable_1403cf990
{
    unsigned int uiPad00;           // +0x00
    unsigned int uiSize;            // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiGood;            // +0x0C
    void* pEOL;                     // +0x10
    void* pAllocPad;                // +0x18
    const WaterUpdateEntry_1403cf990* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_4(WaterUpdateFunctor_1403cf990& aFunctor) const;
};

void WaterUpdateTable_1403cf990::BSTScatterTableBase_ForEachImpl_4(WaterUpdateFunctor_1403cf990& aFunctor) const
{
    const WaterUpdateEntry_1403cf990* pEntry = nullptr;
    const WaterUpdateEntry_1403cf990* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (WaterUpdateEntry_1403cf990::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const WaterUpdateEntry_1403cf990* pLast = nullptr;
    if (pTable)
        pLast = pTable + uiSize;
    while (pEntry != pLast)
    {
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(pEntry->Value, *aFunctor.pDisabled);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace f4m_1403cf990

// @f4 0x1403cfa20
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1505
namespace f4m_1403cfa30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A reference.  src: RTTI
class TESObjectREFR;

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::RemoveReference  // src: modding community (Buffout 4 PDB)
    void BGSObjectVisibilityManager_RemoveReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSingletonImplicit;

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* BSTSingletonImplicit_QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_5(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_27a055d12f660b1e4fab961db4ce5fd2_>: takes each reference out of the visibility manager (the lambda's type has no name in C++).
struct Visibility27a055d1 {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::BSTSingletonImplicit_QInstance()->BGSObjectVisibilityManager_RemoveReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_5<Visibility27a055d1>(Visibility27a055d1& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfa30

// @f4 0x1403cfac0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1505
namespace f4m_1403cfad0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

class TESObjectREFR;

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AddReference  // src: modding community (Buffout 4 PDB)
    void TESObjectCELL_AddReference(TESObjectREFR* ref, bool loading);
};

// A reference.  src: RTTI; layout src: modding community (CommonLibF4 TESObjectREFR, parent cell at +0xb8)
class TESObjectREFR {
public:
    uint8_t pad000[0xb8];
    TESObjectCELL* parentCell;
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_6(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_2f03e60bd840cd64ca8da24f58fb71d0_>: adds each reference to its cell again (the
// lambda's type has no name in C++).
struct AddToCells2f03e60b {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        if (ref && ref->parentCell) {
            ref->parentCell->TESObjectCELL_AddReference(ref, false);
        }
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_6<AddToCells2f03e60b>(AddToCells2f03e60b& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfad0

// @f4 0x1403cfb60
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1505
namespace f4m_1403cfb70 {
extern "C" {
    void* __fastcall BSTObjectArenaScrapAlloc_Allocate(void* arena, uint32_t size);
}

struct RefObj_1403cfb70 {
    uint8_t pad00[0x28];
    long refCount;
};

struct Chunk_1403cfb70 {
    RefObj_1403cfb70* items[64];
    Chunk_1403cfb70* next;
};

struct Arena_1403cfb70 {
    uint64_t pad00;
    uint64_t pad08;
    Chunk_1403cfb70** tailNext;
    Chunk_1403cfb70* curChunk;
    Chunk_1403cfb70* freeChunks;
    RefObj_1403cfb70** curPos;
    Chunk_1403cfb70* headChunk;
    uint32_t count;

    __forceinline void Push(RefObj_1403cfb70* obj) {
        if (!curChunk || curPos == &curChunk->items[64]) {
            Chunk_1403cfb70* c = freeChunks;
            if (c) {
                freeChunks = c->next;
            } else {
                c = (Chunk_1403cfb70*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk_1403cfb70));
            }
            if (c) {
                c->next = 0;
                *tailNext = c;
                tailNext = &c->next;
            } else {
                c = 0;
            }
            curChunk = c;
            curPos = c->items;
            if (!headChunk) {
                headChunk = c;
            }
        }
        RefObj_1403cfb70** slot = curPos;
        ++count;
        curPos = slot + 1;
        if (slot) {
            *slot = obj;
            if (obj) {
                _InterlockedIncrement(&obj->refCount);
            }
        }
    }
};

struct IterEntry_1403cfb70 {
    RefObj_1403cfb70* key;
    IterEntry_1403cfb70* next;
};

struct Iter_1403cfb70 {
    IterEntry_1403cfb70* cur;
    IterEntry_1403cfb70* end;

    __forceinline Iter_1403cfb70(IterEntry_1403cfb70* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Visitor_1403cfb70 {
    Arena_1403cfb70** arenaPtr;
};

struct Table_1403cfb70 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry_1403cfb70* entries;

    // Iterates occupied scatter table entries and pushes each reference-counted key into the visitor object arena.
    // src: PC_PDB_2019 0x1403cfb70
    void ForEach(Visitor_1403cfb70* vis);
};

void Table_1403cfb70::ForEach(Visitor_1403cfb70* vis) {
    Iter_1403cfb70 it(entries, capacity);
    IterEntry_1403cfb70* endPtr = entries ? entries + capacity : 0;
    while (it.cur != endPtr) {
        (*vis->arenaPtr)->Push(it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1403cfb70

// @f4 0x1403cfca0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1505
namespace f4m_1403cfcb0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A reference.  src: RTTI
class TESObjectREFR;

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::AddReference  // src: modding community (Buffout 4 PDB)
    void BGSObjectVisibilityManager_AddReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSingletonImplicit;

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* BSTSingletonImplicit_QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class RefSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_bb39035f80370dd9bc4a628a96084238_>: puts each reference in the visibility manager (the lambda's type has no name in C++).
struct Visibilitybb39035f {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::BSTSingletonImplicit_QInstance()->BGSObjectVisibilityManager_AddReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void RefSet::BSTScatterTableBase_ForEachImpl_7<Visibilitybb39035f>(Visibilitybb39035f& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfcb0

// @f4 0x1403cfd40
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,TESObjectREFR *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESOb   bstscattertable.h:1505
namespace f4m_1403cfd50 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI; layout src: reasoned (its flags at +0x10)
class TESForm {
public:
    // TESForm::InitItem  // src: modding community (Buffout 4 PDB)
    void TESForm_InitItem();

    bool IsFlag8() const { return (formFlags >> 3) & 1; }

    uint8_t pad00[0x10];
    uint32_t formFlags;
};

// A reference in the world.  src: RTTI
class TESObjectREFR : public TESForm {
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        TESObjectREFR* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e690760692bbf7265b44fc24dfeec642_: sets up each reference that is not yet set up (its type has no name in C++).
struct InitReferences {
    void operator()(TESObjectREFR* key) const
    {
        TESObjectREFR* ref = key;
        if (!ref->IsFlag8()) {
            ref->TESForm_InitItem();
            ref->formFlags &= ~0x200000u;
        }
    }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_3<SetForEachConstShimFunctor<InitReferences>>(SetForEachConstShimFunctor<InitReferences>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1403cfd50

// @f4 0x1403cfe30
// TES::ForEachLoadedCell<<lambda_9d229b4f7325ee38c0398078a47c0bd9> >   tes.h:522
namespace f4m_1403cfe40 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 GridCellArray_ForEachAttachedCell(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 lambda_9d229b4f_op_call(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* tes_f;
TESObjectCELL_140cf5760* TES_GetSkyCell(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::TES_ForEachLoadedCell(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = tes_f->pInteriorCell;
    if (cell)
        result = lambda_9d229b4f_op_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = lambda_9d229b4f_op_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1403cfe40

// @f4 0x1403cff50
// TESObjectCELL::ForEachReference<`anonymous namespace'::BuildTeleportDoorsA>   tesobjectcell.h:798
namespace f4m_1403cff60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int BuildTeleportDoorsA_op_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = BuildTeleportDoorsA_op_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1403cff60

// @f4 0x1403cfff0
// TESObjectCELL::ForEachReference<`anonymous namespace'::PickRandomTeleportDoorInSpaceFunctor>   tesobjectcell.h:798
namespace f4m_1403d0000 {
struct Reference;
struct ReferenceVisitor;
struct ReferenceHandle
{
    Reference* reference;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct SpinLock
{
    uint32_t owner;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
VisitResult PickRandomTeleportDoorInSpaceFunctor_op_call(ReferenceVisitor* visitor, const ReferenceHandle& handle);

struct ReferenceArray
{
    ReferenceHandle* volatile entries;
    uint32_t capacity;
    uint32_t growth;
    int32_t count;

    const ReferenceHandle& At(uint32_t index) const { return entries[index]; }
};

struct ReferenceCollection
{
    uint8_t collectionHeader[0x70];
    ReferenceArray references;
    uint8_t collectionMetadata[0x38];
    SpinLock lock;
};

struct ReferenceLockScope
{
    SpinLock* lock;
    void Enter(SpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

VisitResult TESObjectCELL_ForEachReference_2(ReferenceCollection* collection, ReferenceVisitor* visitor)
{
    ReferenceLockScope scope;
    scope.Enter(&collection->lock);
    VisitResult result = Continue;
    for (int32_t index = collection->references.count - 1; index >= 0 && result == Continue; --index)
        result = PickRandomTeleportDoorInSpaceFunctor_op_call(visitor, collection->references.At(index));
    scope.Leave();
    return result;
}
}   // namespace f4m_1403d0000

// @f4 0x1403d0090
// TESObjectCELL::ForEachReference<`anonymous namespace'::TestRefs>   tesobjectcell.h:798
namespace f4m_1403d00a0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int TestRefs_op_call(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int TESObjectCELL_ForEachReference_3(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = TestRefs_op_call(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1403d00a0

// @f4 0x1403d0690
// NiObjectNET::GetOrCreateExtraData<<lambda_d3d174a356bcda56c563f7e787dfc086> >   niobjectnet.h:107
namespace f4m_1403d06a0 {
struct SubMap_1403d06a0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1403d06a0* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_dtor_2(SubMap_1403d06a0* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate(SubMap_1403d06a0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_1403d06a0() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1403d06a0 {
    void* lock;
    AutoWriteLock_1403d06a0(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_1403d06a0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_1403d06a0 {
    uint32_t prev;
    AutoTag_1403d06a0(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_1403d06a0() { etMemContextS = prev; }
};

struct Handler_1403d06a0 {
    uint64_t unk00[4];
    SubMap_1403d06a0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1403d06a0::Dispatch(void* a2, void* a3) {
    AutoTag_1403d06a0 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_1403d06a0(), sizeof(SubMap_1403d06a0), 0, false);
        SubMap_1403d06a0* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1403d06a0 guard(&created->lock);
            }
            BSTArray_dtor_2(created);
            MemoryManager_Deallocate(GetMemMgr_1403d06a0(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate(subMap, a2, a3);
}
}   // namespace f4m_1403d06a0

// @f4 0x1403d0880
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::InsertEntry<BSTBTreePolicy<unsigned int,`anonymous namespace   bstbtree.h:531
namespace f4m_1403d0890 {
typedef unsigned Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[10];
  TreePage *children[11];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 10) {
    BSTBTreePolicy_ShiftRight(page, last, count);
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode(tree);
    if (last < 5) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 4);
      unsigned move = 4 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      page->putEntry(last, next);
      memcpy_s(right->records, 5 * sizeof(TreeEntry), page->records + 5,
               5 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 5 * sizeof(TreePage *), page->children + 6,
               5 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 5;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&promoted, page, 5);
        BSTBTreePolicy_MoveToNode(right, 0, page, 6, distance - 1);
        right->putEntry(distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 5)
        BSTBTreePolicy_MoveToNode(right, index, page, 5 + index, 5 - index);
    }
    page->count = 5;
    right->count = 5;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1403d0890

// @f4 0x1403d0be0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::InsertEntry<BSTBTreePolicy<unsigned int,`anonymous namespace   bstbtree.h:461
namespace f4m_1403d0bf0 {
struct Node_1403d0bf0;

struct EntryAccum {
    unsigned int key;
    void *pValue;
    Node_1403d0bf0 *pNode;
};

struct PreviousValueInvokedDetect {
    void *rHandler;
    unsigned int uiUniqueKey;
};

struct Node_1403d0bf0 {
    unsigned int Entries_Key;        // +0x00
    void *Entries_pValue;           // +0x08
    char pad_0x10[0x90];            // +0x10 to +0xa0
    Node_1403d0bf0 *pNodes[2];      // +0xa0 (pNodes[0]), +0xa8 (pNodes[1])
    char pad_0xb0[0x48];            // +0xb0 to +0xf8
    unsigned int uiUsedEntries;     // +0xf8
};

struct BSTBTreePolicy_1403d0bf0 {
    char pad_0x00[0x08];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    char pad_0x10[0x04];
    Node_1403d0bf0 *pAvailNodes;
};

// Callee declarations
bool BSTBTreePolicy_InsertEntry(
    BSTBTreePolicy_1403d0bf0 *this_ptr,
    Node_1403d0bf0 *node,
    unsigned int *uiheightModified,
    EntryAccum *accum,
    unsigned int *arKey,
    void *arValue,
    PreviousValueInvokedDetect *pvhid,
    bool abRequireUnique);

void *BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy_1403d0bf0 *this_ptr, unsigned int size);

// The target function
// PDB name: BSTBTreePolicy<unsigned int, CollectedObjectData*, ...>::InsertEntry<...::NoOpFunctor>  // src: PDB 1.10.155
int BSTBTreePolicy_InsertEntry_2(
    BSTBTreePolicy_1403d0bf0 *this_ptr,
    Node_1403d0bf0 **arpNode,
    unsigned int *arKey,
    void *arValue,
    void *arPreviousValue,
    bool abRequireUnique)
{
    Node_1403d0bf0 *node = *arpNode;

    EntryAccum accum;
    accum.key = 0;
    accum.pValue = nullptr;
    accum.pNode = nullptr;

    unsigned int uiheightModified = 0;

    PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;

    bool result = BSTBTreePolicy_InsertEntry(
        this_ptr,
        node,
        &uiheightModified,
        &accum,
        arKey,
        arValue,
        &pvhid,
        abRequireUnique);

    if (uiheightModified != 0) {
        Node_1403d0bf0 *pAvailNodes = this_ptr->pAvailNodes;
        if (pAvailNodes != nullptr) {
            this_ptr->pAvailNodes = pAvailNodes->pNodes[0];
        } else {
            pAvailNodes = (Node_1403d0bf0 *)BSTObjectArenaScrapAlloc_Allocate(this_ptr, 0x100u);
            this_ptr->uiAllocatedSize += 10;
        }
        pAvailNodes->uiUsedEntries = 1;
        pAvailNodes->pNodes[0] = node;
        pAvailNodes->Entries_Key = accum.key;
        pAvailNodes->Entries_pValue = accum.pValue;
        pAvailNodes->pNodes[1] = accum.pNode;
        *arpNode = pAvailNodes;
    }

    this_ptr->uiActiveEntry += pvhid.uiUniqueKey;
    return result;
}
}   // namespace f4m_1403d0bf0

// @f4 0x1403d0ce0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::InsertEntryAtRoot<BSTBTreePolicy<unsigned int,`anonymous nam   bstbtree.h:507
namespace f4m_1403d0cf0 {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_1403d0cf0 {
    char pad_a[0xa0];
    PoolNode_1403d0cf0 *next;
    char pad_b[0x50];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_1403d0cf0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_1403d0cf0 *slot;
    PoolNode_1403d0cf0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_1403d0cf0(SlotPool_1403d0cf0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_1403d0cf0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_1403d0cf0 *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
            pool->node_count += 0xa;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_1403d0cf0

// @f4 0x1403d0da0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::IterateNode<<lambda_cf5dae61d3609b09902aea2664c088d3> >   bstbtree.h:1018
namespace f4m_1403d0db0 {
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

class TESObjectCELL
{
public:
    NiNode* CombinedObjectNode() const;
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
};

// B-tree set of form IDs (order 9).
struct FormIDSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        uint32_t Keys[8];
        Node* pChildren[9];
        uint32_t uiUsedEntries;
    };

    bool Contains(uint32_t auiKey) const
    {
        for (const Node* pNode = pRoot; pNode; )
        {
            const uint32_t uiCount = pNode->uiUsedEntries;
            uint32_t uiLow = 0;
            uint32_t uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                uint32_t uiMid = (uiLow + uiHigh) >> 1;
                if (auiKey <= pNode->Keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                return true;
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }

    Node* pRoot;
    Node* pAvailNodes;
};

namespace {
struct CollectedObjectData;
}

struct CollectedObjectEntry
{
    uint32_t uiFormID;
    CollectedObjectData* pData;
};

// Handles one collected object that is not in the skip set.
struct ProcessCollectedObjectFunctor
{
    void operator()(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

// The inner functor's operator() is the separately compiled lambda.
struct ProcessCollectedObjectLambda
{
    void lambda_d9f67374_op_call(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

struct ForEachCollectedObjectFunctor
{
    const FormIDSet* pSkipSet;
    const ProcessCollectedObjectLambda* pProcess;
    const TESObjectCELL* pCell;

    BSContainer::ForEachResult operator()(const CollectedObjectEntry& arEntry) const
    {
        const FormIDSet& rSkipSet = *pSkipSet;
        CollectedObjectData* pData = arEntry.pData;
        uint32_t uiFormID = arEntry.uiFormID;
        if (!rSkipSet.Contains(uiFormID))
        {
            if (!(uiFormID & 0x40000000))
                pProcess->lambda_d9f67374_op_call(uiFormID, pData, pCell->CombinedObjectNode());
            else
                pProcess->lambda_d9f67374_op_call(uiFormID, pData, 0);
        }
        return BSContainer::kContinue;
    }
};

struct CollectedObjectMapPolicy
{
    struct Node
    {
        CollectedObjectEntry Entries[10];
        Node* pChildren[11];
        uint32_t uiUsedEntries;
    };

    static BSContainer::ForEachResult BSTBTreePolicy_IterateNode(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d0db0
BSContainer::ForEachResult CollectedObjectMapPolicy::BSTBTreePolicy_IterateNode(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor)
{
    uint32_t uiCount = apNode->uiUsedEntries;
    if (uiCount)
    {
        Node* const* ppChild = apNode->pChildren;
        const CollectedObjectEntry* pEntry = apNode->Entries;
        do
        {
            if (*ppChild)
            {
                BSContainer::ForEachResult eResult = BSTBTreePolicy_IterateNode(*ppChild, arFunctor);
                if (eResult != BSContainer::kContinue)
                    return eResult;
            }
            arFunctor(*pEntry);
            ++pEntry;
            ++ppChild;
        } while (--uiCount);

        return *ppChild ? BSTBTreePolicy_IterateNode(*ppChild, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403d0db0

// @f4 0x1403d0ed0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::IterateNode<<lambda_e42659673cec1ce316f6396c08019070> >   bstbtree.h:1018
namespace f4m_1403d0ee0 {
class NiNode;

// src: reasoned names for the traversal outcome and callback state.
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace {
// src: reasoned names for the cell scene and its child array.
struct CellSceneRoot {
    std::aligned_storage<0x120, 8>::type objectState;
    const void* childArrayVtable;
    NiNode* const* children;
    uint16_t capacity;
    uint16_t childEnd;
};

struct LoadedCellData {
    std::aligned_storage<0x1c0, 8>::type runtimeState;
    const CellSceneRoot* root;
};

struct CollectedObjectData;

// src: PC_PDB_2019 0x1403d0ee0
struct CollectedObjectEntry {
    enum { kUseCellChild = 1u << 30 };
    uint32_t formID;
    CollectedObjectData* data;
};

// src: reasoned name for the B-tree traversal node.
struct CollectedObjectNode {
    CollectedObjectEntry entries[10];
    const CollectedObjectNode* children[11];
    uint32_t entryCount;
};
}

// src: RTTI
class TESObjectCELL {
public:
    NiNode* CombinedObjectNode() const;

    std::aligned_storage<0xd0, 8>::type formState;
    const LoadedCellData* loadedData;
};

// src: reasoned name for the inner callable.
struct CollectedObjectCallback {
    BSContainer::ForEachResult lambda_d9f67374_op_call(uint32_t formID, CollectedObjectData* data,
                                           NiNode* node) const;
};

// src: reasoned name for the captured callback and cell.
struct CollectedObjectVisitor {
    const CollectedObjectCallback* callback;
    const TESObjectCELL* cell;

    BSContainer::ForEachResult operator()(CollectedObjectData* data, uint32_t formID) const
    {
        NiNode* sceneNode;
        if ((formID & CollectedObjectEntry::kUseCellChild) != 0) {
            const uint16_t childIndex = 9;
            const LoadedCellData* loadedData = cell->loadedData;
            const CellSceneRoot* root = loadedData ? loadedData->root : 0;
            sceneNode = root && childIndex < root->childEnd ? root->children[childIndex] : 0;
        } else {
            sceneNode = cell->CombinedObjectNode();
        }
        return callback->lambda_d9f67374_op_call(formID, data, sceneNode);
    }
};

// src: PC_PDB_2019 0x1403d0ee0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_2(const CollectedObjectNode* apNode,
                                       const CollectedObjectVisitor& arFunctor)
{
    struct Cursor {
        const CollectedObjectEntry* entry;
        const CollectedObjectNode* const* child;
        uint32_t remaining;
    };
    Cursor cursor;
    cursor.entry = apNode->entries;
    cursor.remaining = apNode->entryCount;
    if (cursor.remaining != 0) {
        cursor.child = apNode->children;
        BSContainer::ForEachResult result;
        do {
            if (*cursor.child) {
                result = BSTBTreePolicy_IterateNode_2(*cursor.child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }

            result = arFunctor(cursor.entry->data, cursor.entry->formID);
            if (result != BSContainer::kContinue)
                return result;

            ++cursor.entry;
            ++cursor.child;
        } while (--cursor.remaining);

        if (*cursor.child)
            result = BSTBTreePolicy_IterateNode_2(*cursor.child, arFunctor);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403d0ee0

// @f4 0x1403d1620
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::Search<BSTBTreePolicy<unsigned int,`anonymous namespace'::Co   bstbtree.h:966
namespace f4m_1403d1630 {
unsigned char BSTBTreePolicy_Search(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1001;
    unsigned char v1016;
    __int64 v1019;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1004 = (__int64)((__int64)(a1));
    v1005 = (__int64)((__int64)(a0));
    do {
        v1006 = (unsigned int)(*(int*)((char*)(v1005) + 248));
        v1007 = (unsigned int)((unsigned int)0);
        v1008 = (unsigned int)(v1006);
        if (v1006 != (unsigned int)0) {
            v1009 = (unsigned int)(*(int*)((char*)(v1004)));
            do {
                v1010 = (unsigned int)(v1008 + v1007);
                v1011 = (unsigned int)(v1010 >> (int)1);
                v1012 = (unsigned int)(v1011);
                v1013 = (__int64)(v1012 + v1012);
                if (v1009 <= (unsigned int)*(int*)((char*)(v1005) + (v1013)*8)) {
                    v1008 = (unsigned int)(v1011);
                } else {
                    v1007 = (unsigned int)(v1011 + (unsigned int)1);
                }
            } while (v1007 < v1008);
            if (v1008 < v1006) {
                v1014 = (unsigned int)(v1008);
                v1015 = (__int64)(v1014 + v1014);
                if ((int)*(int*)((char*)(v1005) + (v1015)*8) == (int)(v1009)) goto L1403d16ad;
            }
        }
        v1001 = (unsigned int)(v1008);
        v1005 = (__int64)(*(__int64*)((char*)(v1005) + (v1001)*8 + 160));
    } while (v1005 != (__int64)0);
    v1016 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1016);
    L1403d16ad:;
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
    v1022 = (unsigned int)(v1008);
    v1023 = (__int64)(v1022 + v1022);
    v1024 = (__int64)(*(__int64*)((char*)(v1005) + (v1023)*8 + 8));
    *(__int64*)((char*)(v1019)) = (__int64)(v1024);
    v1025 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1025);
}
}   // namespace f4m_1403d1630

// @f4 0x1403d1b90
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::SetAtImpl<BSTBTreePolicy<unsigned int,`anonymous namespace':   bstbtree.h:251
namespace f4m_1403d1ba0 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1403d1ba0

// @f4 0x1403d1d80
// BSVisit::TraverseScenegraphAVObjects<<lambda_c8770e554950e95bda078162919711e2> >   bsnodevisitation.h:431
namespace f4m_1403d1d90 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_c8770e55_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_c8770e55_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1d90

// @f4 0x1403d1e50
// BSVisit::TraverseScenegraphGeometries<<lambda_27a7d64a6e564e677e0644a5f7a222ad> >   bsnodevisitation.h:130
namespace f4m_1403d1e60 {
struct Node_1403d1e60;
struct Leaf_1403d1e60;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1403d1e60 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1403d1e60* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1403d1e60* AsLeaf();
};

struct Node_1403d1e60 {
    uint8_t unk00[0x128];
    Object_1403d1e60** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_27a7d64a_op_call(void* visitor, Leaf_1403d1e60* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1403d1e60* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1403d1e60* leaf = object->AsLeaf()) {
            result = lambda_27a7d64a_op_call(visitor, leaf);
        } else if (Node_1403d1e60* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1403d1e60* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1e60

// @f4 0x1403d1f10
// BSVisit::TraverseScenegraphGeometries<<lambda_9ff6a16c6e9c3d9c98895c881e594324> >   bsnodevisitation.h:165
namespace f4m_1403d1f20 {
struct Node_1403d1f20;
struct Leaf_1403d1f20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1403d1f20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1403d1f20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1403d1f20* AsLeaf();
};

struct Node_1403d1f20 {
    uint8_t unk00[0x128];
    Object_1403d1f20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_9ff6a16c_op_call(void* visitor, Leaf_1403d1f20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_1403d1f20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1403d1f20* leaf = object->AsLeaf()) {
            result = lambda_9ff6a16c_op_call(visitor, leaf);
        } else if (Node_1403d1f20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1403d1f20* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d1f20

// @f4 0x1403d1fd0
// BSVisit::TraverseScenegraphNPCollision<<lambda_5939b18cff3e9c84ea1e648bfff6cde8> >   bsnodevisitation.h:241
namespace f4m_1403d1fe0 {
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

int lambda_5939b18c_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_5939b18c_op_call(context, child);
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
}   // namespace f4m_1403d1fe0

// @f4 0x1403d20b0
// BSVisit::TraverseScenegraphNPCollision<<lambda_7da93d17d9a3556dcfb12dc1e7f2361e> >   bsnodevisitation.h:241
namespace f4m_1403d20c0 {
extern uint8_t DAT_143828470;

struct NextObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* v25();
};

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();

    int BSVisit_TraverseScenegraphNPCollision_2(void* arg2);
};

int bhkNPCollisionObject_SetVelocity(void* a, void* b, void* c);

int Object::BSVisit_TraverseScenegraphNPCollision_2(void* arg2)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        NextObj* next = *(NextObj**)((uint8_t*)this + 0x100);
        if (next) {
            if (next->v25()) {
                bhkNPCollisionObject_SetVelocity(next, &DAT_143828470, &DAT_143828470);
            }
        }
        void* inner = this->v4();
        if (inner) {
            uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                    result = child->BSVisit_TraverseScenegraphNPCollision_2(arg2);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d20c0

// @f4 0x1403d2180
// BSVisit::TraverseScenegraphNPCollision<<lambda_8234332350d775d1ebd6ca421175ec4b> >   bsnodevisitation.h:241
namespace f4m_1403d2190 {
// Stand-in types for the object graph walked by BSVisit_TraverseScenegraphNPCollision_3.
// src: reasoned name — recursive search over a node tree.

struct Node;

struct SearchData {
    char unused[0x10];
};

// Object stored at Node+0x100.  Its vtable entry at +0xc8 is the probe below.
struct Probe {
    virtual void p00() {}
    virtual void p01() {}
    virtual void p02() {}
    virtual void p03() {}
    virtual void p04() {}
    virtual void p05() {}
    virtual void p06() {}
    virtual void p07() {}
    virtual void p08() {}
    virtual void p09() {}
    virtual void p10() {}
    virtual void p11() {}
    virtual void p12() {}
    virtual void p13() {}
    virtual void p14() {}
    virtual void p15() {}
    virtual void p16() {}
    virtual void p17() {}
    virtual void p18() {}
    virtual void p19() {}
    virtual void p20() {}
    virtual void p21() {}
    virtual void p22() {}
    virtual void p23() {}
    virtual void p24() {}
    virtual void* test() { return 0; }
};

// The child collection returned by the Node vtable entry at +0x20.
struct ChildList {
    char pad0[0x128];
    Node** items;
    char pad1[0x2];
    uint16_t count;
};

// Recursive node.  The vtable entry at +0x20 yields the child collection.
struct Node {
    virtual void n00() {}
    virtual void n01() {}
    virtual void n02() {}
    virtual void n03() {}
    virtual ChildList* children() { return 0; }
    char pad0[0xF8];
    Probe* probe;
};

void bhkNPCollisionObject_ReleaseSystemInstance(Probe* p);

int BSVisit_TraverseScenegraphNPCollision_3(Node* node, SearchData* data) {
    uint32_t i = 0;
    int found = 0;
    if (node) {
        Probe* p = node->probe;
        if (p && p->test()) bhkNPCollisionObject_ReleaseSystemInstance(p);
        ChildList* cl = node->children();
        if (cl) {
            uint16_t count = cl->count;
            for (; i < count; ++i) {
                if (found == 1) break;
                Node* child = cl->items[i];
                found = BSVisit_TraverseScenegraphNPCollision_3(child, data);
            }
        }
    }
    return found;
}
}   // namespace f4m_1403d2190

// @f4 0x1403d2240
// BSVisit::TraverseScenegraphNPCollision<<lambda_afb794824db76778007dbd7d6e857e6c> >   bsnodevisitation.h:241
namespace f4m_1403d2250 {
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

int lambda_afb79482_op_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_afb79482_op_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d2250

// @f4 0x1403d2320
// BSVisit::TraverseScenegraphNPCollision<<lambda_d5143600663ed2a56124d84ff7d3fd66> >   bsnodevisitation.h:241
namespace f4m_1403d2330 {
class NiNode;

class NiObjectController {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void* GetTarget();
};

void bhkNPCollisionObject_ReleaseSystemInstance(NiObjectController* controller);

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();

    uint8_t unk008[0xf8];
    NiObjectController* controller;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk108[0x18];
    ChildArray children;
};

// Updates every controller in the subtree; stops when a visit returns 1.
uint32_t BSVisit_TraverseScenegraphNPCollision_5(NiAVObject* object, void* context) {
    uint32_t i = 0;
    uint32_t result = 0;
    if (object) {
        NiObjectController* controller = object->controller;
        if (controller && controller->GetTarget()) {
            bhkNPCollisionObject_ReleaseSystemInstance(controller);
        }
        NiNode* node = object->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphNPCollision_5(node->children.GetAt(i), context);
            }
        }
    }
    return result;
}
}   // namespace f4m_1403d2330

// @f4 0x1403d23f0
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_1403d2400 {
struct hkVector4_1403d2400
{
    __m128 m_quad;
};

struct hkTransform_1403d2400
{
    hkVector4_1403d2400 m_col0;
    hkVector4_1403d2400 m_col1;
    hkVector4_1403d2400 m_col2;
    hkVector4_1403d2400 m_translation;
};

struct QueryFilterData_1403d2400
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1403d2400 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1403d2400 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1403d2400 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1403d2400* queryFilterData, void* targetShape, hkTransform_1403d2400* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1403d2400* targetFilterData, void* queryInfo, const hkTransform_1403d2400* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1403d2400 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1403d2400

// @f4 0x1403d25b0
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>   hksignalslots.hxx:97
namespace f4m_1403d25c0 {
// hkSignal2_subscribe: subscribes a member function of an FOCollisionListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Thread/Thread/hkThreadLocalData.h (Win32)
template <typename T>
class hkThreadLocalData
{
public:
    __forceinline T getData() const { return (T)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance FOCollisionListener;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (FOCollisionListener::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::hkSignal2_subscribe<FOCollisionListener, CollisionHandler>(FOCollisionListener* object, CollisionHandler method, const char* name);
}   // namespace f4m_1403d25c0

// @f4 0x1403d26a0
// BSScrapArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData>::BSScrapArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData>   bsscraparray.inl:23
namespace f4m_1403d26b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d26b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d26b0* BSScrapArray_ctor_3();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d26b0* Cls1403d26b0::BSScrapArray_ctor_3()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d26b0

// @f4 0x1403d2790
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1403d27a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1403d27a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1403d27a0* BSTArray_ctor_5();
};

extern void BSTArrayBase_ctor(void*);

Cls1403d27a0* Cls1403d27a0::BSTArray_ctor_5()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1403d27a0

// @f4 0x1403d2990
// BSTBTree<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::BSTBTree<unsigned int,`anonymous namespace'::CollectedObjectData *   bstbtree.h:1212
namespace f4m_1403d29a0 {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_2(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d29a0

// @f4 0x1403d2a40
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::BSTBTreePolicy<unsigned int,`anonymous namespace'::Collected   bstbtree.h:212
namespace f4m_1403d2a50 {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t unknown0f8;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_2(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 0xa;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->unknown0f8 = 0;
    result->unknown0a0 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1403d2a50

// @f4 0x1403d2c80
// BSTHashMapBase<BSTHashMapTraits<unsigned int,`anonymous namespace'::CollectedObjectData *,BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BST   bsthashmap.h:151
namespace f4m_1403d2c90 {
struct PoolSlot
{
    void* object;
    PoolSlot* next;
};
struct PoolPage
{
    PoolSlot slots[10];
    PoolPage* next;
    uint8_t pageStorage[0x50];
    uint32_t used;
};
struct PoolAllocator;
struct PagePool
{
    PoolAllocator* allocator;
    uint32_t size;
    uint32_t slotsPerPage;
    PoolPage* firstPage;
    PoolSlot* freeSlots;
};

PoolAllocator** BSTObjectArenaScrapAllocBase_ctor(PoolAllocator** allocator);
PoolPage* BSTObjectArenaScrapAlloc_Allocate(PagePool* pool, uint32_t bytes);

PagePool* BSTHashMapBase_ctor_2(PagePool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(&pool->allocator);
    pool->slotsPerPage = 10;
    pool->size = 0;
    pool->firstPage = 0;
    pool->freeSlots = 0;

    PoolPage* page = BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
    page->used = 0;
    page->next = 0;
    pool->firstPage = page;
    return pool;
}
}   // namespace f4m_1403d2c90

// @f4 0x1403d2e20
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:145
namespace f4m_1403d2e30 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_2(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1403d2e30

// @f4 0x1403d3960
// `anonymous namespace'::CollectedObjectData::CollectedObjectData   tesobjectcell.cpp:299
namespace f4m_1403d3970 {
// src: PC_PDB_2019 0x1403d3970
struct BSTObjectArenaScrapAllocBase {
    void* m_heap;
    BSTObjectArenaScrapAllocBase();
};
namespace {
    struct Arena : BSTObjectArenaScrapAllocBase {
        void* m_head;
        void** m_tail;
        void* m_a;
        void* m_b;
        void* m_c;
        void* m_d;
        unsigned int m_count;
        Arena();
    };
    Arena::Arena() : m_head(0) {
        m_tail = &m_head; m_a = 0; m_b = 0; m_c = 0; m_d = 0; m_count = 0;
    }

    struct CollectedObjectData {
        Arena m_a0, m_a1, m_a2;
        CollectedObjectData();
    };
    CollectedObjectData::CollectedObjectData() {}
}
}   // namespace f4m_1403d3970

// @f4 0x1403d3a80
// `anonymous namespace'::DecalApplier::DecalApplier   tesobjectcell.cpp:9940
namespace f4m_1403d3a90 {
extern void* DAT_142c87358[];
void TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(void* apThis);

void** DecalApplier_ctor(void** apThis)
{
	*apThis = DAT_142c87358;
	TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(apThis);
	return apThis;
}
}   // namespace f4m_1403d3a90

// @f4 0x1403d3e90
// CELLJobs::TransUpdateFunctor::TransUpdateFunctor   tesobjectcell.cpp:597
namespace f4m_1403d3ea0 {
uint64_t CELLJobs_TransUpdateFunctor_op_call(uint64_t, uint64_t);

uint64_t CELLJobs_TransUpdateFunctor_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    CELLJobs_TransUpdateFunctor_op_call(arg1, value3);
    return arg1;
}
}   // namespace f4m_1403d3ea0

// @f4 0x1403d3f90
// BSScrapArray<Actor *>::~BSScrapArray<Actor *>
namespace f4m_1403d3fa0 {
struct Actor;  // Actor
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActorPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1403d3fa0

// @f4 0x1403d3fd0
// BSScrapArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData>::~BSScrapArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData>
namespace f4m_1403d3fe0 {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1403d3fe0

// @f4 0x1403d4150
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::~BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1403d4160 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_6();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_6()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1403d4160

// @f4 0x1403d42e0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::~BSTBTreePolicy<unsigned int,`anonymous namespace'::Collecte   bstbtree.h:237
namespace f4m_1403d42f0 {
// src: PC_PDB_2019 0x1403d42f0
struct BSTObjectArenaScrapAllocBase {
    void* m_heap;
    ~BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void*) const throw();
};
extern "C" void BSTBTreePolicy_ClearNode(void* self, void* node, void* functor, bool flag) throw();
namespace {
    struct NoOpFunctor {};
    struct Entry { char pad[0xa0]; void* next; };
    struct Node {
        char pad[0xa0];
        void* children[11];
        unsigned int count;
    };
    struct TreePolicy : BSTObjectArenaScrapAlloc {
        unsigned int m_scrapCount;
        unsigned int m_count;
        Node* m_root;
        void* m_scrap;
        ~TreePolicy() throw();
    };
    TreePolicy::~TreePolicy() throw() {
        Node* root = m_root;
        if (root) {
            unsigned int count = root->count;
            if (count) {
                struct ChildRef { void** p; } child = { root->children };
                NoOpFunctor functor;
                do {
                    BSTBTreePolicy_ClearNode(this, child.p, &functor, true);
                    ++child.p;
                    --count;
                } while (count);
                BSTBTreePolicy_ClearNode(this, child.p, &functor, true);
            }
            Deallocate(root);
            m_count -= 10;
        }
        m_root = 0;
        void** pScrap = &m_scrap;
        if (*pScrap) {
            void* scrap = *pScrap;
            do {
                void* cur = scrap;
                scrap = ((Entry*)scrap)->next;
                Deallocate(cur);
            } while (scrap);
        }
        m_scrapCount = 0;
    }
}
}   // namespace f4m_1403d42f0

// @f4 0x1403d45e0
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::~BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>   bstobjectarena.h:149
namespace f4m_1403d45f0 {
// BSTObjectArena_dtor  // src: PC_PDB_2019 0x1403d45f0
// BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena

extern "C" void BSTObjectArena_dtor_2(void* arena);
extern "C" void BSTObjectArena_dtor_3(void* arena);
extern "C" void BSTObjectArena_dtor_4(void* arena);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* block);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* arena);

struct ArenaPage
{
    char cBuffer[0x3000];
    ArenaPage* pNext;
};

struct CollectedObjectArena
{
    void* pScrapAlloc;            // 0x00 BSTObjectArenaScrapAlloc
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    ArenaPage* pCurr;             // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
    }
};

void BSTObjectArena_dtor(CollectedObjectArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            char* pCurrHeadPos = aArena->pCurrHeadPos;
            BSTObjectArena_dtor_3(pCurrHeadPos + 0x80);
            BSTObjectArena_dtor_2(pCurrHeadPos + 0x40);
            BSTObjectArena_dtor_4(pCurrHeadPos);

            ArenaPage* pPage = *p_pHead;
            aArena->pCurrHeadPos += 0xC0;
            if (aArena->pCurrHeadPos >= (char*)&pPage->pNext)
            {
                ArenaPage* pNextPage = pPage->pNext;
                if (pPage == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(pPage);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** v9 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = v9;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = v9;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace f4m_1403d45f0

// @f4 0x1403d5830
// `anonymous namespace'::CollectedObjectData::~CollectedObjectData
namespace f4m_1403d5840 {
struct Member40
{
	char data[0x40];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40 k40;
	Member80 k80;
};
void BSTObjectArena_dtor_3(void* apThis);
void BSTObjectArena_dtor_2(void* apThis);
void BSTObjectArena_dtor_4(Object* apThis);

void CollectedObjectData_dtor(Object* apThis)
{
	BSTObjectArena_dtor_3(&apThis->k80);
	BSTObjectArena_dtor_2(&apThis->k40);
	BSTObjectArena_dtor_4(apThis);
}
}   // namespace f4m_1403d5840

// @f4 0x1403d58d0
// `anonymous namespace'::DecalApplier::~DecalApplier   tesobjectcell.cpp:9946
namespace f4m_1403d58e0 {
extern void* DAT_142c87358[];
extern void* DAT_142c87340[];
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void* apThis);

void DecalApplier_dtor(void** apThis)
{
	*apThis = DAT_142c87358;
	TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(apThis);
	*apThis = DAT_142c87340;
}
}   // namespace f4m_1403d58e0

// @f4 0x1403d5910
// ExteriorCellSingleton::~ExteriorCellSingleton   exteriorcellsingleton.h:31
namespace f4m_1403d5920 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_1403d5920
{
    virtual ~NiRefObject_1403d5920();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* DAT_1458d0a90; // the current instance

// src: reasoned
struct Holder_1403d5920
{
    void ExteriorCellSingleton_dtor();

    NiRefObject_1403d5920* object; // 0x00
};

// Drops the held reference and clears the current instance.
void Holder_1403d5920::ExteriorCellSingleton_dtor()
{
    NiRefObject_1403d5920* o = object;
    if (o && _InterlockedDecrement(&o->refCount) == 0)
    {
        o->DeleteThis();
    }
    DAT_1458d0a90 = NULL;
}
}   // namespace f4m_1403d5920

// @f4 0x1403d5970
// LOADED_CELL_DATA::~LOADED_CELL_DATA
namespace f4m_1403d5980 {
struct LOADED_CELL_DATA;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct EntryQueue;
struct Entry;

struct LOADED_CELL_DATA
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x2f];
    unsigned char m38;
    uint8_t pad39[0x2f];
    unsigned char m68;
    uint8_t pad69[0x2f];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x17];
    unsigned char md8;
    uint8_t padd9[0x17];
    void* mf0;
    uint8_t padf8[0x8];
    int m100;
    uint8_t pad104[0x4];
    void* m108;
    uint8_t pad110[0x8];
    int m118;
    uint8_t pad11c[0x4];
    void* m120;
    uint8_t pad128[0x8];
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    uint8_t pad140[0x8];
    int m148;
    uint8_t pad14c[0x4];
    void* m150;
    uint8_t pad158[0x8];
    int m160;
    uint8_t pad164[0x4];
    void* m168;
    uint8_t pad170[0x8];
    int m178;
    uint8_t pad17c[0xc];
    void* m188;
    Object9* m190;
    unsigned char m198;
    uint8_t pad199[0xf];
    unsigned char m1a8;
    uint8_t pad1a9[0xf];
    Object8* m1b8;
    Object7* m1c0;
    Object6* m1c8;
    Object5* m1d0;
    Object4* m1d8;
    Object3* m1e0;
    Object2* m1e8;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object9
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30;
};

struct Object10
{
    uint8_t pad0[0x980];
    uint8_t queues[0x78 * 0x18];
    uint8_t pad14c0[0xc0];
    uint32_t m1580;
};

extern "C" Object10* DAT_1458e3f80;
void* BSSimpleList_dtor(void*);
extern "C" void BSResource_EntryQueue_Push(EntryQueue*, Entry*);
void* BSTArray_dtor_7(void*);
void* BSTScatterTableBase_dtor(void*);
void* BSTScatterTableBase_dtor_4(void*);
void BSTScatterTableBase_dtor_5(void*);
void* BSTScatterTableBase_dtor_6(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void LOADED_CELL_DATA_dtor(LOADED_CELL_DATA* apThis)
{
    if (apThis->m1e8 != 0)
    {
        Object2* value = apThis->m1e8;
        long c1 = _InterlockedDecrement((long*)&apThis->m1e8->m8);
        if (c1 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m1e0 != 0)
    {
        Object3* value3 = apThis->m1e0;
        long c2 = _InterlockedDecrement((long*)&apThis->m1e0->m8);
        if (c2 == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m1d8 != 0)
    {
        Object4* value5 = apThis->m1d8;
        long c3 = _InterlockedDecrement((long*)&apThis->m1d8->m8);
        if (c3 == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m1d0 != 0)
    {
        Object5* value7 = apThis->m1d0;
        long c4 = _InterlockedDecrement((long*)&apThis->m1d0->m8);
        if (c4 == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m1c8 != 0)
    {
        Object6* value9 = apThis->m1c8;
        long c5 = _InterlockedDecrement((long*)&apThis->m1c8->m8);
        if (c5 == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m1c0 != 0)
    {
        Object7* value11 = apThis->m1c0;
        long c6 = _InterlockedDecrement((long*)&apThis->m1c0->m8);
        if (c6 == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m1b8 != 0)
    {
        Object8* value13 = apThis->m1b8;
        long c7 = _InterlockedDecrement((long*)&apThis->m1b8->m8);
        if (c7 == 0)
        {
            value13->vf1();
        }
    }
    BSSimpleList_dtor(&apThis->m1a8);
    BSSimpleList_dtor(&apThis->m198);
    if (apThis->m190 != 0)
    {
        Object9* value17 = apThis->m190;
        long c8 = _InterlockedDecrement((long*)&apThis->m190->m30);
        if (c8 == 0)
        {
            value17->vf0(1);
        }
    }
    void* value23 = apThis->m188;
    if (apThis->m188 != 0)
    {
        void* value19 = apThis->m188;
        Object10* value20 = DAT_1458e3f80;
        unsigned char result11 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(apThis->m188);
        if (result11 != 0)
        {
            const uint32_t& q = value20->m1580 + 0x7f;
            uint32_t index = q & 0x7f;
            EntryQueue* queue = (EntryQueue*)((uint8_t*)value20 + (uint64_t)index * 3 * 8 + 0x980);
            BSResource_EntryQueue_Push(queue, (Entry*)value19);
        }
        value23 = value19;
    }
    if (apThis->m168 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m168);
        apThis->m178 = 0;
    }
    BSTArrayBase_dtor(&apThis->m178);
    BSTArrayHeapAllocator_dtor(&apThis->m168);
    if (apThis->m150 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m150);
        apThis->m160 = 0;
    }
    BSTArrayBase_dtor(&apThis->m160);
    BSTArrayHeapAllocator_dtor(&apThis->m150);
    if (apThis->m138 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m138);
        apThis->m148 = 0;
    }
    BSTArrayBase_dtor(&apThis->m148);
    BSTArrayHeapAllocator_dtor(&apThis->m138);
    if (apThis->m120 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m120);
        apThis->m130 = 0;
    }
    BSTArrayBase_dtor(&apThis->m130);
    BSTArrayHeapAllocator_dtor(&apThis->m120);
    if (apThis->m108 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m108);
        apThis->m118 = 0;
    }
    BSTArrayBase_dtor(&apThis->m118);
    BSTArrayHeapAllocator_dtor(&apThis->m108);
    if (apThis->mf0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->mf0);
        apThis->m100 = 0;
    }
    BSTArrayBase_dtor(&apThis->m100);
    BSTArrayHeapAllocator_dtor(&apThis->mf0);
    BSTArray_dtor_7(&apThis->md8);
    BSTArray_dtor_7(&apThis->mc0);
    BSTScatterTableBase_dtor(&apThis->m98);
    BSTScatterTableBase_dtor_6(&apThis->m68);
    BSTScatterTableBase_dtor_4(&apThis->m38);
    BSTScatterTableBase_dtor_5(&apThis->m8);
}
}   // namespace f4m_1403d5980

// @f4 0x1403d5c30
// NavMeshArray::~NavMeshArray   navmesharray.h:179
namespace f4m_1403d5c40 {
void BSTArray_dtor(void*);
void NavMeshArray_ClearAllMeshes(void*);

void NavMeshArray_dtor(void* apArg1)
{
    NavMeshArray_ClearAllMeshes(apArg1);
    BSTArray_dtor(apArg1);
}
}   // namespace f4m_1403d5c40

// @f4 0x1403d5c70
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator new   hksignalslots.hxx:51
namespace f4m_1403d5c80 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_op_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace f4m_1403d5c80

// @f4 0x1403d5ca0
// bhkWorld::operator new   bhkworld.h:334
namespace f4m_1403d5cb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* bhkWorld_op_new(uint64_t size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, size, 16, true);
}
}   // namespace f4m_1403d5cb0

// @f4 0x1403d5d00
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>::operator delete   hksignalslots.hxx:51
namespace f4m_1403d5d10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void hkSignal2_MemberSlot_op_delete(void* object)
{
    if (object == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x28;
    void* target = object;
    threadData->unknown058->unknown010(target, size);
}
}   // namespace f4m_1403d5d10

// @f4 0x1403d5d40
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::Slot::operator delete   hksignalslots.hxx:19
namespace f4m_1403d5d50 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1403d5d50

// @f4 0x1403d5d80
// hkSlot::operator delete   hksignalslots.h:39
namespace f4m_1403d5d90 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSlot_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1403d5d90

// @f4 0x1403d6080
// bhkAutoWorldMark::operator=   bhkautoworldmark.h:85
namespace f4m_1403d6090 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

void hknpBSWorld_unmarkForRead(unsigned __int64);
void hknpBSWorld_unmarkForWrite(unsigned __int64);

Object* bhkAutoWorldMark_op_assign(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0 != apArg1->u0)
	{
	if (v0)
	{
	if (!apThis->u8)
	{
	hknpBSWorld_unmarkForRead(v0);
	}
	else
	{
	hknpBSWorld_unmarkForWrite(v0);
	}
	apThis->u0 = 0;
	apThis->u8 = 2;
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	apArg1->u0 = 0;
	apArg1->u8 = 2;
	}
	return apThis;
}
}   // namespace f4m_1403d6090

// @f4 0x1403d6810
// BSTSetBase<BSTSetTraits<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShi   bstset.h:155
namespace f4m_1403d6820 {
struct FUN_1403d6820_Target;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(FUN_1403d6820_Target* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct FUN_1403d6820_Functor
{
    int32_t BSTSetBase_SetForEachConstShimFunctor_op_call(FUN_1403d6820_Target** target);

    const uint8_t* value; // 0x00
};

int32_t FUN_1403d6820_Functor::BSTSetBase_SetForEachConstShimFunctor_op_call(FUN_1403d6820_Target** target)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(*target, *value);
    return 1;
}
}   // namespace f4m_1403d6820

// @f4 0x1403d6830
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_27a055d12f660b1e4fab961db4ce5fd2> >::operator()   bstset.h:155
namespace f4m_1403d6840 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_RemoveReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call_2(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	unsigned __int64 r0 = BSTSingletonImplicit_QInstance();
	BGSObjectVisibilityManager_RemoveReference(r0, v0);
	return 1;
}
}   // namespace f4m_1403d6840

// @f4 0x1403d6860
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_2f03e60bd840cd64ca8da24f58fb71d0> >::operator()   bstset.h:155
namespace f4m_1403d6870 {
uint64_t TESObjectCELL_AddReference(uint64_t, uint64_t, uint32_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call_3(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return 1;
    }
    TESObjectCELL_AddReference(value2, value1, 0);
    return 1;
}
}   // namespace f4m_1403d6870

// @f4 0x1403d6890
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_b592087fabf639964ec924c70b8d2c28> >::operator()   bstset.h:155
namespace f4m_1403d68a0 {
uint64_t BSTObjectArena_Reserve(uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call_4(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t callResult151 = BSTObjectArena_Reserve(value121);
    if (!(callResult151 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult151) = value91;
        if (!(value91 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value91)->value);
        }
    }
    return 1;
}
}   // namespace f4m_1403d68a0

// @f4 0x1403d68d0
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_bb39035f80370dd9bc4a628a96084238> >::operator()   bstset.h:155
namespace f4m_1403d68e0 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_QInstance();
void BGSObjectVisibilityManager_AddReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_op_call_5(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	unsigned __int64 r0 = BSTSingletonImplicit_QInstance();
	BGSObjectVisibilityManager_AddReference(r0, v0);
	return 1;
}
}   // namespace f4m_1403d68e0

// @f4 0x1403d6900
// BSTSetBase<BSTSetTraits<TESObjectREFR *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<<lambda_e690760692bbf7265b44fc24dfeec642> >::operator()   bstset.h:155
namespace f4m_1403d6910 {
uint64_t TESForm_InitItem(uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_op_call_6(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return 1;
    }
    TESForm_InitItem(value1);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xffdfffffu);
    return 1;
}
}   // namespace f4m_1403d6910

// @f4 0x1403d6c40
// `anonymous namespace'::PickRandomTeleportDoorInSpaceFunctor::operator()   tesobjectcell.cpp:6028
namespace f4m_1403d6c50 {
struct BaseForm {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t type;
};

struct Object {
    void* vtable;
    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
    uint32_t unk2c;
    void* unk30[22];
    BaseForm* form;

    bool GetFlag5() const { return ((flags >> 5) & 1) != 0; }
    bool GetFlag11() const { return ((flags >> 11) & 1) != 0; }
    bool GetFlag23() const { return ((flags >> 23) & 1) != 0; }
};

struct Context {
    void* arg0;
    void* list;
};

bool TESObjectDOOR_IsRandomDoor(BaseForm* form);
bool TESObjectDOOR_RandomlyTeleportsTo(BaseForm* form, void* arg);
void* TESObjectREFR_GetTeleport(Object* obj);
void BSTArray_Add_3(void* list, Object** obj);

int PickRandomTeleportDoorInSpaceFunctor_op_call(Context* ctx, Object** item)
{
    Object* obj = *item;
    if (obj) {
        if (obj->form->type == 0x20 &&
            !obj->GetFlag5() &&
            !obj->GetFlag11() &&
            !obj->GetFlag23())
        {
            BaseForm* form = obj->form;
            if (form &&
                TESObjectDOOR_IsRandomDoor(form) &&
                TESObjectDOOR_RandomlyTeleportsTo(form, ctx->arg0) &&
                !TESObjectREFR_GetTeleport(*item))
            {
                Object* raw = *item;
                if (raw) {
                    _InterlockedIncrement(&raw->refCount);
                }
                Object* p = raw;
                BSTArray_Add_3(ctx->list, &p);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403d6c50

// @f4 0x1403d6d00
// `anonymous namespace'::TestRefs::operator()   tesobjectcell.cpp:12774
namespace f4m_1403d6d10 {
struct Ref;
struct Cell;

struct VTable {
    uint64_t pad[0x460 / 8];
    Cell* (*getCell)(Ref*);
};

struct Ref {
    VTable* vt;
    uint8_t pad8[0xc8];
    float x;
    float y;
    float z;
};

struct Cell {
    VTable* vt;
    uint8_t pad8[0xa8];
    float x;
    float y;
    float z;
};

struct TestData {
    int64_t a;
    uint64_t b;
    uint8_t result;
};

extern "C" bool TESObjectCELL_RenderTestPos(int64_t a, uint64_t b, uint64_t c);

struct TestRef {
    int64_t a;
    uint64_t b;
    uint8_t result;

    uint64_t operator()(Ref*& aspRef) const;
};

uint64_t TestRef::operator()(Ref*& aspRef) const
{
    float testpos[3];
    Ref* __restrict ref = aspRef;
    if (nullptr != ref)
    {
        testpos[0] = (&ref->x)[0];
        *(1 + testpos) = (&ref->y)[0];
        *(2 + testpos) = (&ref->z)[0];
        Cell* __restrict cell = (&ref->vt)[0]->getCell(ref);
        if (cell != 0)
        {
            cell = (&aspRef->vt)[0]->getCell(aspRef);
            testpos[0] = (&cell->x)[0];
            testpos[1] = (&cell->y)[0];
            *(2 + testpos) = (&cell->z)[0];
        }
        if (!TESObjectCELL_RenderTestPos(a, (uint64_t)testpos, b))
        {
            const_cast<uint8_t&>(result) = 0;
        }
    }
    return 1u;
}
}   // namespace f4m_1403d6d10

// @f4 0x1403d7320
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>::`scalar deleting des
namespace f4m_1403d7330 {
extern const void* const DAT_142c86ac8[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfFOCollisionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfFOCollisionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c86ac8;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_1403d7330

// @f4 0x1403d74c0
// BGSTerrainVisibilityData::`scalar deleting destructor'
namespace f4m_1403d74d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSTerrainVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTerrainVisibilityData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSTerrainVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d74d0

// @f4 0x1403d7520
// `anonymous namespace'::CollectedObjectData::`scalar deleting destructor'
namespace f4m_1403d7530 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Object made of three parts: a base block, a member at 0x40 and a member at 0x80.
struct CompositeObject
{
    uint8_t baseData[0x40];
    uint8_t middle[0x40];  // 0x40
    uint8_t tail[0x40];    // 0x80
};

void BSTObjectArena_dtor_3(void* tail);
void BSTObjectArena_dtor_2(void* middle);
void BSTObjectArena_dtor_4(CompositeObject* object);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
CompositeObject* CollectedObjectData_scalar_deleting_destructor(CompositeObject* object, uint32_t flags)
{
    BSTObjectArena_dtor_3(object->tail);
    BSTObjectArena_dtor_2(object->middle);
    BSTObjectArena_dtor_4(object);
    if (flags & 1)
        GameHeapFree(object);
    return object;
}
}   // namespace f4m_1403d7530

// @f4 0x1403d7590
// `anonymous namespace'::CollectedObjectEntry::`scalar deleting destructor'
namespace f4m_1403d75a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CollectedObjectEntry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1403d75a0

// @f4 0x1403d75e0
// `anonymous namespace'::DecalApplier::`scalar deleting destructor'
namespace f4m_1403d75f0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c87358[];
    extern char DAT_142c87340[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct DecalApplier_scalar_deleting_destructor {
    void* vptr;

    DecalApplier_scalar_deleting_destructor(int flag);
};

DecalApplier_scalar_deleting_destructor::DecalApplier_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142c87358;
    TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(this);
    vptr = DAT_142c87340;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1403d75f0

// @f4 0x1403d7650
// EXTERIOR_DATA::`scalar deleting destructor'
namespace f4m_1403d7660 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void EXTERIOR_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* EXTERIOR_DATA_scalar_deleting_destructor(void* object, uint32_t flags)
{
    EXTERIOR_DATA_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7660

// @f4 0x1403d76b0
// ExteriorCellSingleton::`scalar deleting destructor'
namespace f4m_1403d76c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0a90;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExteriorCellSingleton_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    DAT_1458d0a90 = 0;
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
}   // namespace f4m_1403d76c0

// @f4 0x1403d7720
// TESObjectCELL::IDecalRefFunctor::`scalar deleting destructor'
namespace f4m_1403d7730 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c86b00;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESObjectCELL_IDecalRefFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c86b00;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1403d7730

// @f4 0x1403d7770
// LOADED_CELL_DATA::`scalar deleting destructor'
namespace f4m_1403d7780 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void LOADED_CELL_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* LOADED_CELL_DATA_scalar_deleting_destructor(void* object, uint32_t flags)
{
    LOADED_CELL_DATA_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7780

// @f4 0x1403d77d0
// NavMeshArray::`scalar deleting destructor'
namespace f4m_1403d77e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*);
void NavMeshArray_ClearAllMeshes(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshArray_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NavMeshArray_ClearAllMeshes(apArg1, apArg2);
    BSTArray_dtor(apArg1);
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
}   // namespace f4m_1403d77e0

// @f4 0x1403d7830
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::Slot::`scalar deleting destructor'
namespace f4m_1403d7840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HavokAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
    virtual void Free(void* address, int32_t size);
};

struct HavokThreadMemory
{
    HavokAllocator* GetHeap() const
    {
        const size_t heapOffset = 0x58;
        return *reinterpret_cast<HavokAllocator* const*>(
            reinterpret_cast<const char*>(this) + heapOffset);
    }
};

struct HavokSlot
{
    const void* const* vtable;
    void* object;
    void* callback;
};

extern const void* const DAT_142c86ac8[];
extern unsigned long hkMemoryRouter_s_memoryRouter;

HavokSlot* hkSignal2_Slot_scalar_deleting_destructor(HavokSlot* slot, uint32_t deletionFlags)
{
    slot->vtable = DAT_142c86ac8;
    if (deletionFlags & 1)
    {
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memory->GetHeap()->Free(slot, sizeof(HavokSlot));
    }
    return slot;
}
}   // namespace f4m_1403d7840

// @f4 0x1403d7870
// TESObjectCELL::`scalar deleting destructor'
namespace f4m_1403d7880 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectCELL_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectCELL_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectCELL_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403d7880

// @f4 0x1403d78d0
// hkSlot::`scalar deleting destructor'
namespace f4m_1403d78e0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c86ac8[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSlot_scalar_deleting_destructor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c86ac8);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace f4m_1403d78e0

// @f4 0x1403d7980
// TESObjectCELL::ActorNode   tesobjectcell.h:1282
namespace f4m_1403d7990 {
struct Object;

struct Entry
{
    uint8_t unknown000[0x128];
    Object** data;
    uint8_t unknown130[2];
    uint16_t count;
};

struct Inner
{
    uint8_t unknown000[0x1c0];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0xd0];
    Inner* inner;
};

Object* TESObjectCELL_ActorNode(Object* object)
{
    Inner* inner = object->inner;
    Object* result = nullptr;
    if (inner != nullptr && inner->entry != nullptr)
    {
        Entry* entry = inner->entry;
        if (0 < entry->count)
            result = entry->data[0];
    }
    return result;
}
}   // namespace f4m_1403d7990

// @f4 0x1403d7ab0
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1403d7ac0 {
// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&&>(item));
    return index;
}
}   // namespace f4m_1403d7ac0

// @f4 0x1403d7de0
// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::AddBack   bstlist.inl:311
namespace f4m_1403d7df0 {
// Node of a BSTList; the list head is a sentinel of the same type. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
};

// Intrusive list storing NiPointer<TESObjectREFR> values. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateList // src: PDB 1.10.155
extern bool BSTList_CreateList(BSTList* self);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
extern BSTListNode* BSTList_CreateNode(BSTList* self, const void* aValue);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::AddBack // src: PDB 1.10.155
bool BSTList_AddBack(BSTList* self, const void* aValue)
{
    if (self->pList != nullptr || BSTList_CreateList(self))
    {
        BSTListNode* node = BSTList_CreateNode(self, aValue);
        if (node != nullptr)
        {
            node->pNext = self->pList;
            node->pPrev = self->pList->pPrev;
            self->pList->pPrev->pNext = node;
            self->pList->pPrev = node;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1403d7df0

// @f4 0x1403d8080
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1403d8090 {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData) */);
}
}   // namespace f4m_1403d8090

// @f4 0x1403d8180
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1403d8190 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_1403d8190_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(FUN_1403d8190_Struct* self, uint8_t* src, uint32_t index)
{
    memcpy_s(self, 0x10, src + (static_cast<uint64_t>(index) << 4), 0x10);
    uint32_t i = index + 1;
    self->unk10 = *reinterpret_cast<uint64_t*>(src + static_cast<uint64_t>(i) * 8 + 0xa0);
}
}   // namespace f4m_1403d8190

// @f4 0x1403d8220
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::Allocate   bstobjectarena.h:160
namespace f4m_1403d8230 {
void* BSTObjectArena_Reserve_9(void);
void CollectedObjectData_ctor(void*);

void BSTObjectArena_Allocate(void)
{
    void* result = BSTObjectArena_Reserve_9();
    if (result != 0)
    {
        CollectedObjectData_ctor(result);
    }
}
}   // namespace f4m_1403d8230

// @f4 0x1403d8960
// bhkWorldM::CheckForMove   bhkworldm.h:47
namespace f4m_1403d8970 {
struct PhysicsObject;

struct Point3
{
    float x;
    float y;
    float z;
};

struct PhysicsVector
{
    float x;
    float y;
    float z;
    float w;
};

extern float fBS2HkScaleSC_f;
void bhkWorldM_CheckForMove(PhysicsObject* object, const PhysicsVector& value);

void bhkWorldM_CheckForMove_2(PhysicsObject* object, const Point3& position)
{
    const float scale = fBS2HkScaleSC_f;
    const PhysicsVector value = { scale * position.x, scale * position.y, scale * position.z, 0.0f };
    bhkWorldM_CheckForMove(object, value);
}
}   // namespace f4m_1403d8970

// @f4 0x1403d8b10
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1403d8b20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1403d8b20

// @f4 0x1403d9760
// BSTObjectArena<bhkNPCollisionObject *,BSTObjectArenaScrapAlloc,64>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9770 {
struct Page_1403d9770 {
    uint64_t items[64];
    Page_1403d9770* next;
};

struct ChunkQueue_1403d9770 {
    uint64_t unk00;
    Page_1403d9770* head;
    Page_1403d9770** tailNext;
    Page_1403d9770* tail;
    Page_1403d9770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_1403d9770(ChunkQueue_1403d9770* q, bool freePages)
{
    q->curItem += 1;
    Page_1403d9770* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x200)) {
        Page_1403d9770* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_1403d9770

// @f4 0x1403d97f0
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::ClearFront   bstobjectarena.h:346
namespace f4m_1403d9800 {
uint64_t BSTObjectArena_dtor_3(uint64_t);
uint64_t BSTObjectArena_dtor_2(uint64_t);
uint64_t BSTObjectArena_dtor_4(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage(uint64_t, uint32_t);

void BSTObjectArena_ClearFront(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    BSTObjectArena_dtor_3(value1 + 0x80);
    BSTObjectArena_dtor_2(value1 + 0x40);
    BSTObjectArena_dtor_4(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0xc0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value7 < (value5 + 0x3000))) {
        BSTObjectArena_RemoveHeadPage(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_1403d9800

// @f4 0x1403d9b10
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::ClearImpl   bstbtree.h:401
namespace f4m_1403d9b20 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1403d9b20

// @f4 0x1403d9f60
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::DeleteNode   bstbtree.h:1122
namespace f4m_1403d9f70 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct FUN_1403d9f70_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void BSTBTreePolicy_DeleteNode(FUN_1403d9f70_Struct* self, uint8_t* obj, uint8_t flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->unk0c += 0xFFFFFFF6;
        return;
    }
    void* prev = self->unk18;
    *reinterpret_cast<uint32_t*>(obj + 0xF8) = 0;
    *reinterpret_cast<void**>(obj + 0xA0) = prev;
    self->unk18 = obj;
}
}   // namespace f4m_1403d9f70

// @f4 0x1403da9d0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::GetAtImpl   bstbtree.h:338
namespace f4m_1403da9e0 {
class CollectedObjectData;

struct Entry_1403da9e0
{
	unsigned int key;
	CollectedObjectData* value;
};

struct Node_1403da9e0
{
	Entry_1403da9e0 entries[10];
	Node_1403da9e0* children[11];
	unsigned int count;
};

struct ExtractValueFunctor_1403da9e0
{
	CollectedObjectData** pValue;

	void operator()(const Entry_1403da9e0& e) { *pValue = e.value; }
};

// src: PC_PDB_2019 0x1403da9e0
class CollectedTree_1403da9e0
{
public:
	static bool Search(const Node_1403da9e0* apNode, const unsigned int& arKey, ExtractValueFunctor_1403da9e0& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->count;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				unsigned int key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->entries[mid].key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->entries[hi].key == key)
				{
					bFound = true;
					arFunctor(apNode->entries[hi]);
					break;
				}
			}
			apNode = apNode->children[hi];
		} while (apNode);
		return bFound;
	}

	bool BSTBTreePolicy_GetAtImpl(const unsigned int& arKey, CollectedObjectData*& arValue) const;

	void* unk00;
	void* unk08;
	Node_1403da9e0* root;
};

bool CollectedTree_1403da9e0::BSTBTreePolicy_GetAtImpl(const unsigned int& arKey, CollectedObjectData*& arValue) const
{
		ExtractValueFunctor_1403da9e0 functor = { &arValue };
		bool bFound = false;
		if (root)
			bFound = Search(root, arKey, functor);
		return bFound;
}
}   // namespace f4m_1403da9e0

// @f4 0x1403dad80
// BGSCombinedCellGeometryDB::Data::GetClone   bgscombinedcellgeometrydb.h:170
namespace f4m_1403dad90 {
// BGSCombinedCellGeometryDB_Data_GetClone: looks a_key up in the map at +0x08 and writes the found value to a_value.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, void* a_key, int a_unk);

struct PointerMap
{
    bool BSTScatterTableKernel_GetAt_3(void* a_entries, unsigned int a_hash, void** a_key, void** a_value);

    unsigned char pad00[0x20];
    void* entries;
};

struct MapOwner
{
    bool BGSCombinedCellGeometryDB_Data_GetClone(void* a_key, void** a_value);

    void* unk00;
    PointerMap map;
};

bool MapOwner::BGSCombinedCellGeometryDB_Data_GetClone(void* a_key, void** a_value)
{
    PointerMap* table = &map;
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);
    return table->BSTScatterTableKernel_GetAt_3(table->entries, hash.value, &a_key, a_value);
}
}   // namespace f4m_1403dad90

// @f4 0x1403daed0
// BSXFlags::GetFlags   bsxflags.h:140
namespace f4m_1403daee0 {
struct FUN_1403daee0_Data
{
    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

struct FUN_1403daee0_Object;
FUN_1403daee0_Data* BSXFlags_Find(FUN_1403daee0_Object* object);

// Reasoned: the object's data flags under the mask, 0 without data.
struct FUN_1403daee0_Object
{
    uint32_t BSXFlags_GetFlags(uint32_t mask);
};

uint32_t FUN_1403daee0_Object::BSXFlags_GetFlags(uint32_t mask)
{
    FUN_1403daee0_Data* data = BSXFlags_Find(this);
    if (data)
        return data->flags & mask;
    return 0;
}
}   // namespace f4m_1403daee0

// @f4 0x1403daf30
// TESObjectCELL::GetFullySeen   tesobjectcell.h:723
namespace f4m_1403daf40 {
// Flags of the object: the low bit marks the state this accessor reports.
struct FlagBits_1403daf40
{
    uint8_t unkbit0 : 1;            // bit 0
    uint8_t unkRest : 7;            // bits 1-7
};

// Stand-in for the object whose flag byte at 0x40 is tested.
struct FlagByte_1403daf40
{
    uint8_t unk00[0x40];
    FlagBits_1403daf40 unk40;       // 0x40
};

// Reports whether the low flag bit is set.
uint8_t TESObjectCELL_GetFullySeen(const FlagByte_1403daf40* self)
{
    return self->unk40.unkbit0;
}
}   // namespace f4m_1403daf40

// @f4 0x1403daf50
// TESForm::GetInPlaceableWater   tesform.h:531
namespace f4m_1403daf60 {
struct Record_1403daf60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetInPlaceableWater(const Record_1403daf60* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 6);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1403daf60

// @f4 0x1403daf70
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1403daf80 {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[1];
}
}   // namespace f4m_1403daf80

// @f4 0x1403dafb0
// NiCamera::GetLODAdjust   nicamera.inl:106
namespace f4m_1403dafc0 {
float NiCamera_GetLODAdjust(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x194);
}
}   // namespace f4m_1403dafc0

// @f4 0x1403dafc0
// TESWaterSystem::GetLastWaterCell   teswater.h:545
namespace f4m_1403dafd0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

void* TESWaterSystem_GetLastWaterCell(Obj* self) { return self->m_value; }
}   // namespace f4m_1403dafd0

// @f4 0x1403dafd0
// TESObjectCELL::GetLoadedData   tesobjectcell.h:1527
namespace f4m_1403dafe0 {
struct Obj {
    char m_pad_0x0[0xd0];
    void* m_value;
};

void* TESObjectCELL_GetLoadedData(Obj* self) { return self->m_value; }
}   // namespace f4m_1403dafe0

// @f4 0x1403db200
// BGSEncounterZone::GetNoZone   bgsencounterzone.h:141
namespace f4m_1403db210 {
extern void* BGSEncounterZone_pNoZone;

void* BGSEncounterZone_GetNoZone()
{
    return BGSEncounterZone_pNoZone;
}
}   // namespace f4m_1403db210

// @f4 0x1403db210
// TESWorldSpace::GetNorthRotation   tesworldspace.h:643
namespace f4m_1403db220 {
float TESWorldSpace_GetNorthRotation(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2b8);
}
}   // namespace f4m_1403db220

// @f4 0x1403db2e0
// BGSCombinedCellGeometryDB::Data::GetPhysicsNode   bgscombinedcellgeometrydb.h:174
namespace f4m_1403db2f0 {
struct RefCounted_1403db2f0
{
    virtual void unk00();
    virtual void release();

    long refCount;   
};

struct Holder_1403db2f0
{
    char unk00[0x60];
    RefCounted_1403db2f0* ptr;   
};

void BGSCombinedCellGeometryDB_Data_GetPhysicsNode(Holder_1403db2f0* holder, RefCounted_1403db2f0** slot)
{
    RefCounted_1403db2f0* previous = *slot;
    RefCounted_1403db2f0* incoming = holder->ptr;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->release();
    }
}
}   // namespace f4m_1403db2f0

// @f4 0x1403db330
// BGSCombinedCellGeometryDB::Data::GetRootNode   bgscombinedcellgeometrydb.h:179
namespace f4m_1403db340 {
struct Object;
struct Local8;

struct Member38_Object
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt_5(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void BGSCombinedCellGeometryDB_Data_GetRootNode(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	Member38_Object* t = &apThis->k38;
	Local8 kLocal8;
	BSCRC32_GenerateCRC(&kLocal8, auiArg1, 0);
	BSTScatterTableKernel_GetAt_5(t, t->u20, kLocal8.u0, &auiArg1, auiArg2);
}
}   // namespace f4m_1403db340

// @f4 0x1403db710
// NiMatrix3::MakeXRotation   nimatrix3.inl:491
namespace f4m_1403db720 {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR0;
extern "C" const __m128 DirectX_g_XMNegateY;

struct XMMATRIX3_ { __m128 r[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationX_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX_ M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    void MakeXRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1403db720
void NiMatrix3::MakeXRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationX_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace f4m_1403db720

// @f4 0x1403db7b0
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1403db7c0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace f4m_1403db7c0

// @f4 0x1403db810
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::MoveToNode   bstbtree.h:952
namespace f4m_1403db820 {
void BSTBTreePolicy_MoveToNode(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)



{

  if (argument5 != 0) {

    memcpy_s((void*)((uint64_t)argument2 * 0x10 + argument1), (size_t)((uint64_t)argument5 << 4), (const void*)((argument4 & 0xffffffff) * 0x10 + argument3), (size_t)((uint64_t)argument5 << 4));

    memcpy_s((void*)(argument1 + ((uint64_t)argument2 + 0x15) * 8), (size_t)((uint64_t)argument5 * 8), (const void*)((argument4 & 0xffffffff) * 8 + 0xa8 + argument3), (size_t)((uint64_t)argument5 * 8));

  }

  return;

}
}   // namespace f4m_1403db820

// @f4 0x1403db8f0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::NewNode   bstbtree.h:1100
namespace f4m_1403db900 {
struct FreeNode;

void* BSTObjectArenaScrapAlloc_Allocate(void* allocator, uint32_t size);

struct FreeNode
{
    uint8_t unk00[0xA0];
    FreeNode* next;
    uint8_t unk00A8[0x50];
    uint32_t unk0F8;
};

struct NodePool
{
    uint8_t unk00[0x0C];
    uint32_t allocatedCount;
    uint8_t unk10[0x08];
    FreeNode* freeList;
};

FreeNode* BSTBTreePolicy_NewNode(NodePool* pool)
{
    FreeNode* node = pool->freeList;

    if (node != 0)
    {
        pool->freeList = node->next;
    }
    else
    {
        node = (FreeNode*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
        pool->allocatedCount += 10;
    }

    node->next = 0;
    node->unk0F8 = 0;
    return node;
}
}   // namespace f4m_1403db900

// @f4 0x1403db9c0
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::PageEnd   bstobjectarena.h:66
namespace f4m_1403db9d0 {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_2(Obj* self) { return (Obj*)((char*)self + 0x3000); }
}   // namespace f4m_1403db9d0

// @f4 0x1403dbab0
// `anonymous namespace'::DecalApplier::ProcessEvent   tesobjectcell.cpp:9955
namespace f4m_1403dbac0 {
extern "C" {
    void TESObjectCELL_UpdateAllDecals(void* param);
}

int32_t DecalApplier_ProcessEvent(void* param_rcx, void** param_rdx)
{
    void* ptr = *param_rdx;

    if (ptr != nullptr)
    {
        TESObjectCELL_UpdateAllDecals(ptr);
        return 0;
    }

    return 0;
}
}   // namespace f4m_1403dbac0

// @f4 0x1403dc610
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1403dc620 {
void BSTArray_Remove_3(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace f4m_1403dc620

// @f4 0x1403dc8c0
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1403dc8d0 {
void BSTArrayBase_MoveItems(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);

uint8_t * BSTArray_RemoveAt_2(uint8_t *self,uint8_t *a1,int64_t *a3)
{
    uint8_t *v1;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    v1 = *(uint8_t **)(self + 8);
    w_v3.v = (*a3 - (int64_t)v1) >> 4;
    v2 = (uint32_t)w_v3.v;
    if (*(int *)(self + 0x18) == 1) {
        if (v1 != (uint8_t *)0x0) {
            *(uint32_t *)(self + 0x18) = 0;
        }
    }
    else {
        BSTArrayBase_MoveItems((uint8_t *)(self + 0x18),v1,v2,v2 + 1, (*(int *)(self + 0x18) - v2) - 1,0x10);
        *(int *)(self + 0x18) = *(int *)(self + 0x18) + -1;
    }
    if (*(int *)(self + 0x18) == 0) {
        *(int64_t *)a1 = 0;
    }
    else {
        *(uint64_t *)a1 = (w_v3.v & 0xffffffff) * 0x10 + *(int64_t *)(self + 8);
    }
    return a1;
}
}   // namespace f4m_1403dc8d0

// @f4 0x1403dcbc0
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1121
namespace f4m_1403dcbd0 {
class ScrapHeap;
namespace {
struct AttachedRefData {
    unsigned char storage[16];
};
}

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<AttachedRefData, BSScrapArrayAllocator> AttachedRefDataArray;
typedef BSTArrayIterator<AttachedRefData> AttachedRefDataIterator;

template<>
// src: PC_PDB_2019 0x1403dcbd0
AttachedRefDataIterator AttachedRefDataArray::RemoveFast(AttachedRefDataIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(AttachedRefData));
    --size;
    return AttachedRefDataIterator(*this, index);
}
}   // namespace f4m_1403dcbd0

// @f4 0x1403dcc50
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1403dcc60 {
void BSTArray_RemoveFast_3(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_1403dcc60

// @f4 0x1403dcf00
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1403dcf10 {
// src: PDB 1.10.155
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage

void BSTObjectArenaScrapAlloc_Deallocate(void* a_arena, void* a_page); // src: PDB 1.10.155 (BSTObjectArenaScrapAlloc::Deallocate)

struct FUN_1403dcf10_Page
{
	char cBuffer[0x3000]; // 00
	FUN_1403dcf10_Page* pNext; // 3000
};

struct FUN_1403dcf10_Arena
{
	void* allocator; // 00
	FUN_1403dcf10_Page* pHead; // 08
	FUN_1403dcf10_Page** ppTail; // 10
	FUN_1403dcf10_Page* pCurr; // 18
	FUN_1403dcf10_Page* pAvail; // 20
	char* pCurrAddPos; // 28
	char* pCurrHeadPos; // 30
};

void BSTObjectArena_RemoveHeadPage(FUN_1403dcf10_Arena* a_this, bool a_abFreeMemory)
{
	FUN_1403dcf10_Page** p_pHead = &a_this->pHead;
	FUN_1403dcf10_Page* pHead = a_this->pHead;
	char* cBuffer = pHead->pNext->cBuffer;

	if (pHead == a_this->pCurr)
	{
		a_this->ppTail = p_pHead;
		a_this->pCurrAddPos = 0;
		a_this->pCurrHeadPos = 0;
		a_this->pCurr = 0;
	}
	else
	{
		a_this->pCurrHeadPos = cBuffer;
	}

	if (a_abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(a_this, pHead);
		*p_pHead = (FUN_1403dcf10_Page*)cBuffer;
	}
	else
	{
		pHead->pNext = a_this->pAvail;
		FUN_1403dcf10_Page* v6 = *p_pHead;
		*p_pHead = (FUN_1403dcf10_Page*)cBuffer;
		a_this->pAvail = v6;
	}
}
}   // namespace f4m_1403dcf10

// @f4 0x1403dd3f0
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::Reserve   bstobjectarena.h:72
namespace f4m_1403dd400 {
struct Pool_1403dd400;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool_1403dd400* pool, unsigned int size);

struct Block_1403dd400
{
    unsigned char data[0x3000];
    Block_1403dd400* next;
};

struct Pool_1403dd400
{
    unsigned char pad_0[0x10];
    Block_1403dd400** tail;
    Block_1403dd400* current;
    Block_1403dd400* recycled;
    unsigned char* cursor;
    Block_1403dd400* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_1403dd400(Pool_1403dd400* pool)
{
    Block_1403dd400* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x3000)
    {
        Block_1403dd400* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_1403dd400*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x3008);
        }
        if (fresh != 0)
        {
            Block_1403dd400** link = &fresh->next;
            *link = 0;
            Block_1403dd400** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0xc0;
    return result;
}
}   // namespace f4m_1403dd400

// @f4 0x1403dd870
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403dd880 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_1403dd880

// @f4 0x1403ddd70
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::SetAtImpl   bstbtree.h:259
namespace f4m_1403ddd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0xa0];
    void* ma0;
};

struct Object3
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x50];
    int mf8;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x90];
    void* ma0;
    void* ma8;
    uint8_t padb0[0x48];
    int mf8;
};

struct StackObj50
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

struct StackObj40
{
    void* m0;
    int m8;
};

unsigned char BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_4(Object* arKey, void* arValue, void* apArg1)
{
    int tmp4;
    StackObj40 tmp2;
    StackObj50 tmp3;
    char tmp;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->mf8 = 0;
        arKey->m10 = value4;
        value4->ma0 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp3.m10 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->mf8 = 1;
        value9->ma0 = value5;
        value9->m0 = tmp3.m0;
        value9->m8 = tmp3.m8;
        value9->ma8 = tmp3.m10;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1403ddd80

// @f4 0x1403ddec0
// BSTBTreePolicy<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScrapSet<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandl   bstbtree.h:259
namespace f4m_1403dded0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct StackObj40
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_3(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_5(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m0 = 0;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_3(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1403dded0

// @f4 0x1403de6b0
// BSTBTreePolicy<unsigned int,`anonymous namespace'::CollectedObjectData *,A0x08178118::CollectedObjectEntry,BSTObjectArenaScrapAlloc,256,1>::ShiftRight   bstbtree.h:883
namespace f4m_1403de6c0 {
// src: reasoned (16-byte entry)
struct Entry_1403de6c0
{
    uint64_t q[2];
};

// src: reasoned (two parallel fixed arrays)
struct Lists_1403de6c0
{
    void BSTBTreePolicy_ShiftRight(uint32_t index, uint32_t end);

    Entry_1403de6c0 entries[10];   // 0x00
    uint64_t        unkA0;
    void*           values[10];    // 0xA8
};

// Opens a gap at the index: moves the entries and values in [index, end) up by one.
void Lists_1403de6c0::BSTBTreePolicy_ShiftRight(uint32_t index, uint32_t end)
{
    uint32_t count = end - index;
    if (count)
    {
        memmove_s(entries + index + 1, count * sizeof(Entry_1403de6c0), entries + index, count * sizeof(Entry_1403de6c0));
        memmove_s(values + index + 1, count * sizeof(void*), values + index, count * sizeof(void*));
    }
}
}   // namespace f4m_1403de6c0

// @f4 0x1403de9d0
// BSShaderManager::UpdateTimers   bsshadermanager.h:277
namespace f4m_1403de9e0 {
// A callback that fills one slot from the packed index and a flag.
// src: reasoned name
typedef float (*SlotCallback)(int32_t index, bool flag);

// The callback the slots are filled from.  src: reasoned name
extern "C" SlotCallback BSShaderManager_pTimerFunction;

// The five computed slot values.  src: reasoned name
extern "C" float DAT_146721b98[5];

// The timing state updated after the slots.  src: reasoned names
extern "C" float DAT_146721ba8;
extern "C" float DAT_146721b9c;
extern "C" float DAT_146721bac;
extern "C" int32_t DAT_146721bb0;
extern "C" float DAT_146721cfc;

// Fills the five slots and advances the timing counters.
// src: reasoned name
void BSShaderManager_UpdateTimers(bool flag)
{
    for (int32_t i = 0; i < 5; ++i) {
        float value;
        if (BSShaderManager_pTimerFunction != NULL)
            value = BSShaderManager_pTimerFunction(i, flag);
        else
            value = 0.0f;
        DAT_146721b98[i] = value;
    }

    DAT_146721bac += DAT_146721b9c;
    DAT_146721bb0 = (int32_t)(int64_t)DAT_146721ba8;
    DAT_146721cfc += DAT_146721b9c;
}
}   // namespace f4m_1403de9e0

// @f4 0x1403dea70
// BSSpinLock::Wait   bsspinlock.h:112
namespace f4m_1403dea80 {
// The thread yield used while spinning.  src: reasoned name (Win32 import)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock is free, then issues a full barrier.  src: reasoned name
void BSSpinLock_Wait(volatile BSSpinLock* self)
{
    uint32_t spinCount = 0;

    while (self->lockCount != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    _mm_mfence();
}
}   // namespace f4m_1403dea80

// @f4 0x1403def50
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>::call   hksignalslots.hxx:58
namespace f4m_1403def60 {
// A bound callback: a function taking a pointer, and the target it is called on (base plus a byte offset).
struct BoundCallback1403def60 {
    void* unk00;
    void* unk08;
    char* base;
    void (*function)(void* target);
    int32_t offset;
};

// Calls the bound function on its target.
void hkSignal2_MemberSlot_call(BoundCallback1403def60* callback)
{
    callback->function(callback->base + callback->offset);
}
}   // namespace f4m_1403def60

// @f4 0x1403def90
// BSTArray<`TESObjectCELL::RunAnimations'::`8'::AttachedRefData,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1403defa0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* elements;
    uint8_t unknown010[0x8];
    uint32_t count;
};

Element** BSTArray_end_2(Object* object, Element** result)
{
    if (object->count == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->elements[object->count];
    return result;
}
}   // namespace f4m_1403defa0

// @f4 0x1403df280
// hknpRayCastQueryResult::getShapeCollisionFilterInfo   hknpcollisionresult.inl:120
namespace f4m_1403df290 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403df290 {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int hknpRayCastQueryResult_getShapeCollisionFilterInfo(Owner_1403df290* p) { return p->value; }
}   // namespace f4m_1403df290

// @f4 0x1403df290
// hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::MemberSlot<FOCollisionListener,void (__cdecl FOCollisionListener::*)(hknpEventHandlerInput const &,hknpEvent const &)>::matchMethod   hksignalslots.hxx:61
namespace f4m_1403df2a0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int hkSignal2_MemberSlot_matchMethod(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1403df2a0

// @f4 0x1403df2d0
// hknpShapeQueryInterface::queryPoint   hknpshapequeryinterface.inl:176
namespace f4m_1403df2e0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?queryPoint@hknpShapeQueryInterface@@SAXPEAUhknpCollisionQueryContext@@AEBUhknpPointQuery@@AEBVhknpShape@@AEBVhkTransformf@@PEAVhknpCollisionQueryCollector@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/TESForms/World/TESObjectCELL.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBlockStream;
template<class T0> class hkRelArray;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeQueryInterface;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverInfo;
class hknpTriangleShape;
class hknpShapeQueryInterface
{
public:
	static void queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector);
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hknpShapeType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpPointQuery : public hknpCollisionQuery
{
	hkVector4f m_point;
	hkPadSpu<float> m_maxDistance;
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f DAT_142c5b760;
struct hknpShapeQueryInfo
{
    __m128i m_a;
    unsigned __int64 m_b;
    int m_c;
    int m_d;
    const hkTransformf* m_shapeToWorld;
    unsigned __int64 m_e;
    float m_f;
    int m_g;
    int m_h;
    int m_pad;
    hkVector4f m_i;
    hkVector4f m_j;
    hknpShapeQueryInfo()
    {
        m_a = _mm_setzero_si128();
        m_d = 0;
        m_b = 0;
        m_i = DAT_142c5b760;
        m_j.setZero();
        m_f = 0.0f;
        m_e = 0;
        m_g = 0;
        m_h = 0;
    }
};
struct hkTimerEntry
{
    const char* m_label;
    unsigned int m_ticks;
};
struct hkMonitorStreamHolder
{
    unsigned __int64 m_start;
    hkTimerEntry* m_cursor;
    unsigned __int64 m_pad;
    hkTimerEntry* m_end;
};
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
void hknpShapeQueryInterface::queryPoint(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpShape const & targetShape, hkTransformf const & targetShapeTransform, hknpCollisionQueryCollector * collector)
{
    hkMonitorStreamHolder* stream = (hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
    hkTimerRecord(stream, "TtQueryPoint");
    hknpQueryFilterData targetShapeFilterData;
    targetShapeFilterData.m_materialId = hknpMaterialId::invalid();
    targetShapeFilterData.m_collisionFilterInfo = 0;
    targetShapeFilterData.m_userData = 0;
    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_c = -1;
    targetShapeInfo.m_shapeToWorld = &targetShapeTransform;
    targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    hkTimerRecord(stream, DAT_142c630d0);
}
}   // namespace f4m_1403df2e0

// @f4 0x1429cbf60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429cbf70 {
// Padded rows of the global orientation matrix, four floats per row.
extern float Render_Matrix3x4_Identity[12];

// Clears each padded row of the matrix and sets its diagonal element to one.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity[0], 0, 4 * sizeof(float));
    Render_Matrix3x4_Identity[0] = 1.0f;
    memset(&Render_Matrix3x4_Identity[4], 0, 4 * sizeof(float));
    Render_Matrix3x4_Identity[5] = 1.0f;
    memset(&Render_Matrix3x4_Identity[8], 0, 4 * sizeof(float));
    Render_Matrix3x4_Identity[10] = 1.0f;
}
}   // namespace f4m_1429cbf70

// @f4 0x1429cbfd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cbfe0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429cbfe0

// @f4 0x1429cbfe0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSResourc   bsresourcestreamer.h:162
namespace f4m_1429cbff0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429cbff0

// @f4 0x1429cbff0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429cc000 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429cc000

// @f4 0x1429cc000
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCellGeomet   bsresourcestreamer.h:162
namespace f4m_1429cc010 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429cc010

// @f4 0x1429cc010
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429cc020 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429cc020

// @f4 0x1429cc020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429cc030 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429cc030

// @f4 0x1429cc2f0
// CELLJobs::`dynamic initializer for 'AnimatedRefJobDataA''   tesobjectcell.cpp:553
namespace f4m_1429cc300 {
extern unsigned char CELLJobs_AnimatedRefJobDataA[];
extern unsigned char DAT_1459d6d38[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void CELLJobs_destroy_AnimatedRefJobDataA();

void CELLJobs_init_AnimatedRefJobDataA()
{
    BSTArrayHeapAllocator_ctor(CELLJobs_AnimatedRefJobDataA);
    BSTArrayBase_ctor(DAT_1459d6d38);
    atexit_f(CELLJobs_destroy_AnimatedRefJobDataA);
}
}   // namespace f4m_1429cc300

// @f4 0x1429cc320
// `anonymous namespace'::`dynamic initializer for 'CellDecalApplier''   tesobjectcell.cpp:9963
namespace f4m_1429cc330 {
void TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(void* object);
void atexit_f(void (*callback)());
void destroy_CellDecalApplier();
extern uint64_t DAT_1436e9d10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_CellDecalApplier() {
    TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(&DAT_1436e9d10);
    atexit_f(destroy_CellDecalApplier);
}
}   // namespace f4m_1429cc330

// @f4 0x1429cc380
// `anonymous namespace'::`dynamic initializer for 'EMSystemTurfLink_DO''   tesobjectcell.cpp:230
namespace f4m_1429cc390 {
extern unsigned char DAT_1459d6c50[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_EMSystemTurfLink_DO();

void init_EMSystemTurfLink_DO()
{
    BGSDefaultObject_ctor(DAT_1459d6c50, "EMSystemTurfLink", 4, "This is the keyword used to link EMS actors to their turf.");
    atexit_f(destroy_EMSystemTurfLink_DO);
}
}   // namespace f4m_1429cc390

// @f4 0x1429cc3d0
// `anonymous namespace'::`dynamic initializer for 'HoursToRespawnCellClearedMult_DO''   tesobjectcell.cpp:233
namespace f4m_1429cc3e0 {
extern unsigned char DAT_1459d6cc0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HoursToRespawnCellClearedMult_DO();

void init_HoursToRespawnCellClearedMult_DO()
{
    BGSDefaultObject_ctor(DAT_1459d6cc0, "HoursToRespawnCellClearedMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCellCleared GameSetting");
    atexit_f(destroy_HoursToRespawnCellClearedMult_DO);
}
}   // namespace f4m_1429cc3e0

// @f4 0x1429cc410
// `anonymous namespace'::`dynamic initializer for 'HoursToRespawnCellMult_DO''   tesobjectcell.cpp:232
namespace f4m_1429cc420 {
extern unsigned char DAT_1459d6c88[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HoursToRespawnCellMult_DO();

void init_HoursToRespawnCellMult_DO()
{
    BGSDefaultObject_ctor(DAT_1459d6c88, "HoursToRespawnCellMult_DO", 0xb, "Global multiplier for the iHoursToRespawnCell GameSetting");
    atexit_f(destroy_HoursToRespawnCellMult_DO);
}
}   // namespace f4m_1429cc420

// @f4 0x1429cc450
// `anonymous namespace'::`dynamic initializer for 'SetLowestLock''   tesobjectcell.cpp:9320
namespace f4m_1429cc460 {
extern int DAT_1459d6d44;

void init_SetLowestLock()
{
    DAT_1459d6d44 = 0;
}
}   // namespace f4m_1429cc460

// @f4 0x1429cc460
// `anonymous namespace'::`dynamic initializer for 'Skip3DLoadOnVertibird_DO''   tesobjectcell.cpp:229
namespace f4m_1429cc470 {
extern unsigned char DAT_1459d6c18[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Skip3DLoadOnVertibird_DO();

void init_Skip3DLoadOnVertibird_DO()
{
    BGSDefaultObject_ctor(DAT_1459d6c18, "Skip3DLoadOnVertibird", 4, "Put this keyword on an object to have it skip 3D load during vertibird flights.");
    atexit_f(destroy_Skip3DLoadOnVertibird_DO);
}
}   // namespace f4m_1429cc470

// @f4 0x1429cc620
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429cc630 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429cc630

// @f4 0x1429cc6b0
// HavokWorldProps::`dynamic initializer for 'fIntHavokWorldSizeSC''   tesobjectcell.cpp:1023
namespace f4m_1429cc6c0 {
extern float fHk2BSScaleSC;
extern float DAT_142c87540;
extern float fIntHavokWorldSizeSC_f;

void HavokWorldProps_init_fIntHavokWorldSizeSC()
{
	fIntHavokWorldSizeSC_f = DAT_142c87540 * fHk2BSScaleSC;
}
}   // namespace f4m_1429cc6c0

// @f4 0x1429cc920
// `anonymous namespace'::`dynamic initializer for 'pDrawName''   tesobjectcell.cpp:510
namespace f4m_1429cc930 {
class BSFixedString;

extern BSFixedString pDrawName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_pDrawName();
extern int atexit_f(void (*cleanup)());

void init_pDrawName()
{
    BSFixedString_ctor(&pDrawName_f, "MaxHeightNode");
    atexit_f(destroy_pDrawName);
}
}   // namespace f4m_1429cc930

// @f4 0x1429cc950
// `anonymous namespace'::`dynamic initializer for 'pMaxHeightPath''   tesobjectcell.cpp:511
namespace f4m_1429cc960 {
extern unsigned char pMaxHeightPath_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_pMaxHeightPath();

void init_pMaxHeightPath()
{
    BSFixedString_ctor(pMaxHeightPath_f, "Data\\MaxHeights");
    atexit_f(destroy_pMaxHeightPath);
}
}   // namespace f4m_1429cc960

// @f4 0x1429cc980
// `anonymous namespace'::`dynamic initializer for 'pVisDataPath''   tesobjectcell.cpp:512
namespace f4m_1429cc990 {
extern unsigned char pVisDataPath_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void destroy_pVisDataPath();

void init_pVisDataPath()
{
    BSFixedString_ctor(pVisDataPath_f, "Data\\Vis");
    atexit_f(destroy_pVisDataPath);
}
}   // namespace f4m_1429cc990

// @f4 0x1429cc9b0
// `anonymous namespace'::`dynamic initializer for 'sCellFactory''   tesobjectcell.cpp:282
namespace f4m_1429cc9c0 {
extern unsigned char DAT_1436e9d00[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sCellFactory();

void init_sCellFactory()
{
    IFormFactory_RegisterFormFactory(0x3f, DAT_1436e9d00);
    atexit_f(destroy_sCellFactory);
}
}   // namespace f4m_1429cc9c0

// @f4 0x1429ccb00
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ccb10 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d6d64;
extern "C" float DAT_1459d6d68;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d6d64 = v;
    DAT_1459d6d68 = v;
}
}   // namespace f4m_1429ccb10

// @f4 0x1429ccb30
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ccb40 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d6d54;
extern "C" float DAT_1459d6d58;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d6d54 = v;
    DAT_1459d6d58 = v;
}
}   // namespace f4m_1429ccb40

// @f4 0x142b68fa0
// `dynamic atexit destructor for 'TESObjectCELL::AutoWaterReflectList''
namespace f4m_142b68fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESObjectCELL_AutoWaterReflectList;
void BSSimpleList_dtor(void *object);

void destroy_AutoWaterReflectList() { BSSimpleList_dtor(&TESObjectCELL_AutoWaterReflectList); }
}   // namespace f4m_142b68fb0

// @f4 0x142b69040
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142b69050 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b69050

// @f4 0x142b69050
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b69060 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b69060

// @f4 0x142b69060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142b69070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b69070

// @f4 0x142b69070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b69080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b69080

// @f4 0x142b69080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b69090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b69090

// @f4 0x142b69250
// CELLJobs::`dynamic atexit destructor for 'AnimatedRefJobDataA''
namespace f4m_142b69260 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1459d6d38;
extern void* CELLJobs_AnimatedRefJobDataA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void CELLJobs_destroy_AnimatedRefJobDataA()
{
    Object* value7 = (Object*)CELLJobs_AnimatedRefJobDataA;
    if (CELLJobs_AnimatedRefJobDataA != 0)
    {
        Object* value6 = (Object*)CELLJobs_AnimatedRefJobDataA;
        if (DAT_1459d6d38 != 0)
        {
            void* value = CELLJobs_AnimatedRefJobDataA;
            int value2 = DAT_1459d6d38;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&CELLJobs_AnimatedRefJobDataA);
        DAT_1459d6d38 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&DAT_1459d6d38);
    BSTArrayHeapAllocator_dtor(&CELLJobs_AnimatedRefJobDataA);
}
}   // namespace f4m_142b69260

// @f4 0x142b692d0
// `anonymous namespace'::`dynamic atexit destructor for 'CellDecalApplier''
namespace f4m_142b692e0 {
extern void* DAT_1436e9d10;
extern void* DAT_142c87358[];
extern void* DAT_142c87340[];
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void* apThis);

void destroy_CellDecalApplier()
{
	DAT_1436e9d10 = DAT_142c87358;
	TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(&DAT_1436e9d10);
	DAT_1436e9d10 = DAT_142c87340;
}
}   // namespace f4m_142b692e0

// @f4 0x142b69310
// `anonymous namespace'::`dynamic atexit destructor for 'EMSystemTurfLink_DO''
namespace f4m_142b69320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c50;
void BGSDefaultObject_dtor(void *object);

void destroy_EMSystemTurfLink_DO() { BGSDefaultObject_dtor(&DAT_1459d6c50); }
}   // namespace f4m_142b69320

// @f4 0x142b69320
// `anonymous namespace'::`dynamic atexit destructor for 'HoursToRespawnCellClearedMult_DO''
namespace f4m_142b69330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6cc0;
void BGSDefaultObject_dtor(void *object);

void destroy_HoursToRespawnCellClearedMult_DO() { BGSDefaultObject_dtor(&DAT_1459d6cc0); }
}   // namespace f4m_142b69330

// @f4 0x142b69330
// `anonymous namespace'::`dynamic atexit destructor for 'HoursToRespawnCellMult_DO''
namespace f4m_142b69340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c88;
void BGSDefaultObject_dtor(void *object);

void destroy_HoursToRespawnCellMult_DO() { BGSDefaultObject_dtor(&DAT_1459d6c88); }
}   // namespace f4m_142b69340

// @f4 0x142b69340
// `anonymous namespace'::`dynamic atexit destructor for 'Skip3DLoadOnVertibird_DO''
namespace f4m_142b69350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459d6c18;
void BGSDefaultObject_dtor(void *object);

void destroy_Skip3DLoadOnVertibird_DO() { BGSDefaultObject_dtor(&DAT_1459d6c18); }
}   // namespace f4m_142b69350

// @f4 0x142b69450
// `TESObjectCELL::EnumReferencesCloseToPointFromInterior'::`4'::`dynamic atexit destructor for 'checkedcells''
namespace f4m_142b69460 {
struct Node_142b69460 {
    Node_142b69460* next;   
    uint64_t unk08;         
    void* unk10;            
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern Node_142b69460* checkedcells_f;
extern void* DAT_1459d6da0;
extern uint32_t DAT_1459d6da8;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

void EnumReferencesCloseToPointFromInterior_4_destroy_checkedcells()
{
    Node_142b69460* next = checkedcells_f;
    while (next != 0)
    {
        Node_142b69460* node = next;
        next = next->next;
        node->unk10 = 0;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
    }
    DAT_1459d6da8 = 0;
    checkedcells_f = 0;
    DAT_1459d6da0 = 0;
}
}   // namespace f4m_142b69460

// @f4 0x142b694e0
// `TESObjectCELL::Load3D'::`7'::`dynamic atexit destructor for 'dynamicNode''
namespace f4m_142b694f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char dynamicNode_f;
void BSFixedString_dtor(void *object);

void Load3D_7_destroy_dynamicNode() { BSFixedString_dtor(&dynamicNode_f); }
}   // namespace f4m_142b694f0

// @f4 0x142b69670
// `CELLJobs::PostRenderUpdateJob'::`19'::`dynamic atexit destructor for 'maxStrC''
namespace f4m_142b69680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char maxStrC_f;
void BSFixedString_dtor(void *object);

void PostRenderUpdateJob_19_destroy_maxStrC() { BSFixedString_dtor(&maxStrC_f); }
}   // namespace f4m_142b69680

// @f4 0x142b69680
// `CELLJobs::PostRenderUpdateJob'::`22'::`dynamic atexit destructor for 'minStrC''
namespace f4m_142b69690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char minStrC_f;
void BSFixedString_dtor(void *object);

void PostRenderUpdateJob_22_destroy_minStrC() { BSFixedString_dtor(&minStrC_f); }
}   // namespace f4m_142b69690

// @f4 0x142b69690
// `anonymous namespace'::`dynamic atexit destructor for 'pDrawName''
namespace f4m_142b696a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pDrawName_f;
void BSFixedString_dtor(void *object);

void destroy_pDrawName() { BSFixedString_dtor(&pDrawName_f); }
}   // namespace f4m_142b696a0

// @f4 0x142b696a0
// `anonymous namespace'::`dynamic atexit destructor for 'pMaxHeightPath''
namespace f4m_142b696b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pMaxHeightPath_f;
void BSFixedString_dtor(void *object);

void destroy_pMaxHeightPath() { BSFixedString_dtor(&pMaxHeightPath_f); }
}   // namespace f4m_142b696b0

// @f4 0x142b696b0
// `anonymous namespace'::`dynamic atexit destructor for 'pVisDataPath''
namespace f4m_142b696c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char pVisDataPath_f;
void BSFixedString_dtor(void *object);

void destroy_pVisDataPath() { BSFixedString_dtor(&pVisDataPath_f); }
}   // namespace f4m_142b696c0
