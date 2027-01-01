#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x1400b71e0
// ExtraAnimGraphManager::~ExtraAnimGraphManager   extradataobjects.cpp:164
namespace f4m_1400b71e0 {
struct RC { virtual ~RC(); long rc; };
struct Ptr { RC* p;
  void Reset() { RC* o = p; if (o) { p = 0; if (_InterlockedDecrement(&o->rc) == 0) delete o; } }
  ~Ptr() { RC* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraAnimGraphManager : BSExtraData { Ptr ptr; virtual ~ExtraAnimGraphManager(); };
// src: RTTI
ExtraAnimGraphManager::~ExtraAnimGraphManager() { ptr.Reset(); }
}   // namespace f4m_1400b71e0

// @f4 0x1400b72e0
// ExtraDismemberedLimbs::ExtraDismemberedLimbs   extradataobjects.cpp:203
namespace f4m_1400b72e0 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The limbs cut off an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraDismemberedLimbs : public BSExtraData {
public:
    ExtraDismemberedLimbs();
    ~ExtraDismemberedLimbs();

    uint32_t limbs;
    bool processed;
    BSTArray data;
    void* weapon;
    int64_t formID;
};

// src: modding community (Buffout 4 PDB)
ExtraDismemberedLimbs::ExtraDismemberedLimbs() : BSExtraData(0x5c), limbs(0), processed(false), weapon(0), formID(-1)
{
}
}   // namespace f4m_1400b72e0

// @f4 0x1400b7350
// ExtraDismemberedLimbs::~ExtraDismemberedLimbs   extradataobjects.cpp:207
namespace f4m_1400b7350 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char*, unsigned int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    char extraData[16];
};

class LimbObject {
public:
    virtual ~LimbObject();
    long refCount;
};
struct LimbEntry {
    void* part;
    LimbObject* object;
    ~LimbEntry() {
        LimbObject* retained = object;
        if (retained && _InterlockedDecrement(&retained->refCount) == 0)
            delete retained;
    }
};
template<class T>
class LimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LimbArray() {
        T* item = static_cast<T*>(data);
        if (item) {
            for (unsigned int count = size; count; --count, ++item)
                item->~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct DismemberedLimb {
    struct Entries : BSTArrayHeapAllocator, BSTArrayBase {} entries;
    const char* name;
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), memory, false);
    }
};
class ExtraDismemberedLimbs : public BSExtraData {
public:
    unsigned short sLimbs, AppliedTo3D;
    bool bEaten;
    LimbArray<DismemberedLimb*> DismemberedLimbs;
    void* pDeathObject;
    int eCauseofDeath, eLastHitLimb;
    virtual ~ExtraDismemberedLimbs();
};

extern void BSFixedString_dtor(const char**);

// src: PC_PDB_2019 0x1400b7350
ExtraDismemberedLimbs::~ExtraDismemberedLimbs()
{
    for (unsigned int i = 0; i < DismemberedLimbs.size; ++i) {
        DismemberedLimb* limb = static_cast<DismemberedLimb**>(DismemberedLimbs.data)[i];
        if (limb) {
            BSFixedString_dtor(&limb->name);
            LimbEntry* item = static_cast<LimbEntry*>(limb->entries.data);
            if (item) {
                const unsigned int size = limb->entries.size;
                for (unsigned int index = 0; index < size; ++index) {
                    item->~LimbEntry();
                    ++item;
                }
                limb->entries.Deallocate();
                limb->entries.size = 0;
            }
            BSTArrayBase_dtor(&limb->entries);
            BSTArrayHeapAllocator_dtor(&limb->entries);
            DismemberedLimb::operator delete(limb);
        }
    }
}
}   // namespace f4m_1400b7350

// @f4 0x1400b7490
// ExtraDismemberedLimbs::Dismember   extradataobjects.cpp:215
namespace f4m_1400b7490 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *self) throw();
extern BSFixedString &BSFixedString_op_assign(BSFixedString *self,
                                    const BSFixedString &aRhs) throw();

class BSFixedString {
public:
  const char *pString;
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString &operator=(const BSFixedString &aRhs) {
    return BSFixedString_op_assign(this, aRhs);
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  unsigned Add(const T &value) {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BGSObjectInstance;
extern bool CompareArrays(const BSTArray<BGSObjectInstance> &arArray,
                          const BSTArray<BGSObjectInstance> &arOtherArray) throw();
extern void BSTArray_Clear(BSTArray<BGSObjectInstance> *self,
                          bool abFreeMemory) throw();

struct DismemberedLimb {
  BSTArray<BGSObjectInstance> Objects;
  BSFixedString SeverRoot;
  float fOffset;
  unsigned char eLimb;
  bool bExploded;
  bool bHidden;
  bool bUnused;
  bool bApplied;

  DismemberedLimb()
      : fOffset(0), eLimb(0), bExploded(false), bHidden(false), bUnused(false),
        bApplied(false) {}

  static void *operator new(size_t bytes) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                         bytes, 0, false);
  }
};

class BipedAnim;
extern void BipedAnim_BuildObjectArray(BipedAnim *self,
                          BSTArray<BGSObjectInstance> &arObjectArray) throw();

class TESObjectREFR {
public:
  struct Methods {
    void *baseMethods[162];
    BipedAnim **(*GetBiped)(TESObjectREFR *);
  } *methods;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  BipedAnim **GetBiped() throw() { return methods->GetBiped(this); }
};
class PlayerCharacter;
extern PlayerCharacter *pPlayer;

class BSExtraData {
public:
  virtual ~BSExtraData();
  char extraData[0x10];
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {};
}

class ExtraDismemberedLimbs : public BSExtraData {
public:
  unsigned short sLimbs;
  unsigned short AppliedTo3D;
  bool bEaten;
  BSTArray<DismemberedLimb *> DismemberedLimbs;
  void *pDeathObject;
  int eCauseofDeath;
  int eLastHitLimb;

  void Dismember(TESObjectREFR *apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb,
                 bool abExplodedLimb, const BSFixedString &arSeverRoot,
                 float afOffset);
};

// src: PC_PDB_2019 0x1400b7490
void ExtraDismemberedLimbs::Dismember(TESObjectREFR *apRef,
                                      BGSBodyPartDefs::LIMB_ENUM aeLimb,
                                      bool abExplodedLimb,
                                      const BSFixedString &arSeverRoot,
                                      float afOffset) {
  MemoryContextScope context(0x5e);
  if (!(sLimbs & (1 << aeLimb))) {
    sLimbs |= 1 << aeLimb;
    DismemberedLimb *plimb = new DismemberedLimb;
    unsigned index = DismemberedLimbs.Add(plimb);
    plimb->SeverRoot = arSeverRoot;
    plimb->eLimb = static_cast<unsigned char>(aeLimb);
    plimb->bExploded = abExplodedLimb;
    plimb->fOffset = afOffset;
    plimb->bHidden = false;
    if (abExplodedLimb) {
      plimb->bHidden = true;
    } else if (apRef) {
      Actor *pactor =
          apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pactor && apRef != reinterpret_cast<TESObjectREFR *>(pPlayer)) {
        BipedAnim_BuildObjectArray(*pactor->GetBiped(), plimb->Objects);
        if (index) {
          for (int i = index - 1; i >= 0; --i) {
            DismemberedLimb *pother = DismemberedLimbs[i];
            if (!pother->bHidden) {
              if (CompareArrays(pother->Objects, plimb->Objects)) {
                plimb->bHidden = true;
                BSTArray_Clear(&plimb->Objects, true);
              }
              break;
            }
          }
        }
      }
    }
  }
}
}   // namespace f4m_1400b7490

// @f4 0x1400b8170
// ExtraTeleport::~ExtraTeleport   extradataobjects.cpp:873
namespace f4m_1400b8170 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void DoorTeleportData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraTeleport : public BSExtraData
{
public:
    virtual ~ExtraTeleport();

    DoorTeleportData* teleportData;
};

ExtraTeleport::~ExtraTeleport()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        DoorTeleportData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8170

// @f4 0x1400b8270
// ExtraMapMarker::~ExtraMapMarker   extradataobjects.cpp:901
namespace f4m_1400b8270 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void MapMarkerData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraMapMarker : public BSExtraData
{
public:
    virtual ~ExtraMapMarker();

    DoorTeleportData* teleportData;
};

ExtraMapMarker::~ExtraMapMarker()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        MapMarkerData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8270

// @f4 0x1400b8f70
// ExtraRagDollData::~ExtraRagDollData   extradataobjects.cpp:1410
namespace f4m_1400b8f70 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void RagDollData_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraRagDollData : public BSExtraData
{
public:
    virtual ~ExtraRagDollData();

    DoorTeleportData* teleportData;
};

ExtraRagDollData::~ExtraRagDollData()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        RagDollData_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400b8f70

// @f4 0x1400b9110
// ExtraUsedMarkers::ExtraUsedMarkers   extradataobjects.cpp:1463
namespace f4m_1400b9110 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraUsedMarkers : BSExtraData { Arr arr; ExtraUsedMarkers(); virtual ~ExtraUsedMarkers(); };
ExtraUsedMarkers::ExtraUsedMarkers() : BSExtraData(0x12) {}
}   // namespace f4m_1400b9110

// @f4 0x1400b91c0
// ExtraUsedMarkers::SetMarkerUsed   extradataobjects.cpp:1520
namespace f4m_1400b91c0 {
// Marks or clears an actor's use of one furniture marker of the owning reference.

extern __declspec(thread) uint32_t etMemContextS; // current allocation context of this thread

// src: PC_PDB_2019 (class name)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    // Handles are returned through a hidden pointer, as in the game's calls.
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (symbol map)
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (class name)
class Actor : public TESObjectREFR {
};

// src: PC_PDB_2019 (class name)
struct MarkerUsedData {
    BSPointerHandle<Actor> hActor;  // src: reasoned name
    uint32_t uiMarkerIndex;         // src: reasoned name
    float fTimeStamp;               // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t move = tail < count ? tail : count;
        MoveItems(this->data, index, size - move, move, sizeof(T));
        size -= count;
    }

    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            ConstructItems(index, 1, a1, a2, a3);
        }
        return index;
    }

private:
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 a1, A2 a2, A3 a3);
};

// Sets the thread's allocation context for the lifetime of the scope.
struct MemoryContextScope {
    MemoryContextScope(uint32_t uiContext) : uiSaved(etMemContextS) { etMemContextS = uiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint32_t unk10;
};

// src: PC_PDB_2019 (class name)
class ExtraUsedMarkers : public BSExtraData {
public:
    void SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> UsedMarkerArray;
};

// src: PC_PDB_2019 0x1400b91c0
void ExtraUsedMarkers::SetMarkerUsed(unsigned int auiMarkerIndex, Actor& arActor, bool abVal)
{
    MemoryContextScope scope(0x5e);

    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < UsedMarkerArray.size; ++i) {
        MarkerUsedData& data = UsedMarkerArray[i];
        if (auiMarkerIndex == data.uiMarkerIndex && arActor.GetHandle().handle.handle == data.hActor.handle.handle) {
            if (!abVal) {
                UsedMarkerArray.RemoveFast(i);
            }
            bFound = true;
        }
    }

    if (!bFound && abVal) {
        UsedMarkerArray.Add(auiMarkerIndex, &arActor, 0.0f);
    }
}
}   // namespace f4m_1400b91c0

// @f4 0x1400b93b0
// ExtraReservedMarkers::ExtraReservedMarkers   extradataobjects.cpp:1546
namespace f4m_1400b93b0 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReservedMarkers : BSExtraData { Arr arr; ExtraReservedMarkers(); virtual ~ExtraReservedMarkers(); };
ExtraReservedMarkers::ExtraReservedMarkers() : BSExtraData(0x7e) {}
}   // namespace f4m_1400b93b0

// @f4 0x1400b9450
// ExtraReservedMarkers::SetMarkerReserved   extradataobjects.cpp:1596
namespace f4m_1400b9450 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const Handle& aRhs)
    {
        this->uiHandle = aRhs.uiHandle;
        return *this;
    }
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};

// The empty handle (placeholder name: not in the symbols; its type as the untyped base is reasoned from the copy
// the conditional makes of the returned handle).
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_hNull;
// The current game time in hours, and the two reservation lengths (placeholder names).
extern float AITimer_fTimer;
extern float DAT_142c5443c;
extern float DAT_14371bc18;

// Files the allocations made while it lives under one memory context (reasoned name: the type is not in the symbols).
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The engine's array template, cut down to what this function uses (iterator and begin/end are reasoned names).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }

    // BSTArray::Add<unsigned int, Actor*, float> (symbols): grows the array by one and builds the item in place.
    template <class A1, class A2, class A3>
    uint32_t Add(A1 a1, A2 a2, A3 a3)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
        return uiIndex;
    }
};

// One reserved marker: who holds it and until when.  src: PC_PDB_2019 (names of the type and constructor)
struct MarkerUsedData {
    MarkerUsedData(unsigned int auiMarkerIndex, Actor* apActor, float afTime)
        : hActor(apActor ? apActor->GetActorHandle() : BSUntypedPointerHandle_hNull), uiMarkerIndex(auiMarkerIndex), fReservedUntil(-FLT_MAX)
    {
        fReservedUntil = AITimer_fTimer + afTime;
    }
    // Gives the marker to a new holder (reasoned name).
    void Set(Actor* apActor, float afTime)
    {
        hActor = apActor ? apActor->GetActorHandle() : BSUntypedPointerHandle_hNull;
        fReservedUntil = AITimer_fTimer + afTime;
    }

    BSPointerHandle<Actor> hActor;      // 0x0 (field names are guesses)
    unsigned int uiMarkerIndex;         // 0x4
    float fReservedUntil;               // 0x8
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;                 // 0x08
    uint8_t ucType;                     // 0x10 (guess)
};

class ExtraReservedMarkers : public BSExtraData {
public:
    void SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal);

    BSTArray<MarkerUsedData, BSTArrayHeapAllocator> ReservedMarkerArray;   // 0x18
};

// src: PC_PDB_2019 0x1400b9450
void ExtraReservedMarkers::SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abVal)
{
    MemoryContextScope kContext(94);
    // abVal picks the longer or the shorter reservation (the meaning of the two lengths is a guess).
    float fTime = abVal ? DAT_142c5443c : DAT_14371bc18;
    bool bFound = false;
    for (MarkerUsedData& kData : ReservedMarkerArray) {
        if (auiMarkerIndex == kData.uiMarkerIndex) {
            kData.Set(apActor, fTime);
            bFound = true;
            break;
        }
    }
    if (!bFound) {
        BSTArray<MarkerUsedData, BSTArrayHeapAllocator>& kArray = ReservedMarkerArray;
        kArray.Add(auiMarkerIndex, apActor, fTime);
    }
}
}   // namespace f4m_1400b9450

// @f4 0x1400b9930
// ExtraRunOncePacks::AddRunOncePack   extradataobjects.cpp:1648
namespace f4m_1400b9930 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int etMemContextS;

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool zeroed);

struct ListEntry {
    void* key;
    bool flag;
};

struct ListNode {
    ListEntry* item;
    ListNode* next;

    ListNode(ListEntry* first)
    {
        item = first;
        next = 0;
    }
};

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

struct EntryOwner {
    char pad_00[0x18];
    ListNode* entries;
};

struct AllocationTagScope {
    int previous;
    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

static void* AllocateNode()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, 16, 0, false);
}

void ExtraRunOncePacks_AddRunOncePack(EntryOwner* owner, void* key, bool flag)
{
    AllocationTagScope scope(0x5e);

    ListEntry* entry = 0;
    for (ListNode* node = owner->entries; node; node = node->next) {
        entry = node->item;
        if (!entry)
            break;
        if (entry->key == key)
            goto done;
    }

    entry = static_cast<ListEntry*>(AllocateNode());
    ListNode* head = owner->entries;
    if (entry) {
        if (head->item) {
            void* memory = AllocateNode();
            ListNode* node = memory ? new (memory) ListNode(head->item) : 0;
            node->next = head->next;
            head->next = node;
            head->item = entry;
        } else {
            head->item = entry;
        }
    }
done:
    entry->key = key;
    entry->flag = flag;
}






}   // namespace f4m_1400b9930

// @f4 0x1400ba060
// ExtraLinkedRef::SetLinkedRef   extradataobjects.cpp:1849
namespace f4m_1400ba060 {
class BGSKeyword;

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size; }
};

// src: PC_PDB_2019 (BSExtraData: 0x18 bytes)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;          // 0x08
    char cData10[0x18 - 0x10];
};

extern BGSKeyword* DAT_1458df790;   // a default keyword whose links are saved by form id
extern BGSKeyword* DAT_1458df6b0;   // a second one

// src: PC_PDB_2019 (ExtraLinkedRef: the linked references by keyword; the flag at 0x38 is reasoned)
class ExtraLinkedRef : public BSExtraData
{
public:
    // One link: its keyword and the reference (or, before it is resolved, the reference's form id).
    struct LinkedRef
    {
        explicit LinkedRef(BGSKeyword* apKeyword) : pKeyword(apKeyword) {}

        BGSKeyword* pKeyword;   // 0x0
        TESObjectREFR* pRef;    // 0x8
    };

    void SetLinkedRef(BGSKeyword* apKeyword, TESObjectREFR* apRef, bool abKeepPointer);

    BSTSmallArray<LinkedRef, 1> kLinkedRefs;   // 0x18
    bool bStoreFormIDs;                        // 0x38
};

// Sets the reference linked by the keyword, adding the link if there is none; unless asked to keep the pointer, a link
// that is stored by form id keeps the reference's form id.
// src: PC_PDB_2019 0x1400ba060
void ExtraLinkedRef::SetLinkedRef(BGSKeyword* apKeyword, TESObjectREFR* apRef, bool abKeepPointer)
{
    if (!abKeepPointer)
    {
        bool bByFormID = bStoreFormIDs;
        if (!bByFormID)
        {
            BGSKeyword* const pFirst = DAT_1458df790;
            BGSKeyword* const pSecond = DAT_1458df6b0;
            bByFormID = (pFirst && apKeyword == pFirst) || (pSecond && apKeyword == pSecond);
        }
        if (bByFormID)
            apRef = reinterpret_cast<TESObjectREFR*>(static_cast<unsigned __int64>(apRef ? apRef->iFormID : 0));
    }
    LinkedRef* pLink = 0;
    for (LinkedRef* pIt = kLinkedRefs.begin(), *pEnd = kLinkedRefs.end(); pIt != pEnd; ++pIt)
    {
        if (pIt->pKeyword == apKeyword)
        {
            pLink = pIt;
            break;
        }
    }
    if (!pLink)
    {
        BSTSmallArray<LinkedRef, 1>& rLinkedRefs = kLinkedRefs;   // Q14: the append goes through a reference to the array, which orders the functor set-up as in the game
        const unsigned int uiCapacity = rLinkedRefs.uiAllocSize;
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<sizeof(LinkedRef)> > kAllocFunctor(&rLinkedRefs);
        const unsigned int uiIndex = rLinkedRefs.AddUninitialized(kAllocFunctor, uiCapacity, sizeof(LinkedRef));
        if (uiIndex == static_cast<unsigned int>(-1))
            return;
        pLink = new (&static_cast<LinkedRef*>(kLinkedRefs.QBuffer())[uiIndex]) LinkedRef(apKeyword);
        if (!pLink)
            return;
    }
    pLink->pRef = apRef;
}
}   // namespace f4m_1400ba060

// @f4 0x1400ba510
// ExtraLinkedRefChildren::ExtraLinkedRefChildren   extradataobjects.cpp:1753
namespace f4m_1400ba510 {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// The block of a small array that starts in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmallArrayHeapAllocator {
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    uint8_t local[0x14];
};

// The references linked to this one.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraLinkedRefChildren : public BSExtraData {
public:
    ExtraLinkedRefChildren();
    ~ExtraLinkedRefChildren();

    // BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
    static void BSTArrayBase_ctor(void* array);

    BSTSmallArrayHeapAllocator allocator;
    uint32_t size;
};

// src: modding community (Buffout 4 PDB)
ExtraLinkedRefChildren::ExtraLinkedRefChildren() : BSExtraData(0x51)
{
    BSTArrayBase_ctor(&size);
}
}   // namespace f4m_1400ba510

// @f4 0x1400ba550
// ExtraLinkedRefChildren::~ExtraLinkedRefChildren   extradataobjects.cpp:1759
namespace f4m_1400ba550 {
// The block of a BSTSmallArray while its elements are stored in the object itself.
const uint32_t kBlockIsInline = 0x80000000;

// The destructor of BSTArrayBase is not declared in the image, so it is called by placeholder
// as a free function taking the object pointer.
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

// The heap block of a BSTSmallArray.  The elements live in the object while uiFlags has the
// inline bit, and on the heap otherwise.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiFlags;
    union {
        void* data;
        uint64_t inlineBlock[2];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;

