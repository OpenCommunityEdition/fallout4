#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "TESForm.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f4fe90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f4fea0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f4fea0

// @f4 0x140f4fee0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f4fef0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f4fef0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f4fef0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f4fef0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140f4fef0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140f4fef0** item)
{
    EntryManager140f4fef0* manager = DAT_1458cd0a0;
    Entry140f4fef0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f4fef0

// @f4 0x140f4ff30
// Crime::Crime   alarmpackage.cpp:46
namespace f4m_140f4ff40 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct CrimeWitnessArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ActorHandle
{
    unsigned int value;
    ActorHandle() : value(0) {}
};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
struct AITimeStamp
{
    float m_time;
    AITimeStamp() : m_time(-FLT_MAX) {}
};
class Calendar { public: unsigned int GetDaysPassed() const; };
extern Calendar* DAT_1458d0ac0;
class Crime
{
public:
    unsigned int iRefCount;
    int ecrime;
    ActorHandle hCrimetarget, hCriminal;
    bool breported;
    void* pObjectStolen;
    unsigned int iNumberstolen;
    CrimeWitnessArray pActorsknowofCrime;
    void* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    void* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
    Crime();
};
// src: PC_PDB_2019 0x140f4ff40
Crime::Crime() : Lock(BSReadWriteLock())
{
    iRefCount = 0;
    ecrime = -1;
    hCrimetarget.value = hCriminal.value = 0;
    breported = false;
    pObjectStolen = 0;
    iNumberstolen = 0;
    pOwnership = 0;
    iCrimeNumber = 0;
    iCrimeStamp = 0;
    fCrimeTimeStamp.m_time = -FLT_MAX;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    bCanNotRemove = false;
    iNumberComments = 0;
    iValue = 1;
    fWeight = 0.0f;
    bProcessed = false;
    iCrimeDay = DAT_1458d0ac0->GetDaysPassed();
}
}   // namespace f4m_140f4ff40

// @f4 0x140f4ffe0
// Crime::Crime   alarmpackage.cpp:76
namespace f4m_140f4fff0 {
// The handle value types.  src: PC_PDB_2019 (BSPointerHandle<T,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class TESObjectREFR;
class Actor;
class TESFaction;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFile;
struct TESFileContainer {
    TESFile** files;
};
// src: PC_PDB_2019 (layout)
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject : public TESForm {
};

// Form type 0x2D: an actor base (NPC_).  src: modding community (form type list)
enum { FORM_TYPE_NPC = 0x2D };

// Instance data of an object; virtual names are from the modding community.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual float GetWeight() const;
    virtual int GetValue() const;
};

template <class T> class BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

// src: PC_PDB_2019 (layout)
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};
class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

enum CALENDAR_MONTH : int;
class Calendar {
public:
    static Calendar* pinstanceS;   // DAT_1458d0ac0

    unsigned int GetYear() const;
    CALENDAR_MONTH GetMonth() const;
    unsigned int GetDaysPassed() const;
};
// The day of the month (reasoned: not in the symbols; reads the day global, 17 by default).
char Calendar_GetDay(const Calendar* apCalendar);
extern Calendar* DAT_1458d0ac0;   // Calendar::pinstanceS

// src: PC_PDB_2019 (name only); the field is reasoned: the next crime number.
class ProcessLists {
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    unsigned int iCrimeNumber;   // name is a guess
};
extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

// The current game time (placeholder name).
extern float AITimer_fTimer;

extern SettingT<GameSettingCollection> iCrimeGoldStealHorse;

// src: PC_PDB_2019 (BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>); the allocator and the count are
// modelled as members (the constructors are not in the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&kAllocator);
        BSTArrayBase_ctor(&kBase);
    }

    Allocator kAllocator;
    BSTArrayBase kBase;
};

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes; the field names are reasoned).
class BSReadWriteLock {
public:
    BSReadWriteLock();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (AITimeStamp, 4 bytes)
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    float fTime;   // name is a guess
};

namespace PackageNS {
enum CRIME_TYPE : int;
}

// src: PC_PDB_2019 (layout and names)
class Crime {
public:
    Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
          BGSObjectInstance* apObject, int ainumb, TESForm* apownership);

    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    BSPointerHandle<TESObjectREFR> hCrimetarget;
    BSPointerHandle<Actor> hCriminal;
    bool breported;
    TESBoundObject* pObjectStolen;
    unsigned int iNumberstolen;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> pActorsknowofCrime;
    TESForm* pOwnership;
    unsigned int iCrimeNumber;
    bool bguardrespond;
    unsigned int iCrimeStamp;
    AITimeStamp fCrimeTimeStamp;
    unsigned int iCrimeGoldAdded;
    TESFaction* pCrimeFaction;
    bool bCanNotRemove;
    unsigned short iNumberComments;
    unsigned int iValue;
    float fWeight;
    bool bProcessed;
    unsigned int iCrimeDay;
    BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x140f4fff0
