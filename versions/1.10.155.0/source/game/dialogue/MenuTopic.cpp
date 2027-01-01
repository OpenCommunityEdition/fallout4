#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x140ca24b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca24c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca24c0

// @f4 0x140ca2500
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca2510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca2510

// @f4 0x140ca2550
// MenuTopicManager::MenuTopicManager   menutopic.cpp:63
namespace f4m_140ca2560 {
// MenuTopicManager constructor.
// src: PC_PDB_2019 0x140ca2560

class MenuOpenCloseEvent;
struct PositionPlayerEvent;
struct TESObjectREFR;
struct BSInputEnableLayer;

extern uint32_t BSUntypedPointerHandle_hNull;
extern uint32_t g_1438cce04;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void* DAT_1458ceb30;
extern void* DAT_1458d0898;
extern int32_t _tls_index;
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    BSTSingletonSDM() { DAT_1458ceb30 = static_cast<T*>(this); }
    uint32_t pad;
};

template <class T>
struct BSTEventSink {
    virtual void HandleEvent(T*) {}
};

struct NiPoint3 {
    NiPoint3(const float& aX, const float& aY, const float& aZ) : x(aX), y(aY), z(aZ) {}
    float x, y, z;
};

struct SpeakerHandles {
    SpeakerHandles(const uint32_t& s, const uint32_t& l) : speaker(s), lastSpeaker(l) {}
    uint32_t speaker;
    uint32_t lastSpeaker;
};

inline uint32_t getHandle(const uint32_t& value) { return value; }

inline uint32_t storeLast(uint32_t& dest, const uint32_t& value) {
    dest = value;
    return value;
}

void BSTEventSource_RegisterSink(void* self, void* sink);

// src: PC_PDB_2019 0x140ca2560
class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent>
{
public:
    MenuTopicManager();

    SpeakerHandles handles;    // 0x14
    void* pInputLayer;         // 0x20
    float fReLookTimer;        // 0x28
    float fNotInMenuTimer;     // 0x2c
    float fRestartMenuOnFocus; // 0x30
    float fMenuStart;          // 0x34
    float fButtonShowTimer;    // 0x38
    NiPoint3 CenterPoint;      // 0x3c
    uint32_t uiNumRefsInScene; // 0x48
    bool bMenuOpen;            // 0x4c
    bool bShutMenu;            // 0x4d
    bool bCanSkip;             // 0x4e
    bool bShuttingDown;        // 0x4f
    bool bMenuSlow;            // 0x50
    bool bDoneFOV;             // 0x51
    bool bLeaveMenuOpen;       // 0x52
    bool bShowhelpbutton;      // 0x53
    bool bNeedEnterDialogueAction; // 0x54
    bool bAllowInput;          // 0x55
    bool b3rdPersonCameraReady; // 0x56
    bool bSpeechChallengeAlwaysSucceed; // 0x57
    bool bSpeechChallengeAlwaysFail;    // 0x58
    bool overSceneActor;       // 0x59
    bool bForceCameraRotationonStart; // 0x5a
};

MenuTopicManager::MenuTopicManager()
    : handles(BSUntypedPointerHandle_hNull, g_1438cce04),
      pInputLayer(nullptr),
      fReLookTimer(-1.0f),
      fNotInMenuTimer(0.0f),
      fButtonShowTimer(0.0f),
      CenterPoint(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8),
      uiNumRefsInScene(0),
      bMenuOpen(false),
      bShutMenu(false),
      bCanSkip(true),
      bShuttingDown(false),
      bMenuSlow(false),
      bDoneFOV(true),
      bLeaveMenuOpen(false),
      bShowhelpbutton(false),
      bNeedEnterDialogueAction(false),
      bAllowInput(false),
      b3rdPersonCameraReady(false),
      overSceneActor(true),
      bForceCameraRotationonStart(false)
{
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 0x72;
    BSTEventSource_RegisterSink(static_cast<char*>(DAT_1458d0898) + 0x18,
                  static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));
    etMemContextS = previousContext;
}
}   // namespace f4m_140ca2560

// @f4 0x140ca2660
// MenuTopicManager::~MenuTopicManager   menutopic.cpp:69
namespace f4m_140ca2670 {
struct Object;
struct Type_1458d0898;

struct Object
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x10];
	unsigned __int64 u20;
};

struct Member18_Type_1458d0898
{
	char data[0x8];
};

struct Type_1458d0898
{
	char pad00[0x18];
	Member18_Type_1458d0898 k18;
};

extern Type_1458d0898* DAT_1458d0898;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458ceb30;
extern void* DAT_142d347a8[];
extern void* DAT_142d347c0[];
extern void* DAT_142c55790[];
extern void* DAT_142cb9d28[];
void MenuTopicManager_ClearData();
void BSTEventSource_UnregisterSink(void*, Object*);
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void MenuTopicManager_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d347a8;
	apThis->pVtable8 = DAT_142d347c0;
	MenuTopicManager_ClearData();
	BSTEventSource_UnregisterSink(&DAT_1458d0898->k18, apThis);
	unsigned __int64 v0 = apThis->u20;
	if (v0)
	{
	unsigned int r2 = BSInputEnableLayer_DecRef(v0);
	if (!(unsigned int)r2)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	}
	apThis->pVtable8 = DAT_142c55790;
	apThis->pVtable = DAT_142cb9d28;
	DAT_1458ceb30 = 0;
}
}   // namespace f4m_140ca2670