    ~BSTSmallArray()
    {
        void* block = (allocator.uiFlags & kBlockIsInline) ? (void*)allocator.inlineBlock : allocator.data;
        if (block) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint32_t type;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    struct LinkedRefChild {
        void* object;
        void* reference;
    };

    virtual ~ExtraLinkedRefChildren();

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// src: PC_PDB_2019 0x1400ba550
ExtraLinkedRefChildren::~ExtraLinkedRefChildren()
{
}
}   // namespace f4m_1400ba550

// @f4 0x1400ba710
// ExtraPowerLinks::LoadGame   extradataobjects.cpp:7283
namespace f4m_1400ba710 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400ba710Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the allocator's growth.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400ba710 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A BSTArray<ExtraPowerLinks::Element>.  src: f4decomp_symbols.json (Array_1400dd5d0::Resize)
template <class T>
class Unknown1400ba710Array {
public:
    T* Data() { return static_cast<T*>(allocator.data); }

    T* begin()
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    T* end()
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void Add(const T& item)
    {
        Unknown1400ba710Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraPowerLinks : public BSExtraData {
public:
    // src: PC_PDB_2019 ExtraPowerLinks::Element
    struct Element {
        Element(uint32_t auiFormID, uint32_t auiLinkType) : FormID(auiFormID), LinkType(auiLinkType) {}
        Element(const Element& arElement) : FormID(arElement.FormID), LinkType(arElement.LinkType) {}

        uint32_t FormID;
        uint32_t LinkType;
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown1400ba710Array<Element> PowerLinksA;
};

// The element array of ExtraPowerLinks.  src: f4decomp_symbols.json (Array_1400dd5d0::Resize)
class Array_1400dd5d0 : public Unknown1400ba710Array<ExtraPowerLinks::Element> {
public:
    bool Resize(uint32_t auiSize);
};

// A BSTArray<unsigned int> on the stack.
class Unknown1400ba710FormIDArray {
public:
    Unknown1400ba710FormIDArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown1400ba710FormIDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    uint32_t* Data() { return static_cast<uint32_t*>(allocator.data); }
    uint32_t& operator[](uint32_t index) { return Data()[index]; }

    uint32_t* begin()
    {
        uint32_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    uint32_t* end()
    {
        uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != base.size && auiSize > allocator.capacity) {
            bool bResult;
            if (allocator.capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(&allocator, auiSize, sizeof(uint32_t));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(&allocator, auiSize, base.size, 0, 0, sizeof(uint32_t));
            }
            if (!bResult) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the power links from a save game; saves older than version 63 hold only form IDs.  src: PC_PDB_2019 0x1400ba710
void ExtraPowerLinks::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 63) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        static_cast<Array_1400dd5d0&>(PowerLinksA).Resize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            Element& element = PowerLinksA.Data()[i];
            apLoadGameBuffer->LoadFormID(element.FormID);
            apLoadGameBuffer->LoadDataEndian(&element.LinkType, 4, 4);
        }
    } else {
        Unknown1400ba710FormIDArray formIDA;
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        formIDA.SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(formIDA[i]);
        }
        for (auto& formID : formIDA) {
            if (formID) {
                PowerLinksA.Add(Element(formID, 0));
            }
        }
    }
}
}   // namespace f4m_1400ba710

// @f4 0x1400baaf0
// ExtraActivateRef::Copy   extradataobjects.cpp:2197
namespace f4m_1400baaf0 {
extern __declspec(thread) uint32_t etMemContextS;

class TESObjectREFR;

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) {
        etMemContextS = auiContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

struct REF_ACTIVATE_DATA {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;

    REF_ACTIVATE_DATA() : fActivateDelay(0.0f) {
        hActivateRef.iBits = 0;
    }

    void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
};

void FreeActivateList(BSSimpleList<REF_ACTIVATE_DATA*>* apList);

static inline bool IsActivateListEmpty(const BSSimpleList<REF_ACTIVATE_DATA*>* apList) {
    return !apList->m_pkNext && !apList->m_item;
}

static inline void AddHeadActivateList(BSSimpleList<REF_ACTIVATE_DATA*>& arList, REF_ACTIVATE_DATA* const& arItem) {
    // Q14: Pointer order check against null preserves the post-assignment null test emitted by the game.
    if (arItem > static_cast<REF_ACTIVATE_DATA*>(0)) {
        if (!arList.m_item) {
            arList.m_item = arItem;
        } else {
            BSSimpleList<REF_ACTIVATE_DATA*>* pNew = static_cast<BSSimpleList<REF_ACTIVATE_DATA*>*>(
                MemoryManager::Instance().Allocate(sizeof(BSSimpleList<REF_ACTIVATE_DATA*>), 0, false));
            if (pNew) {
                pNew->m_item = arList.m_item;
                pNew->m_pkNext = 0;
            } else {
                pNew = 0;
            }
            pNew->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNew;
            arList.m_item = arItem;
        }
    }
}

class ExtraActivateRef : public BSExtraData {
public:
    void Copy(BSExtraData* apCopy);

    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;
};

// src: PC_PDB_2019 0x1400baaf0
void ExtraActivateRef::Copy(BSExtraData* apCopy) {
    AutoMemContext kMemContext(0x5e);

    if (cEtype == apCopy->cEtype) {
        ExtraActivateRef* pCopy = static_cast<ExtraActivateRef*>(apCopy);
        FreeActivateList(&ParentList);

        BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &pCopy->ParentList;
        while (pNode && !IsActivateListEmpty(pNode)) {
            REF_ACTIVATE_DATA* pSrc = pNode->m_item;
            pNode = pNode->m_pkNext;
            REF_ACTIVATE_DATA* pNew = new REF_ACTIVATE_DATA();
            *pNew = *pSrc;
            AddHeadActivateList(ParentList, pNew);
        }

        cActivateFlags = pCopy->cActivateFlags;
    }
}
}   // namespace f4m_1400baaf0

// @f4 0x1400bb300
// ExtraReflectorRefs::InitItem   extradataobjects.cpp:2222
namespace f4m_1400bb300 {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return GetData()[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

class TESFile;
class TESObjectREFR;

// src: PC_PDB_2019 (class layout)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    TESFile** SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList
{
public:
    void SetReflectsRef(BSPointerHandle<TESObjectREFR> ahRef, bool abReflects);
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (class layout); the base class data between 0x20 and 0x100 is not used here.
class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;   // meaning unknown (base class data)
    uint64_t uiUnknown28;   // meaning unknown (base class data)
    uint64_t uiUnknown30;   // meaning unknown (base class data)
    uint64_t uiUnknown38;   // meaning unknown (base class data)
    uint64_t uiUnknown40;   // meaning unknown (base class data)
    uint64_t uiUnknown48;   // meaning unknown (base class data)
    uint64_t uiUnknown50;   // meaning unknown (base class data)
    uint64_t uiUnknown58;   // meaning unknown (base class data)
    uint64_t uiUnknown60;   // meaning unknown (base class data)
    uint64_t uiUnknown68;   // meaning unknown (base class data)
    uint64_t uiUnknown70;   // meaning unknown (base class data)
    uint64_t uiUnknown78;   // meaning unknown (base class data)
    uint64_t uiUnknown80;   // meaning unknown (base class data)
    uint64_t uiUnknown88;   // meaning unknown (base class data)
    uint64_t uiUnknown90;   // meaning unknown (base class data)
    uint64_t uiUnknown98;   // meaning unknown (base class data)
    uint64_t uiUnknownA0;   // meaning unknown (base class data)
    uint64_t uiUnknownA8;   // meaning unknown (base class data)
    uint64_t uiUnknownB0;   // meaning unknown (base class data)
    void* pParentCell;      // 0xB8
    uint64_t uiDataC0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;      // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;      // OBJ_REFR data, meaning unknown
    void* pLoadedData;      // 0xF0 LOADED_REF_DATA*
    void* pInventoryList;   // 0xF8 BGSInventoryList*
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};

bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);  // TESObjectREFR::GetPersistFlagValue (not bound in the symbol map)

// src: PC_PDB_2019 (class layout)
class ExtraReflectorRefs : public BSExtraData
{
public:
    void InitItem(TESForm* apOwner);

    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RefList;
};

// src: PC_PDB_2019 0x1400bb300
void ExtraReflectorRefs::InitItem(TESForm* apOwner)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(94), false, 0, 0);
    for (unsigned int i = 0; i < RefList.size; ++i)
    {
        unsigned int uitempint = RefList[i].uiHandle;
        TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
        TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
        if (pRef && TESObjectREFR_GetRefPersists(pRef))
        {
            pRef->spExtraList->SetReflectsRef(static_cast<TESObjectREFR*>(apOwner)->GetHandle(), true);
            RefList[i] = pRef->GetHandle();
        }
        else
        {
            RefList.Remove(i, 1);
            --i;
        }
    }
}
}   // namespace f4m_1400bb300

// @f4 0x1400bb700
// ExtraReflectorRefs::AddReference   extradataobjects.cpp:2495
namespace f4m_1400bb700 {
// src: PC_PDB_2019 0x1400bb700
// ExtraReflectorRefs::AddReference: adds the reference's handle to the reflector list unless it is already there
// (allocations made meanwhile are tagged with memory context 0x5e).

extern __declspec(thread) int etMemContextS;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(int aiContext) : iOldContext(etMemContextS) { etMemContextS = aiContext; }
    ~BSAutoMemContext() { etMemContextS = iOldContext; }

    int iOldContext;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiHandle == arOther.kHandle.uiHandle; }

    U kHandle;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arItem);

    int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        int iIndex = -1;
        for (unsigned int i = auiStart; i < size && iIndex == -1; ++i)
        {
            if (((T*)this->data)[i] == arItem)
                iIndex = i;
        }
        return iIndex;
    }
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class ExtraReflectorRefs
{
public:
    void AddReference(TESObjectREFR* apRef);

    char pad00[0x18];
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator> RefList;
};

void ExtraReflectorRefs::AddReference(TESObjectREFR* apRef)
{
    BSAutoMemContext kContext(0x5e);
    if (apRef)
    {
        if (RefList.Find(apRef->GetHandle()) == -1)
            RefList.Add(apRef->GetHandle());
    }
}
}   // namespace f4m_1400bb700

// @f4 0x1400bcae0
// ExtraSavedAnimation::~ExtraSavedAnimation   extradataobjects.cpp:2911
namespace f4m_1400bcae0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
inline void Free(void* p) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); DAT_1438cc980.Deallocate(p, false); }
struct Holder { void* p; ~Holder() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedAnimation : BSExtraData { Holder data; virtual ~ExtraSavedAnimation(); };
// src: RTTI
ExtraSavedAnimation::~ExtraSavedAnimation() {}
}   // namespace f4m_1400bcae0

// @f4 0x1400bcbe0
// ExtraSavedHavokData::~ExtraSavedHavokData   extradataobjects.cpp:2926
namespace f4m_1400bcbe0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
inline void Free(void* p) { if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); DAT_1438cc980.Deallocate(p, false); }
struct Holder { void* p; ~Holder() { Free(p); p = 0; } };
// src: RTTI
struct BSExtraData { virtual ~BSExtraData() {} BSExtraData* next; unsigned short flags; unsigned char type; };
// src: RTTI
struct ExtraSavedHavokData : BSExtraData { Holder data; virtual ~ExtraSavedHavokData(); };
// src: RTTI
ExtraSavedHavokData::~ExtraSavedHavokData() {}
}   // namespace f4m_1400bcbe0

// @f4 0x1400bccb0
// ExtraFriendHits::ExtraFriendHits   extradataobjects.cpp:2937
namespace f4m_1400bccb0 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraFriendHits : BSExtraData { Arr arr; ExtraFriendHits(); virtual ~ExtraFriendHits(); };
ExtraFriendHits::ExtraFriendHits() : BSExtraData(0x44) {}
}   // namespace f4m_1400bccb0

// @f4 0x1400bcd00
// ExtraFriendHits::AddHit   extradataobjects.cpp:2941
namespace f4m_1400bcd00 {
// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Current game time stamp (bss, runtime-initialized).
extern float AITimer_fTimer;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

struct AITimeStamp {
    float fTime;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* p = &static_cast<T*>(this->data)[index];
            if (p) {
                *p = item;
            }
        }
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint32_t uiType;
};

class ExtraFriendHits : public BSExtraData {
public:
    void RemoveOldHits();
    void AddHit();

    BSTArray<AITimeStamp, BSTArrayHeapAllocator> Hits;
};

// src: PC_PDB_2019 0x1400bcd00
void ExtraFriendHits::AddHit() {
    ScopedMemoryContext kContext(0x5e);
    RemoveOldHits();
    float fNow = AITimer_fTimer;
    int iCount = Hits.GetSize();
    if (iCount > 0) {
        AITimeStamp frecentHitTimeStamp = Hits[iCount - 1];
        if (!(fNow - frecentHitTimeStamp.fTime >= 0.5f)) {
            return;
        }
    }
    AITimeStamp ftimeStamp;
    ftimeStamp.fTime = fNow;
    Hits.push_back(ftimeStamp);
}
}   // namespace f4m_1400bcd00

// @f4 0x1400bd490
// ExtraFactionChanges::~ExtraFactionChanges   extradataobjects.cpp:3127
namespace f4m_1400bd490 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI (class name; its destructor is inline and empty)
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint8_t pad08[0x18];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class ExtraFactionChanges : public BSExtraData {
public:
    ~ExtraFactionChanges();
    HeapArray unk20;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x1400bd490
ExtraFactionChanges::~ExtraFactionChanges()
{
}
}   // namespace f4m_1400bd490

// @f4 0x1400bd540
// ExtraFactionChanges::AddToFaction   extradataobjects.cpp:3160
namespace f4m_1400bd540 {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

class TESFaction;

struct FACTION_RANK {
    bool operator==(const TESFaction* apFaction) const { return faction == apFaction; }

    TESFaction* faction;
    char rank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data);
    }

    T* end()
    {
        if (!this->size)
            return 0;
        return static_cast<T*>(this->data) + this->size;
    }

    template <class A1, class A2>
    uint32_t Add(A1, A2);
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionChangesA;
    TESFaction* pCrimeFaction;

    void AddToFaction(TESFaction* apFaction, int aiRank);
};

// src: PC_PDB_2019 0x1400bd540
void ExtraFactionChanges::AddToFaction(TESFaction* apFaction, int aiRank)
{
    AutoMemContext memContext(0x5E);
    FACTION_RANK* it = FactionChangesA.begin();
    FACTION_RANK* end = FactionChangesA.end();
    bool bFound = false;
    for (; it != end; ++it) {
        bFound = *it == apFaction;
        if (bFound)
            break;
    }
    if (bFound)
        it->rank = static_cast<char>(aiRank);
    else
        FactionChangesA.Add<TESFaction*, char>(apFaction, static_cast<char>(aiRank));
}
}   // namespace f4m_1400bd540

// @f4 0x1400bd740
// ExtraFactionChanges::ExpelFromAllFactions   extradataobjects.cpp:3206
namespace f4m_1400bd740 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        HeapArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    char formState[24];
};
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    char cType[8];
};
class ExtraFactionChanges : public BSExtraData {
public:
    bool bRemoveCrimeFaction;
    BSTArray<FACTION_RANK> FactionChangesA;
    TESFaction* pCrimeFaction;

    __forceinline void SetFactionRankImpl(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        bool found = false;
        for (FACTION_RANK& entry : FactionChangesA) {
            found = (entry.pFaction == apFaction);
            if (found) {
                entry.cRank = acRank;
                break;
            }
        }
        if (!found)
            FactionChangesA.Add(FACTION_RANK(apFaction, acRank));
    }
    __forceinline void SetFactionRank(TESFaction* apFaction, char acRank) {
        MemoryContextScope context(0x5e);
        if (apFaction)
            SetFactionRankImpl(apFaction, acRank);
    }
    void ExpelFromAllFactions(TESActorBase* apActorBase);
};

// src: PC_PDB_2019 0x1400bd740
void ExtraFactionChanges::ExpelFromAllFactions(TESActorBase* apActorBase)
{
    MemoryContextScope context(0x5e);
    for (FACTION_RANK& rank : apActorBase->FactionsA)
        SetFactionRank(rank.pFaction, -1);
    for (FACTION_RANK& rank : FactionChangesA)
        rank.cRank = -1;
}
}   // namespace f4m_1400bd740

// @f4 0x1400be100
// ExtraGuardedRefData::ExtraGuardedRefData   extradataobjects.cpp:687
namespace f4m_1400be100 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraGuardedRefData : BSExtraData { Arr arr; ExtraGuardedRefData(); virtual ~ExtraGuardedRefData(); };
ExtraGuardedRefData::ExtraGuardedRefData() : BSExtraData(0x78) {}
}   // namespace f4m_1400be100

// @f4 0x1400be7d0
// ExtraSayTopicInfoOnceADay::~ExtraSayTopicInfoOnceADay   extradataobjects.cpp:3355
namespace f4m_1400be7d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct SayOnceTopicInfos;

void BSSimpleList_dtor(BSSimpleList<SayOnceTopicInfos*>* pList);

inline void DeleteNode(BSSimpleList<SayOnceTopicInfos*>* pNode)
{
    if (pNode)
    {
        BSSimpleList_dtor(pNode);
        MemoryManager::GetSingleton().Deallocate(pNode, false);
    }
}

inline void RemoveHead(BSSimpleList<SayOnceTopicInfos*>* pList)
{
    BSSimpleList<SayOnceTopicInfos*>* pNext = pList->m_pkNext;
    if (pNext)
    {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        DeleteNode(pNext);
    }
    else
    {
        pList->m_item = 0;
    }
}

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraSayTopicInfoOnceADay : public BSExtraData
{
public:
    virtual ~ExtraSayTopicInfoOnceADay();

    BSSimpleList<SayOnceTopicInfos*>* pListofSaidOnceTopicInfos;
};

// src: PC_PDB_2019 0x1400be7d0
ExtraSayTopicInfoOnceADay::~ExtraSayTopicInfoOnceADay()
{
    BSSimpleList<SayOnceTopicInfos*>* pList = pListofSaidOnceTopicInfos;
    while (pList && pList->m_item)
    {
        SayOnceTopicInfos* pInfo = pList->m_item;
        RemoveHead(pList);
        MemoryManager::GetSingleton().Deallocate(pInfo, false);
    }

    DeleteNode(pListofSaidOnceTopicInfos);
}
}   // namespace f4m_1400be7d0

// @f4 0x1400be9d0
// ExtraSayToTopicInfo::~ExtraSayToTopicInfo   extradataobjects.cpp:3381
namespace f4m_1400be9d0 {
class TESTopic;
class DialogueItem;
class BGSDialogueBranch;
class BGSSoundOutput;
class BGSSoundCategory;
class NiControllerSequence;
class LipSynchAnim;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push (0x1400dabd0) does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits one turn of the release queue.
        void Release(LipEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 1);
            }
        }

        uint8_t pad0[0x2600];
        EntryBucketQueue<LipEntry, 2> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<LipSynchAnimDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<LipSynchAnimDB::DBTraits>* DAT_1458d0790;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return DAT_1458d0790;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

// Handle of a playing sound. The type and its 8-byte size are from PC_PDB_2019 (ExtraSayToTopicInfo::SoundHandle);
// the field names are reasoned.
class BSSoundHandle
{
public:
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// Base of every piece of extra data attached to a reference. // src: RTTI (??_7BSExtraData@@6B@)
// Its 0x18-byte size follows from ExtraSayToTopicInfo's first field; the field names are reasoned.
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The topic a reference is saying, with its voice and lip-sync state. // src: PC_PDB_2019
class ExtraSayToTopicInfo : public BSExtraData
{
public:
    virtual ~ExtraSayToTopicInfo();

    TESTopic* pTopic;
    DialogueItem* pItem;
    BGSDialogueBranch* pExclusiveBranch;
    BSSoundHandle SoundHandle;
    const BGSSoundOutput* pSoundOutput;
    const BGSSoundCategory* pCategory;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    bool bVoicePaused;
    bool bVoiceDone;
    unsigned int SoundID;
    NiControllerSequence* pTalkingSequence;
    BSResource::RHandleType<BSResource::LipEntry, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hLipFile;
};

// src: PC_PDB_2019 0x1400be9d0
ExtraSayToTopicInfo::~ExtraSayToTopicInfo()
{
    pItem = nullptr;
}
}   // namespace f4m_1400be9d0

// @f4 0x1400beef0
// BGSRefAliasInstanceData::LoadGame   extradataobjects.cpp:3785
namespace f4m_1400beef0 {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1400beef0ContextScope {
    explicit Unknown1400beef0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1400beef0ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The base of every form.  src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESPackage;

// A BSTArray<TESPackage*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BGSRefAliasInstanceData::pInstancedPackagesA
class Unknown1400beef0PackageArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An alias of a quest.  src: PC_PDB_2019 BGSBaseAlias
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
};

// An alias of a quest that points at a reference.  src: PC_PDB_2019 BGSRefAlias
class BGSRefAlias : public BGSBaseAlias {
public:
    // The packages this alias gives the reference.  src: PC_PDB_2019 0x1400dac50 (BGSRefAlias::QAliasPackageArray)
    const Unknown1400beef0PackageArray* BGSRefAlias_QAliasPackageArray() const;
};

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public TESForm {
public:
    BGSBaseAlias* GetAlias(uint32_t auiID) const;
};

// The quest alias a reference fills, and the packages it gets from it.  src: PC_PDB_2019 BGSRefAliasInstanceData
class BGSRefAliasInstanceData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const Unknown1400beef0PackageArray* pInstancedPackagesA;
};