Crime::Crime(PackageNS::CRIME_TYPE aeCrime, BSPointerHandle<TESObjectREFR> ahTarget, BSPointerHandle<Actor> ahActor,
             BGSObjectInstance* apObject, int ainumb, TESForm* apownership)
{
    ecrime = aeCrime;
    iRefCount = 0;
    hCriminal = ahActor;
    hCrimetarget = ahTarget;
    breported = false;
    if (apObject) {
        pObjectStolen = static_cast<TESBoundObject*>(apObject->pObject);
    } else {
        pObjectStolen = 0;
    }
    iNumberstolen = ainumb;
    pOwnership = apownership;
    unsigned int uiNumber = DAT_1458cee98->iCrimeNumber++;
    iCrimeNumber = uiNumber;
    bguardrespond = false;
    iCrimeGoldAdded = 0;
    pCrimeFaction = 0;
    Calendar* pCalendar = DAT_1458d0ac0;
    unsigned int uiYear = pCalendar->GetYear();
    char cDay = Calendar_GetDay(pCalendar);
    iCrimeStamp = ((uiYear << 4 | pCalendar->GetMonth()) << 9) | cDay;
    fCrimeTimeStamp.fTime = AITimer_fTimer;
    bCanNotRemove = false;
    iNumberComments = 0;
    if (pObjectStolen) {
        if (pObjectStolen->cFormType == FORM_TYPE_NPC) {
            iValue = iCrimeGoldStealHorse.uValue.i;
        } else {
            if (apObject && apObject->spInstanceData.pPtr) {
                iValue = apObject->spInstanceData.pPtr->GetValue() * iNumberstolen;
                fWeight = apObject->spInstanceData.pPtr->GetWeight() * iNumberstolen;
            } else {
                iValue = TESValueForm::GetFormValue(pObjectStolen, 0) * iNumberstolen;
                fWeight = TESWeightForm::GetFormWeight(pObjectStolen, 0) * iNumberstolen;
            }
        }
    } else {
        iValue = 1;
        fWeight = 0.0f;
    }
    bProcessed = false;
    iCrimeDay = DAT_1458d0ac0->GetDaysPassed();
}
}   // namespace f4m_140f4fff0

// @f4 0x140f50190
// Crime::~Crime   alarmpackage.cpp:160
namespace f4m_140f501a0 {
class Actor;
class Crime;
class ExtraDataList;
class ProcessLists;
class TESFaction;
class TESObjectREFR;
class TESBoundObject;
class TESForm;

class StopActorsRespondingToCrimeVisitor {
public:
    StopActorsRespondingToCrimeVisitor(Crime *apCrime) throw() : pCrime(apCrime) {}
    Crime *pCrime;
};

extern void ProcessLists_ForAllProcessArrays(ProcessLists const *self, StopActorsRespondingToCrimeVisitor &aVisitor) throw();
extern void Crime_ClearActorKnowList(Crime *self) throw();
extern void ProcessLists_RemoveCrimeGlobalCrimeList(ProcessLists *self, Crime *apCrime) throw();
extern bool ProcessLists_IsEnemyFactionofOtherCrime(ProcessLists *self, TESFaction *apFaction, Crime *apCrime) throw();
extern void TESFaction_SetPCAnEnemy(TESFaction *self, bool abVal, bool abClearCrime) throw();
extern void TESFaction_RemoveResistArrestTimeStamp(TESFaction *self) throw();
extern bool BSPointerHandleManagerInterface_GetSmartPointer(void *aHandle, void *spSmartPointerOut) throw();
extern BSSimpleList<Crime *> *ExtraDataList_GetPlayerCrimeList(ExtraDataList *self) throw();
extern void BSSimpleList_Remove(BSSimpleList<Crime *> *self, Crime *const &item, void *apDeallocateFn, void *apArg) throw();
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();

struct TESDataHandler {
    char pad[0x100d];
    bool bClearingData;
};
extern TESDataHandler *DAT_1458cf080;
extern ProcessLists *DAT_1458cee98;

struct PlayerCharacter {
    char pad[0xcf8];
    Crime *pResistArrestCrime;
    char pad2[0xdff - 0xd00];
    unsigned char flags;
};
extern PlayerCharacter *pPlayer;

struct BSHandleRefObject {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    void DecRefCount() throw() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[5];
    BSHandleRefObject refs;
    char pad30[0x100 - 0x30];
    ExtraDataList *extraList;
};

template <class T> struct NiHolder {
    T *ptr;
    ~NiHolder() throw() {
        if (ptr)
            ptr->refs.DecRefCount();
    }
};

struct ObjectRefHandle {
    unsigned value;
};
struct ActorHandle {
    unsigned value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    __forceinline ~BSTArray() throw() {
        Clear();
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class Crime {
public:
    ~Crime();
    void ClearActorKnowList() { Crime_ClearActorKnowList(this); }

    unsigned iRefCount;
    int ecrime;
    ObjectRefHandle hCrimetarget;
    ActorHandle hCriminal;
    bool breported;
    TESBoundObject *pObjectStolen;
    unsigned iNumberstolen;
    BSTArray<ActorHandle> pActorsknowofCrime;
    TESForm *pOwnership;
    unsigned iCrimeNumber;
    bool bguardrespond;
    unsigned iCrimeStamp;
    float fCrimeTimeStamp;
    unsigned iCrimeGoldAdded;
    TESFaction *pCrimeFaction;
};

// src: PC_PDB_2019 0x140f501a0
Crime::~Crime() {
    if (DAT_1458cf080 && !DAT_1458cf080->bClearingData) {
        StopActorsRespondingToCrimeVisitor StopActors(this);
        ProcessLists_ForAllProcessArrays(DAT_1458cee98, StopActors);
        ClearActorKnowList();
        ProcessLists_RemoveCrimeGlobalCrimeList(DAT_1458cee98, this);
        if (pCrimeFaction && !ProcessLists_IsEnemyFactionofOtherCrime(DAT_1458cee98, pCrimeFaction, this)) {
            TESFaction_SetPCAnEnemy(pCrimeFaction, false, false);
            TESFaction_RemoveResistArrestTimeStamp(pCrimeFaction);
        }
        TESObjectREFR *pTarget = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&hCrimetarget, &pTarget);
        NiHolder<TESObjectREFR> spcrimetarget = { pTarget };
        if (spcrimetarget.ptr) {
            BSSimpleList<Crime *> *list = ExtraDataList_GetPlayerCrimeList(spcrimetarget.ptr->extraList);
            if (list)
                BSSimpleList_Remove(list, this, 0, 0);
            Actor *actor = spcrimetarget.ptr->formType == 0x41 ? reinterpret_cast<Actor *>(spcrimetarget.ptr) : 0;
            if (actor) {
                Actor_SetAngryAtPlayer(actor, false);
                list = ExtraDataList_GetPlayerCrimeList(reinterpret_cast<TESObjectREFR *>(actor)->extraList);
                if (list)
                    BSSimpleList_Remove(list, this, 0, 0);
            }
        }
        if (this == pPlayer->pResistArrestCrime) {
            pPlayer->pResistArrestCrime = 0;
            pPlayer->flags &= ~4;
        }
        hCrimetarget.value = 0;
        hCriminal.value = 0;
    }
}
}   // namespace f4m_140f501a0

// @f4 0x140f50370
// Crime::DoesActorKnowaboutCrime   alarmpackage.cpp:290
namespace f4m_140f50380 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() { if (lock) lock->UnlockRead(); }
};

