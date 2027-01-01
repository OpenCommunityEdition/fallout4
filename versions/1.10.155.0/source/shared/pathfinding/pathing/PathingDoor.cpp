#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x140777990
// PathingDoor::~PathingDoor   pathingdoor.cpp:54
namespace f4m_1407779a0 {
struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
};
extern void* DAT_142cffa28[];
void BSPathingLocation_dtor(void* apThis);
extern void* DAT_142cff988[];

void PathingDoor_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cffa28;
	BSPathingLocation_dtor(&apThis->k48);
	BSPathingLocation_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cff988;
}
}   // namespace f4m_1407779a0

// @f4 0x140777a30
// PathingDoor::GetClassType   pathingdoor.cpp:70
namespace f4m_140777a40 {
void BSCRC32_GenerateCRC(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

uint32_t PathingDoor_GetClassType()
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, "PathingDoor", 0, 0);
    return hash;
}
}   // namespace f4m_140777a40

// @f4 0x140777a60
// PathingDoor::GetType   pathingdoor.cpp:80
namespace f4m_140777a70 {
namespace BSCRC32 {
// src: modding community (Buffout 4 PDB)
enum ForceCaseMode {
};

// BSCRC32::GenerateCRC(uint&,char*,ForceCaseMode,uint)  src: modding community (Buffout 4 PDB)
void BSCRC32_GenerateCRC(uint32_t& crc, const char* text, ForceCaseMode mode, uint32_t seed);
}

// A door the pathing knows about.  src: modding community (Buffout 4 PDB)
class PathingDoor {
public:
    uint32_t GetType();
};

// The type id: the CRC of the class name.  src: modding community (Buffout 4 PDB, name); body src: reasoned
uint32_t PathingDoor::GetType()
{
    uint32_t type;
    BSCRC32::BSCRC32_GenerateCRC(type, "PathingDoor", static_cast<BSCRC32::ForceCaseMode>(0), 0);
    return type;
}
}   // namespace f4m_140777a70

// @f4 0x140777a90
// PathingDoor::GetNumericID   pathingdoor.cpp:88
namespace f4m_140777aa0 {
// An object with a 32-bit field at 0x10; the words below it are not read here.
struct Word10Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t word10;   // 0x10
};

// Reads the object's 32-bit field at 0x10.
uint32_t PathingDoor_GetNumericID(Word10Holder* target)
{
    return target->word10;
}
}   // namespace f4m_140777aa0

// @f4 0x140777aa0
// PathingDoor::Write   pathingdoor.cpp:99
namespace f4m_140777ab0 {
// src: reasoned (a save stream with a 32-bit writer in slot 11)
class Stream_140777ab0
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
    virtual void Unk10();
    virtual void WriteUInt32(uint32_t value); // slot 11
};

// src: RTTI
class PathingDoor
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Save(Stream_140777ab0* stream); // slot 3

    uint64_t unk08;
    uint32_t doorId; // 0x10
};

// Virtual slot 3: writes the door id.
void PathingDoor::Save(Stream_140777ab0* stream)
{
    stream->WriteUInt32(doorId);
}
}   // namespace f4m_140777ab0

// @f4 0x140777ac0
// PathingDoor::Read   pathingdoor.cpp:107
namespace f4m_140777ad0 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x3];
    uint32_t unknown014;
    uint8_t unknown018[0x2a];
    uint8_t unknown042;
    uint8_t unknown043[0x2f];
    uint8_t unknown072;
};

struct Source
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual void unknown060(uint8_t* data) {}
};

void PathingDoor_Read(Object* object, Source* source)
{
    source->unknown060(&object->unknown010);
    object->unknown042 |= 2;
    object->unknown072 |= 2;
    object->unknown014 = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_140777ad0

// @f4 0x140777b00
// PathingDoor::FixupNumericID   pathingdoor.cpp:120
namespace f4m_140777b10 {
struct FUN_140777b10_Data;

class FUN_140777b10_Visitor
{
public:
    virtual void Unk00();
    virtual void Visit(FUN_140777b10_Data* data); // 0x08
};

// Reasoned: hands this object's data (at 0x10) to a visitor.
struct FUN_140777b10_Owner
{
    void PathingDoor_FixupNumericID(FUN_140777b10_Visitor* visitor);

    uint8_t unk00[0x10];
    uint8_t data[8]; // 0x10
};

void FUN_140777b10_Owner::PathingDoor_FixupNumericID(FUN_140777b10_Visitor* visitor)
{
    visitor->Visit(reinterpret_cast<FUN_140777b10_Data*>(data));
}
}   // namespace f4m_140777b10

// @f4 0x140778010
// PathingDoor::GetOtherSideDoorLoc   pathingdoor.cpp:228
namespace f4m_140778020 {
class TESObjectCELL;
class TESWorldSpace;
class NiPoint3;
class TESObjectREFR;
extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static BSPointerHandle<T> CreateHandle(T *apObject) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};


class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  TESObjectREFR *AsReference() { return formType == 0x40 ? reinterpret_cast<TESObjectREFR *>(this) : 0; }
};
class TESObjectREFR;
class DoorTeleportData {
public:
  char pad00[8];
  BSPointerHandle<TESObjectREFR> linkedDoor;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self) throw();
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self) throw();
extern const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *self) throw();


