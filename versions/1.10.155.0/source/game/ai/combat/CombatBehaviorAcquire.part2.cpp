#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1410cc570
// CombatAcquireObject::IsValid   combatbehavioracquire.cpp:144
namespace f4m_1410cc580 {
struct BGSObjectInstance
{
    void* pObject;
    void* pInstanceData;
};

struct BSHandleRefObject
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long uiRefCount;

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiFormFlags;
    uint32_t unk14;
    uint64_t unk18;
    BSHandleRefObject refObject;
    uint64_t unk30[22];
    void* pObjectReference;

    bool IsDisabled() const { return (uiFormFlags >> 11) & 1; }
    bool IsDeleted() const { return (uiFormFlags >> 5) & 1; }
};

struct RawRefPtr
{
    TESObjectREFR* object;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, RawRefPtr& result);
extern bool TESObjectREFR_HasInventoryItem(const TESObjectREFR* refr, const BGSObjectInstance& item);

struct NiPointerREFR
{
    TESObjectREFR* ptr;
    NiPointerREFR(TESObjectREFR* p) : ptr(p) {}
    ~NiPointerREFR()
    {
        if (ptr)
            ptr->refObject.DecRef();
    }
};

struct RefHandle
{
    uint32_t handle;

    TESObjectREFR* get() const
    {
        RawRefPtr tmp;
        tmp.object = 0;
        BSPointerHandleManagerInterface_GetSmartPointer(&handle, tmp);
        return tmp.object;
    }
};

class CombatAcquireObject
{
public:
    bool IsValid() const;

    RefHandle hRef;
    uint32_t pad04;
    BGSObjectInstance Object;
    float fRadius;
    float Location[3];
    float fAngle;
};

// src: PC_PDB_2019 0x1410cc580
bool CombatAcquireObject::IsValid() const
{
    NiPointerREFR spref(hRef.get());
    if (spref.ptr &&
        !spref.ptr->IsDisabled() &&
        !spref.ptr->IsDeleted() &&
        (spref.ptr->pObjectReference == Object.pObject || TESObjectREFR_HasInventoryItem(spref.ptr, Object)))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1410cc580

// @f4 0x1410cc610
// CombatAcquireObject::SaveGame   combatbehavioracquire.cpp:152
namespace f4m_1410cc620 {
// src: PC_PDB_2019 0x1410cc620 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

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

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter), as the game's own copy of it does
// (0x14000a060)
template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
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

// src: PDB 1.10.155 (members, the copy constructor and copy assignment it declares, with their parameter)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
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
// of them do (SaveData for float 0x1400088c0, NiPoint3 0x140007c30; SaveSimpleData<float> 0x1400086d0,
// SaveSimpleData<NiPoint3> 0x140007870; SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5> > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const NiPoint3* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(NiPoint3), aiUnusuedMetaDataArg);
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

// src: PDB 1.10.155 (the SaveGame overload for a buffer and an owner's handle; the size, 0x10)
class BGSObjectInstance
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer,
                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner) const;

private:
    uint64_t unknown000[0x2];
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x30)
class CombatAcquireObject
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// Saves the reference the handle names (none when the handle is stale), the object with that reference as its owner,
// then the radius, location and angle to acquire it from. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void CombatAcquireObject::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(hRef, 0);
    Object.SaveGame(apSaveGameBuffer, hRef);
    apSaveGameBuffer->SaveData(&fRadius, sizeof(fRadius), 0);
    apSaveGameBuffer->SaveData(&Location, sizeof(Location), 0);
    apSaveGameBuffer->SaveData(&fAngle, sizeof(fAngle), 0);
}
}   // namespace f4m_1410cc620

