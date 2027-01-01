#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14129c590
// LockpickingMenu::~LockpickingMenu   lockpickingmenu.cpp:237
namespace f4m_14129c5a0 {
extern "C" {
extern const unsigned char DAT_142d8a5b8[];
extern const unsigned char DAT_142d8a668[];
extern struct EntryDB* DAT_1458cd0a0;
extern void* DAT_1458d0ac8;
extern void* LockpickingMenu_pLockTarget_S;
extern struct ImageSpaceManager* ImageSpaceManager_pInstance;
}

struct ReleaseBucket
{
    void* entries[3];
};

struct EntryDB
{
    char pad0[0x88700];
    ReleaseBucket ReleaseQueueBuckets[512];
    volatile unsigned int uiStep;
};

struct ImageSpaceManager
{
    char pad0[0x1b0];
    int ForceNoBokehDepthOfField;
};

struct NiObjectVftable
{
    void (*destructor)(void*);
    void (*deleteThis)(void*);
};

struct NiRefObject
{
    NiObjectVftable* vftable;
    volatile long refCount;
};

struct LockpickingMenu
{
    const void* primaryVftable;
    char pad008[8];
    const void* inputVftable;
    char pad018[0x168 - 0x18];
    void* hLockModelEntry;
    void* hPickModelEntry;
    NiRefObject* spLockRoot;
    char pad180[0x1b6 - 0x180];
    bool VATSWasEnabled;
    bool VATSDepthTestMask;
    char pad1b8[8];

    ~LockpickingMenu();  // src: PC_PDB_2019 0x14129c5a0
};

extern "C" {
void LockpickingMenu_CleanupMenu(LockpickingMenu* self);
const char* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(void* queue, const char* message, int messageType);
void VatsEffectControl_Enable(bool enable, bool depthMask);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push(void* bucket, void* entry);
void GameMenuBase_dtor(LockpickingMenu* self);
}

LockpickingMenu::~LockpickingMenu()
{
    this->primaryVftable = DAT_142d8a5b8;
    this->inputVftable = DAT_142d8a668;

    NiRefObject* lockRoot = this->spLockRoot;
    if (lockRoot != nullptr)
    {
        this->spLockRoot = nullptr;
        unsigned int newRefCount = _InterlockedDecrement(&lockRoot->refCount);
        if (newRefCount == 0)
            lockRoot->vftable->deleteThis(lockRoot);
    }

    LockpickingMenu_CleanupMenu(this);
    LockpickingMenu_pLockTarget_S = nullptr;

    void* queue = DAT_1458d0ac8;
    const char* vignette = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(queue, vignette, 3);

    --ImageSpaceManager_pInstance->ForceNoBokehDepthOfField;

    if (this->VATSWasEnabled)
        VatsEffectControl_Enable(false, this->VATSDepthTestMask);

    NiRefObject* remainingRoot = this->spLockRoot;
    if (remainingRoot != nullptr)
    {
        unsigned int remainingRefCount = _InterlockedDecrement(&remainingRoot->refCount);
        if (remainingRefCount == 0)
            remainingRoot->vftable->deleteThis(remainingRoot);
    }

    void* pickEntry = this->hPickModelEntry;
    if (pickEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pickEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push(&entryDb->ReleaseQueueBuckets[bucketIndex], pickEntry);
        }
    }

    void* lockEntry = this->hLockModelEntry;
    if (lockEntry != nullptr)
    {
        EntryDB* entryDb = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(lockEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push(&entryDb->ReleaseQueueBuckets[bucketIndex], lockEntry);
        }
    }

    GameMenuBase_dtor(this);
}
}   // namespace f4m_14129c5a0

// @f4 0x14129c6f0
// LockpickingMenu::ProcessMessage   lockpickingmenu.cpp:255
namespace f4m_14129c700 {
extern __declspec(thread) uint32_t etMemContextS;

struct LockMenuMessage_14129c700 {
    char unknown[0x10];
    uint32_t type;
};

struct ScopedLockMenuMemory_14129c700 {
    uint32_t previous;

    ScopedLockMenuMemory_14129c700() throw() : previous(etMemContextS)
    {
        etMemContextS = 0x42;
    }

    ~ScopedLockMenuMemory_14129c700() throw()
    {
        etMemContextS = previous;
    }
};

struct LockpickingMenu {
    int LockpickingMenu_ProcessMessage(LockMenuMessage_14129c700* message);
};

void LockpickingMenu_CreateSweetSpot(LockpickingMenu* menu) throw();
int IMenu_ProcessMessage(LockpickingMenu* menu, LockMenuMessage_14129c700* message) throw();

int LockpickingMenu::LockpickingMenu_ProcessMessage(LockMenuMessage_14129c700* message)
{
    ScopedLockMenuMemory_14129c700 memory;
    switch (message->type) {
    case 1:
        LockpickingMenu_CreateSweetSpot(this);
        return 0;
    default:
        return IMenu_ProcessMessage(this, message);
    }
}
}   // namespace f4m_14129c700