class BSPathingLocation {
public:
  float Location[3];
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &arLoc) throw();
  bool IsUnused() const { return (uiFlags & 2) > 0; }
};
class Pathing {
public:
  TESForm *GetFormByNumericID(unsigned int aiFormID) const throw();
  BSPathingLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell, TESWorldSpace *apWorldSpace) throw();
};
extern Pathing *DAT_1458cd038;
static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

struct BSIntrusiveRefCounted {
  mutable unsigned refCount;
};
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const = 0;
};
class PathingDoor : public BSPathingDoor {
public:
  unsigned int DoorID;
  BSPointerHandle<TESObjectREFR> hDoor;
  BSPathingLocation ThisSideDoorLoc;
  BSPathingLocation OtherSideDoorLoc;
  virtual bool GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const;
};

// src: PC_PDB_2019 0x140778020
bool PathingDoor::GetOtherSideDoorLoc(BSPathingLocation &arRetLocation) const {
  bool bvalid = !OtherSideDoorLoc.IsUnused();
  if (!bvalid) {
    PathingDoor *self = const_cast<PathingDoor *>(this);
    if (hDoor.uiHandle == BSUntypedPointerHandle_hNull) {
      TESForm *pform = DAT_1458cd038->GetFormByNumericID(DoorID);
      self->hDoor = GetHandle(pform ? pform->AsReference() : 0);
    }
    BSPointerHandleSmartPointer<TESObjectREFR> spdoor(hDoor);
    if (spdoor) {
      DoorTeleportData *pteleport = TESObjectREFR_GetTeleport(spdoor);
      BSPointerHandleSmartPointer<TESObjectREFR> spotherDoor(pteleport ? pteleport->linkedDoor : BSPointerHandle<TESObjectREFR>());
      if (spotherDoor) {
        TESObjectCELL *pcell = spotherDoor->parentCell;
        Pathing *ppathing = DAT_1458cd038;
        self->OtherSideDoorLoc = ppathing->MakePathingLocation(TESObjectREFR_GetLinkedDoorTeleportPosition(spotherDoor), pcell, TESObjectREFR_GetWorldSpace(spotherDoor));
        bvalid = true;
      }
    }
  }
  arRetLocation = OtherSideDoorLoc;
  return bvalid;
}
}   // namespace f4m_140778020

// @f4 0x140778210
// PathingDoor::GetThisSideHeading   pathingdoor.cpp:261
namespace f4m_140778220 {
// The handle-counted part of a reference.  src: modding community (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    union {
        volatile long refCount;
        uint32_t refBits;
    };
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder() {
        TESObjectREFR* held = object;
        if (held) {
            held->handleRef.DecRef();
        }
    }

    TESObjectREFR* object;
};

struct FormMap;
extern FormMap* DAT_1458cd038;
extern uint32_t BSUntypedPointerHandle_hNull;
TESObjectREFR* Pathing_GetFormByNumericID(FormMap* map, uint32_t formID);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* handle, TESObjectREFR* reference);
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, TESObjectREFR** result);

struct RefData {
    uint64_t unk00;
    uint32_t value;
};
RefData* TESObjectREFR_GetLinkedDoorTeleportRotation(TESObjectREFR* reference);

struct LinkedRef {
    bool PathingDoor_GetThisSideHeading(uint32_t* value);

    uint8_t unk00[0x10];
    uint32_t formID;
    uint32_t handle;
};

