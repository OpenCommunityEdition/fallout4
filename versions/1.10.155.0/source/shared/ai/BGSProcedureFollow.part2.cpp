#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <utility>
#include <new>
#include "Setting.h"

// @f4 0x1406da5f0
// BGSProcedureFollow::InitExecState   bgsprocedurefollow.cpp:193
namespace f4m_1406da600 {
class TESObjectREFR;
class TESPackage;
class Actor;
class HandleManager;

template <uint32_t IndexBits = 21, uint32_t AgeBits = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* m_pObject;
};

struct HandleEntry {
    volatile uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                arHandle.uiHandle = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        arHandle.uiHandle = 0;
        return false;
    }

    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        return false;
    }
};

class AIProcess;
void AIProcess_SetFollowTarget(AIProcess* apProcess, BSPointerHandle<TESObjectREFR> ahTarget);

struct ActorBodyBlock {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
};

class Actor : public TESObjectREFR {
public:
    ActorBodyBlock block030;
    ActorBodyBlock block0B0;
    ActorBodyBlock block130;
    ActorBodyBlock block1B0;
    ActorBodyBlock block230;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class BGSProcedureTargetContext {
public:
    Actor* pActor;
    void* pContextData;
};

class BGSProcedureTargetBase {
public:
    virtual ~BGSProcedureTargetBase();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual BSPointerHandle<TESObjectREFR> GetTargetHandle(const BGSProcedureTargetContext& arContext) const;
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual bool HasMoreTargets() const;
    virtual void AdvanceTarget();
};

class BGSProcedureDataTarget : public BGSProcedureTargetBase, public IPackageData {
public:
};

struct BGSProcedureDataBool {
    void* vtable;
    bool bFlag0 : 1;
    bool bValue : 1;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState {
public:
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unk0C;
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
    bool bFlag68;
    bool bFlag69;
};

struct BGSProcessParams {
    Actor* pActor;
    void* pContextData;
    TESPackage* pPackage;
};

class BGSProcessContext {
public:
    void SetNodeFailed();

    TESPackage* GetPackage() const {
        return rParams.pPackage;
    }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void* BGSProcedureBase_ParameterArray_GetParam(const void* apParamArray, uint32_t auiIndex, TESPackage* apPackage);

class BGSProcedureFollow {
public:
    virtual ~BGSProcedureFollow();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    uint64_t paramsData[6];
};

// src: PC_PDB_2019 0x1406da600
void BGSProcedureFollow::InitExecState(BGSProcessContext& arContext) const {
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;

    IPackageData* pRawTarget = static_cast<IPackageData*>(BGSProcedureBase_ParameterArray_GetParam(paramsData, 0, arContext.GetPackage()));
    BGSProcedureDataTarget* pTarget = static_cast<BGSProcedureDataTarget*>(pRawTarget);
    if (pTarget) {
        BGSProcedureTargetContext targContext;
        targContext.pContextData = arContext.rParams.pContextData;
        targContext.pActor = pActor;

        BSPointerHandle<TESObjectREFR> htarget = pTarget->GetTargetHandle(targContext);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);

        while (!sptarget && pTarget->HasMoreTargets()) {
            pTarget->AdvanceTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                pTarget->GetTargetHandle(targContext),
                sptarget);
        }

        if (!sptarget) {
            arContext.SetNodeFailed();
            return;
        }

        rExecState.hTarget = htarget;
        if (pActor->pCurrentProcess) {
            AIProcess_SetFollowTarget(pActor->pCurrentProcess, htarget);
        }

        BGSProcedureDataBool* pBool3 = static_cast<BGSProcedureDataBool*>(BGSProcedureBase_ParameterArray_GetParam(paramsData, 3, arContext.GetPackage()));
        rExecState.bFlag69 = pBool3 ? pBool3->bValue : false;

        BGSProcedureDataBool* pBool5 = static_cast<BGSProcedureDataBool*>(BGSProcedureBase_ParameterArray_GetParam(paramsData, 5, arContext.GetPackage()));
        rExecState.bFlag68 = pBool5 ? pBool5->bValue : false;
    } else {
        arContext.SetNodeFailed();
    }
}
}   // namespace f4m_1406da600