// @f4 0x1410cccf0
// CombatBehaviorContextAcquireObject::AcquireObject   combatbehavioracquire.cpp:241
namespace f4m_1410ccd00 {
class Actor;
class TESObjectREFR;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class ExtraDataList;
extern short ExtraDataList_GetCount(const ExtraDataList *);
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool TestFlag(unsigned bit) const {
    return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0;
  }
  char referenceState[0xe0 - 0x30];
  TESBoundObject *pObjectReference;
  char cellData[0x18];
  ExtraDataList *spExtraList;
  bool ActivateRef(TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
  unsigned GetInventoryObjectCount(const TESBoundObject *) const;
};
class Actor : public TESObjectREFR {
public:
  float GetRadius() const;
};

extern const ActorHandle BSUntypedPointerHandle_hNull;
// @f4-second-body 0x140023870
template <>
inline bool
BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
template <>
inline bool
BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor)
      : pDirect(apActor), hActor(apActor ? BSUntypedPointerHandle_hNull : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
};
extern float Actor_GetForwardLength(const Actor *);
extern SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult;
class BGSObjectInstance {
public:
  TESBoundObject *pObject;
  TBO_InstanceData *pInstanceData;
  bool operator==(const BGSObjectInstance &rhs) const {
    return pObject == rhs.pObject && pInstanceData == rhs.pInstanceData;
  }
};
class CombatAcquireObject {
public:
  ObjectRefHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  void Clear();
};
class CombatPath;
class CombatBehaviorContextAcquireObject {
public:
  CombatAcquireObject Object, SecondaryObject;
  NiPointer<CombatPath> spPath;
  bool AcquireObject(const CombatAcquireObject &arObject);
};

// src: PC_PDB_2019 0x1410ccd00
bool CombatBehaviorContextAcquireObject::AcquireObject(
    const CombatAcquireObject &arObject) {
  bool acquired = false;
  RefSmartPointer spref(arObject.hRef);
  if (spref && !spref->TestFlag(11) && !spref->TestFlag(5)) {
    CombatController *controller = GetCombatController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                    ActorHandle(controller->hAttacker)));
    int count;
    if (spref->pObjectReference != arObject.Object.pObject)
      count = abs((int)spref->GetInventoryObjectCount(arObject.Object.pObject));
    else
      count = ExtraDataList_GetCount(spref->spExtraList);
    acquired = spref->ActivateRef(spattacker, arObject.Object.pObject, count,
                                  false, false, false);
    if (acquired && Object.Object == arObject.Object &&
        !(SecondaryObject.fRadius < 0.0f)) {
      RefSmartPointer spsecondaryRef(SecondaryObject.hRef);
      if (spsecondaryRef) {
        const float extraRadius = SecondaryObject.fRadius;
        const float scale = fCombatAcquireItemSecondaryReachMult.uValue.f;
        float distance = CombatUtilities::CalculateDistanceSquared(
            spattacker, spsecondaryRef);
        float reach = Actor_GetForwardLength(spattacker) * scale;
        float radius = spattacker->GetRadius() + extraRadius + reach;
        if (!(distance > radius * radius))
          acquired = AcquireObject(SecondaryObject);
      }
    }
  }
  if (arObject.Object == Object.Object)
    Object.Clear();
  else if (arObject.Object == SecondaryObject.Object)
    SecondaryObject.Clear();
  return acquired;
}
}   // namespace f4m_1410ccd00

// @f4 0x1410cd0a0
// CombatBehaviorContextAcquireObject::CheckObject   combatbehavioracquire.cpp:224
namespace f4m_1410cd0b0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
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

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
        arSmartPointer = static_cast<Actor*>(static_cast<TESObjectREFR*>(entry.m_pObject));
        if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
            arSmartPointer->QHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return spObject.m_pObject; }
    T* operator->() const { return spObject.m_pObject; }

    NiPointer<T> spObject;
};

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88;
    uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8;
    uint64_t fieldb0; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8;
    uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8;
    uint64_t fieldf0; uint64_t fieldf8; uint64_t field100; uint64_t field108;
    uint64_t field110; uint64_t field118; uint64_t field120; uint64_t field128;
    uint64_t field130; uint64_t field138; uint64_t field140; uint64_t field148;
    uint64_t field150; uint64_t field158; uint64_t field160; uint64_t field168;
    uint64_t field170;
    Actor* pAttacker;
    Actor* pTarget;
};