// Resolves the cached handle once, then reads the referenced object's value.
bool LinkedRef::PathingDoor_GetThisSideHeading(uint32_t* value) {
    if (handle == BSUntypedPointerHandle_hNull) {
        TESObjectREFR* form = Pathing_GetFormByNumericID(DAT_1458cd038, formID);
        TESObjectREFR* reference = 0;
        if (form) {
            reference = form->formType == 0x40 ? form : 0;
        }
        uint32_t created;
        if (reference && (reference->handleRef.refBits & 0x3ff) == 0) {
            created = BSUntypedPointerHandle_hNull;
        } else {
            BSPointerHandleManagerInterface_CreateHandle(&created, reference);
        }
        handle = created;
    }
    uint32_t current = handle;
    TESObjectREFR* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&current, &found);
    TESObjectREFR* reference = found;
    if (reference) {
        *value = TESObjectREFR_GetLinkedDoorTeleportRotation(reference)->value;
        reference->handleRef.DecRef();
        return true;
    }
    return false;
}
}   // namespace f4m_140778220

// @f4 0x1407782f0
// PathingDoor::GetOtherSideHeading   pathingdoor.cpp:281
namespace f4m_140778300 {
extern unsigned int BSUntypedPointerHandle_hNull;
extern void* DAT_1458cd038;

struct TESForm
{
    unsigned char pad00[0x1a];
    unsigned char formType;
    unsigned char pad1b[0x0d];
    unsigned int flags28;
};

struct TESObjectREFR;
struct SmartPtr
{
    TESObjectREFR* object;
};

struct HandleRef
{
    void* vtable;
    long refCount;
};

struct TESObjectREFR
{
    unsigned char pad00[0x20];
    HandleRef handleRef;
};

struct DoorTeleportData
{
    unsigned char pad00[8];
    unsigned int nextDoor;
};

TESForm* Pathing_GetFormByNumericID(void* manager, unsigned int formId);
void BSPointerHandleManagerInterface_CreateHandle(unsigned int* handle, TESObjectREFR* object);
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int* handle, SmartPtr& out);
DoorTeleportData* TESObjectREFR_GetTeleport(TESObjectREFR* object);
DoorTeleportData* TESObjectREFR_GetLinkedDoorTeleportRotation(TESObjectREFR* object);

class BSPathingDoor
{
public:
    unsigned char pad00[0x10];
};

class PathingDoor : public BSPathingDoor
{
public:
    unsigned int DoorID;
    unsigned int hDoor;
    unsigned char pad18[0x60];
};

// PathingDoor_GetOtherSideHeading: PathingDoor::GetOtherSideHeading  // src: PC_PDB_2019 0x140778300
bool PathingDoor_GetOtherSideHeading(PathingDoor* self, float& arfOutHeading)
{
    bool found = false;
    unsigned int nullBits;
    const long decrement = -1;
    TESObjectREFR* object = nullptr;

    if (self->hDoor == BSUntypedPointerHandle_hNull)
    {
        TESForm* form = Pathing_GetFormByNumericID(DAT_1458cd038, self->DoorID);
        TESObjectREFR* candidate = object;
        if (form != nullptr)
            candidate = form->formType == 0x40 ? reinterpret_cast<TESObjectREFR*>(form) : nullptr;

        unsigned int bits;
        if (candidate != nullptr && (candidate->handleRef.refCount & 0x3ff) == 0)
        {
            bits = BSUntypedPointerHandle_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_CreateHandle(&bits, candidate);
        }
        self->hDoor = bits;
    }

    unsigned int handleBits = self->hDoor;
    SmartPtr spdoor;
    spdoor.object = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&handleBits, spdoor);
    TESObjectREFR* door = spdoor.object;
    if (door != nullptr)
    {
        DoorTeleportData* teleport = TESObjectREFR_GetTeleport(door);
        unsigned int* nextBits;
        unsigned int nextHandle;
        if (teleport != nullptr)
        {
            nextHandle = teleport->nextDoor;
            nextBits = &nextHandle;
        }
        else
        {
            nullBits = BSUntypedPointerHandle_hNull;
            nextBits = &nullBits;
        }
        unsigned int otherBits = *nextBits;

        SmartPtr spother;
        spother.object = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer(&otherBits, spother);
        TESObjectREFR* otherDoor = spother.object;
        if (otherDoor != nullptr)
        {
            arfOutHeading = *reinterpret_cast<float*>(&TESObjectREFR_GetLinkedDoorTeleportRotation(otherDoor)->pad00[8]);
            found = true;

            HandleRef* otherRef = &otherDoor->handleRef;
            long oldCount = _InterlockedDecrement(&otherRef->refCount);
            if ((oldCount & 0x3ff) == 0)
            {
                void** vtable = reinterpret_cast<void**>(otherRef->vtable);
                reinterpret_cast<void (*)(HandleRef*)>(vtable[1])(otherRef);
            }
        }

        HandleRef* doorRef = &door->handleRef;
        long oldCount = _InterlockedDecrement(&doorRef->refCount);
        if ((oldCount & 0x3ff) == 0)
        {
            void** vtable = reinterpret_cast<void**>(doorRef->vtable);
            reinterpret_cast<void (*)(HandleRef*)>(vtable[1])(doorRef);
        }
    }

    return found;
}
}   // namespace f4m_140778300