// @f4 0x1406da810
// BGSProcedureFollow::Process   bgsprocedurefollow.cpp:311
namespace f4m_1406da820 {
class HandleManager;
class Actor;
class TESQuest;
class IPackageData;
class BGSPackageDataList;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's unit sees this body; it keeps no pointer to arSmartPointerOut, so the caller keeps the resolved
    // pointer in a register across later calls. noalias states that here.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

// Package data the procedure reads: a bool keeps its value in bit 1 of the flags byte, a float at +0x10.
class IPackageData
{
public:
    virtual ~IPackageData();
    uint8_t ucFlags;     // 08
    uint8_t pad09[7];
};

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (ucFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public IPackageData
{
public:
    float fValue;        // 10
};

class BGSProcessParams
{
public:
    Actor* pActor;                       // 00
    TESQuest* pQuest;                    // 08
    BGSPackageDataList* pPackageData;    // 10
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;               // 00
    IProcedureTreeExecState& rExecState;     // 08
    bool bNodeDone;                          // 10
    bool bNodeSucceeded;                     // 11
    bool bSuccessCompletesPackage;           // 12
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abMatchSpeed);

    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    uint8_t pad0c[0x50];                      // 0c
    float fMinDistance;                       // 5c
    float fMaxDistance;                       // 60
};

void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackageData);

extern float DAT_14371c158;
extern float DAT_14371c1a0;

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void InitExecState(BGSProcessContext& arContext) const;   // 48

    template <class T> const T* GetParamL(unsigned int auiIndex, BGSPackageDataList* apList) const
    {
        return (const T*)PackageDataArray_GetAt_1406c09e0((void*)Parameters, auiIndex, apList);
    }

    uint8_t Parameters[0x20];   // 08
};

// src: PC_PDB_2019 0x1406da820
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406da820
void BGSProcedureFollow::Process(BGSProcessContext& arContext) const
{
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);

    const BGSPackageDataBool* pMatchSpeed = GetParamL<BGSPackageDataBool>(4, arContext.rParams.pPackageData);
    bool bMatchSpeed = pMatchSpeed ? pMatchSpeed->GetValue() : false;

    float fMin = DAT_14371c158;
    const BGSPackageDataFloat* pMin = GetParamL<BGSPackageDataFloat>(1, arContext.rParams.pPackageData);
    if (pMin)
        fMin = pMin->fValue;
    rExecState.fMinDistance = fMin;

    float fMax = DAT_14371c1a0;
    const BGSPackageDataFloat* pMax = GetParamL<BGSPackageDataFloat>(2, arContext.rParams.pPackageData);
    if (pMax)
        fMax = pMax->fValue;
    rExecState.fMaxDistance = fMax;

    if (!(rExecState.fMaxDistance >= rExecState.fMinDistance))
    {
        float fTemp = rExecState.fMinDistance;
        rExecState.fMinDistance = rExecState.fMaxDistance;
        rExecState.fMaxDistance = fTemp;
    }

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
    if (sptarget)
    {
        rExecState.Process(arContext, bMatchSpeed);
    }
    else
    {
        InitExecState(arContext);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
        if (sptarget)
            rExecState.Process(arContext, bMatchSpeed);
    }
}
}   // namespace f4m_1406da820

// @f4 0x1406dac50
// BGSProcedureFollowTo::InitExecState   bgsprocedurefollow.cpp:393
namespace f4m_1406dac60 {
class Actor;
class TESPackage;
class BGSPackageDataList;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class AIProcess {
public:
  void AIProcess_SetFollowTarget(ObjectHandle ahRef);
};
class Actor {
public:
  char actorData[0x300];
  AIProcess *currentProcess;
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation;
class BGSProcedureFollowToExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
  const IAIWorldLocation *pLocation;
  char pad18[0x50];
  bool bFlag68;
  bool bFlag69;
  char pad6a[2];
  bool bProtectLeader;
};

struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureFollowToExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
  void SetNodeFailed();
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *BGSProcedureBase_ParameterArray_GetParam(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *AllocateLocation(BGSProcessContext &, unsigned, const IAIWorldLocation *&) const;
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.BGSProcedureBase_ParameterArray_GetParam(index, context.Data());
    return pParam ? pParam->Boolean() : false;
  }
};