class CombatBehaviorController
{
public:
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98;
    uint64_t fielda0; uint64_t fielda8; uint64_t fieldb0; uint64_t fieldb8;
    uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8;
    uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8;
    uint64_t field100; uint64_t field108; uint64_t field110; uint64_t field118;
    uint64_t field120; uint64_t field128; uint64_t field130; uint64_t field138;
    uint64_t field140; uint64_t field148; uint64_t field150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck;

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class BGSObjectInstance
{
public:
    void* pObject;
    void* spExtra;
};

class CombatAcquireObject
{
public:
    bool IsValid() const;
    BSPointerHandle<TESObjectREFR> GetRef() const { return hRef; }

    BSPointerHandle<TESObjectREFR> hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatPath;

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
protected:
    bool CheckObject(const CombatAcquireObject& arObject) const;

    CombatAcquireObject Object;
    CombatAcquireObject SecondaryObject;
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1410cd0b0
bool CombatBehaviorContextAcquireObject::CheckObject(const CombatAcquireObject& arObject) const
{
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arObject.GetRef()));
    if (arObject.fRadius < 0.0f)
        return true;
    if (arObject.IsValid()) {
        float fDistance = fCombatAcquireObjectTargetDistanceCheck.uValue.f;
        Actor* pTarget = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget().GetPointer();
        if (CombatUtilities::CalculateDistanceSquared(spref, pTarget) > fDistance * fDistance)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_1410cd0b0

// @f4 0x1410cd770
// CombatBehaviorFindObject::Update   combatbehavioracquire.cpp:477
namespace f4m_1410cd780 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

// Value names reasoned: the furniture and terminal form types.
enum ENUM_FORM_ID
{
    FORM_TYPE_FURNITURE = 0x2A,
    FORM_TYPE_TERMINAL = 0x37
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A

    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool ReserveFurniture(TESObjectREFR* apFurniture);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        template <class T>
        T* QObject() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
        }

        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class NiPoint3;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual void UnknownVirtual48();  // placeholder: not used here
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here

    unsigned int uiUnknown10;  // not used here
    unsigned int eResult;      // +0x14 name is a guess
    unsigned int eState;       // +0x18 name is a guess
};

class CombatPathUtilities
{
public:
    static unsigned int GetGoalIndex(const CombatPath* apPath);
};


class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;            // +0x00
    TBO_InstanceData* spInstanceData;  // +0x08 BSTSmartPointer<TBO_InstanceData>
};

// Only the layout is known; the member names are guesses.
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR> hObject;  // +0x00 the reference to pick up
    BGSObjectInstance Object;                // +0x08
    float fUnknown18;                        // +0x18 added to the path radius, meaning unknown
    float fUnknown1C;                        // meaning unknown
    float fUnknown20;                        // meaning unknown
    float fUnknown24;                        // meaning unknown
    float fUnknown28;                        // meaning unknown
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorContextAcquireObject
{
public:
    CombatAcquireObject Object;           // +0x00 names are guesses
    CombatAcquireObject SecondaryObject;  // +0x30
    NiPointer<CombatPath> spPath;         // +0x60
};


class CombatBehaviorFindObject : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    class ObjectData
    {
    public:
        CombatAcquireObject Object;           // names are guesses
        CombatAcquireObject SecondaryObject;
        float fScore;
    };

    void Update();

    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;  // +0x00
    NiPointer<CombatPath> spPath;                             // +0x18
};