// @f4 0x140ca2710
// MenuTopicManager::ProcessEvent   menutopic.cpp:350
namespace f4m_140ca2720 {
// MenuTopicManager, virtual function slot 1 (src: RTTI).
// The manager keeps a handle to the current topic object; this function looks
// that object up, drops the temporary reference and then dispatches one of the
// topic's virtual slots depending on the class and state of the argument.

// Reference-counted shared block embedded at +0x20 of the topic object.
struct MenuTopicRefCounted
{
    void** vtable;   // 0x00
    long refCount;   // 0x08
};

struct MenuTopicTarget
{
    void* vtable;           // 0x00
    bool unk08;             // 0x08
    uint8_t unk09;          // 0x09
    uint16_t unk0a;         // 0x0a
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1a;          // 0x1a
    uint8_t unk1b;          // 0x1b
    uint32_t unk1c;         // 0x1c
    MenuTopicRefCounted ref; // 0x20
    uint64_t unk30;         // 0x30
    uint64_t unk38;         // 0x38
    uint64_t unk40;         // 0x40
    uint64_t unk48;         // 0x48
    uint64_t unk50;         // 0x50
    uint64_t unk58;         // 0x58
    uint64_t unk60;         // 0x60
    uint64_t unk68;         // 0x68
    uint64_t unk70;         // 0x70
    uint64_t unk78;         // 0x78
    uint64_t unk80;         // 0x80
    uint64_t unk88;         // 0x88
    uint64_t unk90;         // 0x90
    uint64_t unk98;         // 0x98
    uint64_t unkA0;         // 0xa0
    uint64_t unkA8;         // 0xa8
    uint64_t unkB0;         // 0xb0
    uint64_t unkB8;         // 0xb8
    uint64_t unkC0;         // 0xc0
    uint64_t unkC8;         // 0xc8
    uint64_t unkD0;         // 0xd0
    uint64_t unkD8;         // 0xd8
    uint64_t unkE0;         // 0xe0
    uint64_t unkE8;         // 0xe8
    uint64_t unkF0;         // 0xf0
    uint64_t unkF8;         // 0xf8
    uint64_t unk100;        // 0x100
    uint64_t unk108;        // 0x108
    uint64_t unk110;        // 0x110
    uint64_t unk118;        // 0x118
    uint64_t unk120;        // 0x120
    uint64_t unk128;        // 0x128
    uint64_t unk130;        // 0x130
    uint64_t unk138;        // 0x138
    uint64_t unk140;        // 0x140
    uint64_t unk148;        // 0x148
    uint64_t unk150;        // 0x150
    uint64_t unk158;        // 0x158
    uint64_t unk160;        // 0x160
    uint64_t unk168;        // 0x168
    uint64_t unk170;        // 0x170
    uint64_t unk178;        // 0x178
    uint64_t unk180;        // 0x180
    uint64_t unk188;        // 0x188
    uint64_t unk190;        // 0x190
    uint64_t unk198;        // 0x198
    uint64_t unk1A0;        // 0x1a0
    uint64_t unk1A8;        // 0x1a8
    uint64_t unk1B0;        // 0x1b0
    uint64_t unk1B8;        // 0x1b8
    uint64_t unk1C0;        // 0x1c0
    uint64_t unk1C8;        // 0x1c8
    uint64_t unk1D0;        // 0x1d0
    uint64_t unk1D8;        // 0x1d8
    uint64_t unk1E0;        // 0x1e0
    uint64_t unk1E8;        // 0x1e8
    uint64_t unk1F0;        // 0x1f0
    uint64_t unk1F8;        // 0x1f8
    uint64_t unk200;        // 0x200
    uint64_t unk208;        // 0x208
    uint64_t unk210;        // 0x210
    uint64_t unk218;        // 0x218
    uint64_t unk220;        // 0x220
    uint64_t unk228;        // 0x228
    uint64_t unk230;        // 0x230
    uint64_t unk238;        // 0x238
    uint64_t unk240;        // 0x240
    uint64_t unk248;        // 0x248
    uint64_t unk250;        // 0x250
    uint64_t unk258;        // 0x258
    uint64_t unk260;        // 0x260
    uint64_t unk268;        // 0x268
    uint64_t unk270;        // 0x270
    uint64_t unk278;        // 0x278
    uint64_t unk280;        // 0x280
    uint64_t unk288;        // 0x288
    uint64_t unk290;        // 0x290
    uint64_t unk298;        // 0x298
    uint64_t unk2A0;        // 0x2a0
    uint64_t unk2A8;        // 0x2a8
    uint64_t unk2B0;        // 0x2b0
    uint64_t unk2B8;        // 0x2b8
    uint64_t unk2C0;        // 0x2c0
    uint64_t unk2C8;        // 0x2c8
    uint32_t stateFlags;    // 0x2d0
};

// The owning singleton; the handle used below sits at +0x14.
struct MenuTopicManager
{
    uint32_t unk00;  // 0x00
    uint32_t unk04;  // 0x04
    uint32_t unk08;  // 0x08
    uint32_t unk0c;  // 0x0c
    uint32_t unk10;  // 0x10
    uint32_t unk14;  // 0x14
};

// Menu singletons: their first word is the class vtable the comparisons test.
struct MenuSingleton
{
    void* vtable;  // 0x00
};

bool BSPointerHandleManagerInterface_GetSmartPointer(uint32_t* handle, MenuTopicTarget** result);
MenuSingleton* InterfaceStrings_QBarterMenu();
MenuSingleton* InterfaceStrings_QPauseMenu();
MenuSingleton* InterfaceStrings_QPipboyMenu();

int MenuTopicManager_ProcessEvent(MenuTopicManager* manager, MenuTopicTarget* target)
{
    MenuTopicTarget* found = nullptr;
    MenuTopicTarget* temp = nullptr;
    bool isTarget;

    BSPointerHandleManagerInterface_GetSmartPointer(&manager->unk14, &temp);
    if (temp != nullptr && temp->unk1a == 0x41)
        found = temp;
    isTarget = found != nullptr;
    if (temp != nullptr)
    {
        MenuTopicRefCounted* ref = &temp->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
            ((void (*)(MenuTopicRefCounted*))ref->vtable[1])(ref);
    }

    if (!isTarget)
        return 0;

    if (!target->unk08 && target->vtable == InterfaceStrings_QBarterMenu()->vtable)
        ((void (*)(MenuTopicTarget*, int))((void**)found->vtable)[97])(found, 0);

    if (target->vtable != InterfaceStrings_QPauseMenu()->vtable)
    {
        if (target->vtable != InterfaceStrings_QBarterMenu()->vtable)
        {
            if (target->vtable != InterfaceStrings_QPipboyMenu()->vtable)
                return 0;
        }
    }
    {
        if (target->unk08)
        {
            ((void (*)(MenuTopicTarget*))((void**)found->vtable)[99])(found);
            return 0;
        }
        bool busy = (found->stateFlags >> 20) & 1;
        if (busy)
            return 0;
        ((void (*)(MenuTopicTarget*))((void**)found->vtable)[100])(found);
    }
    return 0;
}
}   // namespace f4m_140ca2720

