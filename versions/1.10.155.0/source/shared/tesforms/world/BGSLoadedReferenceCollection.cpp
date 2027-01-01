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

// @f4 0x140379930
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140379940 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140379940

// @f4 0x140379950
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140379960 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140379960

// @f4 0x140379990
// LoadedReferenceMap::LoadedReferenceMap   bgsloadedreferencecollection.cpp:36
namespace f4m_1403799a0 {
extern const char DAT_1436e8c70[];

// BSReadWriteLock::BSReadWriteLock  // src: PC_PDB_2019 0x141b10910
struct BSReadWriteLock_FUN_141b10910 : BSSpinLock
{
    BSReadWriteLock_FUN_141b10910() throw();
};

struct LoadedReferenceMap
{
    LoadedReferenceMap() throw();

    BSReadWriteLock_FUN_141b10910 Lock;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t pad10;
    uint32_t uiCount;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    const char* pFree;
    uint64_t pad28;
    void* pAllocator;
};

// src: PC_PDB_2019 0x1403799a0
LoadedReferenceMap::LoadedReferenceMap() throw()
{
    uiCount = 0;
    uiCapacity = 0;
    uiFreeCount = 0;
    pFree = DAT_1436e8c70;
    pAllocator = 0;
}
}   // namespace f4m_1403799a0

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

// @f4 0x140379da0
// FindObjectIterator::operator()   bgsloadedreferencecollection.cpp:270
namespace f4m_140379db0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0;
    void* m8;
    uint8_t pad4[0x4];
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
};

extern "C" uint8_t BGSInventoryItem_CanBePickedUp(void*);
extern "C" int BGSInventoryItem_ForEachStack(void*, void*);

static inline void Help_1(StackObj20& tmp2, Object*& apArg1, unsigned char& bnullInstanceData, Object2*& apArg2)
{
    (&tmp2.m8)[0] = apArg1;
    tmp2.m0 = &bnullInstanceData;
    tmp2.m10 = apArg2;
}

int FindObjectIterator_op_call(Object* apArg1, Object2* apArg2)
{
    unsigned char bnullInstanceData;
    StackObj20 tmp2;
    unsigned char result = BGSInventoryItem_CanBePickedUp(apArg2);
    if (result != 0)
    {
        void* pObject = apArg1->m8;
        Object3* pItem = apArg2->m0;
        uint32_t matches = false;
        if (pObject != 0)
        {
            matches = pItem == pObject;
        }
        else
        {
            auto t1 = pItem->m1a;
            matches = t1 == ((&apArg1->m0)[0]);
        }
        if ((uint8_t)matches)
        {
            bnullInstanceData = 0;
            Help_1(tmp2, apArg1, bnullInstanceData, apArg2);
            BGSInventoryItem_ForEachStack(apArg2, &tmp2);
        }
    }
    return 1;
}
}   // namespace f4m_140379db0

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

// @f4 0x14037a010
// BGSLoadedReferenceCollection::~BGSLoadedReferenceCollection   bgsloadedreferencecollection.cpp:75
namespace f4m_14037a020 {
struct Member38
{
	char data[0x38];
};

struct Member70
{
	char data[0x38];
};

struct Membera8
{
	char data[0x38];
};

struct Membere0
{
	char data[0x38];
};

struct Member118
{
	char data[0x38];
};

struct Member150
{
	char data[0x38];
};

struct Member188
{
	char data[0x38];
};

struct Member1c0
{
	char data[0x38];
};

struct Member1f8
{
	char data[0x38];
};

struct Member230
{
	char data[0x38];
};

struct Member268
{
	char data[0x38];
};

struct Member2a0
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38 k38;
	Member70 k70;
	Membera8 ka8;
	Membere0 ke0;
	Member118 k118;
	Member150 k150;
	Member188 k188;
	Member1c0 k1c0;
	Member1f8 k1f8;
	Member230 k230;
	Member268 k268;
	Member2a0 k2a0;
};
void LoadedReferenceMap_dtor(void* apThis);