class Actor;
template <int A, int B> class BSUntypedPointerHandle { public: uint32_t handle; BSUntypedPointerHandle(const BSUntypedPointerHandle& r) : handle(r.handle) {} };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class Crime {
public:
    uint8_t unk00[0x28];
    struct HandleArray {
        uint32_t* data;
        uint64_t capacity;
        uint32_t size;
        uint32_t Find(const uint32_t& h) const
        {
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size; ++i)
            {
                if (found != 0xFFFFFFFF) break;
                if (data[i] == h) found = i;
            }
            return found;
        }
    } actors;
    uint8_t unk40[0x7c - 0x40];
    BSReadWriteLock lock;
    bool DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};


// src: PC_PDB_2019 0x140f50380
bool Crime::DoesActorKnowaboutCrime(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&lock));
    return actors.Find(ahActor.handle) != 0xFFFFFFFF;
}
}   // namespace f4m_140f50380

// @f4 0x140f505b0
// Crime::ClearActorKnowList   alarmpackage.cpp:322
namespace f4m_140f505c0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void IncRefHandle() throw() { _InterlockedIncrement(&refCount); }
  void DecRefHandle() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class AIProcess;
class ExtraDataList;
class Crime;
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData0[0x100 - 0x30];
  ExtraDataList *extraList;
  char actorData1[0x300 - 0x108];
  AIProcess *currentProcess;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefHandle();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefHandle();
      ptr = apObject;
      if (pOld)
        pOld->DecRefHandle();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
  unsigned owner;
  unsigned lockCount;
};
class BSAutoWriteLock {
  BSReadWriteLock *lock;

public:
  BSAutoWriteLock(BSReadWriteLock *p) : lock(p) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class AIProcess {
public:
  Crime *GetCrimeReaction() throw();
  void SetCrimeReaction(Crime *apCrime) throw();
};
class ExtraDataList {
public:
  BSSimpleList<Crime *> *GetPlayerCrimeList() throw();
};
template <> class BSSimpleList<Crime *> {
public:
  Crime *m_item;
  BSSimpleList<Crime *> *m_pkNext;
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<Crime *> *, void *), void *apArg) throw();
};
class MemoryManager {
public:
  void Deallocate(void *apMem, bool abAlignmentRequired) throw();
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();

typedef BSSimpleList<Crime *> CrimeList;
static __forceinline void FreeNode(CrimeList *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(node, false);
}
static __forceinline void RemoveCrime(CrimeList *head, Crime *ref) {
  if (head->m_pkNext || head->m_item) {
    CrimeList *node = head;
    CrimeList *previous = head;
    do {
      if (node->m_item == ref) {
        if (node == head) {
          CrimeList *second = head->m_pkNext;
          if (second) {
            head->m_pkNext = second->m_pkNext;
            head->m_item = second->m_item;
            FreeNode(second);
          } else {
            head->m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          FreeNode(node);
        }
        return;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}

struct ActorHandleArray {
  ActorHandle *data;
  unsigned capacity;
  char pad[4];
  unsigned size;
};

class Crime {
public:
  unsigned iRefCount;
  int ecrime;
  unsigned hCrimetarget;
  ActorHandle hCriminal;
  bool breported;
  void *pObjectStolen;
  unsigned iNumberstolen;
  ActorHandleArray pActorsknowofCrime;
  void *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  unsigned iCrimeStamp;
  float fCrimeTimeStamp;
  unsigned iCrimeGoldAdded;
  void *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned iValue;
  float fWeight;
  bool bProcessed;
  unsigned iCrimeDay;
  BSReadWriteLock Lock;
  void ClearActorKnowList();
};

// src: PC_PDB_2019 0x140f505c0
void Crime::ClearActorKnowList() {
  BSAutoWriteLock lock(&Lock);
  for (unsigned i = 0; i < pActorsknowofCrime.size; ++i) {
    NiPointer<Actor> spact;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        pActorsknowofCrime.data[i], spact);
    if (spact) {
      if (spact->currentProcess &&
          spact->currentProcess->GetCrimeReaction() == this)
        spact->currentProcess->SetCrimeReaction(0);
      CrimeList *list = spact->extraList->GetPlayerCrimeList();
      if (list)
        RemoveCrime(list, this);
    }
  }
  iRefCount = 0;
}
}   // namespace f4m_140f505c0

// @f4 0x140f50a40
// Crime::IsCrimeViolent   alarmpackage.cpp:207
namespace f4m_140f50a50 {
// Reasoned: 1 when the state at 0x04 is 3 or 4, else 0.
struct FUN_140f50a50_Object
{
    uint32_t Crime_IsCrimeViolent() const;

    uint32_t unk00;
    int32_t  state; // 0x04
};

uint32_t FUN_140f50a50_Object::Crime_IsCrimeViolent() const
{
    bool result = false;
    int32_t s = state;
    if (s >= 3 && s <= 4)
        result = true;
    return result;
}
}   // namespace f4m_140f50a50

// @f4 0x140f50dc0
// Crime::LoadGame   alarmpackage.cpp:380
namespace f4m_140f50dd0 {
// Loads a saved record from a save-game reader: plain fields, three forms, a counted list of form IDs, and two
// fields that only exist in newer save versions.

// src: RTTI TESBoundObject
class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI TESFaction
class TESFaction : public TESForm
{
public:
    virtual ~TESFaction();
};

// The save-game reader.
class Reader_140f50dd0
{
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();
};

void BGSLoadGameBuffer_LoadDataEndian(Reader_140f50dd0* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader_140f50dd0* reader, uint32_t* value);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(Reader_140f50dd0* reader);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadFormID_2(Reader_140f50dd0* reader, uint32_t* formID);
void BGSLoadGameBuffer_LoadFormID_3(Reader_140f50dd0* reader, uint32_t* value);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader_140f50dd0* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// A growable array of form IDs: the shared BSTArray heap block and count.
struct FormIDArray_140f50dd0
{
    BSTArrayHeapAllocator heap; // 00
    BSTArrayBase base;          // 10
};

struct Record_140f50dd0
{
    uint32_t unk00;                 // 00
    uint32_t unk04;                 // 04
    uint32_t unk08;                 // 08
    uint32_t unk0c;                 // 0C
    uint8_t unk10;                  // 10
    TESBoundObject* boundObject;    // 18
    uint32_t unk20;                 // 20
    FormIDArray_140f50dd0 formIDs;  // 28
    TESForm* form;                  // 40
    uint32_t unk48;                 // 48
    uint8_t unk4c;                  // 4C
    uint32_t unk50;                 // 50
    uint32_t unk54;                 // 54
    uint32_t unk58;                 // 58
    TESFaction* faction;            // 60
    uint8_t unk68;                  // 68
    uint16_t unk6a;                 // 6A
    uint32_t unk6c;                 // 6C
    uint32_t unk70;                 // 70
    uint8_t unk74;                  // 74
    uint32_t unk78;                 // 78
};

void AITimeStamp_LoadGame(uint32_t* field, Reader_140f50dd0* reader);
void BSTArray_SetSize(FormIDArray_140f50dd0* array, uint32_t count);

void Crime_LoadGame(Record_140f50dd0* record, Reader_140f50dd0* reader)
{
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk00, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk04, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk10, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk20, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk48, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk4c, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk50, 4, 4);
    AITimeStamp_LoadGame(&record->unk54, reader);
    BGSLoadGameBuffer_LoadFormID_3(reader, &record->unk08);
    BGSLoadGameBuffer_LoadFormID_2(reader, &record->unk0c);
    record->boundObject = dynamic_cast<TESBoundObject*>(ReadForm(reader));
    record->form = ReadForm(reader);

    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(reader);
    BSTArray_SetSize(&record->formIDs, count);
    for (uint32_t i = 0; i < count; ++i)
        BGSLoadGameBuffer_LoadFormID_2(reader, &((uint32_t*)record->formIDs.heap.data)[i]);

    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk58, 4, 4);
    record->faction = dynamic_cast<TESFaction*>(ReadForm(reader));
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk68, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk6a, 2, 2);
    if (reader->GetVersion() >= 0x1B)
        BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk74, 1, 1);
    if (reader->GetVersion() >= 0x22)
        BGSLoadGameBuffer_LoadDataEndian(reader, &record->unk78, 4, 4);
}
}   // namespace f4m_140f50dd0