// @f4 0x140ca2820
// MenuTopicManager::ProcessEvent   menutopic.cpp:385
namespace f4m_140ca2830 {
extern "C" void* pPlayer;
extern "C" void MenuTopicManager_SpeakerShutMenu(void* self, int edx, void* r8, bool r9);

struct Cls_140ca2830 {
    uint8_t unk00[0x45];
    uint8_t b45;
};

extern "C" int MenuTopicManager_ProcessEvent_2(Cls_140ca2830* self, int* arg)
{
    if (self->b45 == 0 && *arg == 0) {
        void* p = pPlayer;
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[0x2e0 / 8])(p);
        MenuTopicManager_SpeakerShutMenu(reinterpret_cast<uint8_t*>(self) - 8, 0, result, true);
    }
    return 0;
}
}   // namespace f4m_140ca2830

// @f4 0x140ca2870
// MenuTopicManager::ClearData   menutopic.cpp:76
namespace f4m_140ca2880 {
extern unsigned char DAT_1438cc980[];              // MemoryManager::Instance cbuffer  // src: PDB 1.10.155
extern unsigned DAT_1438cce00;                     // MemoryManager::Instance uiinitFence  // src: PDB 1.10.155
extern unsigned char bSkipVoiceAdvance_f;                // bSkipVoiceAdvance  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;   // thread-local load marker

struct BSPointerHandle  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
{
    unsigned int uiHandle;
};

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject refObject;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // BSPointerHandleSmartPointer<...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct BSInputEnableLayer;

struct MenuTopicManager  // src: PDB 1.10.155
{
    void* pMenusSink;                        // BSTEventSink<MenuOpenCloseEvent>  // src: PDB 1.10.155
    void* pPlayerSink;                       // BSTEventSink<PositionPlayerEvent>  // src: PDB 1.10.155
    unsigned int uiSingletonBuffer;          // BSTSingletonSDMOpStaticBuffer  // src: PDB 1.10.155
    BSPointerHandle hSpeaker;                // src: PDB 1.10.155
    BSPointerHandle hLastSpeaker;            // src: PDB 1.10.155
    BSInputEnableLayer* pInputLayer;         // src: PDB 1.10.155
    float fReLookTimer;                      // src: PDB 1.10.155
    float fNotInMenuTimer;                   // src: PDB 1.10.155
    float fRestartMenuOnFocus;               // src: PDB 1.10.155
    float fMenuStart;                        // src: PDB 1.10.155
    float fButtonShowTimer;                  // src: PDB 1.10.155
    NiPoint3 CenterPoint;                    // src: PDB 1.10.155
    unsigned int uiNumRefsInScene;           // src: PDB 1.10.155
    bool bMenuOpen;                          // src: PDB 1.10.155
    bool bShutMenu;                          // src: PDB 1.10.155
    bool bCanSkip;                           // src: PDB 1.10.155
    bool bShuttingDown;                      // src: PDB 1.10.155
    bool bMenuSlow;                          // src: PDB 1.10.155
    bool bDoneFOV;                           // src: PDB 1.10.155
    bool bLeaveMenuOpen;                     // src: PDB 1.10.155
    bool bShowhelpbutton;                    // src: PDB 1.10.155
    bool bNeedEnterDialogueAction;           // src: PDB 1.10.155
    bool bAllowInput;                        // src: PDB 1.10.155
    bool b3rdPersonCameraReady;              // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysSucceed;      // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysFail;         // src: PDB 1.10.155
    bool overSceneActor;                     // src: PDB 1.10.155
    bool bForceCameraRotationonStart;        // src: PDB 1.10.155

private:
    void ClearData();
};

void BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle* apHandle, BSPointerHandleSmartPointer* apOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
int BSInputEnableLayer_DecRef(BSInputEnableLayer* apLayer);                                     // BSInputEnableLayer::DecRef  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool abArg);                     // MemoryManager::Deallocate  // src: PDB 1.10.155

// Saves and restores the thread-local load marker.
struct AllocationTagScope
{
    int iSaved;
    AllocationTagScope(int aiTag) : iSaved(etMemContextS) { etMemContextS = aiTag; }
};

// src: PC_PDB_2019 0x140ca2880
void MenuTopicManager::ClearData()
{
    AllocationTagScope scope(0x72);

    BSPointerHandleSmartPointer spspeaker;
    spspeaker.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&hSpeaker, &spspeaker);

    BSInputEnableLayer* pLayer = pInputLayer;
    if (pLayer != nullptr)
    {
        pInputLayer = nullptr;
        if (BSInputEnableLayer_DecRef(pLayer) == 0)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, pLayer, false);
        }
    }

    TESObjectREFR* pSpeaker = spspeaker.m_pObject;
    bMenuOpen = false;
    bShutMenu = false;
    bSkipVoiceAdvance_f = false;
    bMenuSlow = false;
    bDoneFOV = true;
    fReLookTimer = -1.0f;
    fNotInMenuTimer = 0.0f;
    fRestartMenuOnFocus = 3.402823466e+38F;
    bNeedEnterDialogueAction = false;
    overSceneActor = true;
    fButtonShowTimer = 0.0f;

    if (pSpeaker != nullptr)
        pSpeaker->refObject.DecRefHandle();

    etMemContextS = scope.iSaved;
}
}   // namespace f4m_140ca2880

