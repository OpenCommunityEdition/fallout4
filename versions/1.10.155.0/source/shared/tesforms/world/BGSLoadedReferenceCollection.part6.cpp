#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>

// @f4 0x1403799d0
// LoadedReferenceMap::~LoadedReferenceMap   bgsloadedreferencecollection.cpp:40
namespace f4m_1403799e0 {
extern "C" void BSTScatterTableKernel_NoOpFunctor(void* self, void* a);
extern "C" void BSTScatterTableBase_dtor(void* self);

struct Cls_1403799e0 {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0x10];
    void* unk30;
};

extern "C" void LoadedReferenceMap_dtor(Cls_1403799e0* self)
{
    void* rbx = self->unk30;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x10;
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 4);
        if (edi != 0) {
            uint64_t rbp = 0;
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor(rbx, reinterpret_cast<uint8_t*>(rbx) + 4);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        *reinterpret_cast<uint32_t*>(rsi + 4) = 0;
    }
    uint32_t eax = *reinterpret_cast<uint32_t*>(rsi + 4);
    *reinterpret_cast<uint32_t*>(rsi + 8) = eax;
    *reinterpret_cast<uint32_t*>(rsi + 0xc) = eax;
    BSTScatterTableBase_dtor(rsi);
}
}   // namespace f4m_1403799e0

// @f4 0x140379c20
// FindObjectIterator::FindObjectIterator   bgsloadedreferencecollection.cpp:246
namespace f4m_140379c30 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSPointerHandleManagerInterface_CreateHandle(void* out, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_hNull;

struct Cls_140379c30 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34[4];
    uint8_t unk38[8];
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    float unk4c;
};

extern "C" Cls_140379c30* FindObjectIterator_ctor(Cls_140379c30* self, uint32_t a, void* r8, void* r9, float f)
{
    self->unk00 = a;
    uint64_t zero = 0;
    self->unk08 = zero;
    (&self->unk10)[0] = 0;
    self->unk14 = 0;
    self->unk18 = 0xff7fffff;
    self->unk20 = zero;
    self->unk28 = zero;
    self->unk30 = 0;
    BSTArrayBase_ctor(&self->unk38[0]);
    self->unk40 = *reinterpret_cast<uint32_t*>(r9);
    self->unk44 = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r9) + 4);
    (&self->unk48)[0] = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r9) + 8);
    self->unk4c = f;
    uint32_t eax;
    if (r8 != nullptr && (*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(r8) + 0x28) & 0x3ffU) == 0) {
        eax = BSUntypedPointerHandle_hNull;
    } else {
        uint32_t out;
        BSPointerHandleManagerInterface_CreateHandle(&out, r8);
        eax = out;
    }
    (&self->unk10)[0] = eax;
    return self;
}
}   // namespace f4m_140379c30

// @f4 0x140379cc0
// FindObjectIterator::FindObjectIterator   bgsloadedreferencecollection.cpp:256
namespace f4m_140379cd0 {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class TESForm {
public:
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A 32-bit handle to a reference.  src: modding community (ObjectRefHandle)
class ObjectRefHandle {
public:
    ObjectRefHandle() : handle(0) {}
    uint32_t handle;
};

extern ObjectRefHandle BSUntypedPointerHandle_hNull;

ObjectRefHandle BSPointerHandleManagerInterface_CreateHandle(TESObjectREFR* ref);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Returns the handle of ref, or the invalid handle when ref has no handle yet.
inline ObjectRefHandle GetHandle(TESObjectREFR* ref) {
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0) {
        return BSUntypedPointerHandle_hNull;
    }
    return BSPointerHandleManagerInterface_CreateHandle(ref);
}

// A BSScrapArray: the allocator first, then the element count.
struct BSScrapArray {
    BSScrapArray() { allocator.heap = 0; allocator.data = 0; allocator.capacity = 0; BSTArrayBase_ctor(&base); }
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A form with a target reference, a position and a radius.  src: reasoned name (the fields it holds)
struct FormTarget {
    FormTarget(TESForm* form, TESObjectREFR* ref, const NiPoint3& position, float radius);
    uint32_t formType;
    TESForm* form;
    ObjectRefHandle target;
    uint32_t unk14;
    float distance;
    BSScrapArray items;
    NiPoint3 position;
    float radius;
};

FormTarget::FormTarget(TESForm* form, TESObjectREFR* ref, const NiPoint3& position, float radius)
    : formType(form->formType), form(form), unk14(0), distance(-3.402823466e+38F), position(position), radius(radius) {
    target = GetHandle(ref);
}
}   // namespace f4m_140379cd0

// @f4 0x140379e20
// BGSLoadedReferenceCollection::BGSLoadedReferenceCollection   bgsloadedreferencecollection.cpp:69
namespace f4m_140379e30 {
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end mark of the collection's maps (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_1436e8c70;
// A hash map of loaded references with its own lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSTHashMap<&DAT_1436e8c70> map;
};

// The references loaded around the player, by kind.  src: PC_PDB_2019 (class name and layout)
class BGSLoadedReferenceCollection {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLoadedReferenceCollection();