// @f4 0x140778450
// PathingDoor::GetApproachDistance   pathingdoor.cpp:187
namespace f4m_140778460 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct HandleRefObject_140778460
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct BaseForm_140778460
{
    char pad00[0x130];
    uint32_t flags;
};

class Refr_140778460
{
public:
    virtual void Unknown00();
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
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual const char* GetName();    // 0x1d0

    char pad08[0x20 - 0x8];
    HandleRefObject_140778460 handleRefObject;   // 0x20
    char pad30[0xe0 - 0x30];
    BaseForm_140778460* baseForm;     // 0xe0
};

struct SmartPtr_14000ac90
{
    Refr_140778460* ptr;
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t type;                     // 0x1a
    char pad1b[0x28 - 0x1b];
    uint32_t refCount;                // 0x28
};


class PathingDoor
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
    virtual float GetApproachDistance() const;

    char padBase[8];
    uint32_t DoorID;
    uint32_t hDoor;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(uint32_t id) const throw();
};
extern Pathing* DAT_1458cd038;
extern float DAT_14372c420;
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out, TESForm* ref) throw();

// src: PC_PDB_2019 0x140778460
float PathingDoor::GetApproachDistance() const
{
    PathingDoor* self = const_cast<PathingDoor*>(this);
    float result = 0.0f;
    if (hDoor == BSUntypedPointerHandle_hNull)
    {
        TESForm* form = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESForm* ref = 0;
        if (form)
            ref = form->type == 0x40 ? form : 0;
        uint32_t newHandle;
        if (ref && (ref->refCount & 0x3ff) == 0)
            newHandle = BSUntypedPointerHandle_hNull;
        else
            BSPointerHandleManagerInterface_CreateHandle(&newHandle, ref);
        self->hDoor = newHandle;
    }
    uint32_t h = hDoor;
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&h, sp);
    Refr_140778460* refr = sp.ptr;
    if (refr)
    {
        BaseForm_140778460* base = refr->baseForm;
        if (base && (base->flags & 2))
            result = DAT_14372c420;
        HandleRefObject_140778460* o = &refr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140778460

// @f4 0x140778530
// PathingDoor::GetAdditionalPathingCost   pathingdoor.cpp:308
namespace f4m_140778540 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
typedef int (*Callback)(__int64, __int64, int);

extern float DAT_143744d10;
extern int BSUntypedPointerHandle_hNull;
extern __int64 DAT_1458cd038;
extern __int64 DAT_145a06760;
void BSPointerHandleManagerInterface_CreateHandle(__int64, __int64);
void BSPointerHandleManagerInterface_GetSmartPointer(__int64, __int64);
__int64 Pathing_GetFormByNumericID(__int64, int);

float PathingDoor_GetAdditionalPathingCost(__int64 obj)
{
    unsigned int value;
    float result;
    __int64 ptr;
    __int64 ptr2;
    unsigned int value2;
    int value3;
    unsigned int value4;
    __int64 value5;
    __int64 value6;
    int value7;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    value = BSUntypedPointerHandle_hNull;
    result = (float)0;
    if (*(int*)((char*)obj + 0x14) == (int)value) {
        ptr = Pathing_GetFormByNumericID(DAT_1458cd038, (unsigned int)*(int*)((char*)obj + 0x10));
        ptr2 = 0;
        if (ptr != 0) {
            ptr2 = *(unsigned char*)((char*)ptr + 0x1a) == 64 ? ptr : ptr2;
            if (ptr2 != 0) {
                if ((*(int*)((char*)ptr2 + 0x28) & 1023) == 0) {
                    value2 = BSUntypedPointerHandle_hNull;
                    value3 = value2;
                    goto done;
                }
            }
        }
        BSPointerHandleManagerInterface_CreateHandle((__int64)&value3, ptr2);
        value2 = value3;
        done:
        *(int*)((char*)obj + 0x14) = value2;
    }
    value4 = *(int*)((char*)obj + 0x14);
    value5 = (__int64)&ptr3;
    value6 = (__int64)&value7;
    value7 = value4;
    ptr3 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(value6, value5);
    ptr4 = ptr3;
    if (ptr4 != 0) {
        ptr5 = DAT_145a06760;
        if (ptr5 != 0) {
            if (*(unsigned char*)((char*)ptr5 + 0x1a) == 4) goto done2;
        }
        ptr5 = 0;
        done2:
        if ((unsigned char)((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr4 + 0x50) + 8))(ptr4 + 80, ptr5, 0) != 0) {
            result = DAT_143744d10;
        }
        ptr6 = ptr4 + 32;
        if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr6 + 8)) & 1023) == 0) {
            *(__int64*)ptr6;
            ((VObject*)ptr6)->Unk_01();
        }
    }
    return result;
}
}   // namespace f4m_140778540