// @f4 0x14129cad0
// LockpickingMenu::OnButtonEventRelease   lockpickingmenu.cpp:991
namespace f4m_14129cae0 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
char* InterfaceStrings_QLockpickingMenu(char*);
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char QCancel_2_destroy_CancelStr[];
extern char* DAT_1458d0ac8;
extern char* DAT_145a66d70;
extern char* DAT_145adbeb0;
extern uint32_t DAT_145a66d78;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool LockpickingMenu_OnButtonEventRelease(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a66d78;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a66d78 = value2;
        BSFixedString_ctor(&DAT_145a66d70, "Cancel");
        atexit_f(QCancel_2_destroy_CancelStr);
    }
    char* value6 = DAT_145a66d70;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 == value6) {
        char* value8 = DAT_145adbeb0;
        if (value8 == 0) {
            char* value9 = DAT_1458d0ac8;
            char* result10 = InterfaceStrings_QLockpickingMenu(value6);
            UIMessageQueue_AddMessage(value9, result10, 3);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_14129cae0

// @f4 0x14129ddc0
// LockpickingMenu::OnAnimationFinished   lockpickingmenu.cpp:553
namespace f4m_14129ddd0 {
// src: PC_PDB_2019 0x14129ddd0
class NiControllerSequence
{
public:
    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime, NiControllerSequence* pkTimeSyncSeq, bool bTransition);
};

enum DEFAULT_OBJECT { kTutorialPad = 0x118, kTutorialKbd = 0x117 };

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeObject);
};

class BSInputDeviceManager
{
public:
    bool BSInputDeviceManager_QUsingGamepad(); // IsGamepadConnected
};
extern BSInputDeviceManager* DAT_145a5f668;

class LockpickingMenu
{
public:
    char pad000[0x128];
    NiControllerSequence* pAnimA;      // +0x128
    NiControllerSequence* pSeqA;       // +0x130
    char pad138[0x8];
    NiControllerSequence* pAnimB;      // +0x140
    NiControllerSequence* pSeqB;       // +0x148
    NiControllerSequence* pAnimReset;  // +0x150
    char pad158[0x5c];
    bool bTutorialShown;               // +0x1b4
protected:
    void ResetLock();
    void OnAnimationFinished(NiControllerSequence* apAnimComplete);
};

void LockpickingMenu::OnAnimationFinished(NiControllerSequence* apAnimComplete)
{
    if (apAnimComplete == pAnimA)
    {
        pSeqA->Activate(0, true, 1.0f, 0.0f, 0, false);
        if (DAT_145a5f668->BSInputDeviceManager_QUsingGamepad())
            TutorialMenu::OpenTutorialMenu(kTutorialPad);
        else
            TutorialMenu::OpenTutorialMenu(kTutorialKbd);
        bTutorialShown = true;
    }
    else if (apAnimComplete == pAnimB)
    {
        pSeqB->Activate(0, true, 1.0f, 0.0f, 0, false);
    }
    else if (apAnimComplete == pAnimReset)
    {
        ResetLock();
    }
}
}   // namespace f4m_14129ddd0