    LoadedReferenceMap ItemsMap;                // +000
    LoadedReferenceMap WeaponsMap;              // +038
    LoadedReferenceMap AmmoMap;                 // +070
    LoadedReferenceMap ContainersMap;           // +0A8
    LoadedReferenceMap ActorsMap;               // +0E0
    LoadedReferenceMap AttractionMap;           // +118
    LoadedReferenceMap TeleportDoorMap;         // +150
    LoadedReferenceMap FurnitureMap;            // +188
    LoadedReferenceMap IdleMarkerMap;           // +1C0
    LoadedReferenceMap MovableStaticsMap;       // +1F8
    LoadedReferenceMap HeadtrackTargetsMap;     // +230
    LoadedReferenceMap PoweredItemsMap;         // +268
    LoadedReferenceMap DestructibleObjectsMap;  // +2A0
};

// Builds the collection with thirteen empty maps.
// src: PC_PDB_2019 0x140379e30
BGSLoadedReferenceCollection::BGSLoadedReferenceCollection()
{
}
}   // namespace f4m_140379e30

// @f4 0x14037a160
// BGSLoadedReferenceCollection::Destroy   bgsloadedreferencecollection.cpp:87
namespace f4m_14037a170 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* pLoadedReferenceCollection;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BGSLoadedReferenceCollection_dtor(void*);

void BGSLoadedReferenceCollection_Destroy()
{
    void* value = pLoadedReferenceCollection;
    if (value != 0) {
        BGSLoadedReferenceCollection_dtor(value);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
    }
    pLoadedReferenceCollection = 0;
}
}   // namespace f4m_14037a170

// @f4 0x14037a1c0
// BGSLoadedReferenceCollection::AddReference   bgsloadedreferencecollection.cpp:124
namespace f4m_14037a1d0 {
// Per-thread marker naming the kind of object currently being authored.
extern __declspec(thread) int etMemContextS;

class TESObjectREFR;

// src: PDB 1.10.155
struct NiPoint3A
{
    float x, y, z, w;
};

// src: PDB 1.10.155
struct OBJ_REFR
{
    NiPoint3A angle;                 // 0x00
    NiPoint3A location;              // 0x10
    TESObjectREFR* pObjectReference; // 0x20
};

// The form vtable, base component slots.  src: CommonLibF4
class BaseFormComponent_14037a1d0
{
public:
    virtual ~BaseFormComponent_14037a1d0();
    virtual uint32_t GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent_14037a1d0* apCopy, void* apOwner);
    virtual void CopyComponent(BaseFormComponent_14037a1d0* apCopy);
};

// The in-game flags of a form; bit 0x20 marks a reference the collection tracks as an
// attraction.  src: PDB 1.10.155 (16-bit flags member at 0x18)
union InGameFormFlags_14037a1d0
{
    uint16_t flags;
    struct
    {
        unsigned char unk00 : 5;
        unsigned char bAttraction : 1; // 0x20
        unsigned char unk01 : 2;
    };
};

// src: PDB 1.10.155, slot order src: CommonLibF4
class TESForm : public BaseFormComponent_14037a1d0
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();

    // members
    void* pSourceFiles;        // 0x08
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    InGameFormFlags_14037a1d0 sInGameFormFlags; // 0x18
    uint8_t cFormType;                          // 0x1A
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    uint8_t pad0[0xa0]; // 0x20
    OBJ_REFR data;      // 0xc0
};

// One collection of loaded references.  src: PDB 1.10.155
struct LoadedReferenceMap
{
    uint8_t pad0[0x38];
};