// @f4 0x140778800
// PathingDoor::IsEqual   pathingdoor.cpp:351
namespace f4m_140778810 {
// Stand-in declarations for the pathing door hierarchy (shared headers do not carry them yet).

namespace BSCRC32
{
	enum ForceCaseMode
	{
		kForceCaseNone = 0,
		kForceUpperCase = 1,
		kForceLowerCase = 2
	};

	unsigned int GenerateCRC(unsigned int& aeCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Release(T* apObject)
	{
		if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
			delete apObject;
	}
};

template <class T, class R>
class BSTSmartPointer
{
public:
	~BSTSmartPointer() { R::Release(m_pObject); }
	T* operator->() const { return m_pObject; }
	operator T*() const { return m_pObject; }

	T* m_pObject;
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor();
	virtual unsigned int GetType() const;

	// Type CRC of a pathing door class: the CRC of its class name.
	static unsigned int GetTypeCRC()
	{
		unsigned int uiType;
		BSCRC32::GenerateCRC(uiType, "PathingDoor", BSCRC32::kForceCaseNone, 0);
		return uiType;
	}

	volatile long refCount;
	unsigned int  unk0C;
	unsigned int  DoorID;
};

class PathingDoor : public BSPathingDoor
{
public:
	virtual bool IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const;
};

// src: PC_PDB_2019 0x140778810
bool PathingDoor::IsEqual(const BSTSmartPointer<const BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& aspOtherDoor) const
{
	const BSPathingDoor* pOtherDoor = aspOtherDoor;
	if (!pOtherDoor || pOtherDoor->GetType() != GetTypeCRC())
		return false;

	if (DoorID == aspOtherDoor->DoorID)
		return true;
	return false;
}
}   // namespace f4m_140778810

// @f4 0x1407789a0
// PathingDoor::QDoor   pathingdoor.cpp:378
namespace f4m_1407789b0 {
// src: PC_PDB_2019 0x1407789b0

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }
    long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

extern BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle() {}
    void Reset() { this->iHandle = BSUntypedPointerHandle_hNull.iHandle; }
    bool operator==(const BSUntypedPointerHandle<21, 5>& arOther) const { return this->iHandle == arOther.iHandle; }
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // A handle to the object, or the null handle when nothing references it yet.
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && apObject->QRefCount() == 0) {
            BSPointerHandle<T> hNull;
            hNull.Reset();
            return hNull;
        }
        return CreateHandle(apObject);
    }
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* DAT_1458cd038;

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    uint8_t unk08[0x10 - 0x08];
};

class PathingDoor : public BSPathingDoor {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;

    unsigned int DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// The door reference, looked up from its form id the first time it is asked for.
BSPointerHandle<TESObjectREFR> PathingDoor::QDoor() const
{
    if (hDoor == BSUntypedPointerHandle_hNull) {
        TESForm* pForm = DAT_1458cd038->GetFormByNumericID(DoorID);
        TESObjectREFR* pDoor = 0;
        if (pForm)
            pDoor = pForm->formType == 0x40 ? static_cast<TESObjectREFR*>(pForm) : 0;
        hDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(pDoor);
    }
    return hDoor;
}
}   // namespace f4m_1407789b0

// @f4 0x140778a30
// <lambda_2fe951356b2efd8f0d0977a93b58728b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140778a40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2fe95135_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140778a40