// src: PC_PDB_2019 0x1410cd780
void CombatBehaviorFindObject::Update()
{
    spPath->Update();
    if (spPath->eState != 1 && spPath->eState != 7)
        return;

    unsigned int eResult = spPath->eResult;
    bool bKeepWaiting = eResult == 1 || eResult == 3 || eResult == 7 || eResult == 9;
    if (bKeepWaiting)
        return;

    if (eResult == 6)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    const ObjectData& Data = static_cast<ObjectData*>(ObjectArray.data)[CombatPathUtilities::GetGoalIndex(spPath)];
    CombatBehaviorContextAcquireObject* pContext = CombatBehaviorController_pCurrentThread->ContextPtr.QObject<CombatBehaviorContextAcquireObject>();
    pContext->Object = Data.Object;
    pContext->SecondaryObject = Data.SecondaryObject;

    TESForm* pForm = pContext->Object.Object.pObject;
    if (pForm)
    {
        switch (pForm->GetFormType())
        {
        case FORM_TYPE_FURNITURE:
        case FORM_TYPE_TERMINAL:
        {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
            NiPointer<TESObjectREFR> spfurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(Data.Object.hObject), spfurniture);
            if (spfurniture && spattacker.pPointer->ReserveFurniture(spfurniture))
            {
                CombatBehaviorController_pCurrentThread->Ascend();
            }
            else
            {
                CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
                pThread->SetFailed(true);
                pThread->Ascend();
            }
            return;
        }
        }
    }

    pContext->spPath = spPath;
    CombatBehaviorController_pCurrentThread->Ascend();
}
}   // namespace f4m_1410cd780

// @f4 0x1410cde40
// CombatBehaviorFindObject::FindFurniture   combatbehavioracquire.cpp:550
namespace f4m_1410cde50 {
class BGSKeyword;
class TBO_InstanceData;
class TESRace;

class CombatBehaviorFindObject {
public:
    class SearchData {
    public:
        class CombatController* pCombatController;
        Actor* pAttacker;
    };
    void FindFurniture(const SearchData& arSearchData);
};

struct CombatTargetObservation { unsigned char beforeLastSeen[0x48]; AITimeStamp lastSeen; };
struct CombatObservationState { unsigned char beforeObservation[0x48]; CombatTargetObservation* observation; };
struct CombatThreadController { unsigned char beforeState[0x68]; CombatObservationState* state; };
struct CombatThreadContext { unsigned char beforeController[0x158]; CombatThreadController* controller; };

struct FurnitureHandleTable { unsigned char fields[0x28]; };
struct FurnitureSearchCollection {
    BSReadWriteLock lock;
    unsigned char beforeTable[8];
    FurnitureHandleTable table;
};
struct FurnitureRegistry {
    unsigned char beforeCollection[0x188];
    FurnitureSearchCollection collection;
};

struct FurnitureSearch {
    const CombatBehaviorFindObject::SearchData& searchData;
    const bool& findPowerArmor;
    CombatBehaviorFindObject* behavior;
    const bool& targetSeenRecently;
};
struct VisitReferenceHandle_1410d4980 {
    const FurnitureSearch& search;
};
struct KeywordMethods {
    void* preceding[1];
    bool (*HasKeyword)(const IKeywordFormBase*,const BGSKeyword*,const TBO_InstanceData*);
};
struct FurnitureReadGuard {
    BSReadWriteLock* lock;
    explicit FurnitureReadGuard(BSReadWriteLock& value);
    ~FurnitureReadGuard();
};

extern __declspec(thread) CombatThreadContext* CombatBehaviorController_pCurrentThread;
extern const float DAT_143724b78;
extern float AITimer_fTimer;
extern BGSKeyword* DAT_1459dc220;
extern FurnitureRegistry* pLoadedReferenceCollection;
TESRace* ExtraDataList_GetPowerArmorRace(const ExtraDataList*);
TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList*);
void BSReadWriteLock_LockForRead(BSReadWriteLock*);
void BSReadWriteLock_UnlockRead(BSReadWriteLock*);
void BSTScatterTableBase_ForEachImpl(const FurnitureHandleTable&, const VisitReferenceHandle_1410d4980&);

inline FurnitureReadGuard::FurnitureReadGuard(BSReadWriteLock& value) : lock(&value)
{
    BSReadWriteLock_LockForRead(lock);
}
inline FurnitureReadGuard::~FurnitureReadGuard()
{
    if (lock) BSReadWriteLock_UnlockRead(lock);
}

static inline float TimeSince(AITimeStamp time) { return AITimer_fTimer-time.fTimeStamp; }