// src: PDB 1.10.155
struct BGSLoadedReferenceCollection
{
    LoadedReferenceMap ItemsMap;             // 0x000
    LoadedReferenceMap WeaponsMap;           // 0x038
    LoadedReferenceMap AmmoMap;              // 0x070
    LoadedReferenceMap ContainersMap;        // 0x0a8
    LoadedReferenceMap ActorsMap;            // 0x0e0
    LoadedReferenceMap AttractionMap;        // 0x118
    LoadedReferenceMap TeleportDoorMap;      // 0x150
    LoadedReferenceMap FurnitureMap;         // 0x188
    LoadedReferenceMap IdleMarkerMap;        // 0x1c0
    LoadedReferenceMap MovableStaticsMap;    // 0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;  // 0x230
    LoadedReferenceMap PoweredItemsMap;      // 0x268
    LoadedReferenceMap DestructibleObjectsMap; // 0x2a0

    void AddReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14014f1f0 TESContainer::ContainerCanHoldType
bool TESContainer_ContainerCanHoldType(uint32_t aFormType);
// src: PC_PDB_2019 0x140379a70 LoadedReferenceMap::AddReference
void LoadedReferenceMap_AddReference(LoadedReferenceMap* apMap, TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14037a440 BGSLoadedReferenceCollection::GetFormTypeMap
LoadedReferenceMap* BGSLoadedReferenceCollection_GetFormTypeMap(BGSLoadedReferenceCollection* self, uint32_t aFormType);
// src: PC_PDB_2019 0x14037a9a0 IsPoweredItem
bool IsPoweredItem_f(TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14047fc20 TESObjectREFR::GetTeleport
void* TESObjectREFR_GetTeleport(TESObjectREFR* apRef);

// Saves the thread's object marker and sets the reference marker for the scope.
struct MarkerScope
{
    int saved;
    MarkerScope() : saved(etMemContextS) { etMemContextS = 0x56; }
};

// src: PC_PDB_2019 0x14037a1d0
void BGSLoadedReferenceCollection::AddReference(TESObjectREFR* apRef)
{
    MarkerScope marker;

    uint32_t cFormType = apRef->data.pObjectReference->cFormType;

    if (TESContainer_ContainerCanHoldType(cFormType))
        LoadedReferenceMap_AddReference(&ItemsMap, apRef);

    LoadedReferenceMap* formTypeMap = BGSLoadedReferenceCollection_GetFormTypeMap(this, cFormType);
    if (formTypeMap != nullptr)
        LoadedReferenceMap_AddReference(formTypeMap, apRef);

    if (cFormType == 0x20) // kDOOR
    {
        if (TESObjectREFR_GetTeleport(apRef) != nullptr)
            LoadedReferenceMap_AddReference(&TeleportDoorMap, apRef);
    }
    else if (cFormType == 0x26) // kMSTT
    {
        LoadedReferenceMap_AddReference(&MovableStaticsMap, apRef);
    }

    TESObjectREFR* pActor = apRef->cFormType == 0x41 ? apRef : nullptr; // kACHR
    unsigned char inGameFlags = (unsigned char)(apRef->sInGameFormFlags.flags >> 5);
    if (pActor == nullptr && (inGameFlags & 1) != 0)
        LoadedReferenceMap_AddReference(&AttractionMap, apRef);

    if (apRef->data.pObjectReference->IsHeadtrackMarker())
        LoadedReferenceMap_AddReference(&HeadtrackTargetsMap, apRef);

    if (IsPoweredItem_f(apRef))
        LoadedReferenceMap_AddReference(&PoweredItemsMap, apRef);

    if (((apRef->iFormFlags >> 24) & 1) != 0)
        LoadedReferenceMap_AddReference(&DestructibleObjectsMap, apRef);

    etMemContextS = marker.saved;
}
}   // namespace f4m_14037a1d0

// @f4 0x14037a310
// BGSLoadedReferenceCollection::RemoveReference   bgsloadedreferencecollection.cpp:180
namespace f4m_14037a320 {
// addr: 0x14037a320
// src: reasoned from PC_PDB_2019 0x14037a320

// The form-type discriminator carried by a form at offset 0x1a.
enum ENUM_FORM_ID_14037a320 : int
{
    kFormType_Door = 0x20,
    kFormType_MovableStatic = 0x26,
    kFormType_Activator = 0x41,
};

class TESObjectREFR_14037a320;
class DoorTeleportData_14037a320;
struct TESForm_14037a320;

// The slots the collection reaches through the base object's vtable.
struct TESFormVTable_14037a320
{
    void* reserved[31];
    bool (*isHeadtrackTarget)(TESForm_14037a320* self);
};

struct TESForm_14037a320
{
    TESFormVTable_14037a320* vtable;      // 0x00
    char pad08[0x13 - 0x08];
    uint8_t flags13;            // 0x13
    char pad14[0x18 - 0x14];
    uint16_t flags18raw;        // 0x18
    uint8_t formType;           // 0x1a
    bool HasAttraction() const { return ((flags18raw >> 5) & 1) != 0; }
    char pad1b[0xc0 - 0x1b];
};

struct OBJ_REFR_14037a320
{
    char pad0[0x20];
    TESForm_14037a320* object;            // 0x20 (absolute 0xe0 in the reference)
};

class TESObjectREFR_14037a320
{
public:
    TESForm_14037a320 base;
    OBJ_REFR_14037a320 data;
    char padF0[0x100 - 0xf0];

};

class DoorTeleportData_14037a320
{
public:
    char opaque;
};

class TESContainer_14037a320
{
public:
    char opaque;
};

class LoadedReferenceMap_14037a320
{
public:
    char entries[56];
};

class BGSLoadedReferenceCollection_14037a320
{
public:
    LoadedReferenceMap_14037a320 ItemsMap;
    LoadedReferenceMap_14037a320 WeaponsMap;
    LoadedReferenceMap_14037a320 AmmoMap;
    LoadedReferenceMap_14037a320 ContainersMap;
    LoadedReferenceMap_14037a320 ActorsMap;
    LoadedReferenceMap_14037a320 AttractionMap;
    LoadedReferenceMap_14037a320 TeleportDoorMap;
    LoadedReferenceMap_14037a320 FurnitureMap;
    LoadedReferenceMap_14037a320 IdleMarkerMap;
    LoadedReferenceMap_14037a320 MovableStaticsMap;
    LoadedReferenceMap_14037a320 HeadtrackTargetsMap;
    LoadedReferenceMap_14037a320 PoweredItemsMap;
    LoadedReferenceMap_14037a320 DestructibleObjectsMap;

    void BGSLoadedReferenceCollection_RemoveReference(TESObjectREFR_14037a320* apRef);
};

bool TESContainer_ContainerCanHoldType(ENUM_FORM_ID_14037a320 type);
bool LoadedReferenceMap_RemoveReference(LoadedReferenceMap_14037a320* map, TESObjectREFR_14037a320* ref);
LoadedReferenceMap_14037a320* BGSLoadedReferenceCollection_GetFormTypeMap(BGSLoadedReferenceCollection_14037a320* self, ENUM_FORM_ID_14037a320 type);
DoorTeleportData_14037a320* TESObjectREFR_GetTeleport(const TESObjectREFR_14037a320* ref);
bool IsPoweredItem_f(TESObjectREFR_14037a320* apRef);

// src: PC_PDB_2019 0x14037a320
void BGSLoadedReferenceCollection_14037a320::BGSLoadedReferenceCollection_RemoveReference(TESObjectREFR_14037a320* apRef)
{
    ENUM_FORM_ID_14037a320 formType = static_cast<ENUM_FORM_ID_14037a320>(apRef->data.object->formType);

    if (TESContainer_ContainerCanHoldType(formType))
        LoadedReferenceMap_RemoveReference(&ItemsMap, apRef);

    if (LoadedReferenceMap_14037a320* map = BGSLoadedReferenceCollection_GetFormTypeMap(this, formType))
        LoadedReferenceMap_RemoveReference(map, apRef);

    if (formType == kFormType_Door)
    {
        if (TESObjectREFR_GetTeleport(apRef))
            LoadedReferenceMap_RemoveReference(&TeleportDoorMap, apRef);
    }
    else if (formType == kFormType_MovableStatic)
    {
        LoadedReferenceMap_RemoveReference(&MovableStaticsMap, apRef);
    }

    if (apRef->base.HasAttraction() &&
        !(apRef->base.formType == kFormType_Activator ? apRef : nullptr))
        LoadedReferenceMap_RemoveReference(&AttractionMap, apRef);

    if (apRef->data.object->vtable->isHeadtrackTarget(apRef->data.object))
        LoadedReferenceMap_RemoveReference(&HeadtrackTargetsMap, apRef);

    if (IsPoweredItem_f(apRef))
        LoadedReferenceMap_RemoveReference(&PoweredItemsMap, apRef);

    if (apRef->base.flags13 & 1)
        LoadedReferenceMap_RemoveReference(&DestructibleObjectsMap, apRef);
}
}   // namespace f4m_14037a320

// @f4 0x14037a850
// BGSLoadedReferenceCollection::EnumTeleportDoorsCloseToPoint   bgsloadedreferencecollection.cpp:476
namespace f4m_14037a860 {
// src: PC_PDB_2019 0x14037a860

class TESObjectREFR;

typedef bool (*BGSEnumRefFunc)(TESObjectREFR* apRef, __int64 aiData);

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint64_t m_uiState[2];
};

// One of the collection's per-kind tables: the lock that guards it and the
// scatter table that holds the references of that kind. Enumerating is const,
// so the lock and the table stay writable from a const collection.
class LoadedReferenceMap
{
public:
    mutable BSReadWriteLock Lock;   // 0x00
    mutable uint8_t Table[40];      // 0x10
};

class BGSLoadedReferenceCollection
{
public:
    void EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const;

    LoadedReferenceMap ItemsMap;          // 0x000
    LoadedReferenceMap WeaponsMap;        // 0x038
    LoadedReferenceMap AmmoMap;           // 0x070
    LoadedReferenceMap ContainersMap;     // 0x0a8
    LoadedReferenceMap ActorsMap;         // 0x0e0
    LoadedReferenceMap AttractionMap;     // 0x118
    LoadedReferenceMap TeleportDoorMap;   // 0x150
};

namespace
{
    // Passed to the scatter table's enumeration: the two points and radii to test
    // against, plus the caller's callback and its data.
    struct RunEnumRefsFunc
    {
        NiPoint3 const* pPoint1;      // 0x00
        float fRadius1;               // 0x08
        NiPoint3 const* pPoint2;      // 0x10
        float fRadius2;               // 0x18
        BGSEnumRefFunc pfnEnumFunc;   // 0x20
        __int64 iEnumData;            // 0x28
    };
}

void BSTScatterTableBase_ForEachImpl(void* apTable, void const* apFunc);

void BGSLoadedReferenceCollection::EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const
{
    LoadedReferenceMap const* pMap = &TeleportDoorMap;
    BSReadWriteLock* pLock = &pMap->Lock;

    {
        RunEnumRefsFunc func;
        func.pPoint1 = &aPoint1;
        func.fRadius1 = afRadius1;
        func.pPoint2 = &aPoint2;
        func.fRadius2 = afRadius2;
        func.pfnEnumFunc = apfnEnumFunc;
        func.iEnumData = aiEnumData;

        pLock->LockForRead();

        BSTScatterTableBase_ForEachImpl(&pMap->Table, &func);
    }

    if (!pLock)
        return;

    pLock->UnlockRead();
}
}   // namespace f4m_14037a860

// @f4 0x14037a8d0
// BGSLoadedReferenceCollection::EnumIdleMarkersCloseToPoint   bgsloadedreferencecollection.cpp:486
namespace f4m_14037a8e0 {
// addr: 0x14037a8e0
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct BSReadWriteLock14037a8e0
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct NiPoint314037a8e0
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor14037a8e0
{
    const NiPoint314037a8e0* point;
    float radius;
    bool (*callback)(void*, int64_t);
    int64_t userData;
};

struct LockedReferenceMap14037a8e0
{
    BSReadWriteLock14037a8e0 lock;
    char pad08[0x08];
    char map[1];
};

struct BGSLoadedReferenceCollection14037a8e0
{
    char pad000[0x1c0];
    LockedReferenceMap14037a8e0 idleMarkers;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock14037a8e0* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock14037a8e0* lock);
void BSTScatterTableBase_ForEachImpl_2(void* map, const CloseToPointVisitor14037a8e0& visitor);

// Enumerates idle markers near a point while holding the idle marker map's read lock.
void BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(
    const BGSLoadedReferenceCollection14037a8e0* self,
    const NiPoint314037a8e0& point,
    float radius,
    bool (*callback)(void*, int64_t),
    int64_t userData)
{
    LockedReferenceMap14037a8e0* locked = const_cast<LockedReferenceMap14037a8e0*>(&self->idleMarkers);
    BSReadWriteLock14037a8e0* lock = &locked->lock;
    {
        CloseToPointVisitor14037a8e0 visitor = { &point, radius, callback, userData };
        BSReadWriteLock_LockForRead(lock);
        BSTScatterTableBase_ForEachImpl_2(locked->map, visitor);
    }
    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace f4m_14037a8e0

// @f4 0x14037a930
// BGSLoadedReferenceCollection::EnumFurnitureCloseToPoint   bgsloadedreferencecollection.cpp:496
namespace f4m_14037a940 {
// addr: 0x14037a940
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct BSReadWriteLock14037a940
{
    uint32_t writerThread;
    uint32_t lockCount;
};

struct NiPoint314037a940
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor14037a940
{
    const NiPoint314037a940* point;
    float radius;
    bool (*callback)(void*, int64_t);
    int64_t userData;
};

struct LockedReferenceMap14037a940
{
    BSReadWriteLock14037a940 lock;
    char pad08[0x08];
    char map[1];
};

struct BGSLoadedReferenceCollection14037a940
{
    char pad000[0x188];
    LockedReferenceMap14037a940 furniture;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock14037a940* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock14037a940* lock);
void BSTScatterTableBase_ForEachImpl_2(void* map, const CloseToPointVisitor14037a940& visitor);

// Enumerates furniture near a point while holding the furniture map's read lock.
void BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(
    const BGSLoadedReferenceCollection14037a940* self,
    const NiPoint314037a940& point,
    float radius,
    bool (*callback)(void*, int64_t),
    int64_t userData)
{
    LockedReferenceMap14037a940* locked = const_cast<LockedReferenceMap14037a940*>(&self->furniture);
    BSReadWriteLock14037a940* lock = &locked->lock;
    {
        CloseToPointVisitor14037a940 visitor = { &point, radius, callback, userData };
        BSReadWriteLock_LockForRead(lock);
        BSTScatterTableBase_ForEachImpl_2(locked->map, visitor);
    }
    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace f4m_14037a940

// @f4 0x14037a990
// `anonymous namespace'::IsPoweredItem   bgsloadedreferencecollection.cpp:104
namespace f4m_14037a9a0 {
// addr: 0x14037a9a0
// src: reasoned

class Base14037a9a0
{
};

class ActorValue : public Base14037a9a0
{
public:
    char pad[0x340];
    void* a340;
    void* a348;
    void* a350;
};

template <class T>
class BSTSingletonImplicit : public Base14037a9a0
{
public:
    static T& QInstance();
};

class Sub14037a9a0 : public Base14037a9a0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float Query(void* key);
};

class TESObjectREFR : public Base14037a9a0
{
public:
    char pad[0x58];
    Sub14037a9a0 sub58;
    bool IsSpline() const;
};

namespace PowerUtils { bool ItemCanBePowered(const TESObjectREFR& r); }

bool IsPoweredItem_f(TESObjectREFR* r)
{
    auto has = [](Sub14037a9a0* s, void* key) { return s->Query(key) > 0.0f; };
    if (PowerUtils::ItemCanBePowered(*r) || r->IsSpline())
        return true;
    if (has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a340)
        || has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a348)
        || has(&r->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a350))
        return true;
    return false;
}
}   // namespace f4m_14037a9a0

// @f4 0x14037ab00
// CheckCanAccess   bgsloadedreferencecollection.cpp:294
namespace f4m_14037ab10 {
struct Record { void* f00; void* f08; void* f10; uint16_t f18; uint8_t type; };
struct Owner {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    void* fieldC8;
    void* fieldD0;
    void* fieldD8;
    void* fieldE0;
    void* fieldE8;
    void* fieldF0;
    void* fieldF8;
    void* object;
};
bool ExtraDataList_GetOwnedNoCrime(void*);
bool TESObjectREFR_IsAnOwner(Owner*, Record*, bool, bool);
bool CheckCanAccess_f(Owner* owner, Record* record)
{
    if (record) {
        Record* selected = record->type == 0x41 ? record : 0;
        if (selected && !ExtraDataList_GetOwnedNoCrime(owner->object)) {
            if (!TESObjectREFR_IsAnOwner(owner, selected, true, false))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_14037ab10

// @f4 0x14037c840
// BGSLoadedReferenceCollection::`scalar deleting destructor'
namespace f4m_14037c850 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSLoadedReferenceCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLoadedReferenceCollection_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSLoadedReferenceCollection_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14037c850