void BGSLoadedReferenceCollection_dtor(Object* apThis)
{
	LoadedReferenceMap_dtor(&apThis->k2a0);
	LoadedReferenceMap_dtor(&apThis->k268);
	LoadedReferenceMap_dtor(&apThis->k230);
	LoadedReferenceMap_dtor(&apThis->k1f8);
	LoadedReferenceMap_dtor(&apThis->k1c0);
	LoadedReferenceMap_dtor(&apThis->k188);
	LoadedReferenceMap_dtor(&apThis->k150);
	LoadedReferenceMap_dtor(&apThis->k118);
	LoadedReferenceMap_dtor(&apThis->ke0);
	LoadedReferenceMap_dtor(&apThis->ka8);
	LoadedReferenceMap_dtor(&apThis->k70);
	LoadedReferenceMap_dtor(&apThis->k38);
	LoadedReferenceMap_dtor(apThis);
}
}   // namespace f4m_14037a020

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

// @f4 0x14037a430
// BGSLoadedReferenceCollection::GetFormTypeMap   bgsloadedreferencecollection.cpp:222
namespace f4m_14037a440 {
void* BGSLoadedReferenceCollection_GetFormTypeMap(char* self, int32_t idx) {
    void* res = 0;
    switch (idx) {
    case 44:
        res = self + 0x70;
        break;
    case 43:
        res = self + 0x38;
        break;
    case 45:
        res = self + 0xe0;
        break;
    case 31:
        res = self + 0xa8;
        break;
    case 42:
    case 55:
        res = self + 0x188;
        break;
    case 49:
        res = self + 0x1c0;
        break;
    case 38:
        res = self + 0x1f8;
        break;
    }
    return res;
}
}   // namespace f4m_14037a440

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

// @f4 0x14037aa60
// <lambda_abbeec9d441ff392c3ff81c56f4e4dcc>::operator()   bgsloadedreferencecollection.cpp:277
namespace f4m_14037aa70 {
struct SubObject_14037aa70
{
    uint8_t unk00[0x14];
    uint32_t count;
    float factor;
    uint8_t unk1c[4];
    uint8_t target[0x20];
};

struct Context_14037aa70
{
    uint8_t* flag;
    SubObject_14037aa70* sub;
    void** ref;
};

struct Source_14037aa70
{
    uint8_t unk00[0x18];
    void* handle;
};

struct Workspace_14037aa70
{
    uint8_t unk00[0x10];
};

void* ExtraDataList_GetInstanceData(void* handle);
void* BGSObjectInstance_ctor(Workspace_14037aa70* workspace, void* ptr, void* value);
void BSTArray_Add(void* target, uint32_t* count, void* computed, float factor);

int lambda_abbeec9d_op_call(Context_14037aa70* context, Source_14037aa70* source)
{
    void* found = ExtraDataList_GetInstanceData(source->handle);

    if (found != 0 || *context->flag == 0)
    {
        void* ptr = *context->ref;
        SubObject_14037aa70* sub = context->sub;
        uint32_t count = sub->count;
        Workspace_14037aa70 workspace;
        void* computed = BGSObjectInstance_ctor(&workspace, ptr, found);
        BSTArray_Add(&context->sub->target, &count, computed, sub->factor);
    }

    if (*context->flag == 0 && found != 0)
        *context->flag = 0;
    else
        *context->flag = 1;

    return 1;
}
}   // namespace f4m_14037aa70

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

// @f4 0x14037ae60
// <lambda_6abe02bd79b54d2ae66a6ec3976165f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14037ae70 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6abe02bd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037ae70

// @f4 0x14037aee0
// <lambda_5a711aeda9d57439702f56ab72eb2a80>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14037aef0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_5a711aed_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14037aef0

// @f4 0x14037af70
// <lambda_849af0e0f6bdaebd34132584f02b60a4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14037af80 {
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

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_849af0e0_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14037af80