static inline const ExtraDataList& GetExtraList(const Actor& actor) { return *actor.spExtraList.pPtr; }

// src: PC_PDB_2019 0x1410cde50
void CombatBehaviorFindObject::FindFurniture(const SearchData& arSearchData)
{
    if (!ExtraDataList_GetPowerArmorRace(&GetExtraList(*arSearchData.pAttacker))) {
        const AITimeStamp lastSeen = CombatBehaviorController_pCurrentThread->controller->state->observation->lastSeen;
        const bool btargetSeenRecently = DAT_143724b78 > TimeSince(lastSeen);
        const TBO_InstanceData* instanceData = ExtraDataList_GetInstanceData(&GetExtraList(*arSearchData.pAttacker));
        const IKeywordFormBase& keywords = *reinterpret_cast<const IKeywordFormBase*>(
            reinterpret_cast<const char*>(arSearchData.pAttacker) + 0x50);
        const bool bfindPowerArmor = !(*reinterpret_cast<const KeywordMethods* const*>(&keywords))->HasKeyword(
            &keywords,DAT_1459dc220,instanceData);
        const FurnitureSearch search = {arSearchData, bfindPowerArmor, this, btargetSeenRecently};
        FurnitureSearchCollection& collection = pLoadedReferenceCollection->collection;
        FurnitureReadGuard guard(collection.lock);
        const VisitReferenceHandle_1410d4980 visit = {search};
        BSTScatterTableBase_ForEachImpl(collection.table, visit);
    }
}
}   // namespace f4m_1410cde50

// @f4 0x1410cf700
// CombatBehaviorAcquireItem::Enter   combatbehavioracquire.cpp:913
namespace f4m_1410cf710 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class BSPathingGoal
{
public:
    float fPointToFaceX;         // +0x00 NiPoint3 PointToFace
    float fPointToFaceY;         // +0x04
    float fPointToFaceZ;         // +0x08
    float fAngle;                // +0x0C
    BSPathingLocation Location;  // +0x10
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    unsigned int uiRefCount;  // +0x08 BSIntrusiveRefCounted
    uint64_t uiUnknown10;     // Start, not used here
    uint64_t uiUnknown18;     // Start, not used here
    uint64_t uiUnknown20;     // Start, not used here
    uint64_t uiUnknown28;     // Start, not used here
    uint64_t uiUnknown30;     // Start, not used here
    uint64_t uiUnknown38;     // Start, not used here
    uint64_t uiUnknown40;     // Start, not used here
    BSPathingGoal Goal;       // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class NiPoint3;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    // parameter names are guesses
    static CombatPath* CreatePath(Actor* apActor, TESObjectREFR* apTarget, float afRadius, CombatFlagsT<__int64> aParameters);
};

float Actor_GetForwardLength(Actor* apActor);  // Actor::GetForwardLength

extern SettingT<GameSettingCollection> fCombatAcquireItemReachMult;

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;            // +0x00
    TBO_InstanceData* spInstanceData;  // +0x08 BSTSmartPointer<TBO_InstanceData>
};

// Only the layout is known; the member names are guesses.
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR> hObject;  // +0x00 the reference to pick up
    BGSObjectInstance Object;                // +0x08
    float fUnknown18;                        // +0x18 added to the path radius, meaning unknown
    float fUnknown1C;                        // meaning unknown
    float fUnknown20;                        // meaning unknown
    float fUnknown24;                        // meaning unknown
    float fUnknown28;                        // meaning unknown
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorContextAcquireObject
{
};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +0x00
    CombatAcquireObject Item;      // +0x08
    AITimer PickupTimer;           // +0x38
    AITimer WaitTimer;             // +0x40
};