// @f4 0x140f51010
// Crime::CalculateValueofStolenItem   alarmpackage.cpp:124
namespace f4m_140f51020 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
};
int Crime_CalculateValueofStolenItem(const UnknownRecord* record)
{
    return record->unk6c;
}
}   // namespace f4m_140f51020

// @f4 0x140f51020
// AlarmPackage::AlarmPackage   alarmpackage.cpp:413
namespace f4m_140f51030 {
extern const void* const DAT_142d4a128[];
extern uint8_t* TESPackage_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeAlarmPackage(uint8_t* fields) {
    TESPackage_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = DAT_142d4a128;
    *reinterpret_cast<uint64_t*>(fields + 0xc8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0xd0) = 0;
    return fields;
}
}   // namespace f4m_140f51030

// @f4 0x140f51060
// AlarmPackage::AlarmPackage   alarmpackage.cpp:418
namespace f4m_140f51070 {
extern void TESPackage_ctor(void *package);
extern const void *const DAT_142d4a128[];

// src: RTTI AlarmPackage; reasoned initialization of its optional reference.
void *InitializeAlarmPackage(void *package, void *reference) {
  TESPackage_ctor(package);
  uint8_t *data = static_cast<uint8_t *>(package);
  *reinterpret_cast<const void *const **>(data) = DAT_142d4a128;
  *reinterpret_cast<void **>(data + 0xC8) = 0;
  *reinterpret_cast<void **>(data + 0xD0) = 0;
  if (reference)
    *reinterpret_cast<void **>(data + 0xC8) = reference;
  data[0xD8] = 0;
  return package;
}
}   // namespace f4m_140f51070