// @f4 0x14129eb80
// LockpickingMenu::CheckForLockpickingCrime   lockpickingmenu.cpp:768
namespace f4m_14129eb90 {
extern SettingT<GameSettingCollection> sLockpickingCaught;

class TESForm {
public:
  char formState[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectCELL {
public:
  TESForm *GetOwner() const throw();
};
class DoorTeleportData {
public:
  TESObjectCELL *GetTeleportCell() throw();
};
class TESObjectREFR : public TESForm {
public:
  TESForm *GetOwner() const throw();
  DoorTeleportData *GetTeleport() const throw();
  char refState[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
};
struct PrisonData {
  char pad[0xa0];
  unsigned short usCount;
};
class Actor : public TESObjectREFR {
public:
  void TrespassAlarm(TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) throw();
};
class PlayerCharacter : public Actor {
public:
  void SetEscaping(bool abFlag, bool abEscaped) throw();
  char playerState[0xa28 - sizeof(Actor)];
  PrisonData *pPrison;
};
class ProcessLists {
public:
  int RequestHighestDetectionLevelAgainstActor(Actor *apActor, unsigned int &aruiLOSCount) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kLockpickingCrimeChance = 0x56 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning) throw();
}
int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

extern TESObjectREFR *LockpickingMenu_pLockTarget_S;
extern PlayerCharacter *pPlayer_f;
extern ProcessLists *DAT_1458cee98;

class LockpickingMenu {
public:
  char menuState[0x1b5];
  bool bCrimeDetected;

protected:
  bool CheckForLockpickingCrime();
};

// src: PC_PDB_2019 0x14129eb90
bool LockpickingMenu::CheckForLockpickingCrime() {
  TESForm *pOwner = LockpickingMenu_pLockTarget_S->GetOwner();
  if (!pOwner && LockpickingMenu_pLockTarget_S->pObjectReference->formType == 0x20) {
    DoorTeleportData *pTeleport = LockpickingMenu_pLockTarget_S->GetTeleport();
    if (pTeleport) {
      TESObjectCELL *pCell = pTeleport->GetTeleportCell();
      if (pCell)
        pOwner = pCell->GetOwner();
    }
  }
  if (pOwner) {
    unsigned int uiLOSCount = 1;
    if (pOwner && DAT_1458cee98->RequestHighestDetectionLevelAgainstActor(pPlayer_f, uiLOSCount) > 0) {
      float fchance = 1.0f;
      BGSObjectInstance lockInstance(LockpickingMenu_pLockTarget_S, 0);
      BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kLockpickingCrimeChance, pPlayer_f, &lockInstance, &fchance);
      if (!(BSRandom::Float0To1() >= fchance)) {
        PlayerCharacter *pPlayer = pPlayer_f;
        if (pPlayer->pPrison && pPlayer->pPrison->usCount > 0) {
          pPlayer->SetEscaping(true, false);
        } else {
          pPlayer->TrespassAlarm(LockpickingMenu_pLockTarget_S, pOwner, -1);
          char strTemp[260];
          FormatTextBuffer(strTemp, 260, "%s", sLockpickingCaught.uValue.str);
          SendHUDMessage::ShowHUDMessage(strTemp, 0, true, true);
        }
        bCrimeDetected = true;
      }
    }
  }
  return bCrimeDetected;
}
}   // namespace f4m_14129eb90

// @f4 0x14129ed40
// LocksPicked::`anonymous namespace'::QEventSource   lockpickingmenu.cpp:103
namespace f4m_14129ed50 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int DAT_145adbf88;
extern EventSource evtSource_f;
void QEventSource_2_destroy_evtSource();
int atexit_f(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* LocksPicked_QEventSource()
{
	if (!(DAT_145adbf88 & 1))
	{
		DAT_145adbf88 |= 1;
		evtSource_f.kLock.owningThread = 0;
		evtSource_f.kLock.lockCount = 0;
		(void)evtSource_f.kLock;
		InitArray(&evtSource_f.kSinks);
		InitArray(&evtSource_f.kPendingRegister);
		InitArray(&evtSource_f.kPendingUnregister);
		evtSource_f.ucNotifying = 0;
		atexit_f(QEventSource_2_destroy_evtSource);
	}
	return &evtSource_f;
}
}   // namespace f4m_14129ed50

// @f4 0x14129f3c0
// BSTEventSource<LocksPicked::Event>::~BSTEventSource<LocksPicked::Event>
namespace f4m_14129f3d0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray on the heap allocator.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
    uint32_t pad14;

    // Frees the storage and runs the base destructors.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ThreeArrays
{
    void* owner;        // 0x00
    HeapArray first;    // 0x08
    HeapArray second;   // 0x20
    HeapArray third;    // 0x38

    void BSTEventSource_dtor();
};

// Destructor: releases the arrays in reverse order of declaration.
void ThreeArrays::BSTEventSource_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace f4m_14129f3d0

// @f4 0x14129f4d0
// LockpickingMenu::`scalar deleting destructor'
namespace f4m_14129f4e0 {
extern "C" void LockpickingMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LockpickingMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LockpickingMenu_scalar_deleting_destructor(unsigned int flag)
{
    LockpickingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14129f4e0

// @f4 0x14129f670
// BSGraphics::State::GetWideScreen   bsgraphicsstate.h:140
namespace f4m_14129f680 {
extern float DAT_142d8ac1c;

bool BSGraphics_State_GetWideScreen(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x7c);
    const float value3 = DAT_142d8ac1c;
    return (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value1))) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2)))) > value3;
}
}   // namespace f4m_14129f680

// @f4 0x142accec0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142acced0 {
union Pair_142acced0 { float f[2]; uint64_t q; };