// src: PC_PDB_2019 0x1410cf710
void CombatBehaviorAcquireItem::Enter()
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(Item.hObject), spref);
    if (spref)
    {
        CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
        float fItem = Item.fUnknown18;
        float fMult = fCombatAcquireItemReachMult.uValue.f;
        float fRadius = spattacker.pPointer->GetRadius() + fItem + Actor_GetForwardLength(spattacker.pPointer) * fMult;
        spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, spref, fRadius, 0x100005);
        CombatPathingRequest* pRequest = spPath->GetPathingRequest();
        pRequest->Goal.Location.uiClientData &= ~1;
        pRequest->Goal.Location.uiClientData |= 2;
        spPath->Start();
    }
    else
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_1410cf710

// @f4 0x1410d1ec0
// CombatBehaviorFindObject::SearchData::SearchData   combatbehavioracquire.cpp:339
namespace f4m_1410d1ed0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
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
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class BGSWorldLocation;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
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
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatInventory;
class CombatState;
class CombatController {
public:
  char controllerState[0x40];
  class CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorRef Attacker() {
    return ActorRef(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  }
  ActorRef Target() {
    return ActorRef(ActorSource(spCachedTarget, ActorHandle(hTarget)));
  }
};

extern const float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
struct NiPoint3 {
  float x, y, z;
  NiPoint3() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BGSWorldLocation {
public:
  NiPoint3 position;
  void *world;
  BGSWorldLocation() : world(0) {}
};
class CombatRange {
public:
  float min, max;
  CombatRange() : min(0), max(0) {}
};
extern float Actor_GetRadius(Actor const *self);
extern float CombatPath_CalculateSpeed(class Actor *apActor, int aeSpeed);
extern void CombatAIFormulas_CalcAcquireObjectRanges(class Actor *apActor, class Actor *apTarget,
                          class CombatRange &arAcquireRange);
extern float CombatInventory_GetMaximumScore(CombatInventory const *self, int aeCategory);
extern float Actor_GetArmorRating(Actor const *self);
extern float CombatState_GetUnreachableTargetDistance(CombatState const *self, class Actor *apTarget);
class CombatBehaviorFindObject {
public:
  struct SearchData {
    CombatController *pCombatController;
    Actor *pAttacker;
    float fAttackerRadius, fAttackerSpeed;
    BGSWorldLocation AttackerWorldLocation, TargetWorldLocation;
    float fCurrentOffensiveScore, fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    SearchData(CombatController *);
  };
};
// src: PC_PDB_2019 0x1410d1ed0
CombatBehaviorFindObject::SearchData::SearchData(
    CombatController *apCombatController)
    : pCombatController(apCombatController),
      pAttacker(apCombatController->Attacker().actor) {
  ActorRef sptarget = apCombatController->Target();
  fAttackerRadius = Actor_GetRadius(pAttacker);
  fAttackerSpeed = CombatPath_CalculateSpeed(pAttacker, 5);
  AttackerWorldLocation = pAttacker->GetWorldLocation();
  TargetWorldLocation = sptarget.actor->GetWorldLocation();
  CombatAIFormulas_CalcAcquireObjectRanges(pAttacker, sptarget.actor, AcquireRange);
  fCurrentOffensiveScore =
      CombatInventory_GetMaximumScore(apCombatController->pCombatInventory, 0);
  fCurrentDefensiveScore = Actor_GetArmorRating(pAttacker);
  bTargetUnreachable = CombatState_GetUnreachableTargetDistance(apCombatController->pCombatState, 0) > 0;
}
}   // namespace f4m_1410d1ed0

// @f4 0x1410d28e0
// <lambda_e7075648f8ec183cbb128c26d9bdeaf0>::operator()   bgsloadedreferencecollection.h:59
namespace f4m_1410d28f0 {
// addr: 0x14070dfe0
// src: reasoned; PC_PDB_2019 0x14070dfe0 (lambda operator() in BGSProcedureUseMagic, params __formal, ahRef, local spref)

struct BSHandleRefObject_14070dfe0 {
    virtual void V00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct TESObjectREFR_14070dfe0 {
    char pad00[0x20];
    BSHandleRefObject_14070dfe0 handleRef;
};

template <class T>
struct NiPointer_14070dfe0 {
    T* m_pObject;