// @f4 0x140f510c0
// AlarmPackage::~AlarmPackage   alarmpackage.cpp:426
namespace f4m_140f510d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AlarmEntry;

struct AlarmList
{
    AlarmEntry* value;
    AlarmList* next;

    void BSSimpleList_dtor();
};

struct AlarmPackage
{
    const void* const* dispatch;
    std::aligned_storage<0xc0, 8>::type packageState;
    AlarmList alarms;
};

extern const void* const DAT_142d4a128[];
void TESPackage_dtor(AlarmPackage* package);

inline void ReleaseListNode(AlarmList* node)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}

void AlarmPackage_dtor(AlarmPackage* package)
{
    package->dispatch = DAT_142d4a128;
    AlarmList& alarms = package->alarms;
    while (alarms.next)
    {
        AlarmList* remaining = alarms.next->next;
        alarms.next->next = 0;
        AlarmList* detached = alarms.next;
        if (detached)
        {
            detached->BSSimpleList_dtor();
            ReleaseListNode(detached);
        }
        alarms.next = remaining;
    }
    alarms.value = 0;
    alarms.BSSimpleList_dtor();
    TESPackage_dtor(package);
}
}   // namespace f4m_140f510d0

// @f4 0x140f51190
// AlarmPackage::Copy   alarmpackage.cpp:434
namespace f4m_140f511a0 {
typedef uint64_t vfunc_t(...);

class AlarmPackage;
class MemoryManager;
class TESForm;
class AlarmPackage {
public:
    virtual void Copy(TESForm * apCopy);
};
class MemoryManager {
    friend class AlarmPackage;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    virtual void Copy(TESForm *);
};

extern uint8_t DAT_1436cb140;
extern uint8_t DAT_143794be8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void BSSimpleList_RemoveAll(uint8_t *, vfunc_t *, uint8_t *);

int64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

// src: PC_PDB_2019 0x140f511a0
void AlarmPackage::Copy(TESForm * apCopy)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCopy;
    int64_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    int64_t v3;
    uint64_t *v4;
    uint64_t *v5;

    ((TESForm *)((uint8_t *)self))->TESForm::Copy((TESForm *)(a1));
    v3 = *(int64_t *)(self + 0xd0);
    while (v3 != 0) {
        v3 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 8);
        *(uint64_t *)(*(int64_t *)(self + 0xd0) + 8) = 0;
        this_00 = *(uint8_t **)(self + 0xd0);
        if (this_00 != (uint8_t *)0x0) {
            BSSimpleList_RemoveAll(this_00,(vfunc_t *)0x0, (uint8_t *)0x0);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_00), false);
        }
        *(int64_t *)(self + 0xd0) = v3;
    }
    *(uint64_t *)(self + 200) = 0;
    v3 = RTDynamicCast(a1,0,(uint8_t **)(&DAT_1436cb140), (uint8_t **)(&DAT_143794be8),0);
    if (v3 != 0) {
        for (v1 = (int64_t *)(v3 + 200); (v1 != (int64_t *)0x0 && (v3 = *v1, v3 != 0)); v1 = (int64_t *)v1[1]) {
            if (*(int64_t *)(self + 200) != 0) {
                if (DAT_1438cce00 != 2) {
                    MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                }
                v4 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false))));
                if (v4 != (uint64_t *)0x0) {
                    v2 = *(uint64_t *)(self + 200);
                    v4[1] = 0;
                    *v4 = v2;
                    v5 = v4;
                }
                else {
                    v5 = (uint64_t *)0x0;
                }
                v5[1] = *(uint64_t *)(self + 0xd0);
                *(uint64_t **)(self + 0xd0) = v5;
                v3 = *v1;
            }
            *(int64_t *)(self + 200) = v3;
        }
    }
    return;
}
}   // namespace f4m_140f511a0