// @f4 0x140778ab0
// <lambda_e5f6539b84468769473e93cc612cc2ef>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140778ac0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e5f6539b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140778ac0

// @f4 0x140778b60
// <lambda_37b7f8fb46b9dc5e2da18432697f9840>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140778b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_37b7f8fb_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140778b70

// @f4 0x140778bb0
// <lambda_37b7f8fb46b9dc5e2da18432697f9840>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140778bc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_37b7f8fb(ManagedObject* const& object)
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
}   // namespace f4m_140778bc0

// @f4 0x140778c30
// <lambda_781539b910e7e0205ca1a32dbfd5ca3d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140778c40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_781539b9_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140778c40

// @f4 0x140778c50
// <lambda_781539b910e7e0205ca1a32dbfd5ca3d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140778c60 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_781539b9(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140778c60

// @f4 0x140778c80
// BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>::operator=<PathingDoor>   bstsmartpointer.h:224
namespace f4m_140778c90 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace f4m_140778c90

// @f4 0x140778cc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:962
namespace f4m_140778cd0 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140778cd0

// @f4 0x140778d50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:438
namespace f4m_140778d60 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140778d60

// @f4 0x140778ec0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1058
namespace f4m_140778ed0 {
// BSTScatterTableBase for pathing-door creators  // src: PDB 1.10.155
struct PathingDoorCreatorTable
{
    char reserved[0x618];
    void* pTable; // src: PDB 1.10.155
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(unsigned int* apCrc, unsigned int aKey, unsigned int aSeed);

// BSTScatterTableKernel::SetAt  // src: PDB 1.10.155
bool BSTScatterTableKernel_SetAt(void* apTableOwner, void* apTable, unsigned int aHash,
                   unsigned int* apKey, const void* apValue, void* apPreviousValue);

// BSTScatterTableBase::Rehash  // src: PDB 1.10.155
void BSTScatterTableBase_Rehash(void* apTableOwner);

// BSTScatterTableBase::SetAtImpl<...>  // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl(PathingDoorCreatorTable* this_, unsigned int* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool inserted;
    for (inserted = BSTScatterTableKernel_SetAt(this_, this_->pTable, hash, aKey, aValue, arPreviousValue);
         !inserted;
         inserted = BSTScatterTableKernel_SetAt(this_, this_->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash(this_);
    }
    return inserted;
}
}   // namespace f4m_140778ed0

// @f4 0x140778f60
// AutoRegisterCreator<PathingDoor,BSTSmartPointerPathingFactoryManager<BSPathingDoor,64> >::AutoRegisterCreator<PathingDoor,BSTSmartPointerPathingFactoryManager<BSPathingDoor,64> >   bstcreatefactory.h:124
namespace f4m_140778f70 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142cffb08[];
extern const void* const DAT_142cffb28[];

struct FixedString140778f70 {
    const char* data;
};

struct FactoryManager140778f70 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140778f70* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_2(void* factories, const FixedString140778f70& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140778f70 {
    const void* const* vftable;

    AutoRegisterCreator140778f70* AutoRegisterCreator_ctor(const FixedString140778f70& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140778f70* AutoRegisterCreator140778f70::AutoRegisterCreator_ctor(const FixedString140778f70& name)
{
    vftable = DAT_142cffb08;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_2(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_142cffb28;
    return this;
}
}   // namespace f4m_140778f70

// @f4 0x140778fb0
// AutoRegisterFactory<BSTDerivedCreator<PathingDoor,BSPathingDoor>,BSTSmartPointerPathingFactoryManager<BSPathingDoor,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingDoor,BSPathingDoor>,BSTSmartPoin   bstfactory.h:205
namespace f4m_140778fc0 {
class BSPathingDoor;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingDoor;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingDoor>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingDoor, BSPathingDoor >, BSTSmartPointerPathingFactoryManager<BSPathingDoor, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingDoor>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140778fc0

// @f4 0x1407791f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1024
namespace f4m_140779200 {
void BSTScatterTableKernel_NoOpFunctor(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140779200

// @f4 0x140779340
// AutoRegisterCreator<PathingDoor,BSTSmartPointerPathingFactoryManager<BSPathingDoor,64> >::`scalar deleting destructor'
namespace f4m_140779350 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffac8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffac8;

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
}   // namespace f4m_140779350

// @f4 0x140779390
// AutoRegisterFactory<BSTDerivedCreator<PathingDoor,BSPathingDoor>,BSTSmartPointerPathingFactoryManager<BSPathingDoor,64> >::`scalar deleting destructor'
namespace f4m_1407793a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffac8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffac8;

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
}   // namespace f4m_1407793a0

// @f4 0x1407793e0
// BSTDerivedCreator<PathingDoor,BSPathingDoor>::`scalar deleting destructor'
namespace f4m_1407793f0 {
// Forward declarations for MemoryManager globals and functions
extern void *DAT_142cffac8;
extern void *DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern void MemoryManager_UpdateInitState(void *param1, unsigned int *param2);
extern void MemoryManager_Deallocate(void *param1, void *param2, int param3);

struct BSTDerivedCreator_PathingDoor {
    void *vtable;
};

// scalar deleting destructor // src: PDB 1.10.155
BSTDerivedCreator_PathingDoor *BSTDerivedCreator_scalar_deleting_destructor(BSTDerivedCreator_PathingDoor *thisPtr, char shouldDelete) {
    thisPtr->vtable = &DAT_142cffac8;
    if (shouldDelete & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_1407793f0

// @f4 0x140779430
// BSTScatterTableEntry<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140779440 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140779440

// @f4 0x140779480
// IBSTCreator<BSPathingDoor>::`scalar deleting destructor'
namespace f4m_140779490 {
class BSPathingDoor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSPathingDoor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingDoor>* IBSTCreator_BSPathingDoor_ScalarDeletingDestructor(IBSTCreator<BSPathingDoor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingDoor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140779490

// @f4 0x1407794d0
// BSPathingDoor::`scalar deleting destructor'
namespace f4m_1407794e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff988;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingDoor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff988;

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
}   // namespace f4m_1407794e0

// @f4 0x140779520
// PathingDoor::`scalar deleting destructor'
namespace f4m_140779530 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Member_FUN_1424891c0
{
	~Member_FUN_1424891c0() throw();
	char data[0x10];
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor() throw() {}
	char pad08[0x10];
};

// src: RTTI (class name)
class PathingDoor : public BSPathingDoor
{
public:
	virtual ~PathingDoor() throw() {}

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	void* PathingDoor_scalar_deleting_destructor(uint32_t flags);

	Member_FUN_1424891c0 first;     // 0x18
	char pad28[0x20];
	Member_FUN_1424891c0 second;    // 0x48
};

void* PathingDoor::PathingDoor_scalar_deleting_destructor(uint32_t flags)
{
	this->PathingDoor::~PathingDoor();
	if (flags & 1)
		operator delete(this);
	return this;
}
}   // namespace f4m_140779530

// @f4 0x140779670
// BSTDerivedCreator<PathingDoor,BSPathingDoor>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingDoor_DESTRUCTOR_DECLARED")
namespace f4m_140779680 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingDoor_DESTRUCTOR_DECLARED
#define BSPathingDoor_DESTRUCTOR_DECLARED
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingDoor* product)
{
    delete product;
}
}   // namespace f4m_140779680
#pragma pop_macro("BSPathingDoor_DESTRUCTOR_DECLARED")

// @f4 0x140779690
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:211
namespace f4m_1407796a0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1407796a0

// @f4 0x1407796a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:236
namespace f4m_1407796b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407796b0

// @f4 0x140779760
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:148
namespace f4m_140779770 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140779770

// @f4 0x140779770
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140779780 {
// src: PC_PDB_2019 0x140779780
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingDoor;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143744d20;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143744d20), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingDoor>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a06778;
extern uint32_t DAT_145a06da8;
extern FactoryInstance DAT_145a06780;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a06778;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a06778, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a06778;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a06da8 & 1))
    {
        DAT_145a06da8 |= 1;
        new (&DAT_145a06780) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a06778 = 2;
    }
    return DAT_145a06780;
}
}   // namespace f4m_140779780

// @f4 0x1407798a0
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_1407798b0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_2(&member, first, &second);
    return true;
}
}   // namespace f4m_1407798b0