// Reads the quest and the alias id from a save game and looks the alias and its packages up again.
// src: PC_PDB_2019 0x1400beef0
void BGSRefAliasInstanceData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Unknown1400beef0ContextScope scope(0x5e);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    uint32_t iid = 0;
    apLoadGameBuffer->LoadDataEndian(&iid, sizeof(iid), sizeof(iid));
    if (pQuest) {
        pAlias = static_cast<const BGSRefAlias*>(pQuest->GetAlias(iid));
    }
    if (pAlias) {
        pInstancedPackagesA = pAlias->BGSRefAlias_QAliasPackageArray();
    }
}
}   // namespace f4m_1400beef0

// @f4 0x1400bf040
// ExtraAliasInstanceArray::ExtraAliasInstanceArray   extradataobjects.cpp:3591
namespace f4m_1400bf040 {
class BSExtraData
{
public:
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
    virtual ~BSExtraData();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AliasInstanceArray : ConstructedHeapAllocator, ConstructedArrayBase {};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
class ExtraAliasInstanceArray : public BSExtraData
{
    AliasInstanceArray pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
public:
    ExtraAliasInstanceArray();
    virtual ~ExtraAliasInstanceArray();
};
// src: PC_PDB_2019 0x1400bf040
ExtraAliasInstanceArray::ExtraAliasInstanceArray() : BSExtraData(0x88), AliasArrayLock(BSReadWriteLock()) {}
}   // namespace f4m_1400bf040

// @f4 0x1400bf120
// ExtraAliasInstanceArray::AddAlias   extradataobjects.cpp:3621
namespace f4m_1400bf120 {
class TESQuest;
class TESPackage;
class BGSRefAlias;

// BSTArrayBase::InsertUninitialized (the header does not declare it yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& arArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    // Where the item goes in the sorted array (the name is a guess).
    template <class SortFunc>
    uint32_t FindSortedIndex(const T& arItem, SortFunc aSortFunc) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        int iLow = 0;
        int iHigh = size;
        if (iHigh == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            --iHigh;
            while (iLow <= iHigh && uiIndex == (uint32_t)-1)
            {
                uint32_t uiMid = iLow + ((iHigh - iLow) >> 1);
                int iResult = aSortFunc(arItem, GetData()[uiMid]);
                if (iResult > 0)
                    iLow = uiMid + 1;
                else if (iResult < 0)
                    iHigh = uiMid - 1;
                else
                    uiIndex = uiMid;
            }
            if (uiIndex == (uint32_t)-1)
                uiIndex = iLow;
        }
        return uiIndex;
    }

    bool Insert(uint32_t auiIndex, const T& arItem)
    {
        if (!InsertUninitialized(auiIndex))
            return false;
        T* pItem = GetData() + auiIndex;
        new (pItem) T(arItem);
        return true;
    }

private:
    bool InsertUninitialized(uint32_t auiIndex)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase_InsertUninitialized(*this, functor, this->data, this->capacity, auiIndex, sizeof(T));
    }
};

// One filled alias: the quest, the alias and its package list (field names are reasoned from the parameters).
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pPackArrayA;
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// Write-lock policy for the engine's scoped lock guard (the name is a guess).
template <class T>
struct BSWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// The base of every extra data entry (the field names are reasoned).
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA);

private:
    static int PrioritySortFunc(const BGSRefAliasInstanceData& arA, const BGSRefAliasInstanceData& arB);

public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bf120
void ExtraAliasInstanceArray::AddAlias(TESQuest* apQuest, const BGSRefAlias* apAlias, const BSTArray<TESPackage*, BSTArrayHeapAllocator>* apPackArrayA)
{
    MemoryContextScope context(94);
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(AliasArrayLock);

        BGSRefAliasInstanceData data;
        data.pQuest = apQuest;
        data.pAlias = apAlias;
        data.pPackArrayA = apPackArrayA;

        BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& rArray = pAliasArrayA;

        uint32_t uiIndex = rArray.FindSortedIndex(data, PrioritySortFunc);
        if (uiIndex != (uint32_t)-1)
        {
            rArray.Insert(uiIndex, data);
        }
    }
}
}   // namespace f4m_1400bf120

// @f4 0x1400bf330
// ExtraAliasInstanceArray::ForEachAlias   extradataobjects.cpp:3650
namespace f4m_1400bf330 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 1
};
}

class BGSRefAlias;

namespace TESObjectREFRDef {
class IAliasFunctor {
public:
    virtual ~IAliasFunctor();
    virtual BSContainer::ForEachResult operator()(BGSRefAlias* apAlias);
};
}

struct BGSRefAliasInstanceData {
    void* pQuest;
    BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data);
        return p;
    }

    T* end()
    {
        T* p = 0;
        if (this->size)
            p = static_cast<T*>(this->data) + this->size;
        return p;
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor);
};

// src: PC_PDB_2019 0x1400bf330
void ExtraAliasInstanceArray::ForEachAlias(TESObjectREFRDef::IAliasFunctor& arkFunctor)
{
    BSAutoReadLock lock(&AliasArrayLock);
    BGSRefAliasInstanceData* it = pAliasArrayA.begin();
    BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (; it != end; ++it) {
        if (it->pAlias && arkFunctor(it->pAlias) != BSContainer::Continue)
            break;
    }
}
}   // namespace f4m_1400bf330

// @f4 0x1400bf3e0
// ExtraAliasInstanceArray::FindCurrentPackage   extradataobjects.cpp:3661
namespace f4m_1400bf3e0 {
class Actor;
class TESQuest;
class BGSRefAlias;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (TESPackage::QualifyAsCurrentPackage)
class TESPackage
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
};

// One alias a reference fills, with the packages the alias gives it (24 bytes; field names assumed).
// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    BSTArray<TESPackage*>* pInstancedPackagesA;
};

// src: PC_PDB_2019 (BSExtraData, 24 bytes)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned int uiType;
};

// src: PC_PDB_2019 (ExtraAliasInstanceArray, 56 bytes: pAliasArrayA at 0x18, AliasArrayLock at 0x30)
class ExtraAliasInstanceArray : public BSExtraData
{
public:
    TESPackage* FindCurrentPackage(Actor* apActor);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;   // 0x18
    BSReadWriteLock AliasArrayLock;                   // 0x30
};

// The first alias package that qualifies as the actor's current package, or null.
// src: PC_PDB_2019 0x1400bf3e0
TESPackage* ExtraAliasInstanceArray::FindCurrentPackage(Actor* apActor)
{
    TESPackage* pPackage = 0;
    BSAutoReadLock kLock(&AliasArrayLock);
    const BSTArray<BGSRefAliasInstanceData>::const_iterator itEnd = pAliasArrayA.end();
    for (BSTArray<BGSRefAliasInstanceData>::const_iterator it = pAliasArrayA.begin(); it != itEnd && !pPackage; ++it)
    {
        if (it->pInstancedPackagesA)
        {
            const BSTArray<TESPackage*>::const_iterator itPackageEnd = it->pInstancedPackagesA->end();
            for (BSTArray<TESPackage*>::const_iterator itPackage = it->pInstancedPackagesA->begin(); itPackage != itPackageEnd && !pPackage; ++itPackage)
            {
                TESPackage* pCandidate = *itPackage;
                if (pCandidate && pCandidate->QualifyAsCurrentPackage(apActor))
                    pPackage = pCandidate;
            }
        }
    }
    return pPackage;
}
}   // namespace f4m_1400bf3e0

// @f4 0x1400bfb40
// ExtraAliasInstanceArray::PrinttoDebugtxtPackageList   extradataobjects.cpp:3760
namespace f4m_1400bfb40 {
// src: modding community (BSTArray<T, Allocator>, reduced to what this function reads)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return !size ? 0 : (T*)this->data; }
    T* end() { return !size ? 0 : (T*)this->data + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;     // 00
    uint32_t uiLock;             // 04
};

// src: PC_PDB_2019 (BSAutoReadLock: holds a read lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESForm; only the editor-ID virtual, slot 58)
class TESForm
{
public:
    virtual void VirtualSlot00();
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
    virtual const char* GetFormEditorID() const throw();
};

class TESQuest : public TESForm
{
};

class TESPackage : public TESForm
{
};

// src: PC_PDB_2019 (BGSBaseAlias; only the alias name)
class BGSRefAlias
{
public:
    virtual ~BGSRefAlias();

    BSFixedString aliasName;     // 08
};

// src: PC_PDB_2019 (BGSRefAliasInstanceData)
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;                                        // 00
    const BGSRefAlias* pAlias;                               // 08
    BSTArray<TESPackage*>* pInstancedPackages;               // 10
};

// src: PC_PDB_2019 (IDebugText: the on-screen debug text sink)
class IDebugText
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void Print(uint32_t auiColumn, uint32_t auiLines, const char* apFormat, ...) throw();
};

// src: PC_PDB_2019 (ExtraAliasInstanceArray; only the parts used here)
class ExtraAliasInstanceArray
{
public:
    void PrinttoDebugtxtPackageList(IDebugText* apDebugText);

    char pad00[0x18];
    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;          // 18
    BSReadWriteLock AliasArrayLock;                          // 30
};

// DAT_142c542e0 and DAT_142c54308.
extern const char DAT_142c542e0[];
extern const char DAT_142c54308[];

// src: PC_PDB_2019 0x1400bfb40 (Shared/ExtraData/ExtraDataObjects.cpp)
// Prints each alias of the reference with the packages it adds.
void ExtraAliasInstanceArray::PrinttoDebugtxtPackageList(IDebugText* apDebugText)
{
    BSAutoReadLock kLock(AliasArrayLock);
    for (BGSRefAliasInstanceData* pData = pAliasArrayA.begin(), *pEnd = pAliasArrayA.end(); pData != pEnd; ++pData)
    {
        const char* pAliasName = pData->pAlias->aliasName.QString();
        apDebugText->Print(0, 1, DAT_142c542e0, pData->pQuest->GetFormEditorID(), pAliasName);
        if (pData->pInstancedPackages)
        {
            for (uint32_t i = 0; i < pData->pInstancedPackages->size; ++i)
            {
                TESPackage* pPackage = (*pData->pInstancedPackages)[i];
                if (pPackage)
                    apDebugText->Print(0, 1, DAT_142c54308, pPackage->GetFormEditorID());
            }
        }
    }
}
}   // namespace f4m_1400bfb40

// @f4 0x1400bfc80
// ExtraAliasInstanceArray::LoadGame   extradataobjects.cpp:3820
namespace f4m_1400bfc80 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        T* operator->() const { return pPtr; }
        iterator& operator++()
        {
            ++pPtr;
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data)); }
    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    bool SetSize(uint32_t auiSize);

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

class TESQuest;
class BGSRefAlias;

struct BGSRefAliasInstanceData
{
    void LoadGame(BGSLoadFormBuffer* apBuffer);

    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraAliasInstanceArray : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<BGSRefAliasInstanceData> pAliasArrayA;  // 0x18
    BSReadWriteLock AliasArrayLock;                  // 0x30
};

// src: PC_PDB_2019 0x1400bfc80
void ExtraAliasInstanceArray::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(AliasArrayLock);

    uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    pAliasArrayA.SetSize(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i)
        pAliasArrayA[i].LoadGame(apLoadGameBuffer);

    // Drop instances whose alias no longer exists.
    BSTArray<BGSRefAliasInstanceData>& aliases = pAliasArrayA;
    BSTArray<BGSRefAliasInstanceData>::iterator it = aliases.begin();
    while (&aliases != 0 && it != aliases.end())
    {
        if (it->pAlias == 0)
            it = aliases.Erase(it);
        else
            ++it;
    }
}
}   // namespace f4m_1400bfc80

// @f4 0x1400bfe00
// ExtraAliasInstanceArray::FinishLoadGame   extradataobjects.cpp:3830
namespace f4m_1400bfe00 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes).
class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;      // meaning reasoned
    volatile uint32_t uiLockCount; // meaning reasoned
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

// src: PC_PDB_2019 (class ExtraDataList, 40 bytes)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // The game's own copy is 0x140023f30.
    bool HasExtra(unsigned char aeType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // The game keeps QBuffer on BSTArrayHeapAllocator (out-of-line copy 0x140011fe0); the shared header lacks it.
    void* QBuffer() { return this->data; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 name guess
};

class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    TESObjectCELL* pParentCell;       // +B8
    OBJ_REFR data;                    // +C0
    LOADED_REF_DATA* pLoadedData;     // +F0
    BGSInventoryList* pInventoryList; // +F8
    BSTSmartPointer<ExtraDataList> spExtraList; // +100
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t usFlags;
};

class TESQuest : public TESForm {
public:
    enum { QUEST_FLAG_ENABLED = 1 }; // name reasoned

    bool IsAliasedRef(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR> ahRef) const;

    uint64_t uiUnknown20; // BGSStoryManagerTreeForm data, meaning unknown
    uint64_t uiUnknown28; // TESFullName (vtable)
    uint64_t uiUnknown30; // TESFullName (name)
    BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<void*, BSTArrayHeapAllocator> pAliasesA;
    uint64_t uiAliasedLocMap88; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap90; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMap98; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA0; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapA8; // pAliasedLocMap (hash map), meaning unknown
    uint64_t uiAliasedLocMapB0; // pAliasedLocMap (hash map), meaning unknown
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    void* pNonDormantLocation;    // BGSLocation*
    void* pQuestCompleteXPGlobal; // TESGlobal*
    void* cSWFFile;               // BSFixedString
    QUEST_DATA data;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();

    // Alias flag bit 22: "can apply data to non-aliased refs" (the editor's name for it; accessor name reasoned).
    enum { FLAG_APPLY_TO_NON_ALIASED_REFS = 0x400000 };

    bool QApplyToNonAliasedRefs() const { return (uiFlags & FLAG_APPLY_TO_NON_ALIASED_REFS) != 0; }

    uint32_t GetID() const { return uiAliasID; }

    uint64_t uiUnknown08;  // AliasName (BSFixedString), unused here
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(BSPointerHandle<TESObjectREFR> ahRef) const;
};

class BGSStoryTeller {
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* DAT_1458d0778;

namespace RadioManager {
void RegisterRadioTransmitter(TESObjectREFR& arRef, uint32_t auiQuestID, TESObjectREFR* apSource);
}

struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<void*, BSTArrayHeapAllocator>* pInstancedPackages;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    void FinishLoadGame(TESObjectREFR* apRef);

    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
};

// src: PC_PDB_2019 0x1400bfe00
void ExtraAliasInstanceArray::FinishLoadGame(TESObjectREFR* apRef)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasArrayLock);
    if (apRef) {
        for (uint32_t i = 0; i < pAliasArrayA.size; ++i) {
            BGSRefAliasInstanceData data = pAliasArrayA[i];
            if ((data.pAlias->QApplyToNonAliasedRefs() || data.pQuest->IsAliasedRef(data.pAlias->GetID(), apRef->GetHandle()))
                && ((data.pQuest->data.usFlags & TESQuest::QUEST_FLAG_ENABLED) || DAT_1458d0778->GetIsQuestStarted(data.pQuest))) {
                if (apRef->spExtraList->HasExtra(100)) {
                    RadioManager::RegisterRadioTransmitter(*apRef, data.pQuest->iFormID, 0);
                }
            } else {
                data.pAlias->RemoveFromRef(apRef->GetHandle());
                --i;
            }
        }
    }
}
}   // namespace f4m_1400bfe00

// @f4 0x1400bff60
// ExtraAliasInstanceArray::SaveGame   extradataobjects.cpp:3812
namespace f4m_1400bff60 {
class TESForm;

class BGSBaseAlias {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t uiAliasID;
};

struct BGSRefAliasInstanceData {
    TESForm* pQuest;
    BGSBaseAlias* pAlias;
    uint64_t unk10;
};

class BSReadWriteLock {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSSaveGameBuffer {
public:
    uint64_t unk00;
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiPosition;

    void SaveVariableSizedValue(uint32_t auiVal);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags = 0);

    template <class T>
    void SaveData(T aVal) {
        uint32_t uiNewPos = uiPosition + static_cast<uint32_t>(sizeof(T));
        if (uiNewPos > uiBufferSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aVal;
        uiPosition = uiNewPos;
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiSwapSize, bool abSwap);

    void SaveData(const void* apData, uint32_t auiSize) {
        if (auiSize == 4)
            SaveData(*reinterpret_cast<const uint32_t*>(apData));
        else
            SaveDataEndian(apData, auiSize, auiSize, false);
    }

protected:
    void ExpandBuffer(uint32_t auiNewSize);
};

struct BGSSaveLoadFormHeader {
    uint64_t unk00;
    uint64_t unk08;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

class BSExtraData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    T* data() { return static_cast<T*>(Allocator::data); }
    const T* data() const { return static_cast<const T*>(Allocator::data); }
    const T& operator[](uint32_t i) const { return data()[i]; }
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    BSReadWriteLock AliasArrayLock;

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x1400bff60
void ExtraAliasInstanceArray::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AliasArrayLock);

    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>* pArray = &pAliasArrayA;
    uint32_t uiCount = pArray ? pAliasArrayA.size() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (uint32_t i = 0; i < uiCount; ++i) {
        const BGSRefAliasInstanceData& data = (*pArray)[i];
        apSaveGameBuffer->SaveFormID(data.pQuest, 0);
        uint32_t uiAliasID = data.pAlias ? data.pAlias->uiAliasID : static_cast<uint32_t>(-1);
        apSaveGameBuffer->SaveData(&uiAliasID, sizeof(uiAliasID));
    }
}
}   // namespace f4m_1400bff60

// @f4 0x1400c0050
// ExtraAliasInstanceArray::HasKeyWord   extradataobjects.cpp:3893
namespace f4m_1400c0050 {
class BGSKeyword;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSRefAlias {
public:
    bool HasKeyword(const BGSKeyword* apKeyword) const;
};

struct BGSRefAliasInstanceData {
    void* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstancedPackages;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return p;
    }

    const T* end() const
    {
        if (!this->size)
            return 0;
        return static_cast<const T*>(this->data) + this->size;
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint64_t unk010;
};

class ExtraAliasInstanceArray : public BSExtraData {
public:
    BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator> pAliasArrayA;
    mutable BSReadWriteLock AliasArrayLock;

    bool HasKeyWord(const BGSKeyword* apKeyword) const;
};

// src: PC_PDB_2019 0x1400c0050
bool ExtraAliasInstanceArray::HasKeyWord(const BGSKeyword* apKeyword) const
{
    BSAutoReadLock lock(&AliasArrayLock);
    bool found = false;
    const BGSRefAliasInstanceData* end = pAliasArrayA.end();
    for (const BGSRefAliasInstanceData* it = pAliasArrayA.begin(); it != end && !found; ++it) {
        if (it->pAlias)
            found = it->pAlias->HasKeyword(apKeyword);
    }
    return found;
}
}   // namespace f4m_1400c0050

// @f4 0x1400c0470
// ExtraPromotedRef::ExtraPromotedRef   extradataobjects.cpp:3966
namespace f4m_1400c0470 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPromotedRef : BSExtraData { Arr arr; ExtraPromotedRef(); virtual ~ExtraPromotedRef(); };
ExtraPromotedRef::ExtraPromotedRef() : BSExtraData(0x8c) {}
}   // namespace f4m_1400c0470

// @f4 0x1400c04c0
// ExtraPromotedRef::IsOwner   extradataobjects.cpp:3982
namespace f4m_1400c04c0 {
extern __declspec(thread) int32_t etMemContextS;
extern BSSpinLock ExtraPromotedRef_Lock;
class TESForm;
struct AllocationScope {
    int32_t previous;
    AllocationScope(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AllocationScope() { etMemContextS = previous; }
};
struct OwnerArray : BSTArrayHeapAllocator, BSTArrayBase {
    int find(TESForm* owner) const {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i) {
            if (static_cast<TESForm**>(data)[i] == owner)
                index = i;
        }
        return index;
    }
};
struct ExtraPromotedRef {
    char extraData[0x18];
    OwnerArray owners;
    bool IsOwner(TESForm* owner) const;
};
// src: PC_PDB_2019 0x1400c04c0
bool ExtraPromotedRef::IsOwner(TESForm* owner) const {
    AllocationScope context(0x5e);
    BSAutoLock<BSSpinLock> lock(ExtraPromotedRef_Lock);
    return owners.find(owner) != -1;
}
}   // namespace f4m_1400c04c0