// @f4 0x140f51310
// AlarmPackage::AddCrime   alarmpackage.cpp:461
namespace f4m_140f51320 {
struct Object;
struct Result1;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void AlarmPackage_AddCrime(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	if (apThis->uc8)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned __int64 v0 = apThis->uc8;
	r1->u8 = 0;
	r1->u0 = (unsigned __int64)v0;
	v1 = (Result1*)r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->ud0;
	v1->u8 = v2;
	apThis->ud0 = (unsigned __int64)v1;
	apThis->uc8 = auiArg1;
	return;
	}
	apThis->uc8 = auiArg1;
	}
}
}   // namespace f4m_140f51320

// @f4 0x140f513c0
// AlarmPackage::RemoveCrime   alarmpackage.cpp:466
namespace f4m_140f513d0 {
struct PendingPairStorage
{
    void* first;
    void* second;
};

extern void BSSimpleList_Remove(PendingPairStorage* pair, void** value, void* context, void* flags);
extern void Actor_EndInterruptPackage(void* receiver, void* value);

// src: reasoned name; processes a pending pair and clears the receiver once both entries are empty.
void ProcessPendingPairAndClearReceiver(void* owner, void* value, void* receiver)
{
    PendingPairStorage* pair = reinterpret_cast<PendingPairStorage*>(
        static_cast<char*>(owner) + 0xc8);
    BSSimpleList_Remove(pair, &value, 0, 0);
    if (!pair->second && !pair->first)
        Actor_EndInterruptPackage(receiver, 0);
}
}   // namespace f4m_140f513d0

// @f4 0x140f51420
// AlarmPackage::IsCrimeInList   alarmpackage.cpp:455
namespace f4m_140f51430 {
struct FUN_140f51430_Node
{
    void*               item; // 0x00
    FUN_140f51430_Node* next; // 0x08
};

// Reasoned: whether the list at 0xc8 contains the item.
struct FUN_140f51430_Object
{
    bool AlarmPackage_IsCrimeInList(void* item) const;

    uint8_t            unk00[0xc8];
    FUN_140f51430_Node list; // 0xc8
};

bool FUN_140f51430_Object::AlarmPackage_IsCrimeInList(void* item) const
{
    const FUN_140f51430_Node* node = &list;
    while (node && node->item != item)
        node = node->next;
    return node != NULL;
}
}   // namespace f4m_140f51430

// @f4 0x140f51450
// AlarmPackage::SaveGame   alarmpackage.cpp:476
namespace f4m_140f51460 {
// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiValue, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}

// src: PC_PDB_2019 (Crime; layout from the code)
class Crime
{
public:
    uint8_t pad00[0x04];
    char cCrimeType;    // 04  src: reasoned name
};

// src: PC_PDB_2019
class ProcessLists
{
public:
    uint16_t GetCrimeIndex(PackageNS::CRIME_TYPE aeType, Crime* apCrime);
};

extern ProcessLists* DAT_1458cee98;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51460
void AlarmPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESPackage::SaveGame(apSaveGameBuffer);
    uint32_t uiCount = 0;
    const uint32_t uiPosition = apSaveGameBuffer->StartVariableSizedValue();
    for (const BSSimpleList<Crime*>* pNode = &Crimes; pNode; pNode = pNode->m_pkNext) {
        Crime* pCrime = pNode->m_item;
        if (pCrime) {
            const char ccrimeType = pCrime->cCrimeType;
            const uint16_t icrimeIndex = DAT_1458cee98->GetCrimeIndex((PackageNS::CRIME_TYPE)ccrimeType, pCrime);
            apSaveGameBuffer->Write(ccrimeType);
            apSaveGameBuffer->Write(icrimeIndex);
            ++uiCount;
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiPosition);
    apSaveGameBuffer->Write(bForceGreet);
}
}   // namespace f4m_140f51460

// @f4 0x140f51570
// AlarmPackage::LoadGame   alarmpackage.cpp:491
namespace f4m_140f51580 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1,
    };
}

class Crime;

// src: PC_PDB_2019
class ProcessLists
{
public:
    Crime* GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, uint16_t auiIndex);
};

extern ProcessLists* DAT_1458cee98;     // the process lists singleton

// src: PC_PDB_2019
class TESPackage
{
public:
    virtual ~TESPackage();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad08[0xc8 - 0x08];
};

// src: reasoned name (the node constructor, inlined)
template <class T>
__forceinline BSSimpleList<T>* InitNode(void* apMemory, T aItem)
{
    BSSimpleList<T>* pNode = static_cast<BSSimpleList<T>*>(apMemory);
    pNode->m_item = aItem;
    pNode->m_pkNext = 0;
    return pNode;
}