    ~NiPointer_14070dfe0() throw() {
        if (m_pObject) {
            BSHandleRefObject_14070dfe0* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct Closure_14070dfe0 {
    void* pOwner;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& ahRef, TESObjectREFR_14070dfe0*& aspOut);
int lambda_0a74d5cb_op_call(void* apOwner, TESObjectREFR_14070dfe0* apRef);

int lambda_e7075648_op_call(Closure_14070dfe0* apThis, int, const uint32_t& ahRef) {
    TESObjectREFR_14070dfe0* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(ahRef, raw);
    NiPointer_14070dfe0<TESObjectREFR_14070dfe0> spref;
    spref.m_pObject = raw;
    if (spref.m_pObject) {
        return lambda_0a74d5cb_op_call(apThis->pOwner, spref.m_pObject);
    }
    return 1;
}
}   // namespace f4m_1410d28f0

// @f4 0x1410d3cd0
// CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,CombatHandlePtrProxy<Actor> >   combatutilities.h:209
namespace f4m_1410d3ce0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

template <class T>
class CombatHandlePtr;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    operator T*() const;

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The object: looked up by handle when there is one, else the pointer given.  src: PC_PDB_2019 0x14088bb10
template <class T>
CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pObject;
}

// Combat helpers.  src: PC_PDB_2019 CombatUtilities
class CombatUtilities {
public:
    // A squared distance to compare with ranges.  src: PC_PDB_2019 CombatUtilities::CheckDistanceProxy (layout)
    class CheckDistanceProxy {
    public:
        CheckDistanceProxy(float afDistanceSquared) : fDistanceSquared(afDistanceSquared), fOffsetDistance(0.0f) {}

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410b6a90 (CombatUtilities::CalculateDistanceSquared)
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);

    template <class T1, class T2>
    static CheckDistanceProxy CheckDistance(const T1& arArg1, const T2& arArg2);
};

// The squared distance between the two objects.
// src: PC_PDB_2019 0x1410d3ce0
template <class T1, class T2>
CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance(const T1& arArg1, const T2& arArg2)
{
    return CheckDistanceProxy(CalculateDistanceSquared(arArg1, arArg2));
}

template CombatUtilities::CheckDistanceProxy CombatUtilities::CheckDistance<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >, CombatHandlePtrProxy<Actor> >(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arArg1, const CombatHandlePtrProxy<Actor>& arArg2);
}   // namespace f4m_1410d3ce0

// @f4 0x1410d4970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_1410d4980 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;  // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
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
private:
    T* m_pObject;
};

class HandleManager;
// Struct name is a guess: one slot of the handle table.
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// Name is a guess: the inner lambda's closure type; lambda_0a74d5cb_op_call is its operator().
class ReferenceVisitor_1410d4980;
BSContainer::ForEachResult lambda_0a74d5cb_op_call(const ReferenceVisitor_1410d4980&, TESObjectREFR*);

// Name is ours: the original is the anonymous <lambda_e7075648f8ec183cbb128c26d9bdeaf0>.
struct VisitReferenceHandle_1410d4980
{
    const ReferenceVisitor_1410d4980& visitor;
    BSContainer::ForEachResult operator()(unsigned int, BSPointerHandle<TESObjectREFR> handle) const
    {
        NiPointer<TESObjectREFR> ref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, ref);
        return ref ? lambda_0a74d5cb_op_call(visitor, ref) : BSContainer::kContinue;
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    // src: PC_PDB_2019 0x1410d4980
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it(*this);
        const Entry* end = pTable ? pTable + this->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it.current != end && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned, RefHandle, BSTScatterTableDefaultKVStorage> RefEntry;
typedef BSTScatterTableTraits<unsigned, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<RefEntry>, 8> RefTraits;

template void BSTScatterTableBase<RefTraits>::ForEachImpl(const VisitReferenceHandle_1410d4980&) const;
}   // namespace f4m_1410d4980

// @f4 0x1410d4a60
// TESObjectREFR::ForEachInventoryItem<<lambda_8f0b60fd494f8e990ba00a8049c0e0a5> >   tesobjectrefr.h:1031
namespace f4m_1410d4a70 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject(manager, &pair);
        }
    }
}
}   // namespace f4m_1410d4a70