// @f4 0x1407798c0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:916
namespace f4m_1407798d0 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1407798d0

// @f4 0x140779980
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:370
namespace f4m_140779990 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140779990

// @f4 0x140779ad0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1077
namespace f4m_140779ae0 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash(a_map);
	}
}
}   // namespace f4m_140779ae0

// @f4 0x142a65620
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a65630 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a65630

// @f4 0x142a65630
// `anonymous namespace'::`dynamic initializer for 'ExpensivePathingDoorDO_SC''   pathingdoor.cpp:39
namespace f4m_142a65640 {
extern unsigned char DAT_145a06740[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ExpensivePathingDoorDO_SC();

void init_ExpensivePathingDoorDO_SC()
{
    BGSDefaultObject_ctor(DAT_145a06740, "ExpensivePathingDoor_DO", 4, "Keyword that marks a door as expensive to path through");
    atexit_f(destroy_ExpensivePathingDoorDO_SC);
}
}   // namespace f4m_142a65640

// @f4 0x142a656e0
// `dynamic initializer for 'registerPathingDoor''   pathingdoor.cpp:33
namespace f4m_142a656f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char DAT_142cffb08[];
extern unsigned char DAT_142cffb28[];
extern void* registerPathingDoor_f;
unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, int, void*, void*, void*);
Object* BSTSingletonImplicit_QInstance();
void* BSTScatterTableBase_Rehash(Object2*);
void* BSCRC32_GenerateCRC(void*, const char*, int, int);
void* BSCRC32_GenerateCRC_2(void*, int, int);
void atexit_f(void (*)());
void destroy_registerPathingDoor();