// @f4 0x1400c0640
// ExtraPromotedRef::RemoveOwner   extradataobjects.cpp:3992
namespace f4m_1400c0640 {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context
extern BSSpinLock ExtraPromotedRef_Lock;                  // guards the shared table

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Switches the thread's memory context for the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// Holds the shared table lock until the scope ends.
struct TableLocker_1400c0640
{
    TableLocker_1400c0640() { BSSpinLock_Lock(&ExtraPromotedRef_Lock, NULL); }
    ~TableLocker_1400c0640()
    {
        uint32_t count = ExtraPromotedRef_Lock.lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            ExtraPromotedRef_Lock.owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ExtraPromotedRef_Lock.lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement((long*)&ExtraPromotedRef_Lock.lockCount);
        }
    }
};

// src: reasoned (a BSTArray of pointers at 0x18)
struct Owner_1400c0640
{
    void ExtraPromotedRef_RemoveOwner(void* item);

    uint8_t               unk00[0x18];
    BSTArrayHeapAllocator allocator; // 0x18
    BSTArrayBase          base;      // 0x28
};

// In memory context 0x5E and under the shared lock, removes the item from the array (the last entry fills its slot).
void Owner_1400c0640::ExtraPromotedRef_RemoveOwner(void* item)
{
    MemoryContextScope    context(0x5E);
    TableLocker_1400c0640 locker;
    uint32_t size = base.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (static_cast<void**>(allocator.data)[i] == item)
            index = i;
    }
    if (index != 0xFFFFFFFF)
    {
        uint32_t tail = size - index - 1;
        uint32_t count = tail < 1 ? tail : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
        --base.size;
    }
}
}   // namespace f4m_1400c0640

// @f4 0x1400c07f0
// ExtraAnimationSequencer::~ExtraAnimationSequencer   extradataobjects.cpp:4016
namespace f4m_1400c07f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void BGSAnimationSequencer_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraAnimationSequencer : public BSExtraData
{
public:
    virtual ~ExtraAnimationSequencer();

    DoorTeleportData* teleportData;
};

ExtraAnimationSequencer::~ExtraAnimationSequencer()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        BGSAnimationSequencer_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400c07f0

// @f4 0x1400c0cd0
// ExtraTextDisplayData::SetTextPair   extradataobjects.cpp:4699
namespace f4m_1400c0cd0 {
class MemoryManager {
public:
    void* Allocate(size_t, unsigned, bool);
    void MemoryManager_UpdateInitState(unsigned*);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class TESForm;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct TextPairFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct TextPair {
    BSFixedString first;
    TESForm* second;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);

class TextPairArray {
public:
    TextPairArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraTextDisplayData {
public:
    void SetTextPair(const BSFixedString& arString, TESForm* apForm);

    char pad00[0x38];
    TextPairArray* pTextPairA;
};

// src: PC_PDB_2019 0x1400c0cd0
void ExtraTextDisplayData::SetTextPair(const BSFixedString& arString, TESForm* apForm)
{
    TextPairArray* array = pTextPairA;
    if (!array) {
        pTextPairA = new TextPairArray;
    } else {
        TextPair* end = 0;
        TextPair* begin = 0;
        if (array->base.size) {
            begin = static_cast<TextPair*>(array->allocator.data);
            end = begin + array->base.size;
        }
        for (TextPair* it = begin; it != end; ++it) {
            if (it->first.data == arString.data) {
                it->second = apForm;
                return;
            }
        }
    }
    TextPair pair;
    pair.first = arString;
    pair.second = apForm;
    array = pTextPairA;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    TextPairFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &array->allocator;
    uint32_t index = base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 16);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        TextPair* slot = &static_cast<TextPair*>(array->allocator.data)[index];
        if (slot) {
            new (&slot->first) BSFixedString(pair.first);
            slot->second = pair.second;
        }
    }
}
}   // namespace f4m_1400c0cd0

// @f4 0x1400c0e80
// ExtraTextDisplayData::LoadGame   extradataobjects.cpp:4798
namespace f4m_1400c0e80 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400c0e80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void** AssignStringHandle(void** apHandle, const char* apString);

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    uint32_t QLength() const;

    void* pHandle;
};

// The case-sensitive pooled string handle.  src: f4decomp_symbols.json
class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS& operator=(const BSFixedStringCS& other);
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pHandle, apString);
        return *this;
    }
    const char* QString() const;

    void* pHandle;
};

// A form.  src: f4decomp_symbols.json (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSMessage : public TESForm {
};

class TESQuest : public TESForm {
};

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    char* LoadStringA(char* apBuffer);
    uint32_t LoadVariableSizedValue();
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1400c0e80 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (constructor)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    BSTArray(uint32_t auiInitialSize);

    void Add(const T& aValue)
    {
        Unknown1400c0e80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(aValue);
        }
    }
};

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// src: PC_PDB_2019 ExtraTextDisplayData (layout)
class ExtraTextDisplayData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    uint32_t uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    uint16_t usCustomNameLength;
};

// Reads the display name, its message or owning quest and the text replacement pairs from a save game.
// src: PC_PDB_2019 0x1400c0e80
void ExtraTextDisplayData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    char buffer[1024];
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pDisplayNameText = dynamic_cast<BGSMessage*>(TESForm::GetFormByNumericID(formID));
    formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pOwnerQuest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&uiOwnerInstance, 4, 4);
    uint16_t uiflags = 0;
    apLoadGameBuffer->LoadDataEndian(&uiflags, 2, 2);
    usFlags |= uiflags;
    if (!pDisplayNameText && !pOwnerQuest && uiOwnerInstance == 0xfffffffe) {
        apLoadGameBuffer->LoadStringA(buffer);
        DisplayName = buffer;
        const char* name = DisplayName.QString();
        if (!pDisplayNameText && !pOwnerQuest) {
            DisplayName = name;
            usCustomNameLength = static_cast<uint16_t>(strlen(name));
            uiOwnerInstance = 0xfffffffe;
        }
    } else if (pDisplayNameText || pOwnerQuest) {
        DisplayName = BSFixedStringCS::QEmptyString();
    }
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    if (count) {
        pTextPairA = new BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>(count);
        while (count--) {
            BSTTuple<BSFixedString, TESForm*> pair;
            apLoadGameBuffer->LoadStringA(buffer);
            pair.first = buffer;
            formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pair.second = TESForm::GetFormByNumericID(formID);
            if (pair.first.QLength() && pair.second) {
                pTextPairA->Add(pair);
            }
        }
    }
}
}   // namespace f4m_1400c0e80

// @f4 0x1400c3b10
// ExtraDecalGroup::~ExtraDecalGroup   extradataobjects.cpp:4881
namespace f4m_1400c3b10 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct DoorTeleportData;
void BGSDecalGroup_dtor(DoorTeleportData* a_data);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    unsigned char type;
};

class ExtraDecalGroup : public BSExtraData
{
public:
    virtual ~ExtraDecalGroup();

    DoorTeleportData* teleportData;
};

ExtraDecalGroup::~ExtraDecalGroup()
{
    DoorTeleportData* data = teleportData;
    if (data) {
        BGSDecalGroup_dtor(data);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(data, false);
    }
}
}   // namespace f4m_1400c3b10

// @f4 0x1400c3bc0
// ExtraCellGrassData::ExtraCellGrassData   extradataobjects.cpp:5458
namespace f4m_1400c3bc0 {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};

struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraCellGrassData : BSExtraData { Arr arr; void* extra; ExtraCellGrassData(); virtual ~ExtraCellGrassData(); };
ExtraCellGrassData::ExtraCellGrassData() : BSExtraData(0xa7), extra(0) {}
}   // namespace f4m_1400c3bc0

// @f4 0x1400c4640
// ExtraScriptedAnimDependence::SaveGame   extradataobjects.cpp:5492
namespace f4m_1400c4640 {
// src: PC_PDB_2019 0x1400c4640 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for unsigned int 0x140043fe0; SaveSimpleData<unsigned int> 0x140041a70;
// SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: element access and the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x30)
class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int>,
             BSTArrayHeapAllocator> DependentManagerA;
};

// Saves the number of dependent managers, then for each the reference its handle names (none when the handle is
// stale) and its count. The metadata argument is unused by these writes and the game's code shows no value for it:
// written 0.
void ExtraScriptedAnimDependence::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    unsigned int uinumDependent = DependentManagerA.GetSize();
    apSaveGameBuffer->SaveData(&uinumDependent, sizeof(uinumDependent), 0);
    for (unsigned int i = 0; i < uinumDependent; ++i)
    {
        apSaveGameBuffer->SaveFormID(DependentManagerA[i].First, 0);
        apSaveGameBuffer->SaveData(&DependentManagerA[i].Second, sizeof(unsigned int), 0);
    }
}
}   // namespace f4m_1400c4640

// @f4 0x1400c4f20
// ExtraKeywords::AddOverride   extradataobjects.cpp:5692
namespace f4m_1400c4f20 {
class BGSKeyword {
public:
    virtual ~BGSKeyword();
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

template <class T1, class T2>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    T1 first;
    T2 second;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator and KeywordComparatorTuple in ExtraDataObjects.cpp (bodies kept: the caller's
// code depends on them being known in this unit)
// @f4-second-body 0x1400c99c0
int KeywordComparator_f(const BGSKeyword* apKeyword, const KeywordOverride& arOverride)
{
    int iResult = 0;
    if (arOverride.first && apKeyword) {
        uint32_t uiOther = arOverride.first->uiFormID;
        uint32_t uiThis = apKeyword->uiFormID;
        if (uiOther > uiThis) {
            return -1;
        }
        if (uiOther < uiThis) {
            iResult = 1;
        }
    }
    return iResult;
}

// @f4-second-body 0x1400c9980
int KeywordComparatorTuple_f(const KeywordOverride& arLeft, const KeywordOverride& arRight)
{
    int iResult = 0;
    if (arRight.first && arLeft.first) {
        if (arRight.first->uiFormID > arLeft.first->uiFormID) {
            return -1;
        }
        if (arRight.first->uiFormID < arLeft.first->uiFormID) {
            iResult = 1;
        }
    }
    return iResult;
}

class ExtraKeywords : public BSExtraData {
public:
    void AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded);

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    return static_cast<const T*>(arArray.data)[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare, bool& abFound)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    abFound = false;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
                abFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iHigh = arArray.size - 1;
        int iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

// BSTArray<T, Allocator>::Insert
template <class T, class Allocator>
inline bool ArrayInsert(BSTArray<T, Allocator>& arArray, uint32_t auiIndex, const T& arItem)
{
    BSTArrayAllocatorFunctor<Allocator> kFunctor(&arArray);
    const bool bResult = arArray.InsertUninitialized(kFunctor, arArray.data, arArray.capacity, auiIndex, sizeof(T));
    if (bResult)
        new (static_cast<T*>(arArray.data) + auiIndex) T(arItem);
    return bResult;
}

template <class T, class Compare, class Allocator>
inline uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, Compare& aCompare)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, aCompare);
    if (uiIndex != 0xFFFFFFFF) {
        ArrayInsert(arArray, uiIndex, arItem);
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x1400c4f20
void ExtraKeywords::AddOverride(const BGSKeyword& arKeyword, bool aKeywordAdded)
{
    BSAutoWriteLock kLock(&KeywordLock);

    bool bFound;
    const uint32_t uiLow = FindFirstGreaterEqualSorted(Overrides, &arKeyword, KeywordComparator_f, bFound);
    const uint32_t uiIndex = bFound ? uiLow : 0xFFFFFFFF;
    if (uiIndex == 0xFFFFFFFF) {
        SortedInsert(Overrides, KeywordOverride(&arKeyword, !aKeywordAdded), KeywordComparatorTuple_f);
    } else {
        static_cast<KeywordOverride*>(Overrides.data)[uiIndex].second = !aKeywordAdded;
    }
}
}   // namespace f4m_1400c4f20

// @f4 0x1400c5250
// ExtraKeywords::GetOverride   extradataobjects.cpp:5729
namespace f4m_1400c5250 {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordOverride;

// `anonymous namespace'::KeywordComparator in ExtraDataObjects.cpp
int KeywordComparator_f(const BGSKeyword* apKeyword, const KeywordOverride& arOverride);

class ExtraKeywords : public BSExtraData {
public:
    bool GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const;

    BSTArray<KeywordOverride, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Index of the first element not less than the key; abFound tells whether that element equals the key.
template <class T, class Allocator, class Key, class Compare>
inline uint32_t SortedSearch(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare aCompare, bool& abFound)
{
    int iFound = -1;
    abFound = false;
    int iLow = 0;
    if (arArray.size) {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh && iFound == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = aCompare(aKey, static_cast<const T*>(arArray.data)[static_cast<uint32_t>(iMid)]);
            if (iCompare > 0) {
                iLow = iMid + 1;
            } else if (iCompare < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                abFound = true;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

// src: PC_PDB_2019 0x1400c5250
bool ExtraKeywords::GetOverride(const BGSKeyword& arKeyword, bool& arKeywordAdded) const
{
    BSAutoReadLock kLock(&KeywordLock);

    bool bFound;
    const uint32_t uiLow = SortedSearch(Overrides, &arKeyword, KeywordComparator_f, bFound);
    // The index of the entry, or 0xFFFFFFFF. The test below is on the expression itself, not on uiIndex.
    const uint32_t uiIndex = (bFound ? uiLow : 0xFFFFFFFF);
    if ((bFound ? uiLow : 0xFFFFFFFF) != 0xFFFFFFFF) {
        arKeywordAdded = !static_cast<const KeywordOverride*>(Overrides.data)[uiIndex].second;
        return uiIndex != 0xFFFFFFFF;
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace f4m_1400c5250

// @f4 0x1400c5350
// ExtraKeywords::ApplyOverrides   extradataobjects.cpp:5744
namespace f4m_1400c5350 {
struct Object_1400c5350
{
    uint64_t unk00;                      
};

struct OverrideEntry_1400c5350
{
    void* keyword;                       
    bool applied;                        
};

struct OverrideArray_1400c5350
{
    OverrideEntry_1400c5350* data;       
    uint64_t unk08;                      
    uint32_t size;                       
    uint32_t unk14;                      
};

struct ExtraKeywordsState_1400c5350
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    OverrideArray_1400c5350 overrides;   
    Object_1400c5350 lock;        
};

void BSReadWriteLock_LockForRead(Object_1400c5350* lock);
void BSReadWriteLock_UnlockRead(Object_1400c5350* lock);
int KeywordComparator_f(void* keyword, const OverrideEntry_1400c5350* entry);

struct ReadLockGuard_1400c5350
{
    Object_1400c5350* lock;

    explicit ReadLockGuard_1400c5350(Object_1400c5350& target) : lock(&target)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ReadLockGuard_1400c5350()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};


// src: PC_PDB_2019 0x1400c5350
bool ExtraKeywords_ApplyOverrides(ExtraKeywordsState_1400c5350* self, void* arKeyword, bool aAlreadyFound)
{
    ReadLockGuard_1400c5350 guard(self->lock);

    uint32_t size = self->overrides.size;
    int index = -1;
    bool found = false;
    int low = 0;

    if (size != 0)
    {
        int high = (int)size - 1;
        {
            while (low <= high && index == -1)
            {
                int mid = low + ((high - low) >> 1);
                int compare = KeywordComparator_f(arKeyword, &self->overrides.data[(uint32_t)mid]);
                if (compare > 0)
                    low = mid + 1;
                else if (compare < 0)
                    high = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            }
        }
    }
    if (index == -1)
        index = low;

    unsigned int match = found ? index : -1;
    if (match == -1)
    {
        if (aAlreadyFound)
            return true;
    }
    else if (!(&self->overrides.data[match].applied)[0])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1400c5350

// @f4 0x1400c5450
// ExtraKeywords::ApplyOverrides   extradataobjects.cpp:5757
namespace f4m_1400c5450 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const T* operator->() const { return ptr; }
    };

    const_iterator begin() const
    {
        const T* p = 0;
        if (this->size)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    const_iterator end() const
    {
        return const_iterator(!this->size ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

template <class T, class Allocator, class U>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const U& arItem);

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSKeyword;

class ExtraKeywords : public BSExtraData {
public:
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator> Overrides;
    mutable BSReadWriteLock KeywordLock;

    void ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const;
};

// src: PC_PDB_2019 0x1400c5450
void ExtraKeywords::ApplyOverrides(BSScrapArray<const BGSKeyword*>& arOutKeywords) const
{
    BSAutoReadLock lock(&KeywordLock);
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator it = Overrides.begin();
    BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>::const_iterator end = Overrides.end();
    for (; it != end; ++it) {
        if (it->first) {
            if (it->second)
                RemoveFirstEqualFast(arOutKeywords, it->first);
            else
                AddUnique(arOutKeywords, it->first);
        }
    }
}
}   // namespace f4m_1400c5450

// @f4 0x1400c58a0
// ExtraKeywords::SaveGame   extradataobjects.cpp:5807
namespace f4m_1400c58a0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class BGSKeyword : public TESForm {
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400c58a0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1400c58a0Functor& functor, uint32_t count, uint32_t itemSize) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSScrapArray<T> reserved for a number of items.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown1400c58a0ScrapArray {
    explicit Unknown1400c58a0ScrapArray(uint32_t count)
    {
        allocator.pScrapHeap = nullptr;
        allocator.pBuffer = nullptr;
        allocator.uiAllocSize = 0;
        BSTArrayBase_ctor(&base);
        Unknown1400c58a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }
    ~Unknown1400c58a0ScrapArray()
    {
        if (allocator.pBuffer) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }

    void Add(const T& item)
    {
        Unknown1400c58a0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// The block a save buffer writes into.  src: PC_PDB_2019 BGSSaveLoadBuffer
struct BGSSaveLoadBuffer {
    uint8_t* pBuffer;
};

// The buffer one form's save data is written to.  src: PC_PDB_2019 BGSSaveGameBuffer
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);

    void SaveByte(uint8_t value)
    {
        uint32_t newPosition = iBufferPosition + 1;
        if (newPosition > iBufferSize) {
            ExpandBuffer(newPosition);
        }
        Buffer.pBuffer[iBufferPosition] = value;
        iBufferPosition = newPosition;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

protected:
    void ExpandBuffer(uint32_t auiSize);
};

// A pair.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The keywords of a heap BSTArray.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown1400c58a0KeywordArray {
    BSTTuple<const BGSKeyword*, bool>* Data() const { return static_cast<BSTTuple<const BGSKeyword*, bool>*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 ExtraKeywords
class ExtraKeywords : public BSExtraData {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    Unknown1400c58a0KeywordArray Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Saves the overridden keywords: their count and form ids, then the count and the value of each.
// src: PC_PDB_2019 0x1400c58a0
void ExtraKeywords::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(KeywordLock);
    Unknown1400c58a0ScrapArray<const BGSKeyword*> overrideKeywords(Overrides.base.size);
    Unknown1400c58a0ScrapArray<bool> overrideValues(Overrides.base.size);
    for (uint32_t i = 0; i < Overrides.base.size; ++i) {
        if (Overrides.Data()[i].first) {
            overrideKeywords.Add(Overrides.Data()[i].first);
            overrideValues.Add(Overrides.Data()[i].second);
        }
    }
    uint32_t keywordCount = overrideKeywords.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(keywordCount);
    for (uint32_t i = 0; i < keywordCount; ++i) {
        apSaveGameBuffer->SaveFormID(overrideKeywords.Data()[i], 0);
    }
    uint32_t valueCount = overrideValues.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(valueCount);
    for (uint32_t i = 0; i < valueCount; ++i) {
        apSaveGameBuffer->SaveByte(overrideValues.Data()[i]);
    }
}
}   // namespace f4m_1400c58a0

// @f4 0x1400c5d10
// ExtraPowerArmor::SaveGame   extradataobjects.cpp:5260
namespace f4m_1400c5d10 {
// src: PC_PDB_2019 0x1400c5d10 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overload used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for char 0x1400b5790; SaveSimpleData<char> 0x1400a7910; SaveFormID<TESObjectREFR,
// BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(char), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class TESRace;

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x30)
class ExtraPowerArmor : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArmorFurniture;
    unsigned int uiArmorFurnitureCollisionGroup;
    TESRace* pArmorRace;
    char cState;
    bool bAllowExit;
};

// Saves the power armor furniture the extra data's handle names (none when the handle is stale), then the armor's
// state. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void ExtraPowerArmor::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(hArmorFurniture, 0);
    apSaveGameBuffer->SaveData(&cState, sizeof(cState), 0);
}
}   // namespace f4m_1400c5d10

// @f4 0x1400c60c0
// ExtraDirectAtTarget::SaveGame   extradataobjects.cpp:5916
namespace f4m_1400c60c0 {
// src: PC_PDB_2019 0x1400c60c0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveFormID and the SaveFormID template for a handle, with
// their parameters, and the local spForm); the handle overload resolves the handle and saves the reference it names,
// as the game's own copy of it does (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (base, member, SaveGame; the size, 0x20)
class ExtraDirectAtTarget : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Saves the reference the extra data's target handle names (none when the handle is stale). The metadata argument is
// unused by this write and the game's code shows no value for it: written 0.
void ExtraDirectAtTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(hTarget, 0);
}
}   // namespace f4m_1400c60c0

// @f4 0x1400c6390
// ExtraRadioRepeater::SaveGame   extradataobjects.cpp:5994
namespace f4m_1400c6390 {
// src: PC_PDB_2019 0x1400c6390 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID, the SaveFormID template
// for a handle with its local spForm, the SaveData overloads used here and SaveSimpleData, with their parameters);
// SaveData writes a value of its own size directly and hands any other size to SaveDataEndian, and SaveSimpleData grows
// the buffer when needed; the handle overload resolves the handle and saves the form it names, as the game's own copies
// of them do (SaveData for bool 0x140006c00, float 0x1400088c0; SaveSimpleData<bool> 0x140002410, SaveSimpleData<float>
// 0x1400086d0; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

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

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0x28)
class ExtraRadioRepeater : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TransmitterToRepeat;
    float InnerRadius;
    float OuterRadius;
    bool UnlimitedRange;
};

// Saves the transmitter the handle names (none when the handle is stale), the repeater's inner and outer radius and
// whether its range is unlimited. The metadata argument is unused by these writes and the game's code shows no value for
// it: written 0.
void ExtraRadioRepeater::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(TransmitterToRepeat, 0);
    apSaveGameBuffer->SaveData(&InnerRadius, sizeof(InnerRadius), 0);
    apSaveGameBuffer->SaveData(&OuterRadius, sizeof(OuterRadius), 0);
    apSaveGameBuffer->SaveData(&UnlimitedRange, sizeof(UnlimitedRange), 0);
}
}   // namespace f4m_1400c6390

// @f4 0x1400c6df0
// ExtraObjectBreakable::InitializeBreakableData   extradataobjects.cpp:6165
namespace f4m_1400c6df0 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_StartingPosition = 0x0E,
    kExtraData_ObjectBreakable = 0xC6
};

extern const BSFixedString DestructionNodeNameSC;  // the node name breakable objects need

void* AllocateDefaultAlignedBytes(size_t stSize);

// src: PC_PDB_2019 (class and member names).  Reasoned virtual slot.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void Virtual013();
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);
};

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pPresence;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);
    BSExtraData* GetByTypeLocked(uint8_t aeType)
    {
        BSAutoReadLock kLocker(&kLock);
        return kExtraList.GetExtraData(aeType);
    }

    uint64_t uiRefCount;       // 00
    BaseExtraList kExtraList;  // 08
    BSReadWriteLock kLock;     // 20
};