class BGSProcedureFollowTo : public BGSProcedureBase {
public:
  char pad[0x38 - 0x20];
  bool bProtectLeader;
  virtual void InitExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406dac60
void BGSProcedureFollowTo::InitExecState(BGSProcessContext &arContext) const {
  BGSProcedureFollowToExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  TargetData *pTarget = static_cast<TargetData *>(Parameters.BGSProcedureBase_ParameterArray_GetParam(0, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(actor, arContext.package->package);
    ObjectHandle htarget = pTarget->GetTarget(targContext);
    NiPointer<TESObjectREFR> sptarget;
    RefrHandles::GetSmartPointer(htarget, sptarget);
    while (!sptarget && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      RefrHandles::GetSmartPointer(pTarget->GetTarget(targContext), sptarget);
    }
    if (sptarget) {
      pState->hTarget = htarget;
      if (actor.currentProcess)
        actor.currentProcess->AIProcess_SetFollowTarget(htarget);
      AllocateLocation(arContext, 1, pState->pLocation);
      pState->bFlag69 = GetBool(arContext, 4);
      pState->bFlag68 = GetBool(arContext, 6);
      pState->bProtectLeader = bProtectLeader;
    } else
      arContext.SetNodeFailed();
  } else
    arContext.SetNodeFailed();
}
}   // namespace f4m_1406dac60

// @f4 0x1406deec0
// BGSProcedureFollowExecState::UseTargetNotFollowingPathRequest   bgsprocedurefollow.cpp:1888
namespace f4m_1406deed0 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00 (scalar deleting destructor)

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : ptr(0) {}
	template <class U>
	BSTSmartPointer(const BSTSmartPointer<U>& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	BSTSmartPointer(BSTSmartPointer&& a_rhs) : ptr(a_rhs.ptr) { a_rhs.ptr = 0; }
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	BSTSmartPointer& operator=(BSTSmartPointer&& a_rhs)
	{
		if (ptr != a_rhs.ptr) {
			T* old = ptr;
			ptr = a_rhs.ptr;
			a_rhs.ptr = old;
		}
		return *this;
	}

	T* operator->() const { return ptr; }

	T* ptr;
};

class HandlerData : public RefCountedBase
{
public:
	uint8_t  unk10[0x80];
	uint32_t pending;  // 90
};

class IHandlerSink
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Notify(void* a_key, const BSTSmartPointer<RefCountedBase>& a_data);  // 18
};

class IInterfaceSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual IHandlerSink* QueryInterface(const void* a_id);  // 18
};

struct HandlerSource;
IInterfaceSource** Actor_QMovementControllerNPC(HandlerSource* a_source);

extern const uint8_t IMovementSetGoal_TypeString;  // interface id

// src: reasoned - hands the current data to the source's sink, then makes the queued data current.
struct HandlerSlot
{
	void BGSProcedureFollowExecState_ClearTargetNotFollowingPathData();
	void BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest(HandlerSource* a_source);

	uint64_t                     unk00;    // 00
	uint64_t                     unk08;    // 08
	uint64_t                     unk10;    // 10
	uint64_t                     unk18;    // 18
	uint64_t                     unk20;    // 20
	BSTSmartPointer<HandlerData> queued;   // 28
	uint64_t                     unk30;    // 30
	BSTSmartPointer<HandlerData> current;  // 38
	uint8_t                      key[8];   // 40
};

void HandlerSlot::BGSProcedureFollowExecState_UseTargetNotFollowingPathRequest(HandlerSource* a_source)
{
	current->pending = 0;
	if (*Actor_QMovementControllerNPC(a_source)) {
		IHandlerSink* sink = (*Actor_QMovementControllerNPC(a_source))->QueryInterface(&IMovementSetGoal_TypeString);
		if (sink)
			sink->Notify(key, current);
	}
	std::swap(current, queued);
	BGSProcedureFollowExecState_ClearTargetNotFollowingPathData();
}
}   // namespace f4m_1406deed0

// @f4 0x1406e06d0
// BSTDerivedCreator<BGSProcedureFollow,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406e06e0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406e06e0
{
    UnkArray_1406e06e0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e06e0
{
    UnkList_1406e06e0() { unk18 = false; }

    UnkArray_1406e06e0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e06e0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFollow();
};

BGSProcedureBase* BSTDerivedCreator_Create()
{
    return new BGSProcedureFollow();
}
}   // namespace f4m_1406e06e0

// @f4 0x1406e0770
// BSTDerivedCreator<BGSProcedureFollowTo,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406e0780 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);


template<class T, class Allocator> class BSTArray {
    Allocator allocator;
    BSTArrayBase arrayBase;
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
};