extern Pair_142acced0 Render_Matrix3x4_Identity;
extern uint64_t DAT_1458d0818;
extern Pair_142acced0 DAT_1458d0820;
extern uint64_t DAT_1458d0828;
extern uint64_t DAT_1458d0830;
extern Pair_142acced0 DAT_1458d0838;

void init_Identity()
{
    Render_Matrix3x4_Identity.q = 0;
    DAT_1458d0820.q = 0;
    DAT_1458d0838.q = 0;
    Render_Matrix3x4_Identity.f[0] = 1.0f;
    DAT_1458d0820.f[1] = 1.0f;
    DAT_1458d0838.f[0] = 1.0f;
    DAT_1458d0818 = 0;
    DAT_1458d0828 = 0;
    DAT_1458d0830 = 0;
}
}   // namespace f4m_142acced0

// @f4 0x142accf50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142accf60 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142accf60

// @f4 0x142accf60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142accf70 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142accf70

// @f4 0x142acd970
// `dynamic initializer for 'g_LockpickingMenuFactory''   lockpickingmenu.cpp:57
namespace f4m_142acd980 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_LockpickingMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "LockpickingMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142acd980

// @f4 0x142acd9b0
// `anonymous namespace'::`dynamic initializer for 'strDebugMode''   lockpickingmenu.cpp:130
namespace f4m_142acd9c0 {
class BSFixedString;

extern BSFixedString strDebugMode_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strDebugMode();
extern int atexit_f(void (*cleanup)());

void init_strDebugMode()
{
    BSFixedString_ctor(&strDebugMode_f, "DebugMode");
    atexit_f(destroy_strDebugMode);
}
}   // namespace f4m_142acd9c0

// @f4 0x142acd9e0
// `anonymous namespace'::`dynamic initializer for 'strForceLock''   lockpickingmenu.cpp:129
namespace f4m_142acd9f0 {
class BSFixedString;

extern BSFixedString strForceLock_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strForceLock();
extern int atexit_f(void (*cleanup)());

void init_strForceLock()
{
    BSFixedString_ctor(&strForceLock_f, "ForceLock");
    atexit_f(destroy_strForceLock);
}
}   // namespace f4m_142acd9f0

// @f4 0x142acda10
// `anonymous namespace'::`dynamic initializer for 'strRotateLock''   lockpickingmenu.cpp:128
namespace f4m_142acda20 {
class BSFixedString;

extern BSFixedString strRotateLock_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strRotateLock();
extern int atexit_f(void (*cleanup)());

void init_strRotateLock()
{
    BSFixedString_ctor(&strRotateLock_f, "RotateLock");
    atexit_f(destroy_strRotateLock);
}
}   // namespace f4m_142acda20

// @f4 0x142acda40
// `anonymous namespace'::`dynamic initializer for 'strRotatePick''   lockpickingmenu.cpp:127
namespace f4m_142acda50 {
class BSFixedString;

extern BSFixedString strRotatePick_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_strRotatePick();
extern int atexit_f(void (*cleanup)());

void init_strRotatePick()
{
    BSFixedString_ctor(&strRotatePick_f, "RotatePick");
    atexit_f(destroy_strRotatePick);
}
}   // namespace f4m_142acda50

// @f4 0x142bf4120
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bf4130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf4130

// @f4 0x142bf4130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf4140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf4140

// @f4 0x142bf4140
// `LocksPicked::`anonymous namespace'::QEventSource'::`2'::`dynamic atexit destructor for 'evtSource''
namespace f4m_142bf4150 {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray DAT_145adbf68;
extern ElementArray DAT_145adbf50;
extern ElementArray DAT_145adbf38;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void QEventSource_2_destroy_evtSource() {
    DestroyArray(&DAT_145adbf68);
    DestroyArray(&DAT_145adbf50);
    DestroyArray(&DAT_145adbf38);
}
}   // namespace f4m_142bf4150

// @f4 0x142bf4770
// `anonymous namespace'::`dynamic atexit destructor for 'strDebugMode''
namespace f4m_142bf4780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strDebugMode_f;
void BSFixedString_dtor(void *object);

void destroy_strDebugMode() { BSFixedString_dtor(&strDebugMode_f); }
}   // namespace f4m_142bf4780

// @f4 0x142bf4780
// `anonymous namespace'::`dynamic atexit destructor for 'strForceLock''
namespace f4m_142bf4790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strForceLock_f;
void BSFixedString_dtor(void *object);

void destroy_strForceLock() { BSFixedString_dtor(&strForceLock_f); }
}   // namespace f4m_142bf4790