// src: reasoned name (pushes an item to the front of a BSSimpleList, inlined)
template <class T>
__forceinline void AddHead(BSSimpleList<T>& arList, T aItem)
{
    if (arList.m_item) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BSSimpleList<T>), 0, false);
        BSSimpleList<T>* pNode = pMemory ? InitNode(pMemory, arList.m_item) : 0;
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = aItem;
    } else {
        arList.m_item = aItem;
    }
}

// src: PC_PDB_2019
class AlarmPackage : public TESPackage
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSSimpleList<Crime*> Crimes;    // c8
    bool bForceGreet;               // d8
};

// src: PC_PDB_2019 0x140f51580
void AlarmPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage::LoadGame(apLoadGameBuffer);
    const uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uiCount; ++i) {
        char ccrimeType = 0;
        uint16_t icrimeIndex = 0;
        apLoadGameBuffer->LoadDataEndian(&ccrimeType, sizeof(ccrimeType), sizeof(ccrimeType));
        apLoadGameBuffer->LoadDataEndian(&icrimeIndex, sizeof(icrimeIndex), sizeof(icrimeIndex));
        Crime* pCrime = DAT_1458cee98->GetCrimeByIndex((PackageNS::CRIME_TYPE)ccrimeType, icrimeIndex);
        if (pCrime)
            AddHead(Crimes, pCrime);
    }
    apLoadGameBuffer->LoadDataEndian(&bForceGreet, sizeof(bForceGreet), sizeof(bForceGreet));
}
}   // namespace f4m_140f51580

// @f4 0x140f516c0
// AlarmPackage::InitLoadGame   alarmpackage.cpp:509
namespace f4m_140f516d0 {
void TESForm_InitLoadGame();

void AlarmPackage_InitLoadGame(void)
{
    TESForm_InitLoadGame();
    return;
}
}   // namespace f4m_140f516d0

// @f4 0x140f516d0
// <lambda_b807a286c057509305dbff5b49cbeec4>::<lambda_b807a286c057509305dbff5b49cbeec4>   aiprocess.h:1380
namespace f4m_140f516e0 {
void* lambda_b807a286_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140f516e0

// @f4 0x140f516e0
// <lambda_b807a286c057509305dbff5b49cbeec4>::operator()   aiprocess.h:1380
namespace f4m_140f516f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b807a286_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f516f0

// @f4 0x140f51710
// <lambda_cff21b6287f1c6bf2c822fb224d9812d>::operator()   aiprocess.h:1395
namespace f4m_140f51720 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_cff21b62_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f51720

// @f4 0x140f51740
// <lambda_5bd19d545cd99f9ebf0e897b2860a800>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f51750 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5bd19d54_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f51750

// @f4 0x140f517c0
// <lambda_f73ad0f88c385d20e24ec4e5c02620fe>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f517d0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f73ad0f8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f517d0

// @f4 0x140f51870
// <lambda_45567118bcecfd276bf58669b29ac4ec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f51880 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_45567118_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f51880

// @f4 0x140f51890
// <lambda_45567118bcecfd276bf58669b29ac4ec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f518a0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_45567118(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f518a0

// @f4 0x140f518e0
// <lambda_470832f24cfd39ebf155f632c6127419>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f518f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_470832f2_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f518f0

// @f4 0x140f51930
// <lambda_470832f24cfd39ebf155f632c6127419>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f51940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_470832f2(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f51940

// @f4 0x140f519b0
// <lambda_3e5c5e4ed51c5f4f260899ee22ed329a>::operator()   aiprocess.h:1441
namespace f4m_140f519c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_3e5c5e4e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f519c0

// @f4 0x140f519f0
// <lambda_f94c386785f985d7cad752782eba467d>::operator()   aiprocess.h:1453
namespace f4m_140f51a00 {
void BSTArray_Add_2(void* apArg1);

int lambda_f94c3867_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f51a00

// @f4 0x140f51a30
// <lambda_085aacb3c1771aab3879ff85ab65ab6e>::operator()   aiprocess.h:1441
namespace f4m_140f51a40 {
struct Form_140f51a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f51a40
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f51a40** form);

struct Functor_140f51a40
{
    const uint8_t* formType;
    Collector_140f51a40** collector;