class BGSPackageFlagOverrides;
class __declspec(novtable) IProcedure {
public:
    virtual ~IProcedure();
};
class BGSProcedureBase : public IProcedure {
    struct ParameterArray {
        struct Parameter;
        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
        ParameterArray() : bPointerMode(false) {}
    } Parameters;
    unsigned uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();
};
class BGSProcedureFollowTo : public BGSProcedureBase {
    bool bProtectLeader;
public:
    BGSProcedureFollowTo() : bProtectLeader(false) {}
    virtual ~BGSProcedureFollowTo();
};

template<class Base> class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};
template<class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1406e0780
IProcedure* BSTDerivedCreator<BGSProcedureFollowTo, IProcedure>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSProcedureFollowTo), 0, false);
    return new (storage) BGSProcedureFollowTo;
}
}   // namespace f4m_1406e0780

// @f4 0x142a5b160
// `dynamic initializer for 'bEndOfPathTracksTargetWhenTargetNotFollowingPathS''   bgsprocedurefollow.cpp:71
namespace f4m_142a5b170 {
// src: PC_PDB_2019 0x142a5b170: bEndOfPathTracksTargetWhenTargetNotFollowingPathS. One definition, two functions: its dynamic initializer 0x142a5b170 and its atexit
// destructor 0x142bba300.
SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI", false);
}   // namespace f4m_142a5b170

// @f4 0x142a5b1c0
// `dynamic initializer for 'bUseTargetNotFollowingPathBehaviorS''   bgsprocedurefollow.cpp:70
namespace f4m_142a5b1d0 {
// src: PC_PDB_2019 0x142a5b1d0: bUseTargetNotFollowingPathBehaviorS. One definition, two functions: its dynamic initializer 0x142a5b1d0 and its atexit
// destructor 0x142bba340.
SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);
}   // namespace f4m_142a5b1d0

// @f4 0x142a5baf0
// `dynamic initializer for 'uFollowingCompanionFailsBeforeWarpAttempt''   bgsprocedurefollow.cpp:81
namespace f4m_142a5bb00 {
// src: PC_PDB_2019 0x142a5bb00: uFollowingCompanionFailsBeforeWarpAttempt. One definition, two functions: its dynamic initializer 0x142a5bb00 and its atexit
// destructor 0x142bba600.
SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
}   // namespace f4m_142a5bb00

// @f4 0x142bba2f0
// `dynamic atexit destructor for 'bEndOfPathTracksTargetWhenTargetNotFollowingPathS''
namespace f4m_142bba300 {
// src: PC_PDB_2019 0x142a5b170: bEndOfPathTracksTargetWhenTargetNotFollowingPathS. One definition, two functions: its dynamic initializer 0x142a5b170 and its atexit
// destructor 0x142bba300.
SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI", false);
}   // namespace f4m_142bba300

// @f4 0x142bba330
// `dynamic atexit destructor for 'bUseTargetNotFollowingPathBehaviorS''
namespace f4m_142bba340 {
// src: PC_PDB_2019 0x142a5b1d0: bUseTargetNotFollowingPathBehaviorS. One definition, two functions: its dynamic initializer 0x142a5b1d0 and its atexit
// destructor 0x142bba340.
SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);
}   // namespace f4m_142bba340

// @f4 0x142bba370
// `dynamic atexit destructor for 'fDefaultTimeAheadToCalculateGoalS''
namespace f4m_142bba380 {
// src: PC_PDB_2019 0x142a5b250: fDefaultTimeAheadToCalculateGoalS. One definition, two functions: its dynamic initializer 0x142a5b250 and its atexit
// destructor 0x142bba380.
SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS("fDefaultTimeAheadToCalculateGoal:Pathfinding", 2.0f);
}   // namespace f4m_142bba380

// @f4 0x142bba3b0
// `dynamic atexit destructor for 'fDistanceToStopMultiplierToBuildNewPathS''
namespace f4m_142bba3c0 {
// src: PC_PDB_2019 0x142a5b2c0: fDistanceToStopMultiplierToBuildNewPathS. One definition, two functions: its dynamic initializer 0x142a5b2c0 and its atexit
// destructor 0x142bba3c0.
SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS("fDistanceToStopMultiplierToBuildNewPath:Pathfinding", 1.2f);
}   // namespace f4m_142bba3c0