// @f4 0x140ca2990
// MenuTopicManager::Initialize   menutopic.cpp:264
namespace f4m_140ca29a0 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class BGSScene {
public:
  char sceneData[0xb8];
  unsigned flags;
};
class TESTopicInfo;
class TESIdleForm;
class Actor;
enum DEFAULT_OBJECT { kDialogueIdle = 0x59 };
enum GUN_STATE { kLowered = 1 };
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE { kNoResponse = 4 };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  };
  BGSScene *CurrentScene() const {
    return (*reinterpret_cast<const Methods *const *>(this))
        ->GetCurrentScene(this);
  }
};
class AIProcess {
public:
  void SetPickNewIdle(bool);
  bool SetupSpecialIdle(Actor &, DEFAULT_OBJECT, TESIdleForm *, bool,
                        TESObjectREFR *);
  void ClearQueueofGreetings();
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorData[0x134 - 0x30];
  unsigned : 1;
  unsigned nWeaponState : 3;
  char movementAndAIData[0x2d0 - 0x138];
  unsigned m_uFlags;
  char actorState[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  int GetWeaponState() const { return nWeaponState; }
  void SetCommandState(bool, bool);
  bool ChangeGunState(GUN_STATE);
};
inline Actor *TESObjectREFR::AsActor() {
  return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  Actor *GetActorDoingPlayerCommand();
  void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
  void StartDialogueRotation(TESObjectREFR *, bool);
};
namespace DialogueMenuUtils {
void OpenMenu();
void HideButtons();
} // namespace DialogueMenuUtils
extern PlayerCharacter *pPlayer;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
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
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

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
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && !(apPtr->m_uiRefCount & 0x3ff))
      return HandleType();
    return CreateHandle(apPtr);
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

class MenuTopicManager;
extern MenuTopicManager *DAT_1458ceb30;
class MenuTopicManager {
  void ClearData();

public:
  char sceneState[0x14];
  ObjectHandle hSpeaker, hLastSpeaker;
  void *pInputLayer;
  float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart,
      fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
  bool bNeedEnterDialogueAction, bAllowInput, b3rdPersonCameraReady,
      bSpeechChallengeAlwaysSucceed, bSpeechChallengeAlwaysFail, overSceneActor,
      bForceCameraRotationonStart;
  bool IsCraftingMenuOpen();
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
  void ComputeCenterPoint();
  bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                  TESTopicInfo *apGreetingInfo,
                  bool abSkipSpeakGreeting) throw();
  void DisableInput() {
    BGSScene *scene = pPlayer->CurrentScene();
    if (scene)
      scene->flags &= ~0x400u;
    bCanSkip = false;
    DAT_1458ceb30->bShowhelpbutton = false;
    if (bAllowInput)
      DialogueMenuUtils::HideButtons();
    bAllowInput = false;
  }
};
// src: PC_PDB_2019 0x140ca29a0
bool MenuTopicManager::Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                                  TESTopicInfo *apGreetingInfo,
                                  bool abSkipSpeakGreeting) throw() {
  NiPointer<TESObjectREFR> spcurrentspeaker;
  ReferenceHandles::GetSmartPointer(hSpeaker, spcurrentspeaker);
  Actor *actor = apSpeaker ? apSpeaker->AsActor() : 0;
  if (!IsCraftingMenuOpen()) {
    if (pPlayer->GetActorDoingPlayerCommand() &&
        apSpeaker != pPlayer->GetActorDoingPlayerCommand())
      pPlayer->GetActorDoingPlayerCommand()->SetCommandState(false,
                                                                   false);
    if (abForceGreet || (actor && actor->TestFlag(12)))
      b3rdPersonCameraReady = true;
    if (actor) {
      if (abForceGreet)
        actor->m_uFlags |= 0x1000;
      else
        actor->m_uFlags &= ~0x1000u;
      actor->pCurrentProcess->SetPickNewIdle(true);
      actor->pCurrentProcess->SetupSpecialIdle(*actor, kDialogueIdle, 0, true,
                                               0);
    }
    if (spcurrentspeaker && spcurrentspeaker.m_pObject != apSpeaker)
      SpeakerShutMenu(spcurrentspeaker.m_pObject,
                      spcurrentspeaker.m_pObject->CurrentScene(), false);
    ClearData();
    hSpeaker = ReferenceHandles::GetHandle(apSpeaker);
    if (apSpeaker && apSpeaker->AsActor())
      bNeedEnterDialogueAction = true;
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    if (pPlayer->GetWeaponState() == 3)
      pPlayer->ChangeGunState(kLowered);
    DialogueMenuUtils::OpenMenu();
    bMenuOpen = true;
    pPlayer->pCurrentProcess->ClearQueueofGreetings();
    pPlayer->SetLastDialogueInput(kNoResponse);
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    fMenuStart = 0;
    ComputeCenterPoint();
    DAT_1458ceb30->DisableInput();
    if (bForceCameraRotationonStart)
      pPlayer->StartDialogueRotation(apSpeaker, true);
    bForceCameraRotationonStart = false;
    return true;
  }
  return false;
}
}   // namespace f4m_140ca29a0