    uint32_t operator()(Form_140f51a40** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_085aacb3_op_call(Functor_140f51a40* self, Form_140f51a40** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f51a40

// @f4 0x140f51a70
// ProcessLists::ForAllProcessArrays<StopActorsRespondingToCrimeVisitor>   processlists.h:397
namespace f4m_140f51a80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
void BSSimpleList_RemoveAll(void*, int, int) throw();

struct BSHandleRefObject {
    virtual void v0() throw();
    virtual void DeleteThis() throw();
    long count;
    __forceinline void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};

struct Actor {
    char pad[0x20];
    BSHandleRefObject refs;
};

template <class T> struct NiPointer {
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    __forceinline ~NiPointer() { if (m_pObject) m_pObject->refs.DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

struct ActorHandle { unsigned value; };

__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_2(const ActorHandle*, NiPointer<Actor>&) throw();

template <class T> struct BSSimpleList {
    struct Node {
        T item;
        Node* next;
        __forceinline ~Node() { BSSimpleList_RemoveAll(this, 0, 0); }
        static void* operator new(size_t);
        __forceinline static void operator delete(void* p) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, p, false);
        }
    };
    Node head;

    __forceinline bool IsEmpty() const { return !head.next && !head.item; }
    __forceinline Node* Find(const T& item) {
        for (Node* n = &head; n; n = n->next)
            if (n->item == item)
                return n;
        return 0;
    }
    __forceinline void Remove(const T& item) {
        if (!item || IsEmpty())
            return;
        Node* n = &head;
        Node* prev = &head;
        for (; n; n = n->next) {
            if (n->item == item) {
                if (n == &head) {
                    Node* next = head.next;
                    if (next) {
                        head.next = next->next;
                        head.item = next->item;
                        next->next = 0;
                        delete next;
                    } else {
                        head.item = 0;
                    }
                } else {
                    prev->next = n->next;
                    n->next = 0;
                    delete n;
                }
                return;
            }
            prev = n;
        }
    }
};

struct Crime;

struct TESPackage {
    char pad[0x24];
    unsigned char type;
    char pad2[0xc8 - 0x25];
    BSSimpleList<Crime*> crimes;
};

TESPackage* Actor_GetCurrentPackage(Actor*) throw();
void Actor_EndInterruptPackage(Actor*, bool) throw();

struct StopActorsRespondingToCrimeVisitor {
    Crime* pCrime;
    __forceinline bool operator()(Actor* a) {
        TESPackage* pkg = Actor_GetCurrentPackage(a);
        if (pkg && pkg->type == 0x15) {
            Crime* crime = pCrime;
            if (pkg->crimes.Find(crime)) {
                pkg->crimes.Remove(crime);
                if (pkg->crimes.IsEmpty())
                    Actor_EndInterruptPackage(a, false);
            }
        }
        return true;
    }
};

template <class T> struct BSTArray {
    T* data;
    unsigned capacity;
    unsigned pad;
    unsigned count;
    unsigned size() const { return count; }
    T& operator[](unsigned i) { return data[i]; }
};

struct ProcessLists {
    char pad[0xa0];
    BSTArray<ActorHandle>* AllProcessArrays[4];
    void ProcessLists_ForAllProcessArrays(StopActorsRespondingToCrimeVisitor& aVisitor) const;
};

void ProcessLists::ProcessLists_ForAllProcessArrays(StopActorsRespondingToCrimeVisitor& aVisitor) const
{
    bool bContinue = true;
    for (unsigned i = 0; i < 4 && bContinue; ++i) {
        BSTArray<ActorHandle>& arr = *AllProcessArrays[i];
        for (unsigned j = 0; j < arr.size() && bContinue; ++j) {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface_GetSmartPointer_2(&arr[j], spActor);
            if (spActor)
                { if (!aVisitor(spActor)) bContinue = false; }
        }
    }
}
}   // namespace f4m_140f51a80

// @f4 0x140f51c90
// StopActorsRespondingToCrimeVisitor::operator()   alarmpackage.cpp:142
namespace f4m_140f51ca0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_2(void* self, void** out);
extern "C" void* Actor_GetCurrentPackage(void* self);
extern "C" void AlarmPackage_RemoveCrime(void* a, void* b, void* c);

struct Cls_140f51ca0 {
    void* unk00;
};

struct RefCounted_140f51ca0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool StopActorsRespondingToCrimeVisitor_op_call(Cls_140f51ca0* self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rax = Actor_GetCurrentPackage(ptr);
        if (rax != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x24) == 0x15) {
            void* rdx = self->unk00;
            void** node = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8);
            if (node != nullptr) {
                do {
                    if (node[0] == rdx) {
                        AlarmPackage_RemoveCrime(rax, rdx, ptr);
                        goto done;
                    }
                    node = reinterpret_cast<void**>(node[1]);
                } while (node != nullptr);
            }
        }
    done:
        RefCounted_140f51ca0* rc = reinterpret_cast<RefCounted_140f51ca0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140f51ca0

// @f4 0x140f51d30
// AlarmPackage::`scalar deleting destructor'
namespace f4m_140f51d40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class AlarmPackage;

void AlarmPackage_dtor(AlarmPackage* object);  // AlarmPackage's destructor

// src: RTTI (slot 0 of AlarmPackage's vtable, .?AVAlarmPackage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AlarmPackage* object, unsigned int flags)
{
    AlarmPackage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f51d40

// @f4 0x142ab17c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab17d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab17d0

// @f4 0x142ab17e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab17f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab17f0

// @f4 0x142ab1800
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab1810 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab1810

// @f4 0x142ab1810
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab1820 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab1820

// @f4 0x142ab1830
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab1840 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab1840

// @f4 0x142ab1850
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab1860 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab1860

// @f4 0x142ab1870
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab1880 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab1880

// @f4 0x142ab1890
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab18a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab18a0

// @f4 0x142ab18b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab18c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad4624;
extern float DAT_145ad4628;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad4624 = fBS2HkScaleSC_f;
    DAT_145ad4628 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab18c0

// @f4 0x142ab18e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab18f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad4614;
extern float DAT_145ad4618;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad4614 = fHk2BSScaleSC;
    DAT_145ad4618 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab18f0

// @f4 0x142be6580
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be6590 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142be6590