// @f4 0x142bba3f0
// `dynamic atexit destructor for 'fFollowingCompanionFailsAtDistanceRatio''
namespace f4m_142bba400 {
// src: PC_PDB_2019 0x142a5b330: fFollowingCompanionFailsAtDistanceRatio. One definition, two functions: its dynamic initializer 0x142a5b330 and its atexit
// destructor 0x142bba400.
SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio("fFollowingCompanionFailsAtDistanceRatio", 2.0f);
}   // namespace f4m_142bba400

// @f4 0x142bba430
// `dynamic atexit destructor for 'fFollowingCompanionPreferredWarpDistance''
namespace f4m_142bba440 {
// src: PC_PDB_2019 0x142a5b3a0: fFollowingCompanionPreferredWarpDistance. One definition, two functions: its dynamic initializer 0x142a5b3a0 and its atexit
// destructor 0x142bba440.
SettingT<INISettingCollection> fFollowingCompanionPreferredWarpDistance("fFollowingCompanionPreferredWarpDistance", 400.0f);
}   // namespace f4m_142bba440

// @f4 0x142bba470
// `dynamic atexit destructor for 'fMaxSpeedPercentageReachedToMakeNewPathS''
namespace f4m_142bba480 {
// src: PC_PDB_2019 0x142a5b450: fMaxSpeedPercentageReachedToMakeNewPathS. One definition, two functions: its dynamic initializer 0x142a5b450 and its atexit
// destructor 0x142bba480.
SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS("fMaxSpeedPercentageReachedToMakeNewPath:Pathfinding", 0.1f);
}   // namespace f4m_142bba480

// @f4 0x142bba4b0
// `dynamic atexit destructor for 'fMaxTimeToStartMovingS''
namespace f4m_142bba4c0 {
// src: PC_PDB_2019 0x142a5b4c0: fMaxTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b4c0 and its atexit
// destructor 0x142bba4c0.
SettingT<INISettingCollection> fMaxTimeToStartMovingS("fMaxTimeToStartMoving:Pathfinding", 1.0f);
}   // namespace f4m_142bba4c0

// @f4 0x142bba4f0
// `dynamic atexit destructor for 'fMinTimeToStartMovingS''
namespace f4m_142bba500 {
// src: PC_PDB_2019 0x142a5b530: fMinTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b530 and its atexit
// destructor 0x142bba500.
SettingT<INISettingCollection> fMinTimeToStartMovingS("fMinTimeToStartMoving:Pathfinding", 0.25f);
}   // namespace f4m_142bba500

// @f4 0x142bba530
// `dynamic atexit destructor for 'fPathDistanceOnNewPathToCheckSpeedS''
namespace f4m_142bba540 {
// src: PC_PDB_2019 0x142a5b5a0: fPathDistanceOnNewPathToCheckSpeedS. One definition, two functions: its dynamic initializer 0x142a5b5a0 and its atexit
// destructor 0x142bba540.
SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS("fDistanceToCheck:Pathfinding", 100.0f);
}   // namespace f4m_142bba540

// @f4 0x142bba570
// `dynamic atexit destructor for 'fPercentageOfRadiusToStartPathingIntoRequestS''
namespace f4m_142bba580 {
// src: PC_PDB_2019 0x142a5b610: fPercentageOfRadiusToStartPathingIntoRequestS. One definition, two functions: its dynamic initializer 0x142a5b610 and its atexit
// destructor 0x142bba580.
SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS("fPercentageOfRadiusToStartPathingIntoRequest:Pathfinding", 0.8f);
}   // namespace f4m_142bba580

// @f4 0x142bba5b0
// `dynamic atexit destructor for 'fPrecentageMinRadiusToGetFollowersToS''
namespace f4m_142bba5c0 {
// src: PC_PDB_2019 0x142a5b680: fPrecentageMinRadiusToGetFollowersToS. One definition, two functions: its dynamic initializer 0x142a5b680 and its atexit
// destructor 0x142bba5c0.
SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS("fPrecentageMinRadiusToGetFollowersTo:Pathfinding", 0.9f);
}   // namespace f4m_142bba5c0

// @f4 0x142bba5f0
// `dynamic atexit destructor for 'uFollowingCompanionFailsBeforeWarpAttempt''
namespace f4m_142bba600 {
// src: PC_PDB_2019 0x142a5bb00: uFollowingCompanionFailsBeforeWarpAttempt. One definition, two functions: its dynamic initializer 0x142a5bb00 and its atexit
// destructor 0x142bba600.
SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
}   // namespace f4m_142bba600