// @f4 0x14037afc0
// <lambda_849af0e0f6bdaebd34132584f02b60a4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14037afd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_849af0e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14037afd0

// @f4 0x14037b040
// <lambda_43f7f6b8ba97852de6fdc966d8308ec2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14037b050 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_43f7f6b8_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14037b050

// @f4 0x14037b060
// <lambda_43f7f6b8ba97852de6fdc966d8308ec2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14037b070 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_43f7f6b8(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14037b070

// @f4 0x14037b240
// ArrayPartitionRecursive<FindObjectIterator::ObjectData,<lambda_76bb4c74429e970292e10479ea9705a4>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14037b250 {
// src: PC_PDB_2019 0x14037b250

struct BGSObjectInstance {
	void* pObject;
	void* spInstanceData;
};

namespace FindObjectIterator {
	struct ObjectData {
		unsigned int hRef;
		unsigned int unk04;
		BGSObjectInstance Object;
		float fDistanceSquared;
		unsigned int unk1c;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};


namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ObjectDistanceFunctor {
	int operator()(const FindObjectIterator::ObjectData& arLeft, const FindObjectIterator::ObjectData& arRight) const
	{
		if (arLeft.fDistanceSquared > arRight.fDistanceSquared)
			return 1;
		return arLeft.fDistanceSquared < arRight.fDistanceSquared ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<FindObjectIterator::ObjectData, ObjectDistanceFunctor, BSScrapArrayAllocator>(BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>&, const ObjectDistanceFunctor&, unsigned int, unsigned int);
}   // namespace f4m_14037b250

// @f4 0x14037b420
// ArrayQuickSortRecursive<FindObjectIterator::ObjectData,<lambda_76bb4c74429e970292e10479ea9705a4>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14037b430 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14037b430

// @f4 0x14037b4b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:606
namespace f4m_14037b4c0 {
struct ScatterTableEntry14037b4c0
{
    uint32_t key;
    ScatterTableEntry14037b4c0* next;
};

struct ScatterTable14037b4c0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14037b4c0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14037b4c0(ScatterTable14037b4c0* table, ScatterTableEntry14037b4c0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14037b4c0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14037b4c0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14037b4c0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14037b4c0

// @f4 0x14037b620
// LoadedReferenceMap::ForEach<`anonymous namespace'::RunEnumRefsFunc>   bgsloadedreferencecollection.h:57
namespace f4m_14037b630 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_14037b630

// @f4 0x14037b670
// LoadedReferenceMap::ForEach<`anonymous namespace'::RunEnumRefsSimplifiedFunc>   bgsloadedreferencecollection.h:57
namespace f4m_14037b680 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_2(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_2(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_2((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_14037b680

// @f4 0x14037b6c0
// LoadedReferenceMap::ForEach<<lambda_b7509ea5ddc90518bf629916c97b4875> >   bgsloadedreferencecollection.h:58
namespace f4m_14037b6d0 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_3(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_3(void* apArg1, void* apArg2)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_3((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace f4m_14037b6d0

// @f4 0x14037b700
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<FindObjectIterator>   bstarray.h:688
namespace f4m_14037b710 {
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

struct FindObjectIterator;
struct FindObjectStackVisitor;

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::CanBePickedUp  // src: modding community (Buffout 4 PDB)
    bool BGSInventoryItem_CanBePickedUp();
    // BGSInventoryItem::ForEachStack<lambda>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachStack(FindObjectStackVisitor& visitor);

    TESBoundObject* object;
    void* stacks;
};

// The lambda that FindObjectIterator gives to ForEachStack.  src: reasoned (its captures)
struct FindObjectStackVisitor {
    bool& found;
    FindObjectIterator& iterator;
    BGSInventoryItem& item;
};

// Finds items that are one object, or one form type.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindObjectIterator {
    bool Matches(TESBoundObject* itemObject) const
    {
        return object ? itemObject == object : itemObject->formType == formType;
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.BGSInventoryItem_CanBePickedUp() && Matches(item.object)) {
            {
                bool found = false;
                FindObjectStackVisitor visitor = { found, *this, item };
                item.BGSInventoryItem_ForEachStack(visitor);
            }
        }
        return BSContainer::kContinue;
    }

    uint32_t formType;
    TESBoundObject* object;  // src: reasoned (+0x8)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindObjectIterator>(FindObjectIterator& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14037b710

// @f4 0x14037b7b0
// BGSInventoryList::ForEach<FindObjectIterator>   bgsinventorylist.h:147
namespace f4m_14037b7c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock14037b7c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock14037b7c0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock14037b7c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard14037b7c0 {
    explicit ReadLockGuard14037b7c0(ReadWriteLock14037b7c0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard14037b7c0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock14037b7c0* lock;
};

struct Collection14037b7c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock14037b7c0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach(void* items, void* argument) throw();

// Run BSTArray_ForEach on the items under the read lock.
void Collection14037b7c0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard14037b7c0 guard(&lock);
    BSTArray_ForEach(items, argument);
}
}   // namespace f4m_14037b7c0

// @f4 0x14037b800
// TESContainer::ForEachContainerObject<<lambda_c66ea436c00c509f4dcd34e0bc47a637> >   tescontainer.h:183
namespace f4m_14037b810 {
extern "C" bool BGSInventoryItem_CanBePickedUp(void*);
extern "C" void BGSInventoryItem_ForEachStack(void*, void*);

struct Item
{
    int value;
    void* ptr;
};

struct ItemList
{
    char pad00[0x08];
    Item** items;
    unsigned int count;
};

struct Out
{
    void** slot;
    void* other;
};

struct CallArg
{
    void* p0;
    void* other;
    void* item;
};

extern "C" unsigned int TESContainer_ForEachContainerObject(ItemList* list, Out* out)
{
    unsigned int i = 0;
    ItemList* p = list;
    unsigned int next = i + 1;
    if (p->count > i)
    {
    do
    {
        Item* item = p->items[i];
        if (!item)
            continue;
        int value = item->value;
        void** slot = out->slot;
        *slot = item->ptr;
        void* second = slot[1];
        if (second)
        {
            unsigned int v = (unsigned int)value;
            if (v < next)
                v = next;
            *(unsigned int*)((char*)second + 0x20) = v;
        }
        void* inv = (void*)out->slot;
        void* other = out->other;
        if (!BGSInventoryItem_CanBePickedUp(inv))
            continue;
        void* cmp = *(void**)((char*)other + 8);
        void* key = *(void**)inv;
        if (!((signed char)(cmp ? key == cmp : *(unsigned char*)((char*)key + 0x1a) == *(unsigned int*)other)))
            continue;
        char flag = 0;
        CallArg arg = { &flag, other, inv };
        BGSInventoryItem_ForEachStack(inv, &arg);
    } while (++i < p->count);
    return next;
    }
    return 1;
}
}   // namespace f4m_14037b810

// @f4 0x14037b8f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1520
namespace f4m_14037b900 {
struct HandleVisitor;
int RunEnumRefsFunc_op_call(HandleVisitor* visitor, uint32_t key, const uint32_t& value);

// One slot of a hash table: key, value and the chain link (null when the slot is empty).
struct HandleEntry
{
    uint32_t key;
    uint32_t value;
    HandleEntry* next;
};

// A hash table whose slots live in one heap block.
struct HandleTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HandleEntry* sentinel;
    uint64_t unk18;
    HandleEntry* entries;

    void BSTScatterTableBase_ForEachImpl(HandleVisitor* visitor);
};

// Passes every used slot to the visitor until it returns something other than 1 (continue).
void HandleTable::BSTScatterTableBase_ForEachImpl(HandleVisitor* visitor)
{
    HandleEntry* entry = 0;
    HandleEntry* last = 0;
    if (entries)
    {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last)
        {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    HandleEntry* end = 0;
    if (entries)
        end = entries + capacity;

    int result = 1;
    while (entry != end && result == 1)
    {
        uint32_t value = entry->value;
        result = RunEnumRefsFunc_op_call(visitor, entry->key, value);
        do
            ++entry;
        while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14037b900

// @f4 0x14037b9a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1520
namespace f4m_14037b9b0 {
struct Entry { uint32_t key; uint32_t value; void* link; };
struct Holder { uint32_t unk00; uint32_t count; uint32_t unk08; uint32_t unk0C; uint32_t unk10; uint32_t unk14; uint32_t unk18; uint32_t unk1C; Entry* entries; };
int RunEnumRefsSimplifiedFunc_op_call(void* context, uint32_t key, uint32_t* value);

static inline bool notValid(Entry* p, Entry* end) {
    return p < end && p->link == nullptr;
}

void BSTScatterTableBase_ForEachImpl_2(Holder* holder, void* context) {
    Entry* table = holder->entries;
    Entry* it = nullptr;
    Entry* limit = nullptr;
    if (table != nullptr) {
        limit = table + holder->count;
        it = table;
        while (notValid(it, limit))
            ++it;
    }
    Entry* finish = nullptr;
    if (table != nullptr)
        finish = table + holder->count;

    int result = 1;
    while (it != finish) {
        if (result != 1) break;
        uint32_t value = it->value;
        uint32_t key = it->key;
        result = RunEnumRefsSimplifiedFunc_op_call(context, key, &value);
        do { ++it; } while (it < limit && it->link == nullptr);
    }
}
}   // namespace f4m_14037b9b0

// @f4 0x14037ba50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_14037ba60 {
// BSTScatterTableBase_ForEachImpl_3: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (lambda_b7509ea5_op_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t lambda_b7509ea5_op_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_3(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_3(const EntryVisitor& visitor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = visitor.lambda_b7509ea5_op_call(it.entry->key, it.entry->value);
}
}   // namespace f4m_14037ba60

// @f4 0x14037bb90
// BGSInventoryItem::ForEachStack<<lambda_abbeec9d441ff392c3ff81c56f4e4dcc> >   bgsinventoryitem.h:265
namespace f4m_14037bba0 {
struct Holder_14037bba0 {
    void* a;
    void* b;
};

struct Param_14037bba0 {
    uint32_t value;
};

struct Item_14037bba0 {
    char pad[0x18];
    void* field18;
};

struct Node_14037bba0 {
    Item_14037bba0* item;   // 0x00 (unused here)
    Node_14037bba0* next;
};

void* ExtraDataList_GetInstanceData(void* field) throw();
Holder_14037bba0* BGSObjectInstance_ctor(Holder_14037bba0* out, void* target, void* arg) throw();
void BSTArray_Add(void* self, const Param_14037bba0& p, Holder_14037bba0* h, float f) throw();

struct Source_14037bba0 {
    char pad[0x14];
    uint32_t value14;
    float value18;
    char pad2[0x20 - 0x1c];
    char sub20[1];
};

struct Context_14037bba0 {
    char* flag;
    Source_14037bba0* source;
    void** target;
};

struct List_14037bba0 {
    char pad[8];
    struct Entry {
        char pad[0x10];
        Entry* next;
        void* field18;
    }* head;
};


int BGSInventoryItem_ForEachStack(List_14037bba0* list, Context_14037bba0* ctx) {
    List_14037bba0::Entry* e = list->head;
    bool done = false;
    while (!done) {
        if (!e) {
            done = true;
        } else {
            void* found = ExtraDataList_GetInstanceData(e->field18);
            if (found || !*ctx->flag) {
                Source_14037bba0* src = ctx->source;
                void* tv = *ctx->target;
                Holder_14037bba0 holder;
                Param_14037bba0 p;
                p.value = src->value14;
                Holder_14037bba0* h = BGSObjectInstance_ctor(&holder, tv, found);
                BSTArray_Add(ctx->source->sub20, p, h, src->value18);
            }
            char* flag = ctx->flag;
            *flag = (!*flag && found) ? 0 : 1;
            e = e->next;
        }
    }
    return 1;
}
}   // namespace f4m_14037bba0

// @f4 0x14037bc50
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14037bc60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14037bc60
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037bd10
// QuickSort<FindObjectIterator::ObjectData,<lambda_76bb4c74429e970292e10479ea9705a4>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_14037bd20 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14037bd20

// @f4 0x14037bf00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1058
namespace f4m_14037bf10 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_14037bf10

// @f4 0x14037bfa0
// BSScrapArray<LoadedReferenceMap *>::BSScrapArray<LoadedReferenceMap *>   bsscraparray.inl:35
namespace f4m_14037bfb0 {
class LoadedReferenceMap;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<LoadedReferenceMap*>: a BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>.
class LoadedReferenceMapPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    LoadedReferenceMapPtrScrapArray* BSScrapArray_ctor(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
LoadedReferenceMapPtrScrapArray* LoadedReferenceMapPtrScrapArray::BSScrapArray_ctor(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(LoadedReferenceMap*));
    return this;
}
}   // namespace f4m_14037bfb0

// @f4 0x14037c010
// BSScrapArray<FindObjectIterator::ObjectData>::BSScrapArray<FindObjectIterator::ObjectData>   bsscraparray.inl:23
namespace f4m_14037c020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14037c020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14037c020* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14037c020* Cls14037c020::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14037c020

// @f4 0x14037c040
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>   bstarray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14037c050 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14037c050
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14037c0b0
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14037c0c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14037c0c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14037c0c0* BSTArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls14037c0c0* Cls14037c0c0::BSTArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_14037c0c0

// @f4 0x14037c210
// FindObjectIterator::ObjectData::ObjectData   bgsloadedreferencecollection.h:81
namespace f4m_14037c220 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	float f18;
};

void BGSObjectInstance_ctor_2(void*, unsigned __int64);

Object* FindObjectIterator_ObjectData_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, float afArg3)
{
	apThis->u0 = apArg1->u0;
	BGSObjectInstance_ctor_2(&apThis->k8, auiArg2);
	apThis->f18 = afArg3;
	return apThis;
}
}   // namespace f4m_14037c220

// @f4 0x14037c2a0
// BSScrapArray<LoadedReferenceMap *>::~BSScrapArray<LoadedReferenceMap *>
namespace f4m_14037c2b0 {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void LoadedReferenceMapPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14037c2b0

// @f4 0x14037c2e0
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::~BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14037c2f0 {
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

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14037c2f0

// @f4 0x14037c310
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::~BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14037c320 {
class RefCounted_14037c320
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct Entry_14037c320
{
    char pad00[0x10];
    RefCounted_14037c320* object;   // 0x10
    char pad18[8];
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_14037c320
{
    void* unknown00;                // 0x00
    Entry_14037c320* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(Owner_14037c320* owner) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

void BSTArray_dtor_2(Owner_14037c320* owner)
{
    Entry_14037c320* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefCounted_14037c320* object = entry[i].object;
            if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
                object->Destroy(1);
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->base.size = 0;
    }
    BSTArrayBase_dtor(&owner->base);
}
}   // namespace f4m_14037c320

// @f4 0x14037c3e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1024
namespace f4m_14037c3f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_14037c3f0

// @f4 0x14037c7f0
// BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14037c800 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    uint32_t key;
    uint32_t value;
    UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_14037c800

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

// @f4 0x14037c8a0
// FindObjectIterator::ObjectData::`scalar deleting destructor'
namespace f4m_14037c8b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* FindObjectIterator_ObjectData_scalar_deleting_destructor(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14037c8b0

// @f4 0x14037c910
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_14037c920 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_2(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14037c920

// @f4 0x14037c970
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14037c980 {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedReferenceMapPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LoadedReferenceMap*));
}
}   // namespace f4m_14037c980

// @f4 0x14037c9b0
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14037c9c0 {
struct FindObjectIterator_ObjectData;  // FindObjectIterator::ObjectData
class ScrapHeap;

// BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>
struct FindObjectIterator_ObjectDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FindObjectIterator_ObjectDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(FindObjectIterator::ObjectData) */);
}
}   // namespace f4m_14037c9c0

// @f4 0x14037c9f0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14037ca00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Allocate(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_14037ca00

// @f4 0x14037ca80
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14037ca90 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14037ca90

// @f4 0x14037cab0
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14037cac0 {
struct RefCounted
{
    virtual ~RefCounted();
    long references;
};

struct Entry
{
    uint64_t key;
    uint64_t state;
    RefCounted* object;
    uint64_t metadata;

    void Release() const
    {
        RefCounted* reference = object;
        if (reference && !_InterlockedDecrement(&reference->references))
            delete reference;
    }
};

struct ScratchAllocator;
struct EntryStorage
{
    ScratchAllocator* allocator;
    Entry* entries;
    uint32_t capacity;
};

struct EntryArray : EntryStorage
{
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(EntryStorage* storage);

void BSTArray_Clear_2(EntryArray* array, bool releaseStorage)
{
    Entry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace f4m_14037cac0

// @f4 0x14037cb80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14037cb90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14037cb90

// @f4 0x14037cbe0
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14037cbf0 {
// src: reasoned name. Destroys a run of 32-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+0x10) drops its reference, and the last reference deletes the object through its
// virtual destructor.

class SharedObject
{
public:
    virtual ~SharedObject();

    long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct SmartEntry20
{
    void* unk00;                            // 00
    void* unk08;                            // 08
    BSTSmartPointer<SharedObject> object;   // 10
    void* unk18;                            // 18
};

struct SmartEntry20ScrapArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* heap;     // 00
    SmartEntry20* data;    // 08
};

void SmartEntry20ScrapArray::DestroyItems(uint32_t index, uint32_t count)
{
    SmartEntry20* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~SmartEntry20();
        ++item;
    }
}
}   // namespace f4m_14037cbf0

// @f4 0x14037cca0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:236
namespace f4m_14037ccb0 {
struct HashEntry_14037ccb0
{
    uint64_t value;     // 00
    HashEntry_14037ccb0* next;    // 08
};

struct HashTable_14037ccb0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14037ccb0* BSTScatterTableKernel_GetNewEntry(HashTable_14037ccb0* table, HashEntry_14037ccb0* entries)
{
    HashEntry_14037ccb0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14037ccb0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14037ccb0

// @f4 0x14037ccf0
// TESForm::GetNoAIAcquire   tesform.h:525
namespace f4m_14037cd00 {
struct Record_14037cd00
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetNoAIAcquire(const Record_14037cd00* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 25);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14037cd00

// @f4 0x14037cd00
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:171
namespace f4m_14037cd10 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14037cd10 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14037cd10(const Entry_14037cd10* a_it, const Entry_14037cd10* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14037cd10* BSTScatterTableKernel_GetOccupied(Entry_14037cd10* a_begin, Entry_14037cd10* a_end)
{
    while (IsEmpty_14037cd10(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14037cd10

// @f4 0x14037cd20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:217
namespace f4m_14037cd30 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14037cd30

// @f4 0x14037cd40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:213
namespace f4m_14037cd50 {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14037cd50

// @f4 0x14037cd50
// BSTArray<LoadedReferenceMap *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14037cd60 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14037cd60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14037cd60::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14037cd60

// @f4 0x14037ce40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:148
namespace f4m_14037ce50 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14037ce50

// @f4 0x14037ce50
// BSTScatterTableDefaultKVStorage<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::QKey   bstscattertable.h:1615
namespace f4m_14037ce60 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_14037ce60

// @f4 0x14037ce60
// BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_14037ce70 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14037ce70

// @f4 0x14037ce70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:163
namespace f4m_14037ce80 {
// src: reasoned name

extern unsigned char DAT_1436e8c70[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436e8c70;
}
}   // namespace f4m_14037ce80

// @f4 0x14037ce80
// BSTScatterTableDefaultKVStorage<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::QValue   bstscattertable.h:1616
namespace f4m_14037ce90 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14037ce90

// @f4 0x14037ce90
// BSTScatterTableEntry<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_14037cea0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14037cea0

// @f4 0x14037cea0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14037ceb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14037ceb0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037cfb0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTDefaultScatterTable<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>   bsthashmap.h:238
namespace f4m_14037cfc0 {
struct Bucket
{
    uint32_t key;
    Bucket* next;
};

struct FormIdSet
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

struct FormIdCollection
{
    void* vtable;
    FormIdSet ids;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(FormIdSet* set, Bucket* buckets, uint32_t hash, const uint32_t* key, bool* removed);

bool BSTHashMapBase_Remove(FormIdCollection* collection, const uint32_t* key)
{
    FormIdSet* ids = &collection->ids;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt(ids, ids->buckets, hash, key, &removed);
}
}   // namespace f4m_14037cfc0

// @f4 0x14037d000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:691
namespace f4m_14037d010 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_14037d010

// @f4 0x14037d020
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1159
namespace f4m_14037d030 {
// Bethesda scatter table forward declarations // src: reasoned
extern "C" void __cdecl BSCRC32_GenerateCRC( uint32_t* outHash, uint32_t key, uint32_t seed );
extern "C" bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt( void* table, void* entries, uint32_t hash, const uint32_t* key, bool* outValue );

struct ScatterTable  // src: reasoned
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	void* sentinel;
	void* unk18;
	void* entries;

	bool BSTScatterTableBase_RemoveImpl( const uint32_t* key );  // src: reasoned
};

bool ScatterTable::BSTScatterTableBase_RemoveImpl( const uint32_t* key )
{
	bool removed;
	uint32_t hash;
	BSCRC32_GenerateCRC( &hash, *key, 0 );
	return BSTScatterTableKernel_ConditionalRemoveAt( this, entries, hash, key, &removed );
}
}   // namespace f4m_14037d030

// @f4 0x14037d080
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BST   bstscattertable.h:370
namespace f4m_14037d090 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14037d090

// @f4 0x14037d210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1077
namespace f4m_14037d220 {
struct FormValueEntry
{
    uint32_t formId;
    uint32_t value;
    FormValueEntry* next;
};

struct FormValueTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormValueEntry* chainEnd;
    void* allocator;
    FormValueEntry* entries;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(FormValueTable* table, FormValueEntry* entries, uint32_t hash,
    const uint32_t& formId, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash(FormValueTable* table);

inline uint32_t HashFormId(const uint32_t& formId)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, formId, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(FormValueTable* table, const uint32_t& formId, const uint32_t& value)
{
    const uint32_t hash = HashFormId(formId);
    bool inserted;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, formId, value, &inserted))
        BSTScatterTableBase_Rehash(table);
}
}   // namespace f4m_14037d220

// @f4 0x14037d2d0
// BSTArray<FindObjectIterator::ObjectData,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14037d2e0 {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void BSTArrayInternal_SwapElements(Record* first, Record* second, Record* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record));
}
}   // namespace f4m_14037d2e0

// @f4 0x14037d310
// BSTArrayInternal::SwapItems<FindObjectIterator::ObjectData,32>::Swap   bstarray.inl:1231
namespace f4m_14037d320 {
struct Object_14037d320;

void BSTArrayInternal_SwapElements(Object_14037d320* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 32-byte scratch buffer.
void BSTArrayInternal_SwapItems_Swap(Object_14037d320* object, void* argument)
{
    uint8_t buffer[0x20];
    BSTArrayInternal_SwapElements(object, argument, buffer, sizeof(buffer));
}
}   // namespace f4m_14037d320

// @f4 0x1429cad40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cad50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cad50

// @f4 0x142b68190
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b681a0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b681a0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b681a0