void init_registerPathingDoor()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        BSCRC32_GenerateCRC(&tmp, "PathingDoor", 0, 0);
        tmp2 = tmp;
        registerPathingDoor_f = DAT_142cffb08;
        tmp3 = &registerPathingDoor_f;
        Object* __restrict result2 = (Object*)BSTSingletonImplicit_QInstance();
        Object2* sub = (Object2*)&result2->m8;
        BSCRC32_GenerateCRC_2(&tmp4, tmp2, 0);
        int value5;
        value5 = tmp4;
        unsigned char result4;
        result4 = BSTScatterTableKernel_SetAt(sub, sub->m618, tmp4, &tmp2, &tmp3, &tmp);
        if (0 == result4)
        {
            uint8_t result6;
            do
            {
                BSTScatterTableBase_Rehash(sub);
                result6 = BSTScatterTableKernel_SetAt(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (!result6);
        }
    }
    registerPathingDoor_f = DAT_142cffb28;
    atexit_f(destroy_registerPathingDoor);
}
}   // namespace f4m_142a656f0

// @f4 0x142bbe060
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe070 {
// Object whose low 10 bits of the word at 0x08 count references.
class HandleObject
{
public:
    virtual void Slot00();
    virtual void DeleteThis();  // slot 1

    volatile long refCountAndFlags;  // 0x08
};

// One slot of the global handle table.
struct HandleEntry
{
    HandleObject* object;
    uint64_t data;
};

extern HandleEntry DAT_1438cd038[0x200000];

// Exit-time cleanup of the handle table: releases every slot's object, last slot first.
void destroy_HandleEntries()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = &DAT_1438cd038[0x200000];
    for (; remaining >= 0; --remaining)
    {
        --entry;
        HandleObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndFlags) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142bbe070

// @f4 0x142bbe0f0
// `anonymous namespace'::`dynamic atexit destructor for 'ExpensivePathingDoorDO_SC''
namespace f4m_142bbe100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06740;
void BGSDefaultObject_dtor(void *object);

void destroy_ExpensivePathingDoorDO_SC() { BGSDefaultObject_dtor(&DAT_145a06740); }
}   // namespace f4m_142bbe100

// @f4 0x142bbe100
// `anonymous namespace'::`dynamic atexit destructor for 'fExpensiveDoorCost''
namespace f4m_142bbe110 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fExpensiveDoorCost:Pathfinding".
extern SettingT<INISettingCollection> DAT_143744d08;

// Exit-time destructor of the INI setting "fExpensiveDoorCost:Pathfinding".  src: STRING "fExpensiveDoorCost:Pathfinding" (the setting's key)
void DestroyINISetting_fExpensiveDoorCost_Pathfinding()
{
    DAT_143744d08.~SettingT();
}
}   // namespace f4m_142bbe110

// @f4 0x142bbe140
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bbe150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06788;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145a06788); }
}   // namespace f4m_142bbe150

// @f4 0x142bbe150
// `dynamic atexit destructor for 'registerPathingDoor''
namespace f4m_142bbe160 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffac8;
extern void* registerPathingDoor_f;

void destroy_registerPathingDoor()
{
    registerPathingDoor_f = &DAT_142cffac8;
}
}   // namespace f4m_142bbe160