// src: PC_PDB_2019 (class and member names).  Reasoned virtual slots.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Virtual001();
    virtual void Virtual002();
    virtual void Virtual003();
    virtual void Virtual004();
    virtual void Virtual005();
    virtual void Virtual006();
    virtual void Virtual007();
    virtual void Virtual008();
    virtual void Virtual009();
    virtual void Virtual010();
    virtual void Virtual011();
    virtual void Virtual012();
    virtual void AddChange(uint32_t auiChangeFlags);
    virtual void Virtual014();
    virtual void Virtual015();
    virtual void Virtual016();
    virtual void Virtual017();
    virtual void Virtual018();
    virtual void Virtual019();
    virtual void Virtual020();
    virtual void Virtual021();
    virtual void Virtual022();
    virtual void Virtual023();
    virtual void Virtual024();
    virtual void Virtual025();
    virtual void Virtual026();
    virtual void Virtual027();
    virtual void Virtual028();
    virtual void Virtual029();
    virtual void Virtual030();
    virtual void Virtual031();
    virtual void Virtual032();
    virtual void Virtual033();
    virtual void Virtual034();
    virtual void Virtual035();
    virtual void Virtual036();
    virtual void Virtual037();
    virtual void Virtual038();
    virtual void Virtual039();
    virtual void Virtual040();
    virtual void Virtual041();
    virtual void Virtual042();
    virtual void Virtual043();
    virtual void Virtual044();
    virtual void Virtual045();
    virtual void Virtual046();
    virtual void Virtual047();
    virtual void Virtual048();
    virtual void Virtual049();
    virtual void Virtual050();
    virtual void Virtual051();
    virtual void Virtual052();
    virtual void Virtual053();
    virtual void Virtual054();
    virtual void Virtual055();
    virtual void Virtual056();
    virtual void Virtual057();
    virtual void Virtual058();
    virtual void Virtual059();
    virtual void Virtual060();
    virtual void Virtual061();
    virtual void Virtual062();
    virtual void Virtual063();
    virtual void Virtual064();
    virtual void Virtual065();
    virtual void Virtual066();
    virtual void Virtual067();
    virtual void Virtual068();
    virtual void Virtual069();
    virtual void Virtual070();
    virtual void Virtual071();
    virtual void Virtual072();
    virtual void Virtual073();
    virtual void Virtual074();
    virtual void Virtual075();
    virtual void Virtual076();
    virtual void Virtual077();
    virtual void Virtual078();
    virtual void Virtual079();
    virtual void Virtual080();
    virtual void Virtual081();
    virtual void Virtual082();
    virtual void Virtual083();
    virtual void Virtual084();
    virtual void Virtual085();
    virtual void Virtual086();
    virtual void Virtual087();
    virtual void Virtual088();
    virtual void Virtual089();
    virtual void Virtual090();
    virtual void Virtual091();
    virtual void Virtual092();
    virtual void Virtual093();
    virtual void Virtual094();
    virtual void Virtual095();
    virtual void Virtual096();
    virtual void Virtual097();
    virtual void Virtual098();
    virtual void Virtual099();
    virtual void Virtual100();
    virtual void Virtual101();
    virtual void Virtual102();
    virtual void Virtual103();
    virtual void Virtual104();
    virtual void Virtual105();
    virtual void Virtual106();
    virtual void Virtual107();
    virtual void Virtual108();
    virtual void Virtual109();
    virtual void Virtual110();
    virtual void Virtual111();
    virtual void Virtual112();
    virtual void Virtual113();
    virtual void Virtual114();
    virtual void Virtual115();
    virtual void Virtual116();
    virtual void Virtual117();
    virtual void Virtual118();
    virtual void Virtual119();
    virtual void Virtual120();
    virtual void Virtual121();
    virtual void Virtual122();
    virtual void Virtual123();
    virtual void Virtual124();
    virtual void Virtual125();
    virtual void Virtual126();
    virtual void Virtual127();
    virtual void Virtual128();
    virtual void Virtual129();
    virtual void Virtual130();
    virtual void Virtual131();
    virtual void Virtual132();
    virtual void Virtual133();
    virtual void Virtual134();
    virtual void Virtual135();
    virtual void Virtual136();
    virtual void Virtual137();
    virtual void Virtual138();
    virtual void Virtual139();
    virtual NiAVObject* Get3D() const;

    BSExtraData* GetExtraData(uint8_t aeType) const;

    uint8_t unk08[0x100 - 0x08];
    ExtraDataList* pExtraList;  // 100
};

// Fills a new breakable-object extra from the 3D's breakable nodes (name from the shared symbol map)
bool ValidateAndProcessEntries(void* apExtra, void* ap3D);

// src: PC_PDB_2019 (class name)
class ExtraStartingPosition : public BSExtraData {
public:
    explicit ExtraStartingPosition(TESObjectREFR* apRef);

    static void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }

    uint8_t unk18[0x38 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class ExtraObjectBreakable : public BSExtraData {
public:
    ExtraObjectBreakable();
    virtual ~ExtraObjectBreakable();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* apMemory);

    static void InitializeBreakableData(TESObjectREFR& arRef);

private:
    bool AttachBodiesBasedOnHealth(NiAVObject& ar3D) const;

    uint8_t unk18[0x30 - 0x18];
};

// src: PC_PDB_2019 0x1400c6df0
void ExtraObjectBreakable::InitializeBreakableData(TESObjectREFR& arRef)
{
    NiAVObject* p3D = arRef.Get3D();
    if (!p3D || !p3D->GetObjectByName(DestructionNodeNameSC)) {
        return;
    }
    ExtraObjectBreakable* pExtra =
        static_cast<ExtraObjectBreakable*>(arRef.pExtraList->GetByTypeLocked(kExtraData_ObjectBreakable));
    if (!pExtra) {
        ExtraObjectBreakable* pNew = new ExtraObjectBreakable();
        if (ValidateAndProcessEntries(pNew, p3D)) {
            arRef.pExtraList->AddExtra(pNew);
            arRef.AddChange(0x80000000);
            arRef.AddChange(4);
            if (!arRef.GetExtraData(kExtraData_StartingPosition)) {
                arRef.pExtraList->AddExtra(new ExtraStartingPosition(&arRef));
            }
        } else {
            delete pNew;
        }
    } else if (!pExtra->AttachBodiesBasedOnHealth(*p3D)) {
        arRef.pExtraList->RemoveExtra(pExtra, true);
    }
}
}   // namespace f4m_1400c6df0

// @f4 0x1400c7a00
// ExtraObjectBreakable::BreakOffBody   extradataobjects.cpp:6644
namespace f4m_1400c7a00 {
// The memory-context guard: entering saves the thread's current context and
// installs the given one, leaving restores the saved one.
// src: PDB 1.10.155 (the enumerator)
enum MEM_CONTEXT
{
	MC_GAME_EXTRADATA = 0x5e
};

// src: PDB 1.10.155 (the member and the four methods)
class AutoMemContext
{
public:
	AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
	{
		Enter(memContext, overridable, apFile, aiLine);
	}

	~AutoMemContext()
	{
		Leave();
	}

	void Enter(MEM_CONTEXT memContext, bool, const char*, int)
	{
		iOldMemContext = (MEM_CONTEXT)etMemContextS;
		etMemContextS = (uint32_t)memContext;
	}

	void Leave()
	{
		etMemContextS = iOldMemContext;
	}

	MEM_CONTEXT iOldMemContext;
};

// A Havok local array: storage from the memory router's stack allocator for
// the initial capacity, falling back to the heap allocator when it grows.
// src: PDB 1.10.155 (the two members, the constructor, wasReallocated and the destructor)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity) : m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class NiRTTI;
class NiNode;

// src: PDB 1.10.155 (the virtual slots up to IsNode, by their names)
class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;
	virtual NiNode* IsNode();
	virtual const NiNode* IsNode() const;
};

// src: PDB 1.10.155 (the base chain only)
class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (the base chain only)
class NiAVObject : public NiObjectNET
{
};

// src: PDB 1.10.155 (the base chain only)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (the base and the scene-object member)
class NiCollisionObject : public NiObject
{
public:
	uint8_t unknown008[8];
	NiAVObject* m_pkSceneObject; // +0x10
};

class hknpBody;
class hknpMotion;
class hknpShape;
class hknpBSWorld;
class hknpWorld;
class hknpMotionManager;

// src: PDB 1.10.155 (the discriminant type names of the three id handles)
struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};

// src: PDB 1.10.155 (the handle base and the two constructors)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int i) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(i) {}
};

// src: PDB 1.10.155 (the handle base and the two constructors)
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int i) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(i) {}
};

// src: PDB 1.10.155 (the handle base and the enumerators)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0xffff,
		PRESET_STATIC = 0,
		PRESET_DYNAMIC = 1,
		PRESET_KEYFRAMED = 2,
		PRESET_FROZEN = 3,
		PRESET_DEBRIS = 4,
		NUM_PRESETS = 5
	};
};

// src: PDB 1.10.155 (the members used and the size, 0x90)
class hknpBody
{
public:
	uint8_t unknown000[0x40];
	unsigned int m_flags; // +0x40 (hknpCollisionFlags)
	const hknpShape* m_shape; // +0x48
	uint8_t unknown050[0x10];
	hknpBodyId m_id; // +0x60
	hknpBodyId m_nextAttachedBodyId; // +0x64
	hknpMotionId m_motionId; // +0x68
	uint8_t unknown06c[0x90 - 0x6c];
};

// src: PDB 1.10.155 (the member used and the size, 0x80)
class hknpMotion
{
public:
	uint8_t unknown000[0x38];
	hknpMotionPropertiesId m_motionPropertiesId; // +0x38
	uint8_t unknown03a[0x80 - 0x3a];
};

// src: PDB 1.10.155 (the two access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	// src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_owner;
	};

	uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (the body array, the getter and the size, 0xc8)
class hknpBodyManager
{
public:
	hknpWorld* m_world; // +0x00
	hknpMotionManager* m_motionManager; // +0x08
	hkArray<hknpBody> m_bodies;
	uint8_t unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.m_value];
	}
};

// src: PDB 1.10.155 (the body-manager pointer, the motion array and the size, 0x48)
class hknpMotionManager
{
public:
	hknpBodyManager* m_bodyManager; // +0x00
	hkArray<hknpMotion> m_motions; // +0x08
	uint8_t unknown018[0x48 - 0x18];
};

// src: PDB 1.10.155 (the managers and the thread-safety check at their offsets, the enumerators, getBodyUnchecked and getMotion, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
	enum UpdateMassPropertiesMode
	{
		REBUILD_MASS_PROPERTIES = 0,
		UPDATE_MASS_PROPERTIES = 1,
		KEEP_MASS_PROPERTIES = 2
	};

	enum RebuildMassPropertiesMode
	{
		REBUILD_NOW = 0,
		REBUILD_DELAYED = 1
	};

	void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode mode);

	const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_motionManager.m_motions[(int)motionId.m_value];
	}

	hknpBodyManager m_bodyManager; // +0x10
	hknpMotionManager m_motionManager; // +0xd8
	uint8_t unknown120[0x690 - 0x120];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck; // +0x690
	uint8_t unknown6c8[8];
};

// src: PDB 1.10.155 (the derived class and the methods used here, by their names)
class hknpBSWorld : public hknpWorld
{
public:
	void hknpBSWorld_markForRead(); // hknpBSWorld::markForRead
	void hknpBSWorld_markForWrite(); // hknpBSWorld::markForWrite
	void hknpBSWorld_unmarkForWrite(); // hknpBSWorld::unmarkForWrite
	void hknpBSWorld_unmarkForRead(); // hknpBSWorld::unmarkForRead
	void hknpBSWorld_detachBodies(const hknpBodyId* bodies, int size, hknpWorld::UpdateMassPropertiesMode mode); // hknpBSWorld::detachBodies

	void setBodyMass(hknpBodyId bodyId, float mass);
	void rebuildBodyCollisionCaches(hknpBodyId bodyId);
	hknpMotion& accessMotion(hknpMotionId motionId);
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// The scoped world access lock: marks the world for read or write access
// unless deferred commands are active, in which case it stays out of the way.
// Our stand-in: the PDB has no class for the inlined mark and unmark calls.
class bhkWorldLock
{
public:
	enum LockType
	{
		kRead = 0,
		kWrite = 1,
		kNone = 2
	};

	void Lock()
	{
		if (eType == kRead)
			pWorld->hknpBSWorld_markForRead();
		else
			pWorld->hknpBSWorld_markForWrite();
	}

	bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
	{
		if (!bhkAutoWorldMark_UseEmptyMarks)
		{
			if (pWorld)
				Lock();
		}
		else
		{
			pWorld = 0;
			eType = kNone;
		}
	}

	~bhkWorldLock()
	{
		if (pWorld)
		{
			if (eType == kRead)
				pWorld->hknpBSWorld_unmarkForRead();
			else
				pWorld->hknpBSWorld_unmarkForWrite();
		}
	}

	hknpBSWorld* pWorld;
	LockType eType;
};

// src: PDB 1.10.155 (the flag word at 0x18, as a gap)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
	uint8_t unknown018[8]; // m_uFlags (+0x18)
};

// src: PDB 1.10.155 (the methods used, the system index and the size, 0x30)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
	hknpBSWorld* bhkNPCollisionObject_AccessWorld() const; // bhkNPCollisionObject::AccessWorld
	const hknpBody* GetBody() const;
	static bhkNPCollisionObject* Getbhk(const hknpBody& body);
	float GetMassFromSystemData() const;
	bool SetMass(float mass);
	void SetMotionType(hknpMotionPropertiesId::Preset preset) const;

	uint8_t unknown020[8]; // spSystem (+0x20)
	unsigned int uiSystemBodyIdx; // +0x28
};

// src: PDB 1.10.155 (the queue method used)
class TaskQueueInterface
{
public:
	void QueueBreakableParticleFX(unsigned int materialId, NiNode& node);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

namespace bhkUtilFunctions
{
	void AttachBodies(hknpBSWorld& world, hknpBodyId bodyId, const hkLocalArray<hknpBodyId>& bodies);
	float ComputeAttachedBodySystemMass(const hknpBSWorld& world, hknpBodyId bodyId);
	unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int materialId);
}

namespace BSVisit
{
	enum BSVisitControl
	{
	};
}

// The lambda of this function, written out as the closure the compiler
// generates (its two captures), because only placeholder names bind for the
// traversal call.
// src: PDB 1.10.155 (the two reference members; the closure's own name is the compiler's)
struct BreakOffBodyLambda
{
	hkLocalArray<hknpBodyId>& attachedBodiesA;
	hkLocalArray<hknpBodyId>& attachedChildBodyA;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision(NiAVObject* object, const BreakOffBodyLambda& lambda); // BSVisit::TraverseScenegraphNPCollision

// src: PDB 1.10.155 (the method and the health array at 0x18, the size, 0x30)
class ExtraObjectBreakable : public BSExtraData
{
public:
	void BreakOffBody(bhkNPCollisionObject& arColObj) const;

	BSTArray<float, BSTArrayHeapAllocator> BodyHealthA; // +0x18
};

// src: PC_PDB_2019 0x1400c7a00
void ExtraObjectBreakable::BreakOffBody(bhkNPCollisionObject& arColObj) const
{
	AutoMemContext autoMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);

	NiAVObject* pSceneObject = arColObj.m_pkSceneObject;
	hknpBSWorld* pWorld = arColObj.bhkNPCollisionObject_AccessWorld();
	bhkWorldLock worldLock(pWorld, bhkWorldLock::kWrite);

	hkLocalArray<hknpBodyId> attachedBodiesA(BodyHealthA.size);

	const hknpBody* pBody = arColObj.GetBody();
	if (pBody)
	{
		const hknpBody* pCurrentBody = pBody;
		while (pCurrentBody->m_nextAttachedBodyId != pBody->m_id)
		{
			attachedBodiesA.pushBack(pCurrentBody->m_nextAttachedBodyId);
			pCurrentBody = &pWorld->getBodyUnchecked(pCurrentBody->m_nextAttachedBodyId);
		}
	}

	bool bChanged = false;
	bool bStaticOrKeyframed = pBody ? (pBody->m_flags & 5) != 0 : false;

	if (attachedBodiesA.getSize() != 0)
	{
		hkLocalArray<hknpBodyId> attachedChildBodyA(BodyHealthA.size);

		BreakOffBodyLambda lambda = { attachedBodiesA, attachedChildBodyA };
		BSVisit_TraverseScenegraphNPCollision(pSceneObject, lambda);

		attachedChildBodyA.pushBack(pBody->m_id);

		for (hknpBodyId* pAttachedBody = attachedBodiesA.begin(); pAttachedBody != attachedBodiesA.end(); ++pAttachedBody)
		{
			hknpBodyId bodyId = *pAttachedBody; // kept for the bytes; 1682 B with it (exact), 1681 B without
			if (attachedChildBodyA.indexOf(bodyId) == -1)
			{
				bChanged = true;
				pWorld->hknpBSWorld_detachBodies(attachedChildBodyA.begin(), attachedChildBodyA.getSize(), attachedChildBodyA.getSize() > 1 ? hknpWorld::KEEP_MASS_PROPERTIES : hknpWorld::REBUILD_MASS_PROPERTIES);
				attachedChildBodyA.popBack();

				if (attachedChildBodyA.getSize() != 0)
				{
					bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedChildBodyA);
				}
				else
				{
					bhkNPCollisionObject* pBhkObject = bhkNPCollisionObject::Getbhk(*pBody);
					if (pBhkObject)
						pBhkObject->SetMass(pBhkObject->GetMassFromSystemData());
				}

				for (hknpBodyId* pAttachedBody2 = attachedBodiesA.begin(); pAttachedBody2 != attachedBodiesA.end(); ++pAttachedBody2)
				{
					hknpBodyId bodyId = *pAttachedBody2;
					if (attachedChildBodyA.indexOf(bodyId) == -1)
					{
						if (bodyId == pBody->m_id)
							continue;
						if (bodyId == hknpBodyId(0x7fffffff))
							break;

						const hknpBody& body = pWorld->getBodyUnchecked(bodyId);
						if ((body.m_flags & 5) == 0)
						{
							pWorld->rebuildMotionMassProperties(body.m_motionId, hknpWorld::REBUILD_NOW);
							pWorld->setBodyMass(bodyId, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, bodyId));
						}
						break;
					}
				}
				break;
			}
		}
	}

	if (pBody && bStaticOrKeyframed)
	{
		arColObj.SetMotionType(hknpMotionPropertiesId::PRESET_DYNAMIC);

		if (!bChanged && attachedBodiesA.getSize() != 0)
		{
			pWorld->hknpBSWorld_detachBodies(attachedBodiesA.begin(), attachedBodiesA.getSize(), hknpWorld::KEEP_MASS_PROPERTIES);
			bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedBodiesA);
		}
		else
		{
			pWorld->rebuildMotionMassProperties(pBody->m_motionId, hknpWorld::REBUILD_NOW);
			pWorld->setBodyMass(pBody->m_id, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, pBody->m_id));
		}

		if (NiNode* pNode = pSceneObject->IsNode())
		{
			TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance; // kept for the bytes: the global is read before the material call; 1682 B with it (exact), 1679 B without
			pTaskQueue->QueueBreakableParticleFX(bhkUtilFunctions::GetMaterialForShape(pBody->m_shape, -1), *pNode);
		}

		if (pWorld)
		{
			pWorld->rebuildBodyCollisionCaches(pBody->m_id);

			const hknpMotion& motion = pWorld->getMotion(pBody->m_motionId);
			if (motion.m_motionPropertiesId.m_value == hknpMotionPropertiesId::PRESET_KEYFRAMED)
				pWorld->accessMotion(pBody->m_motionId).m_motionPropertiesId.m_value = hknpMotionPropertiesId::PRESET_DYNAMIC;
		}
	}
}
}   // namespace f4m_1400c7a00