// @f4 0x1410d4af0
// TESObjectREFR::ForEachInventoryItem<ActorUtils::ArmorRatingVisitor>   tesobjectrefr.h:1004
namespace f4m_1410d4b00 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_ForEach_2(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_2(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_2(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_ForEach_2(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_2(manager, &pair);
        }
    }
}
}   // namespace f4m_1410d4b00

// @f4 0x1410d75a0
// BSTArray<CombatBehaviorFindObject::ObjectData,BSTArrayHeapAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_1410d75b0 {
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void BGSObjectInstance_ctor(BGSObjectInstance*, TESForm*, TBO_InstanceData*);

class BGSObjectInstance {
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
public:
    BGSObjectInstance() { BGSObjectInstance_ctor(this, 0, 0); }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;

class CombatAcquireObject {
    unsigned hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
public:
    CombatAcquireObject() : hRef(0), Object(), fRadius(-1.0f),
                            Location(NiPoint3_ZERO), fAngle(-FLT_MAX) {}
};

class CombatBehaviorFindObject {
public:
    class ObjectData {
        CombatAcquireObject Object, SecondaryObject;
        float fScore;
    public:
        ObjectData() {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef CombatBehaviorFindObject::ObjectData ObjectData;
template<>
// src: PC_PDB_2019 0x1410d75b0
void BSTArray<ObjectData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    ObjectData* next = static_cast<ObjectData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) ObjectData;
}
}   // namespace f4m_1410d75b0

// @f4 0x1410d7690
// BSTDerivedCreator<CombatAcquireSearchDebugData,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_1410d76a0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class A>
class BSTArray {
    A allocator;
    BSTArrayBase elements;
public:
    ~BSTArray();
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
struct CombatRange { float fMinRange, fMaxRange; };
extern const CombatRange CombatRange_ZERO;

class Actor {
public:
    const NiPoint3& GetPosition() const;
};

class CombatAcquireSearchDebugData : public CombatObject {
public:
    virtual ~CombatAcquireSearchDebugData();
    struct ObjectData;
    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectDataArray;
    NiPoint3 AttackerLocation, TargetLocation;
    CombatRange AcquireRange;
    CombatAcquireSearchDebugData(Actor* apAttacker = 0, Actor* apTarget = 0,
                                const CombatRange& arAcquireRange = CombatRange_ZERO)
        : AttackerLocation(apAttacker ? apAttacker->GetPosition() : NiPoint3_ZERO),
          TargetLocation(apTarget ? apTarget->GetPosition() : NiPoint3_ZERO), AcquireRange(arAcquireRange) {}
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410d76a0
CombatObjectBase* BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    void* storage = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), sizeof(CombatAcquireSearchDebugData), 0, false);
    return new (storage) CombatAcquireSearchDebugData;
}
}   // namespace f4m_1410d76a0

// @f4 0x1410d8850
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_1410d8860 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                long c = _InterlockedDecrement(&pOld->uiRefCount);
                if (c == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_1410d8d10 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_1410d8d10* GetSingletonArray_1410d8d10();
class CombatAcquireObject {
public:
    uint64_t aData[6];
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};
class CombatBehaviorContextAcquireObject : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> > {
public:
    CombatAcquireObject kObj0;
    CombatAcquireObject kObj1;
    CombatSmartPtr<CombatObject> spObj;
    CombatBehaviorContextAcquireObject();
    __forceinline void LoadGame(BGSLoadFormBuffer* apBuffer) {
        CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextAcquireObject, CombatBehaviorContextBase> >::LoadGame(apBuffer);
        kObj0.LoadGame(apBuffer);
        kObj1.LoadGame(apBuffer);
        spObj.Set(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apBuffer));
    }
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410d8860
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextAcquireObject>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_1410d8d10()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x65) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextAcquireObject();
    reinterpret_cast<CombatBehaviorContextAcquireObject*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1410d8860