// @f4 0x140ca2c30
// MenuTopicManager::IsCraftingMenuOpen   menutopic.cpp:242
namespace f4m_140ca2c40 {
extern unsigned __int64 DAT_1458d0898;
unsigned __int64 InterfaceStrings_QWorkshopMenu();
unsigned char UI_GetMenuOpen(unsigned __int64, unsigned __int64);
unsigned __int64 InterfaceStrings_QCookingMenu();
unsigned __int64 InterfaceStrings_QCraftingMenu();
unsigned __int64 InterfaceStrings_QExamineMenu();
unsigned __int64 InterfaceStrings_QPowerArmorModMenu();
unsigned __int64 InterfaceStrings_QWorkshop_CaravanMenu();

unsigned char MenuTopicManager_IsCraftingMenuOpen()
{
	unsigned __int64 v0 = DAT_1458d0898;
	unsigned __int64 r0 = InterfaceStrings_QWorkshopMenu();
	unsigned char r1 = UI_GetMenuOpen(v0, r0);
	if (!(unsigned char)r1)
	{
	unsigned __int64 v1 = DAT_1458d0898;
	unsigned __int64 r2 = InterfaceStrings_QCookingMenu();
	unsigned char r3 = UI_GetMenuOpen(v1, r2);
	if (!(unsigned char)r3)
	{
	unsigned __int64 v2 = DAT_1458d0898;
	unsigned __int64 r4 = InterfaceStrings_QCraftingMenu();
	unsigned char r5 = UI_GetMenuOpen(v2, r4);
	if (!(unsigned char)r5)
	{
	unsigned __int64 v3 = DAT_1458d0898;
	unsigned __int64 r6 = InterfaceStrings_QExamineMenu();
	unsigned char r7 = UI_GetMenuOpen(v3, r6);
	if (!(unsigned char)r7)
	{
	unsigned __int64 v4 = DAT_1458d0898;
	unsigned __int64 r8 = InterfaceStrings_QPowerArmorModMenu();
	unsigned char r9 = UI_GetMenuOpen(v4, r8);
	if (!(unsigned char)r9)
	{
	unsigned __int64 v5 = DAT_1458d0898;
	unsigned __int64 r10 = InterfaceStrings_QWorkshop_CaravanMenu();
	unsigned char r11 = UI_GetMenuOpen(v5, r10);
	if (!(unsigned char)r11)
	{
	return (unsigned char)r11;
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_140ca2c40

// @f4 0x140ca3070
// MenuTopicManager::ResetLookTimer   menutopic.cpp:652
namespace f4m_140ca3080 {
struct Object_140ca3080
{
    void MenuTopicManager_ResetLookTimer();

    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Sets the field at 0x28 to 0xc0000000.
void Object_140ca3080::MenuTopicManager_ResetLookTimer()
{
    value = 0xc0000000;
}
}   // namespace f4m_140ca3080

// @f4 0x140ca30b0
// MenuTopicManager::SetOutofDialogueMenuTimer   menutopic.cpp:100
namespace f4m_140ca30c0 {
struct Self140ca30c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; int f028;
    float value;
};

// src: reasoned - field accessor at offset 0x2c
void MenuTopicManager_SetOutofDialogueMenuTimer(Self140ca30c0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140ca30c0

// @f4 0x140ca30c0
// MenuTopicManager::UpdateOutofDialogueMenuTimer   menutopic.cpp:95
namespace f4m_140ca30d0 {
struct Object;

struct Object
{
	char pad00[0x2c];
	float f2c;
};

extern float DAT_145b5b6d0;

void MenuTopicManager_UpdateOutofDialogueMenuTimer(Object* apThis)
{
	float v0 = apThis->f2c - DAT_145b5b6d0;
	apThis->f2c = v0;
}
}   // namespace f4m_140ca30d0

// @f4 0x140ca30e0
// MenuTopicManager::StartCamera   menutopic.cpp:336
namespace f4m_140ca30f0 {
// Does nothing (an empty override or callback).
void MenuTopicManager_StartCamera()
{
}
}   // namespace f4m_140ca30f0

// @f4 0x140ca30f0
// MenuTopicManager::StopCamera   menutopic.cpp:342
namespace f4m_140ca3100 {
// Does nothing (an empty override or callback).
void MenuTopicManager_StopCamera()
{
}
}   // namespace f4m_140ca3100

// @f4 0x140ca3100
// MenuTopicManager::GetActorIsInDialogue   menutopic.cpp:564
namespace f4m_140ca3110 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_140ca3110 {
    uint8_t unk00[0x14];
};

struct RefCounted_140ca3110 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* MenuTopicManager_GetActorIsInDialogue(Cls_140ca3110* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->unk00[0x14], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted_140ca3110* rc = reinterpret_cast<RefCounted_140ca3110*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace f4m_140ca3110

// @f4 0x140ca3e80
// MenuTopicManager::SetLastSpeaker   menutopic.cpp:233
namespace f4m_140ca3e90 {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
extern uint32_t BSUntypedPointerHandle_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MenuTopicManager_SetLastSpeaker(char* arg0, char* arg1)
{
    uint64_t out1;
    if (arg1 != 0) {
        char* result2 = TESObjectREFR_GetHandle(arg1, &out1);
        uint32_t value3 = *reinterpret_cast<uint32_t*>(result2);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value3;
        return;
    }
    uint32_t value1 = BSUntypedPointerHandle_hNull;
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value1;
}
}   // namespace f4m_140ca3e90

// @f4 0x140ca3ec0
// MenuTopicManager::GetSpeakerAsActor   menutopic.cpp:399
namespace f4m_140ca3ed0 {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer(void* self, void** out);

struct Cls_140ca3ed0 {
    uint8_t unk00[0x14];
};

struct RefCounted_140ca3ed0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool MenuTopicManager_GetSpeakerAsActor(Cls_140ca3ed0* self, void** out)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(&self->unk00[0x14], &result);
    void* rax = result;
    void* rbx = nullptr;
    if (rax != nullptr) {
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x41) {
            rbx = rax;
        }
    }
    *out = rbx;
    bool ok = (rbx != nullptr);
    if (rax != nullptr) {
        RefCounted_140ca3ed0* rc = reinterpret_cast<RefCounted_140ca3ed0*>(reinterpret_cast<uint8_t*>(rax) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return ok;
}
}   // namespace f4m_140ca3ed0

// @f4 0x140ca41b0
// MenuTopicManager::ComputeCenterPoint   menutopic.cpp:321
namespace f4m_140ca41c0 {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t* handle, void** out);
extern "C" void* BGSScene_FindSceneCenterPoint(void* self, void* out, uint32_t flags);
extern "C" uint32_t BGSScene_GetActorCount(void* self);

struct Cls_140ca41c0 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x24];
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
};

struct RefCounted_140ca41c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MenuTopicManager_ComputeCenterPoint(Cls_140ca41c0* self)
{
    uint32_t handle = self->unk14;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[0x5c])(ptr);
        if (obj != nullptr) {
            uint32_t tmp[4];
            void* v = BGSScene_FindSceneCenterPoint(obj, tmp, 0);
            self->unk3c = *reinterpret_cast<uint32_t*>(v);
            self->unk40 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 4);
            self->unk44 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
            self->unk48 = BGSScene_GetActorCount(obj);
        }
        RefCounted_140ca41c0* rc = reinterpret_cast<RefCounted_140ca41c0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
}
}   // namespace f4m_140ca41c0

// @f4 0x140ca4260
// MenuTopicManager::SaveGame   menutopic.cpp:104
namespace f4m_140ca4270 {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: reasoned name (saves the form ID of the reference behind a handle)
inline void SaveRef(BGSSaveGameBuffer* buffer, const ObjectRefHandle& handle)
{
    RefPointer ref = LookupRef(handle);
    buffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
}

class MenuOpenCloseEvent;
class PositionPlayerEvent;
class BSInputEnableLayer;
class BSTSmartPointerIntrusiveRefCount;
class BSTSingletonSDMOpStaticBuffer;

// src: symbol map (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: symbol map (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    uint32_t pad00;
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: PC_PDB_2019 (MenuTopicManager)
class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ObjectRefHandle hSpeaker;                           // 14
    ObjectRefHandle hLastSpeaker;                       // 18
    BSTSmartPointer<BSInputEnableLayer> pInputLayer;    // 20
    float fReLookTimer;                                 // 28
    float fNotInMenuTimer;                              // 2c
    float fRestartMenuOnFocus;                          // 30
    float fMenuStart;                                   // 34
    float fButtonShowTimer;                             // 38
    NiPoint3 CenterPoint;                               // 3c
    uint32_t uiNumRefsInScene;                          // 48
    bool bMenuOpen;                                     // 4c
    bool bShutMenu;                                     // 4d
    bool bCanSkip;                                      // 4e
    bool bShuttingDown;                                 // 4f
    bool bMenuSlow;                                     // 50
    bool bDoneFOV;                                      // 51
    bool bLeaveMenuOpen;                                // 52
    bool bShowhelpbutton;                               // 53
    bool bNeedEnterDialogueAction;                      // 54
    bool bAllowInput;                                   // 55
    bool b3rdPersonCameraReady;                         // 56
    bool bSpeechChallengeAlwaysSucceed;                 // 57
    bool bSpeechChallengeAlwaysFail;                    // 58
    bool overSceneActor;                                // 59
    bool bForceCameraRotationonStart;                   // 5a
};

// src: PC_PDB_2019 0x140ca4270
void MenuTopicManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    SaveRef(apSaveGameBuffer, hLastSpeaker);
    SaveRef(apSaveGameBuffer, hSpeaker);
    apSaveGameBuffer->Write(fReLookTimer);
    apSaveGameBuffer->Write(fNotInMenuTimer);
    apSaveGameBuffer->Write(CenterPoint);
    apSaveGameBuffer->Write(uiNumRefsInScene);
    apSaveGameBuffer->Write(bMenuOpen);
    apSaveGameBuffer->Write(bShutMenu);
    apSaveGameBuffer->Write(bCanSkip);
    apSaveGameBuffer->Write(bShuttingDown);
    apSaveGameBuffer->Write(bMenuSlow);
    apSaveGameBuffer->Write(bLeaveMenuOpen);
    apSaveGameBuffer->Write(b3rdPersonCameraReady);
}
}   // namespace f4m_140ca4270

// @f4 0x140ca4500
// MenuTopicManager::LoadGame   menutopic.cpp:122
namespace f4m_140ca4510 {
struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(void*);};struct Point{float x,y,z;};struct Object{unsigned f0;unsigned f4;unsigned f8;unsigned fc;unsigned f10;unsigned f14;unsigned f18;unsigned f1c;unsigned f20;unsigned f24;unsigned f28;unsigned f2c;unsigned f30;unsigned f34;unsigned f38;Point p3c;unsigned f48;unsigned char f4c;unsigned char f4d;unsigned char f4e;unsigned char f4f;unsigned char f50;unsigned char f51;unsigned char f52;unsigned char f53;unsigned char f54;unsigned char f55;unsigned char f56;void MenuTopicManager_LoadGame(Buffer*);};
void Object::MenuTopicManager_LoadGame(Buffer*b){b->BGSLoadGameBuffer_LoadFormID(&f18);b->BGSLoadGameBuffer_LoadFormID(&f14);b->BGSLoadGameBuffer_LoadDataEndian(&f28,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&p3c,12,4);b->BGSLoadGameBuffer_LoadDataEndian(&f48,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f4c,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f4d,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f4e,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f4f,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f50,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f52,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f56,1,1);}
}   // namespace f4m_140ca4510

// @f4 0x140ca4620
// MenuTopicManager::Revert   menutopic.cpp:139
#pragma push_macro("BSInputEnableLayer_140ca4630")
#pragma push_macro("BSTSmartPointerIntrusiveRefCount_140ca4630")
#pragma push_macro("BSTSmartPointer_140ca4630")
#pragma push_macro("MemoryManager_140ca4630")
#pragma push_macro("MenuTopicManager_140ca4630")
#pragma push_macro("ObjectRefHandle_140ca4630")
namespace f4m_140ca4630 {
// addr: 0x140ca4630
// src: Fallout dialogue menu topic manager revert (PC_PDB_2019 0x140ca4630)

#define MemoryManager_140ca4630 MemoryManager
#define BSInputEnableLayer_140ca4630 BSInputEnableLayer
#define BSTSmartPointerIntrusiveRefCount_140ca4630 BSTSmartPointerIntrusiveRefCount
#define BSTSmartPointer_140ca4630 BSTSmartPointer
#define ObjectRefHandle_140ca4630 ObjectRefHandle
#define MenuTopicManager_140ca4630 MenuTopicManager

// MenuTopicManager_140ca4630::Revert: on a game load, forgets the current and last speakers, releases the menu's input
// layer and resets the dialogue menu state.

extern unsigned int DAT_1438cce00;
class MemoryManager_140ca4630;
extern MemoryManager_140ca4630 DAT_1438cc980;

class MemoryManager_140ca4630
{
public:
    static MemoryManager_140ca4630& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager_140ca4630 DAT_1438cc980;   // the engine heap
extern unsigned int DAT_1438cce00;    // its initialisation state (2 = ready)


class BSInputEnableLayer_140ca4630
{
public:
    unsigned int DecRef();

    void operator delete(void* apMemory) { MemoryManager_140ca4630::GetSingleton().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount_140ca4630
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount_140ca4630>
class BSTSmartPointer_140ca4630
{
public:
    void reset()
    {
        T* pOld = _ptr;
        if (pOld)
        {
            _ptr = 0;
            RefManager::Release(pOld);
        }
    }

    T* _ptr;
};

struct ObjectRefHandle_140ca4630
{
    uint32_t uiHandle;
    ObjectRefHandle_140ca4630& operator=(const ObjectRefHandle_140ca4630& o) { uiHandle = o.uiHandle; return *this; }
};

extern const ObjectRefHandle_140ca4630 BSUntypedPointerHandle_hNull;   // the null handle

class BGSLoadGameBuffer;

class MenuTopicManager_140ca4630
{
public:
    void MenuTopicManager_Revert(BGSLoadGameBuffer* apBuffer);
    void ClearState()
    {
        bFlag56 = false; bFlag57 = false;
        bFlag58 = false;
        fTimeRemaining = 3.402823466e+38F;
        fElapsed = 0;
        bFlag4d = false;
        uiTopicCount = 0;
        bFlag55 = false;
        bFlag53 = false;
    }

    uint8_t unk00[0x14];
    ObjectRefHandle_140ca4630 hLastSpeaker;
    ObjectRefHandle_140ca4630 hCurrentSpeaker;
    uint8_t unk1c[0x20 - 0x1c];
    BSTSmartPointer_140ca4630<BSInputEnableLayer_140ca4630> spInputLayer;
    uint8_t unk28[0x2c - 0x28];
    uint32_t uiTopicCount;
    float fTimeRemaining;
    float fElapsed;
    uint8_t unk38[0x4d - 0x38];
    bool bFlag4d;
    uint8_t unk4e[0x53 - 0x4e];
    bool bFlag53;
    bool bFlag54;
    bool bFlag55;
    bool bFlag56; bool bFlag57;
    bool bFlag58;
};

void MenuTopicManager_140ca4630::MenuTopicManager_Revert(BGSLoadGameBuffer*)
{
    hCurrentSpeaker = BSUntypedPointerHandle_hNull;
    hLastSpeaker = BSUntypedPointerHandle_hNull;
    bFlag54 = false;
    spInputLayer.reset();
    ClearState();
}
}   // namespace f4m_140ca4630
#pragma pop_macro("BSInputEnableLayer_140ca4630")
#pragma pop_macro("BSTSmartPointerIntrusiveRefCount_140ca4630")
#pragma pop_macro("BSTSmartPointer_140ca4630")
#pragma pop_macro("MemoryManager_140ca4630")
#pragma pop_macro("MenuTopicManager_140ca4630")
#pragma pop_macro("ObjectRefHandle_140ca4630")

// @f4 0x140ca4790
// MenuTopicManager::ResetInputLayer   menutopic.cpp:227
namespace f4m_140ca47a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

uint32_t BSInputEnableLayer_DecRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MenuTopicManager_ResetInputLayer(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 0) {
        *reinterpret_cast<char**>((arg0 + 0x20)) = 0;
        uint32_t result2 = BSInputEnableLayer_DecRef(value1);
        if (result2 == 0) {
            int value3 = DAT_1438cce00;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140ca47a0

// @f4 0x140ca4800
// <lambda_8d1841b5acdfaf1848a8a4f8a06ae30f>::operator()   bgsbasealias.h:166
namespace f4m_140ca4810 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_8d1841b5_op_call: notify the optional object, then report success.
int lambda_8d1841b5_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca4810

// @f4 0x140ca4830
// <lambda_8d1841b5acdfaf1848a8a4f8a06ae30f>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140ca4840 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_8d1841b5(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca4840

// @f4 0x140ca4870
// <lambda_f4daca99aa68acdb63fd9cbf21d75993>::operator()   aiprocess.h:1380
namespace f4m_140ca4880 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f4daca99_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140ca4880

// @f4 0x140ca48a0
// <lambda_2ed9bd8ad45dae324d62ad2dc786b497>::operator()   aiprocess.h:1395
namespace f4m_140ca48b0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2ed9bd8a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140ca48b0

// @f4 0x140ca48d0
// <lambda_0183a1083b444b9fd1a5d528e2445cea>::operator()   menutopic.cpp:204
namespace f4m_140ca48e0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESForm
{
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
    virtual const char* GetFullName() const;

    char pad8[0x14 - 8];
    uint32_t uiFormID;
};

struct SpeakerMessageFunctor
{
    TESForm** ppSpeaker;

    void operator()(BSFixedString& arsStringOut) const;
};

// src: PC_PDB_2019 0x140ca48e0
void SpeakerMessageFunctor::operator()(BSFixedString& arsStringOut) const
{
    TESForm* pSpeaker = *ppSpeaker;
    uint32_t uiFormID = pSpeaker->uiFormID;
    char acBuffer[0x100];
    FormatTextBuffer(acBuffer, sizeof(acBuffer), "%s (%08X) now dialogue speaker", pSpeaker->GetFullName(), uiFormID);
    arsStringOut = acBuffer;
}
}   // namespace f4m_140ca48e0

// @f4 0x140ca4950
// <lambda_257f5a260f84974bd3c6a69763e9123f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca4960 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_257f5a26_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4960

// @f4 0x140ca49d0
// <lambda_c120040816c456dce7204cf4a4f157eb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca49e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c1200408_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca49e0

// @f4 0x140ca4a50
// <lambda_d57f17d2b9ef949db9165c4fce95bc63>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca4a60 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d57f17d2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4a60

// @f4 0x140ca4ad0
// <lambda_5b75cdc1b992ea23f756784dbef89df8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca4ae0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5b75cdc1_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4ae0

// @f4 0x140ca4b50
// <lambda_58e1c74ffc739df166f37864846a72da>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca4b60 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_58e1c74f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca4b60

// @f4 0x140ca4be0
// <lambda_32d471e424448f2769f140619ed30730>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca4bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32d471e4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca4bf0

// @f4 0x140ca4c30
// <lambda_32d471e424448f2769f140619ed30730>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca4c40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32d471e4(ManagedObject* const& object)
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
}   // namespace f4m_140ca4c40

// @f4 0x140ca4cb0
// <lambda_01d302f4c97ad7abae36ec29dbbd2e7a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca4cc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_01d302f4_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca4cc0

// @f4 0x140ca4cd0
// <lambda_01d302f4c97ad7abae36ec29dbbd2e7a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca4ce0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_01d302f4(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca4ce0

// @f4 0x140ca4d20
// <lambda_09abf3ec985d1514b982fec3c27ed76a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca4d30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_09abf3ec_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca4d30

// @f4 0x140ca4d70
// <lambda_09abf3ec985d1514b982fec3c27ed76a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca4d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_09abf3ec(ManagedObject* const& object)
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
}   // namespace f4m_140ca4d80

// @f4 0x140ca4dd0
// <lambda_7cb67293b67d96fd83face2499f22062>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca4de0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_7cb67293_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140ca4de0

// @f4 0x140ca4df0
// <lambda_7cb67293b67d96fd83face2499f22062>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca4e00 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_7cb67293(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140ca4e00

// @f4 0x140ca4e20
// <lambda_b661747ae15acc40674c5d2f5b4a1858>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca4e30 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_b661747a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140ca4e30

// @f4 0x140ca4e40
// <lambda_b661747ae15acc40674c5d2f5b4a1858>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca4e50 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_b661747a(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140ca4e50

// @f4 0x140ca4e90
// <lambda_ddb6fbbb1bc2d21a349d8e188e8704d2>::operator()   aiprocess.h:1441
namespace f4m_140ca4ea0 {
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
int lambda_ddb6fbbb_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ca4ea0

// @f4 0x140ca4ed0
// <lambda_0a820ad199c3a7d4170cb5facb7ed29f>::operator()   aiprocess.h:1453
namespace f4m_140ca4ee0 {
void BSTArray_Add_2(void* apArg1);

int lambda_0a820ad1_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140ca4ee0

// @f4 0x140ca4f10
// <lambda_6061ab7a9b835e19b3c8459fd9b1f853>::operator()   aiprocess.h:1441
namespace f4m_140ca4f20 {
struct Form_140ca4f20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ca4f20
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140ca4f20** form);

struct Functor_140ca4f20
{
    const uint8_t* formType;
    Collector_140ca4f20** collector;

    uint32_t operator()(Form_140ca4f20** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_6061ab7a_op_call(Functor_140ca4f20* self, Form_140ca4f20** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ca4f20

// @f4 0x140ca4f40
// BSInputEnableManager::AllocateNewLayer<<lambda_0183a1083b444b9fd1a5d528e2445cea> >   bsinputenablemanager.h:157
namespace f4m_140ca4f50 {
extern const void* const DAT_142d34880[];
struct DebugNameFunctor_140ca4f50 { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor_140ca4f50* functor);
void ForEachWithDebugName_140ca4f50(void* a, void* b, void* name) { DebugNameFunctor_140ca4f50 f; f.vtable = DAT_142d34880; f.name = name; BSInputEnableManager_AllocateNewLayerImpl(a, b, &f); }
}   // namespace f4m_140ca4f50

// @f4 0x140ca5040
// BSInputEnableManager::DebugNameFunctor<<lambda_0183a1083b444b9fd1a5d528e2445cea> >::operator()   bsinputenablemanager.h:148
namespace f4m_140ca5050 {
extern "C" int BSsprintf(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* BSFixedString_op_shift_left(void* self, const char* str);
extern "C" char DAT_142d34858;

struct Cls_140ca5050 {
    uint8_t unk00[8];
    void* unk08;
};

struct Vtbl_140ca5050 {
    uint8_t unk00[0x1d0];
    const char* (*getText)(void* self);
};

struct Obj_140ca5050 {
    Vtbl_140ca5050* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void BSInputEnableManager_DebugNameFunctor_op_call(Cls_140ca5050* self, void* out)
{
    Obj_140ca5050* obj = *reinterpret_cast<Obj_140ca5050**>(*reinterpret_cast<void**>(self->unk08));
    uint32_t ebx = obj->unk14;
    const char* text = obj->vtable->getText(obj);
    char buffer[0x100];
    BSsprintf(buffer, 0x100, &DAT_142d34858, text, ebx);
    BSFixedString_op_shift_left(out, buffer);
}
}   // namespace f4m_140ca5050

// @f4 0x140ca50b0
// BSInputEnableManager::DebugNameFunctor<<lambda_0183a1083b444b9fd1a5d528e2445cea> >::`scalar deleting destructor'
namespace f4m_140ca50c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d34880[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142d34880;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ca50c0

// @f4 0x140ca5100
// MenuTopicManager::`scalar deleting destructor'
namespace f4m_140ca5110 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MenuTopicManager;

void MenuTopicManager_dtor(MenuTopicManager* object);  // MenuTopicManager's destructor

// src: RTTI (slot 0 of MenuTopicManager's vtable, .?AVMenuTopicManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MenuTopicManager* object, unsigned int flags)
{
    MenuTopicManager_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ca5110

// @f4 0x142a9aa20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9aa30 {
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
}   // namespace f4m_142a9aa30

// @f4 0x142a9aa50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9aa60 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9aa60

// @f4 0x142a9aa60
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a9aa70 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a9aa70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a9aa70

// @f4 0x142a9aab0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9aac0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9aac0

// @f4 0x142a9aac0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9aad0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9aad0

// @f4 0x142a9aad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142a9aae0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9aae0

// @f4 0x142a9aae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9aaf0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9aaf0

// @f4 0x142a9aaf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9ab00 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a9ab00

// @f4 0x142a9ab00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9ab10 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a9ab10

// @f4 0x142a9ab10
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9ab20 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9ab20

// @f4 0x142a9ab30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9ab40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9ab40

// @f4 0x142a9ab50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9ab60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9ab60

// @f4 0x142a9ac80
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9ac90 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9ac90

// @f4 0x142a9aca0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9acb0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9acb0

// @f4 0x142a9acc0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a9acd0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a9acd0

// @f4 0x142a9ace0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9acf0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9acf0

// @f4 0x142a9ad00
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9ad10 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9ad10

// @f4 0x142a9ad20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9ad30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bbc4;
extern float DAT_145a6bbc8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bbc4 = fBS2HkScaleSC_f;
	DAT_145a6bbc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9ad30

// @f4 0x142a9ad50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9ad60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6bbb4;
extern float DAT_145a6bbb8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6bbb4 = fHk2BSScaleSC;
	DAT_145a6bbb8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9ad60

// @f4 0x142bd7290
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd72a0 {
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
void DestroyNiPtrArray_142bd72a0() {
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
}   // namespace f4m_142bd72a0

// @f4 0x142bd72f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7300

// @f4 0x142bd7300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7310

// @f4 0x142bd7310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bd7320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd7320

// @f4 0x142bd7320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd7330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd7330

// @f4 0x142bd7330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd7340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd7340

// @f4 0x142bd7340
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bd7350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd7350