// @f4 0x1400c86e0
// ExtraAnimGraphPreload::LoadAnimGraphs   extradataobjects.cpp:7009
namespace f4m_1400c86e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
class Unknown1400c86e0ContextScope {
public:
    explicit Unknown1400c86e0ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1400c86e0ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400c86e0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown1400c86e0Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown1400c86e0Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown1400c86e0String : public Unknown1400c86e0Buffer {
public:
    explicit Unknown1400c86e0String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_Set(apString, 0); }
    ~Unknown1400c86e0String()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool BSStringT_Set(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT : public Unknown1400c86e0String {
public:
    explicit BSStaticStringT(const char* apString) : Unknown1400c86e0String(apString) {}
    explicit BSStaticStringT(const BSFixedString& aString) : Unknown1400c86e0String(aString.QString()) {}
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1400c86e0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown1400c86e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    template <class A0>
    void Add(A0 aP0)
    {
        Unknown1400c86e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(aP0);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};

// src: PC_PDB_2019 (Actor::GetAnimationSex)
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (CreateBackgroundSimpleManager parameter)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_MID = 3
};

// src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: f4decomp_symbols.json (Actor members)
class Actor : public TESObjectREFR {
public:
    SEX GetAnimationSex() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class PlayerCharacter : public Actor {
};

// The player.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

// The behaviour graph of a race for one sex.  src: PC_PDB_2019 BGSBehaviorGraphModel (TESModel)
class BGSBehaviorGraphModel {
public:
    virtual ~BGSBehaviorGraphModel();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual const char* GetModel() const;

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};

// src: PC_PDB_2019 TESRace (pBehaviorGraph at 0x2e8)
class TESRace {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    BGSBehaviorGraphModel pBehaviorGraph[2];

    const char* GetBehaviorGraphProject(SEX aeSex) const { return pBehaviorGraph[aeSex].GetModel(); }
};

// src: f4decomp_symbols.json (AnimationSystemUtils::GetPotentialFirstPersonProject)
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char* apProjectName, BSFixedString& arFirstPersonProject);
}

// The empty string.
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 SimpleAnimationGraphManagerHolder
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
    bool CreateBackgroundSimpleManager(const BSScrapArray<BSStaticStringT<260> >& arFiles, IO_TASK_PRIORITY aePriority);

public:
    void* spAnimationGraphManager;
    void* spLoadingTask;
};

// src: PC_PDB_2019 ExtraAnimGraphPreload
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    bool LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    BSPointerHandle<TESObjectREFR> hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    TESRace* pRace;
    BSPointerHandle<Actor> hActor;
    bool bTaskCompleted;
};

// Starts loading the race's behaviour graph for the actor's sex (and the first-person one for the player).
// src: PC_PDB_2019 0x1400c86e0
bool ExtraAnimGraphPreload::LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture)
{
    Unknown1400c86e0ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > FilesA;
    FilesA.InitialReserve(2);
    const char* pProjectName;
    if (pRace) {
        pProjectName = pRace->GetBehaviorGraphProject(arActor.GetAnimationSex());
        if (pProjectName && *pProjectName) {
            FilesA.Add(pProjectName);
        }
    } else {
        pProjectName = DAT_142c4bb83;
    }
    if (&arActor == TESObjectREFR_pPlayerRefr) {
        BSFixedString firstPersonProject;
        AnimationSystemUtils::GetPotentialFirstPersonProject(pProjectName, firstPersonProject);
        FilesA.Add<const BSFixedString&>(firstPersonProject);
    }
    hActor = arActor.GetActorHandle();
    if (apFurniture) {
        hFurniture = apFurniture->GetHandle();
    }
    return CreateBackgroundSimpleManager(FilesA, IO_TASK_PRIORITY_MID);
}
}   // namespace f4m_1400c86e0

// @f4 0x1400c8a50
// ExtraAnimGraphPreload::ReloadWeaponGraph   extradataobjects.cpp:7120
namespace f4m_1400c8a50 {
// Preloaded animation graphs: releases the weapon sub-graphs and requests them again for the actor's current weapons.

// The out-of-line constructor, destructor and first reservation of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    void* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

// src: PC_PDB_2019 (class key)
struct BSIntrusiveRefCounted {
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};

struct BSAnimationGraphEvent;

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// src: PC_PDB_2019 (class name)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
};

// src: PC_PDB_2019 (class name)
struct SubgraphHandle {
    uint64_t unk00;
};

// src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t unk00;
};

class Actor;
class TESRace;
class IKeywordFormBase;
class BSFixedString;

// src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple;

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t PAGE_COUNT>
class BSTObjectArena {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (class name)
class BGSAnimationSubGraphDataSingleton {
public:
    // src: PC_PDB_2019 (enum name)
    enum Role {
        ROLE_1 = 1
    };
};

typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> IdleManagerRootArena;

namespace AnimationSystemUtils {
    // src: PC_PDB_2019 0x140803be0
    void ReleaseSubGraph(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA);
}

namespace MiddleHighUtil {
    // src: PC_PDB_2019 0x140e85020
    void AddActorWeaponsToTargetKeywords(const Actor& arActor, BSScrapArray<const IKeywordFormBase*>& arTargetA);
}

namespace BGSAnimationSystemUtils {
    // src: PC_PDB_2019 0x140f91c10
    bool RequestAnimationSubGraph(const Actor& arActorC, const TESRace& arRaceC, const BSAnimationGraphManager& arAnimationGraphManager,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA,
                                  const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                                  BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphIDA, IdleManagerRootArena* apIdleManagerRootsA);
}

// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    // src: modding community
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

// src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
public:
    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    void ReloadWeaponGraph(Actor& arActor);

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> subgraphHandles;  // 30
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    IdleManagerRootArena idleManagerRoots;  // 80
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
    BSTSmallArray<SubgraphIdentifier, 2> subgraphIDs;  // 110
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    TESRace* race;  // 158
    uint32_t unk160;
    bool weaponGraphLoaded;  // 164
};

// src: PC_PDB_2019 0x1400c8a50
void ExtraAnimGraphPreload::ReloadWeaponGraph(Actor& arActor)
{
    if (weaponGraphLoaded) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;
        if (GetAnimationGraphManagerImpl(spManager)) {
            AnimationSystemUtils::ReleaseSubGraph(spManager, subgraphHandles[2]);
            BSScrapArray<const IKeywordFormBase*> targetKeywords(2);
            MiddleHighUtil::AddActorWeaponsToTargetKeywords(arActor, targetKeywords);
            IO_TASK_PRIORITY priority = IO_TASK_PRIORITY_3;
            BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::ROLE_1;
            BGSAnimationSystemUtils::RequestAnimationSubGraph(arActor, *race, *spManager.pObject, role, targetKeywords, priority,
                                                              subgraphHandles[2], subgraphIDs, &idleManagerRoots);
        }
    }
}
}   // namespace f4m_1400c8a50

// @f4 0x1400c9ad0
// <lambda_59bfd90966fc8829193a9dc59d492910>::operator()   extradataobjects.cpp:6067
namespace f4m_1400c9ad0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (the lambda's call operator and its name)
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases and layouts of the
// stand-in types; template parameter and typedef names are ours; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (the CRC generation function and its parameters)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

// src: PDB 1.10.155 (function templates CRC: the four-byte and eight-byte forms and the one that picks it by size)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        return GenerateCRC(uiCRC, *reinterpret_cast<const unsigned int*>(&aData), aInitialValue), uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        return GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue), uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference
// and getPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    BSTSmartPointer(T* apPtr);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr);

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* getPtr() const;
    T* operator->() const { return pPtr; }
    T& operator*() const;

    T* pPtr;
};

template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage;

namespace BSStringPool { class Entry; }

class BSFixedStringCS;

// src: PDB 1.10.155 (the destructor, the constructors, the copy assignment, members at their offsets, the size, 0x8); a
// private stand-in, because the shared header declares no members
class BSFixedString
{
public:
    BSFixedString(BSFixedString&& aRhs);
    BSFixedString(const BSFixedStringCS& aRhs);
    BSFixedString(const BSFixedString& aRhs);
    BSFixedString(const char* apString);
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (class ExtraAnimSounds::SoundData: base BSIntrusiveRefCounted, its members; the size, 0x18)

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its parameter)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const { return BSCRC32::CRC(arKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key and the value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage and the link)
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableDefaultKVStorage<TLookup, TStored> KV;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the members, FindEntry and its parameters)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* FindEntry(const EntryType* apTable, unsigned int auiHash, const KeyType& arKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + (auiHash & (uiSize - 1));
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->KV.Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the base over the kernel, GetAt and its parameters, the
// member pTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        unsigned int uiHash = this->Hash(arKey);
        const EntryType* pEntry = this->FindEntry(pTable, uiHash, arKey);
        bool bFound = (pEntry != 0);
        if (bFound) arOut = pEntry->KV.Value;
        return bFound;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base over the table base)
template <class TLookup, class TStored, class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage<TLookup, TStored>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and its parameters)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& arKey, typename TTraits::ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: the base)
template <class TLookup, class TStored, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class ExtraAnimSounds: base; the size, 0x48)
class ExtraAnimSounds : public BSExtraData
{
public:
    class SoundData : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };

    BSTHashMap<BSFixedString, BSTSmartPointer<SoundData, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SoundsMap;  // 18
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is ExtraAnimSounds::CompareImpl.
// src: PDB 1.10.155 (class ExtraAnimSounds::CompareImpl::__l6::<lambda_59bfd90966fc8829193a9dc59d492910>: its captures
// in their order)
class lambda_59bfd90966fc8829193a9dc59d492910
{
public:
    bool& bdifferent;
    const ExtraAnimSounds*& pcomp;

    lambda_59bfd90966fc8829193a9dc59d492910(bool& abDifferent, const ExtraAnimSounds*& apComp) : bdifferent(abDifferent), pcomp(apComp) {}

    BSContainer::ForEachResult operator()(const BSFixedString& aKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& aspMyData) const;
};

// src: PDB 1.10.155 (the call operator of this closure)
BSContainer::ForEachResult lambda_59bfd90966fc8829193a9dc59d492910::operator()(const BSFixedString& aKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& aspMyData) const
{
    BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount> spOtherData;
    bdifferent = !(pcomp->SoundsMap.GetAt(aKey, spOtherData) && aspMyData->NodeName.pData == spOtherData->NodeName.pData &&
                   aspMyData->DescriptorID == spOtherData->DescriptorID);

    return bdifferent ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1400c9ad0

// @f4 0x1400c9ff0
// <lambda_41d616da5f1e99a5fc907ff0b36b7749>::operator()   extradataobjects.cpp:6487
namespace f4m_1400c9ff0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class BGSMaterialType {
public:
    char pad[0x50];
    BGSMaterialType* pParent;
};



template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

class BSMagicShaderParticles;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;

extern const BSFixedString& BGSMaterialType_GetModelForBreakableFX(const BGSMaterialType* self);
extern unsigned BSFixedString_QLength(const BSFixedString* self);
extern void BSCRC32_GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern BSFixedString& BSFixedString_op_assign(BSFixedString* self, const BSFixedString& aRhs);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern BSMagicShaderParticles* BSMagicShaderParticles_ctor(void* self);
extern void BSMagicShaderParticles_Load(BSMagicShaderParticles* self, const char* apSourceNIF, bool abForce);
void* AllocateDefaultAlignedBytes(unsigned __int64 size);

static inline void* AllocateValue(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

class BSTSmallArrayParticles : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase {
public:
    __forceinline BSTSmallArrayParticles()
    {
        capacity = 0x80000000;
        BSTArrayBase_ctor(this);
        {
            size = 0;
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > functor(this);
            if (BSTArrayBase_InitialReserve(this, functor, 5, 8))
                size = 5;
        }
    }
    BSMagicShaderParticles*& At(size_t offset)
    {
        char* buffer = (capacity & 0x80000000u) ? reinterpret_cast<char*>(local) : reinterpret_cast<char*>(heap);
        return *reinterpret_cast<BSMagicShaderParticles**>(buffer + offset);
    }
};

// Q14: null-preserving form of the walk's start; the plain copy stores the parameter register instead of the walk register
static __forceinline const BGSMaterialType* GetWalkStart(const BGSMaterialType* apMaterialType)
{
    if (!apMaterialType)
        return 0;
    return apMaterialType;
}

struct Entry {
    const BGSMaterialType* key;
    BSTSmallArrayParticles* value;
    Entry* next;
};
struct NoOpPreviousValueFunctor {};
struct Kernel;
extern bool BSTScatterTableKernel_SetAt(Kernel* self, Entry* apTable, unsigned auiHashValue, const BGSMaterialType* const& aKey, BSTSmallArrayParticles* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash(Kernel* self);

struct Kernel {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const BGSMaterialType* key)
    {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, (unsigned __int64)key, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    __forceinline bool Lookup(const BGSMaterialType* key, BSTSmallArrayParticles*& out)
    {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            out = e->value;
        return hit;
    }
    __forceinline void SetAt(const BGSMaterialType* hashKey, const BGSMaterialType* const& key, BSTSmallArrayParticles* const& value)
    {
        unsigned hash;
        BSCRC32_GenerateCRC(hash, (unsigned __int64)hashKey, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt(this, entries, hashValue, key, value, handler))
            BSTScatterTableBase_Rehash(this);
    }
};

extern Kernel DAT_1436d2ee8;

struct lambda_41d616da5f1e99a5fc907ff0b36b7749 {
    int operator()(const BGSMaterialType* apForm) const;
};

// src: PC_PDB_2019 0x1400c9ff0
int lambda_41d616da5f1e99a5fc907ff0b36b7749::operator()(const BGSMaterialType* apForm) const
{
    BSTSmallArrayParticles* pnewMaterialTypeFXA = 0;
    const BGSMaterialType* pmaterialType = apForm;
    BSFixedString breakableFXFilePath(BGSMaterialType_GetModelForBreakableFX(apForm));
    BSTSmallArrayParticles* pparentMaterialTypeFXA;
    if (BSFixedString_QLength(&breakableFXFilePath) && !DAT_1436d2ee8.Find(apForm)) {
        void* mem = AllocateValue(0x38);
        pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
        pparentMaterialTypeFXA = pnewMaterialTypeFXA;
        DAT_1436d2ee8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
    } else {
        const BGSMaterialType* pcurrentMaterial = GetWalkStart(apForm);
        const BGSMaterialType* pparentMaterial = pcurrentMaterial;
        while (pcurrentMaterial && !BSFixedString_QLength(&BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial))) {
            pcurrentMaterial = pcurrentMaterial->pParent;
            pparentMaterial = pcurrentMaterial;
        }
        if (pcurrentMaterial && BSFixedString_QLength(&BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial))) {
            BSFixedString_op_assign(&breakableFXFilePath, BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial));
            if (!DAT_1436d2ee8.Lookup(pcurrentMaterial, pparentMaterialTypeFXA)) {
                void* mem = AllocateDefaultAlignedBytes(0x38);
                pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
                DAT_1436d2ee8.SetAt(pcurrentMaterial, pparentMaterial, pparentMaterialTypeFXA);
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
            }
            DAT_1436d2ee8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
        }
    }
    if (pnewMaterialTypeFXA) {
        size_t offset = 0;
        for (unsigned i = 0; i < 5; ++i, offset += sizeof(void*)) {
            void* mem = AllocateValue(0x20);
            pnewMaterialTypeFXA->At(offset) = mem ? BSMagicShaderParticles_ctor(mem) : 0;
            const char* path = BSFixedString_QString(&breakableFXFilePath);
            BSMagicShaderParticles_Load(pnewMaterialTypeFXA->At(offset), path, false);
        }
    }
    return 1;
}
}   // namespace f4m_1400c9ff0

// @f4 0x1400cb240
// BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<BSFixedString const &>   bstarray.inl:629
namespace f4m_1400cb240 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400cb240Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString::QString)
class BSFixedString {
public:
    const char* QString() const;

    const char* data;
};

// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown1400cb240Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown1400cb240String : public Unknown1400cb240Buffer {
public:
    explicit Unknown1400cb240String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_Set(apString, 0); }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool BSStringT_Set(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A static string of 260 characters.  src: PC_PDB_2019 BSStaticStringT<260>
class BSStaticStringT260 : public Unknown1400cb240String {
public:
    explicit BSStaticStringT260(const BSFixedString& aString) : Unknown1400cb240String(aString.QString()) {}
};

static_assert(sizeof(BSStaticStringT260) == 280, "BSStaticStringT<260>");

// A BSScrapArray<BSStaticStringT<260> >.
template <class T>
class Unknown1400cb240Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1400cb240 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<BSFixedString const &>)
    template <class A0>
    uint32_t BSTArray_Add(A0 aP0)
    {
        Unknown1400cb240Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0);
        }
        return index;
    }
};

template uint32_t Unknown1400cb240Array<BSStaticStringT260>::BSTArray_Add<const BSFixedString&>(const BSFixedString& aP0);
}   // namespace f4m_1400cb240

// @f4 0x1400cb300
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::Add<BSFixedString const &,BSFixedString const &>   bstarray.inl:641
namespace f4m_1400cb300 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400cb300Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,BSFixedString>
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1400cb300Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,BSFixedString>, BSTArrayHeapAllocator>::Add<const BSFixedString&, const BSFixedString&>.
    // src: PC_PDB_2019 0x1400cb300
    uint32_t BSTArray_Add_2(const BSFixedString& aP0, const BSFixedString& aP1);
};

uint32_t Unknown1400cb300Array::BSTArray_Add_2(const BSFixedString& aP0, const BSFixedString& aP1)
{
    Unknown1400cb300Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, BSFixedString>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, BSFixedString>*>(data) + index) BSTTuple<BSFixedString, BSFixedString>(aP0, aP1);
    }
    return index;
}
}   // namespace f4m_1400cb300

// @f4 0x1400cb5b0
// BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<char const *>   bstarray.inl:629
namespace f4m_1400cb5b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1400cb5b0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A string in a fixed 260-character buffer.  src: PC_PDB_2019 BSStaticStringT<260>
class Unknown1400cb5b0String {
public:
    Unknown1400cb5b0String(const char* string) : text(nullptr), length(0), capacity(0)
    {
        BSStringT_Set(string, 0);
    }

    bool BSStringT_Set(const char* string, uint64_t maxLength);

    char buffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
};

// A BSScrapArray of fixed strings.
class Unknown1400cb5b0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a string made from string and returns its index.
    // src: PC_PDB_2019 0x1400cb5b0 (BSTArray<BSStaticStringT<260>,BSScrapArrayAllocator>::Add<char const *>)
    uint32_t BSTArray_Add_3(const char* string);
};

uint32_t Unknown1400cb5b0Array::BSTArray_Add_3(const char* string)
{
    Unknown1400cb5b0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown1400cb5b0String));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown1400cb5b0String*>(pBuffer) + index) Unknown1400cb5b0String(string);
    }
    return index;
}
}   // namespace f4m_1400cb5b0

// @f4 0x1400cc220
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ConditionalRemove<<lambda_72dbd5e1d520cd50fe0b8a2a1e9d6779> >   bstarray.h:614
namespace f4m_1400cc220 {
class TESObjectREFR;
class BGSKeyword;

struct LinkedReference
{
    TESObjectREFR* reference;
    BGSKeyword* keyword;
};

enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

struct RemoveLinkedReference;
VisitResult lambda_72dbd5e1_op_call(const RemoveLinkedReference* predicate, LinkedReference& item, bool& remove);

struct LinkedReferenceStorage
{
    uint32_t capacity : 31;
    uint32_t usingLocalStorage : 1;
    uint32_t reserveSize;
    union
    {
        LinkedReference* allocation;
        LinkedReference local;
    };

    LinkedReference* Data()
    {
        return usingLocalStorage ? &local : allocation;
    }
};

class LinkedReferenceArray : public LinkedReferenceStorage, public BSTArrayBase
{
public:
    struct iterator
    {
        LinkedReference* entry;

        iterator(LinkedReference* item) : entry(item) {}
        ~iterator() {}
        LinkedReference& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
    };

    iterator begin() { return size == 0 ? 0 : Data(); }
    iterator end() { return size == 0 ? 0 : Data() + size; }

    void Clear()
    {
        if (Data())
            size = 0;
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        uint32_t tail = size - index - count;
        if (tail < moveCount)
            moveCount = tail;
        const uint32_t source = size - moveCount;
        MoveItems(Data(), index, source, moveCount, sizeof(LinkedReference));
        size -= count;
    }

    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size)
            Clear();
        else
        {
            const uint32_t moveCount = size - index - count;
            MoveItems(Data(), index, index + count, moveCount, sizeof(LinkedReference));
            size -= count;
        }
    }

    iterator EraseFast(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        RemoveFast(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    iterator Erase(iterator item)
    {
        uint32_t index = static_cast<uint32_t>(item.entry - Data());
        Remove(index, 1);
        return size == 0 ? 0 : Data() + index;
    }

    void ConditionalRemove(const RemoveLinkedReference& predicate, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc220
void LinkedReferenceArray::ConditionalRemove(const RemoveLinkedReference& predicate, bool abRemoveFast)
{
    bool remove = false;
    iterator it = begin();
    VisitResult status = kContinue;
    while (it != end() && status == kContinue)
    {
        remove = false;
        status = lambda_72dbd5e1_op_call(&predicate, *it, remove);
        if (remove)
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400cc220

// @f4 0x1400cc400
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_bbfc9f756910b355d1ebad68aad9cea7> >   bstarray.h:614
namespace f4m_1400cc400 {
struct BGSRefAliasInstanceData
{
    void* pQuest;
    void* pAlias;
    uint64_t unk10;
};

struct RemoveNullAliasFunctor
{
    bool operator()(const BGSRefAliasInstanceData& arData) const
    {
        return arData.pAlias == 0;
    }
};

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem = 0) : pItem(apItem) {}
        ~iterator() {}

        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        T* pItem;
    };

    T* GetData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        return iterator(this->size == 0 ? 0 : GetData());
    }

    iterator end()
    {
        return iterator(this->size == 0 ? 0 : GetData() + this->size);
    }

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator EraseFast(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        uint32_t uiMoveCount = 1;
        uint32_t uiTail = this->size - uiIndex - 1;
        if (uiTail < uiMoveCount)
            uiMoveCount = uiTail;
        MoveItems(this->data, uiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        --this->size;
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    iterator Erase(const iterator& aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - GetData());
        if (this->size == 1)
        {
            Clear();
        }
        else
        {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        return iterator(this->size == 0 ? 0 : GetData() + uiIndex);
    }

    void ConditionalRemove(const RemoveNullAliasFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cc400
template <>
void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveNullAliasFunctor& aFunctor,
    bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace f4m_1400cc400

// @f4 0x1400cc730
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dcce5b1a110d42ec876f4766cc8bd486> >   bstarray.h:614
namespace f4m_1400cc730 {
// ForEachResult, iterator and the Remove helpers below are reasoned names (only ConditionalRemove and Remove are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// The engine's pooled string: equal strings share one data pointer, so == compares pointers.
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    const char* pData;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one string by reference): it marks every pair whose second
// string equals that string for removal and never stops the walk.
struct RemovePairsWithValue
{
    const BSFixedString& rValue;

    BSContainer::ForEachResult operator()(BSTTuple<BSFixedString, BSFixedString>& arPair, bool& abRemove) const
    {
        abRemove = arPair.second == rValue;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1400cc730
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConditionalRemove<RemovePairsWithValue>(const RemovePairsWithValue& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cc730

// @f4 0x1400cc8a0
// BSTArray<BGSRefAliasInstanceData,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_dd78897c3b82ccc4cafd269a040f4e65> >   bstarray.h:614
namespace f4m_1400cc8a0 {
class BGSRefAlias;
class TESQuest;

// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Only pAlias (+0x08) is read here; the other two names are reasoned, the size (0x18) is from the code.
struct BGSRefAliasInstanceData
{
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    void* pInstanceData;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { return iterator(size == 0 ? 0 : GetData() + auiIndex); }

    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        if (size - auiIndex - 1 < uiCount)
            uiCount = size - auiIndex - 1;
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveAt(uiIndex);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the caller's lambda (it captures one alias pointer by value): it marks the entry of that alias
// for removal and stops the walk.
struct RemoveAliasFunctor
{
    const BGSRefAlias* pAlias;

    BSContainer::ForEachResult operator()(BGSRefAliasInstanceData& arData, bool& abRemove) const
    {
        abRemove = false;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arData.pAlias == pAlias)
        {
            eResult = BSContainer::Stop;
            abRemove = true;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x1400cc8a0
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator iter = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*iter, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                iter = RemoveFast(iter);
            else
                iter = RemoveAt(iter);
        }
        else
        {
            ++iter;
        }
    }
}

template void BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>::ConditionalRemove<RemoveAliasFunctor>(const RemoveAliasFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cc8a0

// @f4 0x1400cca70
// BSTArray<ExtraFollower::FollowerInfo,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_ffaf301cd5d0dbf6f8836984ce871b42> >   bstarray.h:614
namespace f4m_1400cca70 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
public:
    bool IsFollowing(Actor* apOther);
};

template <class T>
class NiPointer {
public:
    T* pObject;

    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) {
            pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = pObject;
            pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle kHandle;
};

class HandleManager;

struct HandleTableEntry {
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits) {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->uiRefCount) >> 11) == uiIndex) {
                return true;
            }
        }
        arSmartPointer = 0;
        return false;
    }
};

namespace ExtraFollower {
struct FollowerInfo {
    BSPointerHandle<Actor> hActor;
    uint32_t uiFlags;
};
}

struct RemoveNotFollowingFunctor {
    Actor* pTarget;

    bool operator()(const ExtraFollower::FollowerInfo& arInfo) const {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInfo.hActor, spActor);
        return !spActor || !spActor->IsFollowing(pTarget);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator() : pPtr(0) {}
        const_iterator(T* apPtr) : pPtr(apPtr) {}
        const_iterator(const const_iterator& aRhs) : pPtr(aRhs.pPtr) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& aRhs) { pPtr = aRhs.pPtr; return *this; }
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    class iterator : public const_iterator {
    public:
        iterator() : const_iterator(0) {}
        iterator(T* apPtr) : const_iterator(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *this->pPtr; }
        iterator& operator++() { ++this->pPtr; return *this; }
    };

    iterator begin() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end() {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear() {
        if (this->data) {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount) {
        if (auiCount == this->size) {
            Clear();
        } else {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    iterator Erase(const_iterator aIter) {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        if (this->size == 0)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + index);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1400cca70
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    while (this != 0 && curr != end()) {
        if (aFunctor(*curr)) {
            if (abRemoveFast)
                curr = EraseFast(curr);
            else
                curr = Erase(curr);
        } else {
            ++curr;
        }
    }
}

template void BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::ConditionalRemove(const RemoveNotFollowingFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_1400cca70

// @f4 0x1400cd040
// BSTArray<MarkerUsedData,BSTArrayHeapAllocator>::ConstructItems<unsigned int,Actor *,float>   bstarray.inl:1380
namespace f4m_1400cd040 {
extern unsigned BSUntypedPointerHandle_hNull;
extern float AITimer_fTimer;

struct ActorHandle {
    unsigned value;
    ActorHandle() : value(BSUntypedPointerHandle_hNull) {}
    ActorHandle(const ActorHandle& other) : value(other.value) {}
};
class Actor {
public:
    ActorHandle Actor_GetActorHandle();
};

struct AITimeStamp {
    float time;
    AITimeStamp() : time(-FLT_MAX) {}
};

struct MarkerUsedData {
    ActorHandle hActorinMarker;
    unsigned uiMarkerId;
    AITimeStamp Expiration;

    MarkerUsedData(unsigned auiMarkerIndex, Actor* apActor, float afSeconds)
        : hActorinMarker(apActor ? ActorHandle(apActor->Actor_GetActorHandle()) : ActorHandle()), uiMarkerId(auiMarkerIndex)
    {
        Expiration.time = AITimer_fTimer + afSeconds;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};

template<>
template<>
// src: PC_PDB_2019 0x1400cd040
void BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::ConstructItems<unsigned, Actor*, float>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, Actor* aP1, float aP2)
{
    MarkerUsedData* next = static_cast<MarkerUsedData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MarkerUsedData(aP0, aP1, aP2);
}
}   // namespace f4m_1400cd040

// @f4 0x1400d38e0
// hkLocalArray<hknpBodyId>::~hkLocalArray<hknpBodyId>   hklocalarray.h:54
namespace f4m_1400d38e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
struct hknpBodyId {
    uint8_t data[0x4];  // src: reasoned (the size the code uses)
};

// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBodyId>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace f4m_1400d38e0

// @f4 0x1400d3dc0
// ExtraLinkedRef::~ExtraLinkedRef
namespace f4m_1400d3dc0 {
// addr: 0x1400d3dc0
// src: RTTI


extern void* DAT_142c4bdf0[];
void BSTArrayBase_dtor(BSTArrayBase* base);

class BSTSmallArrayHeapAllocatorCore_1400d3dc0
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator_1400d3dc0 : public BSTSmallArrayHeapAllocatorCore_1400d3dc0
{
public:
    union
    {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray_1400d3dc0 : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray_1400d3dc0()
    {
        void* buffer = this->bLocal ? (void*)this->Local : this->pHeap;
        if (buffer)
        {
            uint32_t count = this->size;
            T* items = (T*)buffer;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T, uint32_t N>
class BSTSmallArray_1400d3dc0 : public BSTArray_1400d3dc0<T, BSTSmallArrayHeapAllocator_1400d3dc0<sizeof(T) * N> >
{
};

struct BSExtraData_1400d3dc0
{
    void* vftable;
    BSExtraData_1400d3dc0* pNext;
    uint16_t flags;
    uint8_t type;

    ~BSExtraData_1400d3dc0()
    {
        vftable = DAT_142c4bdf0;
    }
};

struct LinkedRef_1400d3dc0
{
    void* pKeyword;
    void* pRef;
};

struct ExtraLinkedRef_1400d3dc0 : BSExtraData_1400d3dc0
{
    BSTSmallArray_1400d3dc0<LinkedRef_1400d3dc0, 1> LinkedRefsA;
    bool bTransientRefs;
};

void ExtraLinkedRef_dtor(ExtraLinkedRef_1400d3dc0* self)
{
    self->~ExtraLinkedRef_1400d3dc0();
}
}   // namespace f4m_1400d3dc0

// @f4 0x1400d51f0
// `anonymous namespace'::TextPairParserFunc::operator()   extradataobjects.cpp:4558
namespace f4m_1400d51f0 {
struct FixedString;
extern FixedString DAT_1458d0750;
extern int DAT_1458d0758;
extern "C" void operator_5_destroy_TokenTag(void);
extern "C" int atexit(void (*)(void));

FixedString* BSFixedString_ctor_2(void*, const char*);
void* BSFixedString_ctor_3(void*, const void*);
void BSFixedString_dtor(void*);

struct FixedString {
    BSStringPool::Entry* pData;

    FixedString() {}
    FixedString(const char* str) {
        BSFixedString_ctor_2(this, str);
    }
    FixedString(const FixedString& other) {
        BSFixedString_ctor_3(this, &other);
    }
    ~FixedString() {
        BSFixedString_dtor(this);
    }
    bool operator==(const FixedString& other) const {
        return pData == other.pData;
    }
};

struct Form {
    virtual void vf0();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28();
    virtual void vf29(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52();
    virtual const char* GetTextForParsedSubTag(const FixedString& subTag);
};

struct TextPair {
    FixedString First;
    Form* Second;
};

class PairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const TextPair* begin() const { return empty() ? 0 : static_cast<const TextPair*>(data); }
    const TextPair* end() const { return empty() ? 0 : static_cast<const TextPair*>(data) + size; }
};

struct TextPairParserFunc {
    const PairArray& rPairArray;

    const char* TextPairParserFunc_op_call(const char* apTag, const char* apSubTag, const char* apLabel) const;
};

const char* TextPairParserFunc::TextPairParserFunc_op_call(const char* apTag, const char* apSubTag, const char* apLabel) const
{
    const char* result = 0;
    if (apTag != 0 && apLabel != 0 && !rPairArray.empty()) {
        if ((DAT_1458d0758 & 1) == 0) {
            DAT_1458d0758 |= 1;
            BSFixedString_ctor_2(&DAT_1458d0750, "Token");
            atexit(operator_5_destroy_TokenTag);
        }
        FixedString tag(apTag);
        if (tag == DAT_1458d0750) {
            FixedString label(apLabel);
            for (const TextPair& item : rPairArray) {
                TextPair pair(item);
                if (pair.First == label) {
                    if (pair.Second != 0) {
                        FixedString tmp;
                        result = pair.Second->GetTextForParsedSubTag(*BSFixedString_ctor_2(&tmp, apSubTag));
                    }
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1400d51f0

// @f4 0x1400d6aa0
// ExtraLinkedRefChildren::`scalar deleting destructor'
namespace f4m_1400d6aa0 {
// src: PC_PDB_2019 0x1400d6aa0
// Shared/ExtraData/ExtraDataObjects.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class TESObjectREFR;
class BGSKeyword;

// src: modding community (CommonLibF4 field names)
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        unsigned int hChild;     // ObjectRefHandle
        BGSKeyword* pKeyword;
    };

    virtual ~ExtraLinkedRefChildren() {}

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// ExtraLinkedRefChildren::`scalar deleting destructor'
void* ExtraLinkedRefChildren_scalar_deleting_destructor(ExtraLinkedRefChildren* p, unsigned int uiFlags)
{
    p->ExtraLinkedRefChildren::~ExtraLinkedRefChildren();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_1400d6aa0

// @f4 0x1400d7f40
// BSTArray<BSTTuple<BSFixedString,TESForm *>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1400d7f40 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1400d7f40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;

// A pair of values.  src: PC_PDB_2019 BSTTuple<BSFixedString,TESForm*>
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1400d7f40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // BSTArray<BSTTuple<BSFixedString,TESForm*>, BSTArrayHeapAllocator>::Add.  src: PC_PDB_2019 0x1400d7f40
    uint32_t BSTArray_Add_4(const BSTTuple<BSFixedString, TESForm*>& aValue);
};

uint32_t Unknown1400d7f40Array::BSTArray_Add_4(const BSTTuple<BSFixedString, TESForm*>& aValue)
{
    Unknown1400d7f40Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSTTuple<BSFixedString, TESForm*>));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSTTuple<BSFixedString, TESForm*>*>(data) + index) BSTTuple<BSFixedString, TESForm*>(aValue);
    }
    return index;
}
}   // namespace f4m_1400d7f40

// @f4 0x1400db700
// BSTArray<BSTTuple<BSFixedString,BSFixedString>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1400db700 {
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamePair {
    BSFixedString first;
    BSFixedString second;
};

struct NamePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Remove(uint32_t index, uint32_t count);
};

// Destroys count entries starting at index and closes the gap.
void NamePairArray::BSTArray_Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        NamePair* items = static_cast<NamePair*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->~NamePair();
                ++items;
            }
            size = 0;
        }
    } else {
        NamePair* item = static_cast<NamePair*>(data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            item->~NamePair();
            ++item;
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NamePair));
        size -= count;
    }
}
}   // namespace f4m_1400db700

// @f4 0x1400dc560
// ExtraAttachedArrows3D::DataItem::ReplaceWithNULL   extradataobjects.h:3063
namespace f4m_1400dc560 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1400dc560
{
    explicit ScopedMemoryContext_1400dc560(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1400dc560() throw() { etMemContextS = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;     // 0x08
    char pad0c[0x28 - 0x0c];
    void* m_pkParent;               // 0x28
};

// TaskQueueInterface::QueueNodeDetach
void TaskQueueInterface_QueueNodeDetach(void* queue, NiAVObject* object) throw();
extern void* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x1400dc560
struct DataItem_1400dc560
{
    NiAVObject* spArrow3D;      // 0x00
    uint64_t uiTimeStamp;       // 0x08
    void* pSource;              // 0x10

    bool ReplaceWithNULL();
};

bool DataItem_1400dc560::ReplaceWithNULL()
{
    ScopedMemoryContext_1400dc560 scope(0x5e);
    bool result = false;
    if (spArrow3D)
    {
        result = true;
        if (spArrow3D->m_pkParent)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, spArrow3D);
    }
    NiAVObject* old = spArrow3D;
    if (old)
    {
        spArrow3D = 0;
        if (AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    uiTimeStamp = 0;
    pSource = 0;
    return result;
}
}   // namespace f4m_1400dc560

// @f4 0x1429a6500
// `dynamic initializer for 'fDestructionMassHealthMult''   extradataobjects.cpp:6138
namespace f4m_1429a6510 {
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);
}   // namespace f4m_1429a6510

// @f4 0x1429a6570
// `dynamic initializer for 'fHealthDataValue1''   extradataobjects.cpp:1108
namespace f4m_1429a6580 {
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
}   // namespace f4m_1429a6580

// @f4 0x1429a65e0
// `dynamic initializer for 'fHealthDataValue2''   extradataobjects.cpp:1111
namespace f4m_1429a65f0 {
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
}   // namespace f4m_1429a65f0

// @f4 0x1429a6650
// `dynamic initializer for 'fHealthDataValue3''   extradataobjects.cpp:1114
namespace f4m_1429a6660 {
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
}   // namespace f4m_1429a6660

// @f4 0x1429a66c0
// `dynamic initializer for 'fHealthDataValue4''   extradataobjects.cpp:1117
namespace f4m_1429a66d0 {
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
}   // namespace f4m_1429a66d0

// @f4 0x1429a6730
// `dynamic initializer for 'fHealthDataValue5''   extradataobjects.cpp:1120
namespace f4m_1429a6740 {
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
}   // namespace f4m_1429a6740

// @f4 0x1429a67a0
// `dynamic initializer for 'fHealthDataValue6''   extradataobjects.cpp:1123
namespace f4m_1429a67b0 {
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
}   // namespace f4m_1429a67b0

// @f4 0x1429a6810
// `dynamic initializer for 'fLeveledActorMultEasy''   extradataobjects.cpp:2603
namespace f4m_1429a6820 {
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
}   // namespace f4m_1429a6820

// @f4 0x1429a6880
// `dynamic initializer for 'fLeveledActorMultHard''   extradataobjects.cpp:2605
namespace f4m_1429a6890 {
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
}   // namespace f4m_1429a6890

// @f4 0x1429a68f0
// `dynamic initializer for 'fLeveledActorMultMedium''   extradataobjects.cpp:2604
namespace f4m_1429a6900 {
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
}   // namespace f4m_1429a6900

// @f4 0x1429a6960
// `dynamic initializer for 'fLeveledActorMultVeryHard''   extradataobjects.cpp:2606
namespace f4m_1429a6970 {
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
}   // namespace f4m_1429a6970

// @f4 0x1429a69d0
// `dynamic initializer for 'fLeveledLockMult''   extradataobjects.cpp:124
namespace f4m_1429a69e0 {
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
}   // namespace f4m_1429a69e0

// @f4 0x1429a6a80
// `dynamic initializer for 'fRefTranslationAlmostDonePercentSC''   extradataobjects.cpp:122
namespace f4m_1429a6a90 {
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
}   // namespace f4m_1429a6a90

// @f4 0x1429a6b30
// `dynamic initializer for 'iLockLevelMaxAverage''   extradataobjects.cpp:496
namespace f4m_1429a6b40 {
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
}   // namespace f4m_1429a6b40

// @f4 0x1429a6b90
// `dynamic initializer for 'iLockLevelMaxBarred''   extradataobjects.cpp:499
namespace f4m_1429a6ba0 {
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
}   // namespace f4m_1429a6ba0

// @f4 0x1429a6bf0
// `dynamic initializer for 'iLockLevelMaxChained''   extradataobjects.cpp:500
namespace f4m_1429a6c00 {
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
}   // namespace f4m_1429a6c00

// @f4 0x1429a6c50
// `dynamic initializer for 'iLockLevelMaxEasy''   extradataobjects.cpp:495
namespace f4m_1429a6c60 {
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
}   // namespace f4m_1429a6c60

// @f4 0x1429a6cb0
// `dynamic initializer for 'iLockLevelMaxHard''   extradataobjects.cpp:497
namespace f4m_1429a6cc0 {
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
}   // namespace f4m_1429a6cc0

// @f4 0x1429a6d10
// `dynamic initializer for 'iLockLevelMaxImpossible''   extradataobjects.cpp:503
namespace f4m_1429a6d20 {
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
}   // namespace f4m_1429a6d20

// @f4 0x1429a6d70
// `dynamic initializer for 'iLockLevelMaxInaccessible''   extradataobjects.cpp:502
namespace f4m_1429a6d80 {
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
}   // namespace f4m_1429a6d80

// @f4 0x1429a6dd0
// `dynamic initializer for 'iLockLevelMaxTerminal''   extradataobjects.cpp:501
namespace f4m_1429a6de0 {
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
}   // namespace f4m_1429a6de0

// @f4 0x1429a6e30
// `dynamic initializer for 'iLockLevelMaxVeryHard''   extradataobjects.cpp:498
namespace f4m_1429a6e40 {
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
}   // namespace f4m_1429a6e40

// @f4 0x1429a6e90
// `dynamic initializer for 'sHealthDataPrefixArmo1''   extradataobjects.cpp:1110
namespace f4m_1429a6ea0 {
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
}   // namespace f4m_1429a6ea0

// @f4 0x1429a6ef0
// `dynamic initializer for 'sHealthDataPrefixArmo2''   extradataobjects.cpp:1113
namespace f4m_1429a6f00 {
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
}   // namespace f4m_1429a6f00

// @f4 0x1429a6f50
// `dynamic initializer for 'sHealthDataPrefixArmo3''   extradataobjects.cpp:1116
namespace f4m_1429a6f60 {
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
}   // namespace f4m_1429a6f60

// @f4 0x1429a6fb0
// `dynamic initializer for 'sHealthDataPrefixArmo4''   extradataobjects.cpp:1119
namespace f4m_1429a6fc0 {
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
}   // namespace f4m_1429a6fc0

// @f4 0x1429a7010
// `dynamic initializer for 'sHealthDataPrefixArmo5''   extradataobjects.cpp:1122
namespace f4m_1429a7020 {
// src: PC_PDB_2019 0x1429a7020: sHealthDataPrefixArmo5. One definition, two functions: its dynamic initializer 0x1429a7020 and its atexit
// destructor 0x142b54d40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
}   // namespace f4m_1429a7020

// @f4 0x1429a7070
// `dynamic initializer for 'sHealthDataPrefixArmo6''   extradataobjects.cpp:1125
namespace f4m_1429a7080 {
// src: PC_PDB_2019 0x1429a7080: sHealthDataPrefixArmo6. One definition, two functions: its dynamic initializer 0x1429a7080 and its atexit
// destructor 0x142b54d80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");
}   // namespace f4m_1429a7080

// @f4 0x1429a70d0
// `dynamic initializer for 'sHealthDataPrefixWeap1''   extradataobjects.cpp:1109
namespace f4m_1429a70e0 {
// src: PC_PDB_2019 0x1429a70e0: sHealthDataPrefixWeap1. One definition, two functions: its dynamic initializer 0x1429a70e0 and its atexit
// destructor 0x142b54dc0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
}   // namespace f4m_1429a70e0

// @f4 0x1429a7130
// `dynamic initializer for 'sHealthDataPrefixWeap2''   extradataobjects.cpp:1112
namespace f4m_1429a7140 {
// src: PC_PDB_2019 0x1429a7140: sHealthDataPrefixWeap2. One definition, two functions: its dynamic initializer 0x1429a7140 and its atexit
// destructor 0x142b54e00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
}   // namespace f4m_1429a7140

// @f4 0x1429a7190
// `dynamic initializer for 'sHealthDataPrefixWeap3''   extradataobjects.cpp:1115
namespace f4m_1429a71a0 {
// src: PC_PDB_2019 0x1429a71a0: sHealthDataPrefixWeap3. One definition, two functions: its dynamic initializer 0x1429a71a0 and its atexit
// destructor 0x142b54e40.
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
}   // namespace f4m_1429a71a0

// @f4 0x1429a71f0
// `dynamic initializer for 'sHealthDataPrefixWeap4''   extradataobjects.cpp:1118
namespace f4m_1429a7200 {
// src: PC_PDB_2019 0x1429a7200: sHealthDataPrefixWeap4. One definition, two functions: its dynamic initializer 0x1429a7200 and its atexit
// destructor 0x142b54e80.
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
}   // namespace f4m_1429a7200

// @f4 0x1429a7250
// `dynamic initializer for 'sHealthDataPrefixWeap5''   extradataobjects.cpp:1121
namespace f4m_1429a7260 {
// src: PC_PDB_2019 0x1429a7260: sHealthDataPrefixWeap5. One definition, two functions: its dynamic initializer 0x1429a7260 and its atexit
// destructor 0x142b54ec0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
}   // namespace f4m_1429a7260

// @f4 0x1429a72b0
// `dynamic initializer for 'sHealthDataPrefixWeap6''   extradataobjects.cpp:1124
namespace f4m_1429a72c0 {
// src: PC_PDB_2019 0x1429a72c0: sHealthDataPrefixWeap6. One definition, two functions: its dynamic initializer 0x1429a72c0 and its atexit
// destructor 0x142b54f00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
}   // namespace f4m_1429a72c0

// @f4 0x1429a7310
// `dynamic initializer for 'sLockLevelNameAverage''   extradataobjects.cpp:486
namespace f4m_1429a7320 {
// src: PC_PDB_2019 0x1429a7320: sLockLevelNameAverage. One definition, two functions: its dynamic initializer 0x1429a7320 and its atexit
// destructor 0x142b54f40.
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
}   // namespace f4m_1429a7320

// @f4 0x1429a7370
// `dynamic initializer for 'sLockLevelNameBarred''   extradataobjects.cpp:492
namespace f4m_1429a7380 {
// src: PC_PDB_2019 0x1429a7380: sLockLevelNameBarred. One definition, two functions: its dynamic initializer 0x1429a7380 and its atexit
// destructor 0x142b54f80.
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
}   // namespace f4m_1429a7380

// @f4 0x1429a73d0
// `dynamic initializer for 'sLockLevelNameChained''   extradataobjects.cpp:493
namespace f4m_1429a73e0 {
// src: PC_PDB_2019 0x1429a73e0: sLockLevelNameChained. One definition, two functions: its dynamic initializer 0x1429a73e0 and its atexit
// destructor 0x142b54fc0.
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
}   // namespace f4m_1429a73e0

// @f4 0x1429a7430
// `dynamic initializer for 'sLockLevelNameEasy''   extradataobjects.cpp:485
namespace f4m_1429a7440 {
// src: PC_PDB_2019 0x1429a7440: sLockLevelNameEasy. One definition, two functions: its dynamic initializer 0x1429a7440 and its atexit
// destructor 0x142b55000.
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
}   // namespace f4m_1429a7440

// @f4 0x1429a7490
// `dynamic initializer for 'sLockLevelNameHard''   extradataobjects.cpp:487
namespace f4m_1429a74a0 {
// src: PC_PDB_2019 0x1429a74a0: sLockLevelNameHard. One definition, two functions: its dynamic initializer 0x1429a74a0 and its atexit
// destructor 0x142b55040.
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
}   // namespace f4m_1429a74a0

// @f4 0x1429a74f0
// `dynamic initializer for 'sLockLevelNameImpossible''   extradataobjects.cpp:491
namespace f4m_1429a7500 {
// src: PC_PDB_2019 0x1429a7500: sLockLevelNameImpossible. One definition, two functions: its dynamic initializer 0x1429a7500 and its atexit
// destructor 0x142b55080.
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
}   // namespace f4m_1429a7500

// @f4 0x1429a7550
// `dynamic initializer for 'sLockLevelNameInaccessible''   extradataobjects.cpp:490
namespace f4m_1429a7560 {
// src: PC_PDB_2019 0x1429a7560: sLockLevelNameInaccessible. One definition, two functions: its dynamic initializer 0x1429a7560 and its atexit
// destructor 0x142b550c0.
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
}   // namespace f4m_1429a7560

// @f4 0x1429a75b0
// `dynamic initializer for 'sLockLevelNameTerminal''   extradataobjects.cpp:489
namespace f4m_1429a75c0 {
// src: PC_PDB_2019 0x1429a75c0: sLockLevelNameTerminal. One definition, two functions: its dynamic initializer 0x1429a75c0 and its atexit
// destructor 0x142b55100.
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
}   // namespace f4m_1429a75c0

// @f4 0x1429a7610
// `dynamic initializer for 'sLockLevelNameVeryHard''   extradataobjects.cpp:488
namespace f4m_1429a7620 {
// src: PC_PDB_2019 0x1429a7620: sLockLevelNameVeryHard. One definition, two functions: its dynamic initializer 0x1429a7620 and its atexit
// destructor 0x142b55140.
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
}   // namespace f4m_1429a7620

// @f4 0x142b546b0
// `dynamic atexit destructor for 'fDestructionMassHealthMult''
namespace f4m_142b546c0 {
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);
}   // namespace f4m_142b546c0

// @f4 0x142b546f0
// `dynamic atexit destructor for 'fHealthDataValue1''
namespace f4m_142b54700 {
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
}   // namespace f4m_142b54700

// @f4 0x142b54730
// `dynamic atexit destructor for 'fHealthDataValue2''
namespace f4m_142b54740 {
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
}   // namespace f4m_142b54740

// @f4 0x142b54770
// `dynamic atexit destructor for 'fHealthDataValue3''
namespace f4m_142b54780 {
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
}   // namespace f4m_142b54780

// @f4 0x142b547b0
// `dynamic atexit destructor for 'fHealthDataValue4''
namespace f4m_142b547c0 {
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
}   // namespace f4m_142b547c0

// @f4 0x142b547f0
// `dynamic atexit destructor for 'fHealthDataValue5''
namespace f4m_142b54800 {
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
}   // namespace f4m_142b54800

// @f4 0x142b54830
// `dynamic atexit destructor for 'fHealthDataValue6''
namespace f4m_142b54840 {
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
}   // namespace f4m_142b54840

// @f4 0x142b54870
// `dynamic atexit destructor for 'fLeveledActorMultEasy''
namespace f4m_142b54880 {
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
}   // namespace f4m_142b54880

// @f4 0x142b548b0
// `dynamic atexit destructor for 'fLeveledActorMultHard''
namespace f4m_142b548c0 {
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
}   // namespace f4m_142b548c0

// @f4 0x142b548f0
// `dynamic atexit destructor for 'fLeveledActorMultMedium''
namespace f4m_142b54900 {
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
}   // namespace f4m_142b54900

// @f4 0x142b54930
// `dynamic atexit destructor for 'fLeveledActorMultVeryHard''
namespace f4m_142b54940 {
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
}   // namespace f4m_142b54940

// @f4 0x142b54970
// `dynamic atexit destructor for 'fLeveledLockMult''
namespace f4m_142b54980 {
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
}   // namespace f4m_142b54980

// @f4 0x142b549b0
// `dynamic atexit destructor for 'fRefTranslationAlmostDonePercentSC''
namespace f4m_142b549c0 {
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
}   // namespace f4m_142b549c0

// @f4 0x142b549f0
// `dynamic atexit destructor for 'iLockLevelMaxAverage''
namespace f4m_142b54a00 {
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
}   // namespace f4m_142b54a00

// @f4 0x142b54a30
// `dynamic atexit destructor for 'iLockLevelMaxBarred''
namespace f4m_142b54a40 {
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
}   // namespace f4m_142b54a40

// @f4 0x142b54a70
// `dynamic atexit destructor for 'iLockLevelMaxChained''
namespace f4m_142b54a80 {
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
}   // namespace f4m_142b54a80

// @f4 0x142b54ab0
// `dynamic atexit destructor for 'iLockLevelMaxEasy''
namespace f4m_142b54ac0 {
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
}   // namespace f4m_142b54ac0

// @f4 0x142b54af0
// `dynamic atexit destructor for 'iLockLevelMaxHard''
namespace f4m_142b54b00 {
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
}   // namespace f4m_142b54b00

// @f4 0x142b54b30
// `dynamic atexit destructor for 'iLockLevelMaxImpossible''
namespace f4m_142b54b40 {
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
}   // namespace f4m_142b54b40

// @f4 0x142b54b70
// `dynamic atexit destructor for 'iLockLevelMaxInaccessible''
namespace f4m_142b54b80 {
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
}   // namespace f4m_142b54b80

// @f4 0x142b54bb0
// `dynamic atexit destructor for 'iLockLevelMaxTerminal''
namespace f4m_142b54bc0 {
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
}   // namespace f4m_142b54bc0

// @f4 0x142b54bf0
// `dynamic atexit destructor for 'iLockLevelMaxVeryHard''
namespace f4m_142b54c00 {
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
}   // namespace f4m_142b54c00

// @f4 0x142b54c30
// `dynamic atexit destructor for 'sHealthDataPrefixArmo1''
namespace f4m_142b54c40 {
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
}   // namespace f4m_142b54c40

// @f4 0x142b54c70
// `dynamic atexit destructor for 'sHealthDataPrefixArmo2''
namespace f4m_142b54c80 {
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
}   // namespace f4m_142b54c80

// @f4 0x142b54cb0
// `dynamic atexit destructor for 'sHealthDataPrefixArmo3''
namespace f4m_142b54cc0 {
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
}   // namespace f4m_142b54cc0

// @f4 0x142b54cf0
// `dynamic atexit destructor for 'sHealthDataPrefixArmo4''
namespace f4m_142b54d00 {
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
}   // namespace f4m_142b54d00

// @f4 0x142b54d30
// `dynamic atexit destructor for 'sHealthDataPrefixArmo5''
namespace f4m_142b54d40 {
// src: PC_PDB_2019 0x1429a7020: sHealthDataPrefixArmo5. One definition, two functions: its dynamic initializer 0x1429a7020 and its atexit
// destructor 0x142b54d40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo5("sHealthDataPrefixArmo5", "Super Duper Fine");
}   // namespace f4m_142b54d40

// @f4 0x142b54d70
// `dynamic atexit destructor for 'sHealthDataPrefixArmo6''
namespace f4m_142b54d80 {
// src: PC_PDB_2019 0x1429a7080: sHealthDataPrefixArmo6. One definition, two functions: its dynamic initializer 0x1429a7080 and its atexit
// destructor 0x142b54d80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo6("sHealthDataPrefixArmo6", "Ultra Fine");
}   // namespace f4m_142b54d80

// @f4 0x142b54db0
// `dynamic atexit destructor for 'sHealthDataPrefixWeap1''
namespace f4m_142b54dc0 {
// src: PC_PDB_2019 0x1429a70e0: sHealthDataPrefixWeap1. One definition, two functions: its dynamic initializer 0x1429a70e0 and its atexit
// destructor 0x142b54dc0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap1("sHealthDataPrefixWeap1", "Fine");
}   // namespace f4m_142b54dc0

// @f4 0x142b54df0
// `dynamic atexit destructor for 'sHealthDataPrefixWeap2''
namespace f4m_142b54e00 {
// src: PC_PDB_2019 0x1429a7140: sHealthDataPrefixWeap2. One definition, two functions: its dynamic initializer 0x1429a7140 and its atexit
// destructor 0x142b54e00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap2("sHealthDataPrefixWeap2", "Very Fine");
}   // namespace f4m_142b54e00

// @f4 0x142b54e30
// `dynamic atexit destructor for 'sHealthDataPrefixWeap3''
namespace f4m_142b54e40 {
// src: PC_PDB_2019 0x1429a71a0: sHealthDataPrefixWeap3. One definition, two functions: its dynamic initializer 0x1429a71a0 and its atexit
// destructor 0x142b54e40.
SettingT<GameSettingCollection> sHealthDataPrefixWeap3("sHealthDataPrefixWeap3", "Extra Fine");
}   // namespace f4m_142b54e40

// @f4 0x142b54e70
// `dynamic atexit destructor for 'sHealthDataPrefixWeap4''
namespace f4m_142b54e80 {
// src: PC_PDB_2019 0x1429a7200: sHealthDataPrefixWeap4. One definition, two functions: its dynamic initializer 0x1429a7200 and its atexit
// destructor 0x142b54e80.
SettingT<GameSettingCollection> sHealthDataPrefixWeap4("sHealthDataPrefixWeap4", "Super Fine");
}   // namespace f4m_142b54e80

// @f4 0x142b54eb0
// `dynamic atexit destructor for 'sHealthDataPrefixWeap5''
namespace f4m_142b54ec0 {
// src: PC_PDB_2019 0x1429a7260: sHealthDataPrefixWeap5. One definition, two functions: its dynamic initializer 0x1429a7260 and its atexit
// destructor 0x142b54ec0.
SettingT<GameSettingCollection> sHealthDataPrefixWeap5("sHealthDataPrefixWeap5", "Super Duper Fine");
}   // namespace f4m_142b54ec0

// @f4 0x142b54ef0
// `dynamic atexit destructor for 'sHealthDataPrefixWeap6''
namespace f4m_142b54f00 {
// src: PC_PDB_2019 0x1429a72c0: sHealthDataPrefixWeap6. One definition, two functions: its dynamic initializer 0x1429a72c0 and its atexit
// destructor 0x142b54f00.
SettingT<GameSettingCollection> sHealthDataPrefixWeap6("sHealthDataPrefixWeap6", "Ultra Fine");
}   // namespace f4m_142b54f00

// @f4 0x142b54f30
// `dynamic atexit destructor for 'sLockLevelNameAverage''
namespace f4m_142b54f40 {
// src: PC_PDB_2019 0x1429a7320: sLockLevelNameAverage. One definition, two functions: its dynamic initializer 0x1429a7320 and its atexit
// destructor 0x142b54f40.
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
}   // namespace f4m_142b54f40

// @f4 0x142b54f70
// `dynamic atexit destructor for 'sLockLevelNameBarred''
namespace f4m_142b54f80 {
// src: PC_PDB_2019 0x1429a7380: sLockLevelNameBarred. One definition, two functions: its dynamic initializer 0x1429a7380 and its atexit
// destructor 0x142b54f80.
SettingT<GameSettingCollection> sLockLevelNameBarred("sLockLevelNameBarred", "Barred");
}   // namespace f4m_142b54f80

// @f4 0x142b54fb0
// `dynamic atexit destructor for 'sLockLevelNameChained''
namespace f4m_142b54fc0 {
// src: PC_PDB_2019 0x1429a73e0: sLockLevelNameChained. One definition, two functions: its dynamic initializer 0x1429a73e0 and its atexit
// destructor 0x142b54fc0.
SettingT<GameSettingCollection> sLockLevelNameChained("sLockLevelNameChained", "Chained");
}   // namespace f4m_142b54fc0

// @f4 0x142b54ff0
// `dynamic atexit destructor for 'sLockLevelNameEasy''
namespace f4m_142b55000 {
// src: PC_PDB_2019 0x1429a7440: sLockLevelNameEasy. One definition, two functions: its dynamic initializer 0x1429a7440 and its atexit
// destructor 0x142b55000.
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
}   // namespace f4m_142b55000

// @f4 0x142b55030
// `dynamic atexit destructor for 'sLockLevelNameHard''
namespace f4m_142b55040 {
// src: PC_PDB_2019 0x1429a74a0: sLockLevelNameHard. One definition, two functions: its dynamic initializer 0x1429a74a0 and its atexit
// destructor 0x142b55040.
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
}   // namespace f4m_142b55040

// @f4 0x142b55070
// `dynamic atexit destructor for 'sLockLevelNameImpossible''
namespace f4m_142b55080 {
// src: PC_PDB_2019 0x1429a7500: sLockLevelNameImpossible. One definition, two functions: its dynamic initializer 0x1429a7500 and its atexit
// destructor 0x142b55080.
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Requires Key");
}   // namespace f4m_142b55080

// @f4 0x142b550b0
// `dynamic atexit destructor for 'sLockLevelNameInaccessible''
namespace f4m_142b550c0 {
// src: PC_PDB_2019 0x1429a7560: sLockLevelNameInaccessible. One definition, two functions: its dynamic initializer 0x1429a7560 and its atexit
// destructor 0x142b550c0.
SettingT<GameSettingCollection> sLockLevelNameInaccessible("sLockLevelNameinaccessible", "Inaccessible");
}   // namespace f4m_142b550c0

// @f4 0x142b550f0
// `dynamic atexit destructor for 'sLockLevelNameTerminal''
namespace f4m_142b55100 {
// src: PC_PDB_2019 0x1429a75c0: sLockLevelNameTerminal. One definition, two functions: its dynamic initializer 0x1429a75c0 and its atexit
// destructor 0x142b55100.
SettingT<GameSettingCollection> sLockLevelNameTerminal("sLockLevelNameTerminal", "Requires Terminal");
}   // namespace f4m_142b55100

// @f4 0x142b55130
// `dynamic atexit destructor for 'sLockLevelNameVeryHard''
namespace f4m_142b55140 {
// src: PC_PDB_2019 0x1429a7620: sLockLevelNameVeryHard. One definition, two functions: its dynamic initializer 0x1429a7620 and its atexit
// destructor 0x142b55140.
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
}   // namespace f4m_142b55140
