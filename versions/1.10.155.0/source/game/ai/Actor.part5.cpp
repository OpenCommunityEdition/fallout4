#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "NiAVObject.h"

// @f4 0x140d72370
// Actor::CanRun   actor.cpp:4824
namespace f4m_140d72380 {
class ActorValueInfo;
class ActorValue { public: ActorValueInfo* unk00; ActorValueInfo* unk08; };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};
class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;
    void* pHead;
    void* pTail;
    void* pPresenceBitfield;
};
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};
class ExtraDataList {
public:
    bool HasType(uint8_t type) const
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return BaseExtraList_.HasExtra(type);
    }
    void* unk00;
    BaseExtraList BaseExtraList_;
    mutable BSReadWriteLock ExtraRWLock;
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info) const;
};
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};
class TESObjectREFR : public TESObjectREFRBase, public ActorValueOwner {
public:
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
    uint64_t unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    ExtraDataList* extraList;
    uint64_t unk108, unk110, unk118, unk120;
};
class ActorState {
public:
    virtual ~ActorState();
protected:
    bool DoGetMoveModeBits(uint16_t bits) const;
};
class Actor;
class BGSEntryPoint {
public:
    enum ENTRY_POINT { ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED = 0x83 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* perkOwner, ...);
};
class BSInputEnableManager {
public:
    bool OtherEventEnabled(uint32_t flag) const;
};
class Actor : public TESObjectREFR, public ActorState {
public:
    bool CanRun() const;
    bool IsOverEncumbered() const;
    uint8_t GetMobilityCrippled() const;
};
struct PlayerControlState_FUN_140d72380 {
    uint8_t unk000[0xb48];
    int32_t unkb48;
    uint32_t unkb4c, unkb50, unkb54, unkb58, unkb5c;
    float unkb60;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerControlState_FUN_140d72380* pPlayer_f;
extern BSInputEnableManager* DAT_1458d0780;
extern const float DAT_14372c270;

// src: PC_PDB_2019 0x140d72380
bool Actor::CanRun() const
{
    bool result = true;
    if (DoGetMoveModeBits(0x400))
    {
        if (extraList->HasType(0xBB))
            result = false;
    }

    float foverEncumberedRunAllowed = 0.0f;
    ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    if (GetActorValue(*actorValues.unk08) != 0.0f)
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_ALLOW_RUNNING_WHILE_OVER_ENCUMBERED,
                                        (Actor*)this, &foverEncumberedRunAllowed);

    if (result)
    {
        if ((IsOverEncumbered() && foverEncumberedRunAllowed == 0.0f) || (this == TESObjectREFR_pPlayerRefr && pPlayer_f->unkb48 != 0 && DAT_14372c270 < pPlayer_f->unkb60))
            result = false;
    }
    if (result)
    {
        if (GetMobilityCrippled())
            result = false;
    }
    if (result)
    {
        if (this == TESObjectREFR_pPlayerRefr && !DAT_1458d0780->OtherEventEnabled(0x100))
            result = false;
    }
    return result;
}
}   // namespace f4m_140d72380

// @f4 0x140d73760
// Actor::Jump   actor.cpp:4932
namespace f4m_140d73770 {
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_QInstance() throw();

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo : public TESForm {};
extern TESForm *DAT_145a01610;
inline ActorValueInfo *GetJumpHeightModifier() {
  if (DAT_145a01610 && DAT_145a01610->cFormType == 0x62)
    return static_cast<ActorValueInfo *>(DAT_145a01610);
  return 0;
}
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceInterfaces[0x58 - 0x30];
  ActorValueOwner actorValues;
  float GetScale() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release() {
    if (ptr)
      ptr->Release();
  }
};
class hknpCharacterContext {
  char contextData[0x60];
};
extern int hknpCharacterContext_getState(const hknpCharacterContext *) throw();
class bhkCharacterController {
  char characterData[0x2a0];
  hknpCharacterContext Context;

public:
  int GetState() const { return hknpCharacterContext_getState(&Context); }
  void Jump(float) throw();
};
class AIProcess {
public:
  bhkCharacterController *GetCharController() throw();
};
extern unsigned DAT_1437925c4;
extern bool DAT_143792718;
extern float DAT_14372aae8, DAT_14372ab00, DAT_14372c630;
class Actor;
extern Actor *TESObjectREFR_pPlayerRefr;
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &) throw();
void DrainPlayerBattery(float) throw();
} // namespace PowerArmor
class Actor : public TESObjectREFR {
  char processData[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char characterData[0x43c - 0x308];
  unsigned uiFlags;

public:
  unsigned char GetMobilityCrippled() const throw();
  bool GetControllingActor(NiPointer<Actor> &) throw();
  bool IsInActiveCombat() const throw();
  bool IsJumpRestricted() const { return ((uiFlags >> 3) & 1) != 0; }
  void Jump(float afRequestedJumpHeightC);
};
// src: PC_PDB_2019 0x140d73770
void Actor::Jump(float afRequestedJumpHeightC) {
  if (GetMobilityCrippled() == DAT_1437925c4)
    return;
  bhkCharacterController *controller =
      pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
  NiPointer<Actor> spactor;
  if (controller && GetControllingActor(spactor) &&
      !spactor.ptr->IsJumpRestricted()) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_QInstance();
    TESActionData actionData(ActionInput::Normal, spactor.ptr,
                             defaults.objects[44], 0, ActionInput::Data(0));
    bool canJump =
        actionData.DoIt() || controller->GetState() == 5 || IsInActiveCombat();
    if (!DAT_143792718 && canJump && spactor.ptr == this) {
      float height = afRequestedJumpHeightC;
      if (height <= 0.0f) {
        float baseHeight = DAT_14372aae8;
        height = GetScale() * baseHeight;
        if (controller->GetState() == 5)
          height *= DAT_14372ab00;
        ActorValueInfo *jumpModifier = GetJumpHeightModifier();
        if (jumpModifier) {
          float modifier = actorValues.GetActorValue(*jumpModifier);
          if (modifier != 0.0f)
            height *= modifier;
        }
      }
      controller->Jump(height);
      if (this == TESObjectREFR_pPlayerRefr && PowerArmor::QActorInPowerArmor(*this))
        PowerArmor::DrainPlayerBattery(DAT_14372c630);
    }
  }
  spactor.Release();
}
}   // namespace f4m_140d73770

// @f4 0x140d92c50
// Actor::UpdateSoundCallBack   actor.cpp:28678
#pragma push_macro("F4_SLOTS10")
namespace f4m_140d92c60 {
class BGSDialogueBranch;
class BGSNote;
class BGSSoundCategory;
class BGSSoundOutput;
class SubtitleManager;
class TESIdleForm;
class PlayerCharacter;

// BSPointerHandle<TESObjectREFR>: a by-value handle needs a nontrivial copy constructor. Each
// argument uses a fresh copy. Returned handles use a hidden pointer.
struct ActorHandle;
struct RefHandle {
    RefHandle() {}
    explicit RefHandle(unsigned int bits) : iBits(bits) {}
    RefHandle(const RefHandle& arHandle) : iBits(arHandle.iBits) {}
    RefHandle(const ActorHandle& arHandle);
    RefHandle& operator=(const RefHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
    unsigned int iBits;
};
extern RefHandle BSUntypedPointerHandle_hNull; // the null handle
// BSPointerHandle<Actor>, same shape
struct ActorHandle {
    ActorHandle() {}
    ActorHandle(const ActorHandle& arHandle) : iBits(arHandle.iBits) {}
    explicit ActorHandle(const RefHandle& arHandle) : iBits(arHandle.iBits) {}
    unsigned int iBits;
};
// the handle conversion BSPointerHandle<Actor> -> BSPointerHandle<TESObjectREFR>
inline RefHandle::RefHandle(const ActorHandle& arHandle) : iBits(arHandle.iBits) {}
// BSPointerHandleManagerInterface<Actor,HandleManager>::CreateHandle
extern ActorHandle BSPointerHandleManagerInterface_CreateHandle(Actor* apPtr);

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>: the handle table
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

static inline NiPointer<TESObjectREFR> Resolve(const RefHandle& handle) {
    NiPointer<TESObjectREFR> ref;
    BSPointerHandleManagerInterface_GetSmartPointer(handle, ref);
    return ref;
}
class BSFixedStringCS {
public:
    void* pData;
};
extern unsigned int BSFixedStringCS_QLength(const BSFixedStringCS* self);      // BSFixedStringCS::QLength
extern const char* BSFixedString_QString(const BSFixedString* self);         // BSFixedString::QString

class TESTopic : public TESForm {
public:
    char pad_0020[0x12];
    unsigned short usSubtype; // 0x32: DIALOGUE_DATA subtype
};
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
    void* pResetGlobal;
    char objConditions[0x10];
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority; // 0x42
};
class BGSScene : public TESForm {
public:
    void* pKeywordFormBase;
    unsigned int m_uFlags; // 0x28
};
class TESPackage : public TESForm {
public:
    unsigned int iPackFlags;
    unsigned char cPackageType; // 0x24
};
// The listing writes a float at +0xe0 of a running package of type 0x1c (past TESPackage's 0xc8 bytes: a subclass)
class TESPackageType1c : public TESPackage {
public:
    char pad_0028[0xe0 - 0x28];
    float fValue;
};

class DialogueResponse {
public:
    BSFixedStringCS cText;
    void* pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;    // 0x18
    TESIdleForm* pSpeakerIdle; // 0x20
};
class DialogueItem;
extern void DialogueItem_dtor(DialogueItem* self); // ~DialogueItem
class DialogueItem {
public:
    ~DialogueItem() { DialogueItem_dtor(this); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    char lResponses[0x18];
    TESTopicInfo* pInfo; // 0x18
    TESTopic* pTopic;    // 0x20
    void* pQuest;
    char pad_0030[8];
    unsigned int CurrentResponse;
    bool bEndResponse; // 0x3c
    bool bCanSkip;
    bool bSubtitle; // 0x3e
};
extern DialogueResponse* DialogueItem_GetCurrentResponse(const DialogueItem* self); // GetCurrentResponse
extern bool DialogueItem_NextResponse(DialogueItem* self);                    // NextResponse

class ExtraSayToTopicInfo : public BSExtraData {
public:
    char pad_0018[0x20];
    const BGSSoundOutput* pSoundOutput;  // 0x38
    const BGSSoundCategory* pCategory;   // 0x40
};
extern DialogueItem* ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList* self);              // GetExtraSayToTopicDialogueItem
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList* self);                       // RemoveSayToInfoExtra
extern ExtraSayToTopicInfo* ExtraDataList_GetSayToExtra(const ExtraDataList* self); // GetSayToExtra

class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
extern unsigned int BSSoundHandle_NullHandle; // BSSoundHandle's invalid id
// Both GetSoundType tests read only the low byte of the result.
extern unsigned int BSSoundHandle_IsValid(const BSSoundHandle* self);               // GetSoundType
extern bool BSSoundHandle_IsReady(const BSSoundHandle* self);               // IsReady
extern unsigned __int64 BSSoundHandle_GetDuration(const BSSoundHandle* self);   // GetDuration
// The audio flags are read at 0x20c in the platform instance.
class BSAudio {
public:
    char pad_0000[0x20c];
    unsigned int uiFlags;
};
extern BSAudio& BSAudioManager_QInstance();

enum ACTOR_SOUND_HANDLE { kVoice = 0 };
enum COMMAND_REFUSAL_TYPE : int;
enum OBJECT_ACTION : int;
enum SCENE_ACTION_TYPE : int;
enum ContainerMenuMode : int;
enum ACTOR_ACTION_TYPE : int;
enum TOPIC_INFO_RESULT_SCRIPT : int;

// AIProcess members
extern const BSSoundHandle& AIProcess_GetSoundHandle(const AIProcess* self, ACTOR_SOUND_HANDLE aeType);          // GetSoundHandle
extern void AIProcess_SetSoundHandle(AIProcess* self, ACTOR_SOUND_HANDLE aeType, const BSSoundHandle& aSound);   // SetSoundHandle
extern void AIProcess_SetDoingSayTo(AIProcess* self, bool abFlag);                               // SetDoingSayTo
extern TESPackage* AIProcess_GetPackageThatIsRunning(AIProcess* self);                                     // GetPackageThatIsRunning
extern void AIProcess_CleanUpGreetingInfo(AIProcess* self);                                            // CleanUpGreetingInfo
extern void AIProcess_SetSpeakingTopic(AIProcess* self, TESTopic* apTopic);                         // SetSpeakingTopic
extern void AIProcess_SetPlayingPCap(AIProcess* self, bool abFailed);                             // SetPCapLineFailed
extern void AIProcess_SetGreetingFlag(AIProcess* self, bool abFlag);                               // SetGreetingFlag
extern bool AIProcess_GetGreetingFlag(const AIProcess* self);                                      // GetGreetingFlag
extern DialogueItem* AIProcess_GetGreetingInfo(AIProcess* self);                                   // GetGreetingInfo
extern bool AIProcess_GetCommandState(const AIProcess* self);                                      // GetCommandWorkShopState
extern bool AIProcess_IsDoingCommand(const AIProcess* self);                                      // IsDoingCommand
extern void AIProcess_SetDoingCommand(AIProcess* self, bool abLineFired);                          // SetPCapLineFired
enum COMMAND_TYPE : int;
enum DIALOGUE_TYPE { kCommand = 4 };
enum DIALOGUE_SUBTYPE : int;
extern bool AIProcess_ProcessGreet(AIProcess* self, Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget,
                          BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern bool AIProcess_ProcessGreet_2(AIProcess* self, Actor* apActor, TESTopic* apGreetTopic, TESTopicInfo* apGreetTopicInfo,
                          bool abForceSub, bool abStop, bool abQue, bool abSayCallBack); // ProcessGreet
extern void AIProcess_ClearLipAnim(AIProcess* self, Actor* apActor);                            // ClearLipAnim
extern void AIProcess_SetLastGreeted(AIProcess* self, RefHandle ahRef);                           // SetLastGreeted
extern void AIProcess_ClearActionHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearActionHeadTrackTarget
extern void AIProcess_ClearDialogHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault);     // ClearDialogHeadTrackTarget
extern void AIProcess_ClearQueueofGreetings(AIProcess* self);                                            // ClearQueueofGreetings
extern TESPackage* AIProcess_GetRunOncePackage(AIProcess* self);                                     // GetRunOncePackage
extern void AIProcess_SetRunOncePackage(AIProcess* self, TESPackage* apPack, Actor* apActor);        // SetRunOncePackage
extern void AIProcess_SetSkipVoiceEndIdleStop(AIProcess* self, bool abValue);                              // SetSkipVoiceEndIdleStop
extern void AIProcess_SetHelloTimer(AIProcess* self, float afTimer);                             // SetHelloTimer
extern void AIProcess_ClearSubtitleItem(AIProcess* self);                                            // ClearSubtitleItem
extern void AIProcess_ResetFaceData(AIProcess* self, Actor& arActor, float afOverTime);          // ResetFaceData
extern bool AIProcess_IsPlayingPCap(const AIProcess* self);                                      // IsPlayingPCap
extern const BSFixedStringCS& AIProcess_GetSubtitleItem(const AIProcess* self);                    // GetSubtitleItem

// TESObjectREFR members
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR* self, TESTopic* apTopic);                     // SetSayToTopic
extern COMMAND_REFUSAL_TYPE TESObjectREFR_CalculateWouldDoFavor(TESObjectREFR* self, Actor* apActor);                         // CalculateWouldDoFavor
extern void TESObjectREFR_SetAction(TESObjectREFR* self, OBJECT_ACTION aeType);                            // SetAction
extern void TESObjectREFR_SetActionRef(TESObjectREFR* self, TESObjectREFR* apRefIn);                // SetActionRef
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR* self, BSSoundHandle& arOutHandle, TESTopic* apTopic, Actor* apTarget,
                          const BGSSoundOutput* apOutputModel, const BGSSoundCategory* apCategory); // VoiceSoundFunction
extern void TESObjectREFR_SetCurrentSceneActionComplete(TESObjectREFR* self, SCENE_ACTION_TYPE aeType);                            // SetCurrentSceneActionComplete
extern void TESObjectREFR_Events_SendCommandModeGiveCommand(const NiPointer<TESObjectREFR>& ahActor, const NiPointer<TESObjectREFR>& ahTarget,
                          int aiCommandValue); // TESObjectREFR_Events::SendCommandModeGiveCommand
extern void TESObjectREFR_Events_SendActivate(const NiPointer<TESObjectREFR>& ahObjectActivated,
                          const NiPointer<TESObjectREFR>& ahActionRef); // TESObjectREFR_Events::SendActivate
extern void ContainerMenu_OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen); // ContainerMenu::OpenContainerMenu
extern BGSScene* TESTopicInfo_RunResult(TESTopicInfo* self, TOPIC_INFO_RESULT_SCRIPT aeScript, RefHandle ahRef, bool abSkipSceneStart); // RunResult
extern BGSScene* BGSNote_GetNoteScene(const BGSNote* self);                                   // BGSNote::GetNoteScene
extern void BGSScene_SetCurrentActionComplete(BGSScene* self, TESObjectREFR* apRef, SCENE_ACTION_TYPE aeType);           // SetCurrentActionComplete
extern void BGSScene_EvaluateOutsideActorAction(BGSScene* self, const TESObjectREFR* apRef, ACTOR_ACTION_TYPE aeAction, bool abActionDone); // EvaluateOutsideActorAction

// Member calls: the listing loads the manager pointer before it evaluates ShowSubtitle's arguments
class SubtitleManager {
public:
    void HideSubtitle(TESObjectREFR* apSpeaker);
    void ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo,
                      bool aSpokenToPlayer);
};
extern SubtitleManager* DAT_1458d0ae0;

class MenuTopicManager {
public:
    char pad_0000[0x18];
    RefHandle hLastSpeaker; // 0x18
    char pad_001c[0x30];
    bool bMenuOpen; // 0x4c
    bool bShutMenu;
    bool bCanSkip; // 0x4e
};
extern MenuTopicManager* DAT_1458ceb30;
extern void MenuTopicManager_SetLastSpeaker(MenuTopicManager* self, Actor* apActor); // SetLastSpeaker

class BSFaceGenManager {
public:
    char pad_0000[0x34a4];
    bool bFlag; // 0x34a4 (name not in the facts)
};
extern BSFaceGenManager* DAT_1458d0880;

extern const float DAT_14371b4e0; // hello timer value
extern const float DAT_142c4b1f0; // -1.0
extern const float DAT_142c4b194; // milliseconds to seconds
extern const float DAT_14371b1e0; // seconds per character
extern const float DAT_14372c5b8;

// NiTFlags<unsigned int,Actor>
struct ActorFlags {
    void Set(unsigned int auiMask) { m_Flags |= auiMask; }
    bool Test(unsigned int auiBit) const { return (m_Flags >> auiBit) & 1; }
    unsigned int m_Flags;
};

// Virtual slots (TESForm ends at slot 73)
// clang-format off
#define F4_SLOTS10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
// clang-format on

class ActorSound : public Actor {
public:
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    F4_SLOTS10(slot8)
    virtual void slot90();
    virtual void slot91();
    virtual BGSScene* GetCurrentScene() const; // slot 92 (+0x2e0)
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    F4_SLOTS10(slot10)
    F4_SLOTS10(slot11)
    F4_SLOTS10(slot12)
    F4_SLOTS10(slot13)
    F4_SLOTS10(slot14)
    F4_SLOTS10(slot15)
    F4_SLOTS10(slot16)
    F4_SLOTS10(slot17)
    F4_SLOTS10(slot18)
    F4_SLOTS10(slot19)
    F4_SLOTS10(slot20)
    F4_SLOTS10(slot21)
    F4_SLOTS10(slot22)
    F4_SLOTS10(slot23)
    F4_SLOTS10(slot24)
    virtual void slot250();
    virtual void slot251();
    virtual void slot252();
    virtual void slot253();
    virtual bool slot254() const; // +0x7f0
    virtual void slot255();
    virtual void slot256();
    virtual void slot257();
    virtual void slot258();
    virtual void slot259();
    F4_SLOTS10(slot26)
    virtual void slot270();
    virtual void slot271();
    virtual void slot272();
    virtual void slot273();
    virtual void slot274(bool abFlag); // +0x890
    virtual void UpdateSoundCallBack(bool abEndSceneAction);

    // Actor::GetHeadingTarget (a member: the listing passes this in rcx and the result slot in rdx)
    RefHandle Actor_GetHeadingTarget();

    RefHandle& DialogueTarget() { return reinterpret_cast<RefHandle&>(hDialogueItemTarget); }
    ActorFlags& Flags() { return *reinterpret_cast<ActorFlags*>(m_uFlags); }
};
extern void Actor_SetCommandState(Actor* self, bool abFlag, bool abWorkShopCommandMode);       // SetCommandState
extern void Actor_InitiateFavorPackage(Actor* self, TESObjectREFR* apRef, COMMAND_TYPE aeType);              // InitiateFavorPackage
extern bool Actor_PlayTalkIdle(Actor* self, TESIdleForm* apResponseSpeakerIdle, const char* arSoundFile); // PlayTalkIdle
extern Actor* TESObjectREFR_pPlayerRefr; // the player as an Actor

class PlayerCharacter : public Actor {
public:
    char pad_0490[0xa40 - 0x490];
    BGSNote* pCurrHolotape; // 0xa40
    char pad_0a48[0xd28 - 0xa48];
    TESObjectREFR* pCommandTarget;   // 0xd28
    TESObjectREFR* pWalkThroughDoor; // 0xd30
    COMMAND_TYPE eCurrentCommand;             // 0xd38
    char pad_0d3c[0xe02 - 0xd3c];
    bool bIdleChatter : 1; // 0xe02
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;

    TESObjectREFR* GetCommandTarget() const { return pCommandTarget; }
    BGSNote* GetCurrentHolotape() const { return pCurrHolotape; }
    static PlayerCharacter* GetSingleton();
};
extern PlayerCharacter* pPlayer_f;
inline PlayerCharacter* PlayerCharacter::GetSingleton() { return pPlayer_f; }

struct PlayerCommand {
    const PlayerCharacter& player;
    COMMAND_TYPE GetType() const { return player.eCurrentCommand; }
    bool ShouldRespond() const { return player.bSayCommandResponse; }
};

extern void PlayerCharacter_ResetPlayerGreetFlag(PlayerCharacter* self);                   // ResetPlayerGreetFlag
extern void PlayerCharacter_SpeakDoneCallback(void* context, bool done);                    // SpeakDoneCallback
extern Actor* PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter* self);                  // GetActorDoingPlayerCommand
extern void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter* self, Actor* apActor);    // SetActorDoingPlayerCommand
extern const BGSScene* PlayerCharacter_QHoloTapeScene(const PlayerCharacter* self);   // QHoloTapeScene

static inline ExtraDataList* GetExtraList(const TESObjectREFR* apRef) { return apRef->spExtraList.pPtr; }
// BSPointerHandle<Actor> of a live actor (no handle while its handle count is zero)
static inline ActorHandle GetHandle(Actor* apActor)
{
    if (!(apActor->m_uiRefCount & 0x3ff))
        return ActorHandle(BSUntypedPointerHandle_hNull);
    return BSPointerHandleManagerInterface_CreateHandle(apActor);
}
static inline ActorHandle GetSpeakerHandle(Actor* actor)
{
    if (!(actor->m_uiRefCount & 0x3ff))
        return ActorHandle(BSUntypedPointerHandle_hNull);
    const ActorHandle h = BSPointerHandleManagerInterface_CreateHandle(actor);
    return h;
}
// NiTFlags-style bit read
static inline bool TestBit(unsigned int auiFlags, unsigned int auiBit) { return (auiFlags >> auiBit) & 1; }

// Actor::UpdateSoundCallBack uses virtual calls at slots 92, 254 and 274.
// ActorSound supplies those slots while keeping the shared Actor layout.
// src: PC_PDB_2019 0x140d92c60
void ActorSound::UpdateSoundCallBack(bool abEndSceneAction)
{
    BSSoundHandle handle = AIProcess_GetSoundHandle(pCurrentProcess, kVoice);
    if (cSoundCallBackSet == 0 && ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this))) {
        TESObjectREFR_SetSayToTopic(this, 0);
        delete ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this));
        ExtraDataList_RemoveSayToInfoExtra(GetExtraList(this));
        if (!Flags().Test(28))
            fVoiceTimer = 1.0f;
        AIProcess_SetDoingSayTo(pCurrentProcess, false);
        Flags().Set(0x180);
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface_GetSmartPointer(htarget, spactortarget);
        if (spactortarget == pPlayer_f)
            PlayerCharacter_ResetPlayerGreetFlag(pPlayer_f);
        if (pCurrentProcess) {
            TESPackage* ppackage = AIProcess_GetPackageThatIsRunning(pCurrentProcess);
            if (ppackage && ppackage->cPackageType == 0x1c && Flags().Test(28)) {
                if (Flags().Test(7))
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 0.3f;
                else
                    static_cast<TESPackageType1c*>(ppackage)->fValue = 20.0f;
            }
        }
        Flags().Set(0x100);
        DAT_1458d0ae0->HideSubtitle(this);
        AIProcess_CleanUpGreetingInfo(pCurrentProcess);
        cSoundCallBackSet = -1;
        AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
        DialogueTarget() = BSUntypedPointerHandle_hNull;
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
    } else if (cSoundCallBackSet == 1) {
        Flags().Set(0x180);
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
        AIProcess_SetGreetingFlag(pCurrentProcess, false);
        bool bdone = false;
        DialogueItem* pitem = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (this == TESObjectREFR_pPlayerRefr) {
            PlayerCharacter_SpeakDoneCallback(0, true);
            Actor* pcommanded = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_f);
            if (pcommanded) {
                if (pcommanded->pCurrentProcess && pitem && pitem->pTopic->usSubtype == 0xb) {
                    Actor_SetCommandState(pcommanded, false, false);
                } else if (pitem && pitem->pTopic->usSubtype >= 4 && pitem->pTopic->usSubtype <= 0x10) {
                    NiPointer<TESObjectREFR> spactor(pcommanded);
                    NiPointer<TESObjectREFR> target(PlayerCharacter::GetSingleton()->GetCommandTarget());
                    const PlayerCommand command = { *PlayerCharacter::GetSingleton() };
                    COMMAND_TYPE ecommand = command.GetType();
                    if (command.ShouldRespond()) {
                        if (!AIProcess_GetCommandState(pcommanded->pCurrentProcess)) {
                            if (!slot254())
                                AIProcess_ProcessGreet(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x15), pPlayer_f, 0, false, false,
                                              true, false);
                            PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_f, 0);
                        } else {
                            PlayerCharacter::GetSingleton()->bSayCommandResponse = false;
                            AIProcess_ProcessGreet(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x12), pPlayer_f, 0, false, false, true,
                                          false);
                        }
                    }
                    TESObjectREFR_Events_SendCommandModeGiveCommand(spactor, target, ecommand);
                    if (target) {
                        if (TestBit(target->sInGameFormFlags, 4)) {
                            AIProcess_ProcessGreet(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x14), pPlayer_f, 0, false, false, true,
                                          false);
                            AIProcess_SetDoingCommand(pcommanded->pCurrentProcess, false);
                        } else if (TESObjectREFR_CalculateWouldDoFavor(target, pcommanded) == 0) {
                            Actor_InitiateFavorPackage(pcommanded, target, ecommand);
                        }
                    }
                    if (target == pcommanded) {
                        TESObjectREFR_Events_SendActivate(NiPointer<TESObjectREFR>(target), NiPointer<TESObjectREFR>(pcommanded));
                        TESObjectREFR_SetAction(this, OBJECT_ACTION(2));
                        TESObjectREFR_SetActionRef(this, pcommanded);
                    }
                    if (AIProcess_IsDoingCommand(pcommanded->pCurrentProcess))
                        AIProcess_ProcessGreet(pcommanded->pCurrentProcess, pcommanded, kCommand, DIALOGUE_SUBTYPE(0x13), pPlayer_f, 0, false, false, true,
                                      false);
                }
            }
        }
        RefHandle htarget(hDialogueItemTarget.iBits);
        NiPointer<TESObjectREFR> spactortarget;
        BSPointerHandleManagerInterface_GetSmartPointer(htarget, spactortarget);
        if (!pitem) {
            pitem = ExtraDataList_GetExtraSayToTopicDialogueItem(GetExtraList(this));
            if (pitem && DialogueItem_GetCurrentResponse(pitem)) {
                ExtraSayToTopicInfo* psayto = ExtraDataList_GetSayToExtra(GetExtraList(this));
                const BGSSoundOutput* poutput = 0;
                const BGSSoundCategory* pcategory = 0;
                if (psayto) {
                    poutput = psayto->pSoundOutput;
                    pcategory = psayto->pCategory;
                }
                TESObjectREFR_VoiceSoundFunction(this, handle, 0, this, poutput, pcategory);
                AIProcess_SetSoundHandle(pCurrentProcess, kVoice, handle);
                cSoundCallBackSet = 3;
            }
        } else {
            unsigned short usubtype = pitem->pTopic->usSubtype;
            if (usubtype == 0x75)
                bdone = true;
            else if (usubtype == 0x17)
                ContainerMenu_OpenContainerMenu(*this, ContainerMenuMode(3), false);
            DialogueItem_NextResponse(pitem);
            if (DialogueItem_GetCurrentResponse(pitem)) {
                cSoundCallBackSet = -1;
                DAT_1458d0ae0->HideSubtitle(this);
                AIProcess_ClearLipAnim(pCurrentProcess, this);
                AIProcess_ProcessGreet_2(pCurrentProcess, this, 0, 0, false, false, false, false);
                return;
            }
        }
        if (cSoundCallBackSet != 3 && (!pitem || !DialogueItem_GetCurrentResponse(pitem) || pitem->bEndResponse)) {
            if (this == TESObjectREFR_pPlayerRefr) {
                if (PlayerCharacter_QHoloTapeScene(pPlayer_f)) {
                    BGSScene* pscene = BGSNote_GetNoteScene(PlayerCharacter::GetSingleton()->GetCurrentHolotape());
                    if (abEndSceneAction)
                        BGSScene_SetCurrentActionComplete(pscene, pPlayer_f, SCENE_ACTION_TYPE(6));
                } else if (abEndSceneAction) {
                    TESObjectREFR_SetCurrentSceneActionComplete(pPlayer_f, SCENE_ACTION_TYPE(6));
                }
            }
            NiPointer<TESObjectREFR> spHeadingTarget = Resolve(Actor_GetHeadingTarget());
            if (spHeadingTarget) {
                Actor* pactor = spHeadingTarget->cFormType == 0x41 ? static_cast<Actor*>(spHeadingTarget.operator->()) : 0;
                if (pactor && pactor->pCurrentProcess && pactor != pPlayer_f) {
                    AIProcess_SetLastGreeted(pactor->pCurrentProcess, BSUntypedPointerHandle_hNull);
                    AIProcess_ClearActionHeadTrackTarget(pactor->pCurrentProcess, pactor, true);
                }
            }
            if (!DAT_1458ceb30->bMenuOpen) {
                BGSScene* pscene = GetCurrentScene();
                if (pscene && TestBit(pscene->m_uFlags, 2)) {
                    BGSScene_EvaluateOutsideActorAction(pscene, this, ACTOR_ACTION_TYPE(2), true);
                    AIProcess_ClearQueueofGreetings(pCurrentProcess);
                }
                if (AIProcess_GetRunOncePackage(pCurrentProcess) && AIProcess_GetRunOncePackage(pCurrentProcess)->cPackageType == 1)
                    AIProcess_SetRunOncePackage(pCurrentProcess, 0, this);
            }
            ActorHandle hme = GetHandle(this);
            if (DAT_1458ceb30->hLastSpeaker.iBits == hme.iBits)
                MenuTopicManager_SetLastSpeaker(DAT_1458ceb30, 0);
            bool bholddefault = true;
            if (this == TESObjectREFR_pPlayerRefr)
                bholddefault = false;
            AIProcess_ClearActionHeadTrackTarget(pCurrentProcess, this, bholddefault);
            AIProcess_ClearDialogHeadTrackTarget(pCurrentProcess, this, bholddefault);
            if (spactortarget == pPlayer_f)
                PlayerCharacter_ResetPlayerGreetFlag(pPlayer_f);
            AIProcess_CleanUpGreetingInfo(pCurrentProcess);
            AIProcess_SetSkipVoiceEndIdleStop(pCurrentProcess, false);
            if (uiMoreFlags & 1)
                AIProcess_SetHelloTimer(pCurrentProcess, DAT_14371b4e0);
            uiMoreFlags &= ~1u;
            TESObjectREFR_SetSayToTopic(this, 0);
            if (!GetCurrentScene())
                AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
            bdone = true;
        }
        DAT_1458d0ae0->HideSubtitle(this);
        AIProcess_ClearLipAnim(pCurrentProcess, this);
        fVoiceTimer = -1.0f;
        if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    } else if (cSoundCallBackSet == 2) {
        bool bgreet = false;
        bool bdone = false;
        AIProcess_SetPlayingPCap(pCurrentProcess, false);
        DialogueItem* pitem = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (pitem) {
            DialogueItem_NextResponse(pitem);
            if (!pitem->bEndResponse && DialogueItem_GetCurrentResponse(pitem)) {
                if (!pitem->bEndResponse)
                    bgreet = true;
            } else {
                if (pitem->pTopic->usSubtype == 0x75)
                    bdone = true;
                AIProcess_CleanUpGreetingInfo(pCurrentProcess);
                TESObjectREFR_SetSayToTopic(this, 0);
                if (uiMoreFlags & 1)
                    AIProcess_SetHelloTimer(pCurrentProcess, DAT_14371b4e0);
                uiMoreFlags &= ~1u;
                AIProcess_SetSkipVoiceEndIdleStop(pCurrentProcess, false);
            }
        }
        slot274(true);
        Flags().Set(0x180);
        if (this == TESObjectREFR_pPlayerRefr)
            PlayerCharacter_SpeakDoneCallback(0, true);
        AIProcess_ClearLipAnim(pCurrentProcess, this);
        DAT_1458d0ae0->HideSubtitle(this);
        AIProcess_ClearSubtitleItem(pCurrentProcess);
        fVoiceTimer = -1.0f;
        if (!GetCurrentScene())
            AIProcess_SetSpeakingTopic(pCurrentProcess, 0);
        cSoundCallBackSet = -1;
        if (bgreet) {
            AIProcess_ProcessGreet_2(pCurrentProcess, this, 0, 0, false, false, false, false);
        } else if (bdone) {
            cSoundCallBackSet = -1;
            return;
        }
    }
    if (cSoundCallBackSet == 3) {
        if (!TestBit(BSAudioManager_QInstance().uiFlags, 5) && static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)) &&
            (!BSSoundHandle_IsReady(&handle) || (fVoiceTimer != DAT_142c4b1f0 && Flags().Test(28)))) {
            if (static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)))
                return;
            if (Flags().Test(8) && Flags().Test(7) && (!TestBit(uiMoreFlags, 3) || !DAT_1458ceb30->bCanSkip))
                return;
        }
        if (BSSoundHandle_NullHandle == handle.iSoundID)
            return;
        if (static_cast<unsigned char>(BSSoundHandle_IsValid(&handle)) && !TestBit(BSAudioManager_QInstance().uiFlags, 5)) {
            fVoiceTimer = (float)BSSoundHandle_GetDuration(&handle) * DAT_142c4b194;
            if (fVoiceLengthTotal > 0.0f)
                fVoiceTimer = fVoiceLengthTotal + fVoiceTimer;
        }
        DialogueItem* pgreet = AIProcess_GetGreetingInfo(pCurrentProcess);
        if (pgreet && pgreet->pInfo)
            TESTopicInfo_RunResult(pgreet->pInfo, TOPIC_INFO_RESULT_SCRIPT(0), GetSpeakerHandle(this), false);
        if (!BSSoundHandle_GetDuration(&handle)) {
            unsigned __int64 ulength = 20;
            if (pgreet && DialogueItem_GetCurrentResponse(pgreet) && BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText) > 20)
                ulength = BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText);
            fVoiceTimer = (float)ulength * DAT_14371b1e0;
        }
        cSoundCallBackSet = 4;
        fVoiceLengthTotal = fVoiceTimer;
        if (AIProcess_GetGreetingFlag(pCurrentProcess)) {
            if (!DAT_1458d0880->bFlag)
                AIProcess_ResetFaceData(pCurrentProcess, *this, 0.0f);
            if (!AIProcess_IsPlayingPCap(pCurrentProcess) && pgreet) {
                DialogueResponse* presponse = DialogueItem_GetCurrentResponse(pgreet);
                if (presponse)
                    Actor_PlayTalkIdle(this, presponse->pSpeakerIdle, BSFixedString_QString(&presponse->strVoice));
            }
            if (pgreet && DialogueItem_GetCurrentResponse(pgreet)) {
                unsigned __int64 ulength = BSFixedStringCS_QLength(&DialogueItem_GetCurrentResponse(pgreet)->cText);
                if (this != TESObjectREFR_pPlayerRefr || !(fVoiceLengthTotal > DAT_14372c5b8) ||
                    (float)ulength * DAT_14371b1e0 * DAT_14372c5b8 > fVoiceLengthTotal) {
                    TESTopic* ptopic = pgreet->pTopic;
                    TESTopicInfo* pinfo = pgreet->pInfo;
                    unsigned int usubtype = ptopic ? ptopic->usSubtype : 0x7d;
                    if (pinfo && !(usubtype >= 0x71 && usubtype <= 0x74)) {
                        SubtitleManager* psubtitles = DAT_1458d0ae0;
                        psubtitles->ShowSubtitle(this, AIProcess_GetSubtitleItem(pCurrentProcess), pinfo, pinfo->ucSubtitlePriority == 3);
                    }
                    pgreet->bSubtitle = true;
                }
            }
        }
        cSoundCallBackSet = -1;
    }
}
}   // namespace f4m_140d92c60
#pragma pop_macro("F4_SLOTS10")

// @f4 0x140d97510
// Actor::IsEscorterBehind   actor.cpp:4619
namespace f4m_140d97520 {
class TESObjectCELL {
public:
    char pad00[0x40];
    unsigned char cellFlags;
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xb8 - 0x30];
    TESObjectCELL *parentCell;
    char padC0[0xd0 - 0xc0];
    NiPoint3A position;
};

class TESPackage;
class Actor;
class AIProcess;

struct SmartPtr_14000ac90;
__declspec(noalias) bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) : p(0) { ResolveHandle_14000ac90(ahHandle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
};

class TESPackage {
public:
    char pad00[0x24];
    unsigned char type;
    const NiPoint3 GetLocationCoord(Actor *apActor);
};

extern TESPackage *AIProcess_GetPackageThatIsRunning(AIProcess *self);
extern TESObjectCELL *TESPackage_GetLocationCell(TESPackage *self, Actor *apActor);
unsigned *AIProcess_GetTarget(AIProcess *self, unsigned *out);
extern TESObjectREFR *pPlayer_f;

class Actor : public TESObjectREFR {
public:
    char pad_d0[0x300 - 0xe0];
    AIProcess *pCurrentProcess;
    bool IsEscorterBehind();
};

// src: PC_PDB_2019 0x140d97520
bool Actor::IsEscorterBehind() {
    bool bResult = false;
    if (pCurrentProcess) {
        TESPackage *pPackage = AIProcess_GetPackageThatIsRunning(pCurrentProcess);
        unsigned hTarget;
        SmartPtr_14000ac90 sptarget(AIProcess_GetTarget(pCurrentProcess, &hTarget));
        if (pPackage && pPackage->type == 2 && sptarget.p == pPlayer_f && sptarget.p) {
            NiPoint3A toMe = position - NiPoint3A(pPackage->GetLocationCoord(this));
            NiPoint3A toTarget = sptarget.p->position - NiPoint3A(pPackage->GetLocationCoord(this));
            TESObjectCELL *pCell = pPlayer_f->parentCell;
            TESObjectCELL *pPlayerCell;
            if (!(pCell && (pCell->cellFlags & 1) && TESPackage_GetLocationCell(pPackage, this) &&
                  (TESPackage_GetLocationCell(pPackage, this)->cellFlags & 1) &&
                  TESPackage_GetLocationCell(pPackage, this) != (pPlayerCell = pPlayer_f->parentCell))) {
                if (toMe.Length() > toTarget.Length())
                    bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140d97520

// @f4 0x140dabb40
// Actor::CalculateDetectionFormula   actor.cpp:29868
namespace f4m_140dabb50 {


enum ACTOR_LOS_LOCATION { LOS_LOC_DUMMY };
enum FIGHT_REACTION { FIGHT_REACTION_DUMMY };
struct DetectionLevels {
    void Set(int16_t v, int16_t s) { visual = v; sound = s; }
    int16_t visual; int16_t sound;
};

struct DetectionFormulaData {
    ACTOR_LOS_LOCATION eLOSLocation;
    int fTimeStamp;
    int iAmbush;
    int iTargetRaceSize;
    int iTargetActionSound;
    float fLightLevel;
    float fModifiedLightLevel;
    float fVisualDetectionDistance;
    float fSoundDetectionDistance;
    float fPerception;
    float fBasePerception;
    float fBlindness;
    float fDeafness;
    float fTargetDistance;
    float fTargetAngle;
    float fTargetVerticalAngle;
    float fTargetAgility;
    float fTargetSneakSkill;
    float fTargetBaseStealth;
    float fTargetEquippedWeight;
    float fTargetMovementNoiseMult;
    float fTargetStealth;
    float fTargetVisibility;
    float fVisualDetectionLevel;
    float fSoundDetectionLevel;
    bool bLOS;
    bool b360LOS;
    bool bExterior;
    bool bAlert;
    bool bSleeping;
    bool bNightEye;
    bool bTargetMoving;
    bool bTargetRunning;
    bool bTargetSneaking;
    bool bTargetInvisible;
    bool bTargetInCover;
    bool bTargetObserved;
    bool bCombatTarget;
    bool bFlying;
};

struct DetectionData : DetectionFormulaData {
    DetectionData(const DetectionData& other);
    NiPoint3 DetectedLocation;
    DetectionLevels DetectionLevel;
    int eDetectionType;
};

struct DetectionEvent {
    int iActionValue;
    NiPoint3 Location;
    int fTimeStamp;
    uint32_t hRef;
};


class AIProcess { public: DetectionEvent* GetActorsDetectionEvent(); };

class TESFormBase {
public:
    virtual ~TESFormBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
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
    NiPoint3 angle;
    uint32_t unkCC;
    NiPoint3 location;
    uint32_t unkDC;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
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

class Actor : public TESObjectREFR {
public:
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
    uint64_t unk2A0;
    uint64_t unk2A8;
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
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    void* pCombatController;

    void CalculateDetectionFormula(Actor& arTarget, DetectionData& arDetectionData);
    FIGHT_REACTION GetFactionFightReaction(Actor* a);
    bool GetHostileToActor(Actor* a);
    bool CalculateLOS(TESObjectREFR* ref, const NiPoint3& loc, float fov);
    bool CalculateLOS(const NiPoint3& loc, float fov);
    float CalculateViewDelta(const NiPoint3& loc) const;
};

struct AiFormulas {
    static void CalculateDetectionFormula(Actor& a, Actor& b, DetectionFormulaData& d);
    static void CalculateDetectionEventFormula(DetectionFormulaData& d);
};

struct ActorHandle {
    ActorHandle(const ActorHandle& o) : v(o.v) {}
    uint32_t v;
};
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ProjPtr { void* p; };

struct ProjIter {
    ProjPtr* p;
    ProjIter(ProjPtr* ptr) : p(ptr) {}
    ProjIter& operator++() { ++p; return *this; }
    bool operator!=(const ProjIter& o) const { return p != o.p; }
    ProjPtr& operator*() const { return *p; }
};

struct ProjArray {
    ProjIter begin() { ProjPtr* p = 0; if (base.size) p = (ProjPtr*)alloc.data; return ProjIter(p); }
    ProjIter end() { return ProjIter(!base.size ? 0 : (ProjPtr*)alloc.data + base.size); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct ProjectileManager {
    uint64_t unk00;
    ProjArray unlimited;
    ProjArray limited;
    ProjArray pending;
    BSSpinLock lock;
};

struct FindProjectileFunctor {
    ActorHandle* htarget;
    NiPoint3* headLocation;
    DetectionData* projectileData;
    Actor* self;
    Actor* target;
    DetectionData* detectionData;
    int lambda_efdc1428_op_call(ProjPtr* proj);
};

typedef void (*GetLosLocFn)(Actor*, NiPoint3*, int);

bool GatherDetectionFormulaData(Actor* a, Actor* b, DetectionData* d, int flag);
class HandleEntry {
public:
    bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
    unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
    unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

// Q14: the handle manager's GetSmartPointer (non-const handle form), defined in this unit as in the game's header
bool BSPointerHandleManagerInterface_GetSmartPointer_2(uint32_t& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    if (aHandle) {
        const unsigned int uiEntryIndex = aHandle & 0x1fffff;
        const unsigned int uiEntryAge = aHandle & 0x3e00000;
        const HandleEntry& rEntry = BSPointerHandleManager_HandleEntries[uiEntryIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex) {
            aHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

ActorHandle BSPointerHandleManagerInterface_CreateHandle(Actor* a);
inline ActorHandle GetActorHandle(Actor* a)
{
    if ((a->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface_CreateHandle(a);
}
bool Projectile_Manager_IsProjectileCellAttached(ProjPtr* p);

extern Actor* TESObjectREFR_pPlayerRefr;
extern ProjectileManager* DAT_1458d32f0;
extern const int DAT_143719a88;
extern const int DAT_143719b48;
extern const int DAT_143719b30;
extern const float DEG_1;
extern const float DAT_143719968;
extern const float DAT_143719b60;
extern const float DAT_143719b78;
extern const float DAT_143719ad0;
extern const float DAT_143719ae8;
extern const float DAT_143719b00;
extern const float DEG_360;

static int CeilInt(float f)
{
    float t = (float)(int)f;
    if (t - f < 0.0f) t += 1.0f;
    return (int)t;
}

// src: PC_PDB_2019 0x140dabb50
void Actor::CalculateDetectionFormula(Actor& arTarget, DetectionData& arDetectionData)
{
    if (pCurrentProcess && arTarget.pCurrentProcess) {
        if (GatherDetectionFormulaData(this, &arTarget, &arDetectionData, 0)) {
            AiFormulas::CalculateDetectionFormula(*this, arTarget, arDetectionData);
            int vis = CeilInt(arDetectionData.fVisualDetectionLevel);
            int snd = CeilInt(arDetectionData.fSoundDetectionLevel);
            int16_t v16 = (int16_t)(vis == 0 ? -1 : vis);
            arDetectionData.DetectionLevel.visual = v16;
            int16_t s16 = (int16_t)(snd == 0 ? -1 : snd);
            arDetectionData.DetectionLevel.sound = s16;
            arDetectionData.DetectedLocation = arTarget.location;
        }
        int16_t best = arDetectionData.DetectionLevel.sound;
        if (arDetectionData.DetectionLevel.visual > best) best = arDetectionData.DetectionLevel.visual;
        if (best < 0) {
            int reaction = GetFactionFightReaction(&arTarget);
            if (reaction != 2 && reaction != 3) {
                bool go = true;
                if (!pCombatController && !arTarget.pCombatController) {
                    if (&arTarget != TESObjectREFR_pPlayerRefr) go = false;
                    else if (!GetHostileToActor(&arTarget)) go = false;
                }
                if (go && (&arTarget == TESObjectREFR_pPlayerRefr || arTarget.pCombatController)) {
                    DetectionData projectileDetectionData(arDetectionData);
                    float dist = (&arTarget == TESObjectREFR_pPlayerRefr) ? DAT_143719b60 : DAT_143719b78;
                    projectileDetectionData.fSoundDetectionDistance = dist;
                    projectileDetectionData.fVisualDetectionDistance = dist;
                    NiPoint3 actorHeadLocation;
                    // Q14: the actor's head location comes from its virtual at vtable offset 0x898 (not declared here)
                    ((GetLosLocFn)(*(void***)this)[0x898 / 8])(this, &actorHeadLocation, 1);
                    ActorHandle htarget(GetActorHandle(&arTarget));
                    FindProjectileFunctor findProjectileFunctor;
                    findProjectileFunctor.htarget = &htarget;
                    findProjectileFunctor.headLocation = &actorHeadLocation;
                    findProjectileFunctor.projectileData = &projectileDetectionData;
                    findProjectileFunctor.self = this;
                    findProjectileFunctor.target = &arTarget;
                    findProjectileFunctor.detectionData = &arDetectionData;
                    {
                        ProjectileManager* mgr = DAT_1458d32f0;
                        BSAutoLock<BSSpinLock> guard(mgr->lock);
                        for (ProjIter it = mgr->unlimited.begin(), end = mgr->unlimited.end(); it != end; ++it) {
                            // Q14: the iterator is reached through its address, which keeps it in its stack slot
                            ProjIter* pit = &it;
                            if (Projectile_Manager_IsProjectileCellAttached(&**pit)) {
                                if (findProjectileFunctor.lambda_efdc1428_op_call(&**pit) != 1) break;
                            }
                        }
                    }
                    DetectionEvent* ev = arTarget.pCurrentProcess->GetActorsDetectionEvent();
                    int16_t best2 = arDetectionData.DetectionLevel.sound;
                    if (arDetectionData.DetectionLevel.visual > best2) best2 = arDetectionData.DetectionLevel.visual;
                    if (best2 < 0 && ev) {
                        // Q14: one named reference to the event location gives the event pointer its register
                        const NiPoint3& rEventLocation = ev->Location;
                        DetectionData eventDetectionData(arDetectionData);
                        float base = (&arTarget == TESObjectREFR_pPlayerRefr) ? DAT_143719ad0 : DAT_143719ae8;
                        float mult = 1.0f;
                        if (ev->iActionValue >= DAT_143719a88) mult = DAT_143719b00;
                        float range = mult * base;
                        NiPoint3 diff;
                        diff.x = rEventLocation.x - location.x;
                        diff.y = rEventLocation.y - location.y;
                        diff.z = rEventLocation.z - location.z;
                        float d2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
                        eventDetectionData.fSoundDetectionDistance = range;
                        eventDetectionData.fVisualDetectionDistance = range;
                        if (d2 < range * range) {
                            NiPointer<TESObjectREFR> spevent;
                            BSPointerHandleManagerInterface_GetSmartPointer_2(ev->hRef, spevent);
                            if (spevent.m_pObject)
                                eventDetectionData.b360LOS = CalculateLOS(spevent.m_pObject, rEventLocation, DEG_360);
                            else
                                eventDetectionData.b360LOS = CalculateLOS(rEventLocation, DEG_360);
                            if (eventDetectionData.b360LOS) {
                                // Q14: operand order sets which constant is loaded first
                                float fov = DEG_1 * DAT_143719968;
                                float delta = CalculateViewDelta(rEventLocation);
                                eventDetectionData.bLOS = true;
                                if (delta >= fov * 0.5f) eventDetectionData.bLOS = false;
                            } else {
                                eventDetectionData.bLOS = false;
                            }
                            int lvl = eventDetectionData.bExterior ? DAT_143719b30 : DAT_143719b48;
                            eventDetectionData.fTargetDistance = sqrtf(d2);
                            eventDetectionData.fModifiedLightLevel = (float)lvl;
                            eventDetectionData.iTargetActionSound = ev->iActionValue;
                            AiFormulas::CalculateDetectionEventFormula(eventDetectionData);
                            float v = eventDetectionData.fVisualDetectionLevel;
                            float s = eventDetectionData.fSoundDetectionLevel;
                            if (v > 0.0f || s > 0.0f) {
                                // Q14: both levels go through one setter so the type store follows them
                                arDetectionData.DetectionLevel.Set((v > 0.0f) ? 0 : -1000, (s > 0.0f) ? 0 : -1000);
                                arDetectionData.eDetectionType = 2;
                                arDetectionData.DetectedLocation = rEventLocation;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140dabb50

// @f4 0x140db1720
// Actor::OnActorCollision   actor.cpp:32496
namespace f4m_140db1730 {
// src: PC_PDB_2019 0x140db1730 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_ACTOR = 0x65
};

// src: PDB 1.10.155 (member, constructor and its parameters, destructor): files the thread's allocations under one
// context while it lives (the thread's context is the shared Setting.h's placeholder)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

// src: PDB 1.10.155 (enumerators)
enum BUMP_TYPE
{
    BUMP_TYPE_NONE = -1,
    BUMP_TYPE_SMALL = 0,
    BUMP_TYPE_LARGE = 1
};

// src: PDB 1.10.155 (enumerator)
enum PLAYER_ACTION
{
    PLAYER_ACTION_ACTOR_COLLISION = 14
};

// src: PDB 1.10.155 (enumerator)
enum PTYPE
{
    PTYPE_BUMP_REACTION = 0x20
};

// src: PDB 1.10.155 (members, the constructor and the copy constructor it declares, GetZAngleFromVector)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructor, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned loads show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};

// src: PDB 1.10.155 (DecRefCount): the low ten bits of the count word are the references
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion, operator->)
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

// src: PDB 1.10.155 (member)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor it declares, with its parameter)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Untyped(ahThat) {}
};

class Actor;
class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the actor the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<Actor>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<Actor>& ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class MovementMessage
{
public:
    virtual ~MovementMessage();

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base, member, QOtherActor)
class MovementMessageActorCollision : public MovementMessage
{
public:
    BSPointerHandle<Actor> QOtherActor() const { return hOtherActor; }

private:
    BSPointerHandle<Actor> hOtherActor;
};

// src: PDB 1.10.155 (member)
struct PACKAGE_DATA
{
    uint8_t unknown000[0x4];
    char cPackType;  // 04
};

class TESObjectREFR;
class TESPackage;

// src: PDB 1.10.155 (GetBumped, SetBumped, SetLastBumpDirection, SetPlayerActionReactionType, RespondToSmallBump)
class AIProcess
{
public:
    BUMP_TYPE GetBumped() const;
    void SetBumped(BUMP_TYPE);
    void SetLastBumpDirection(float);
    void SetPlayerActionReactionType(PLAYER_ACTION);
    void RespondToSmallBump(Actor*, Actor*);
};

// AIProcess::GetRunOncePackage (src: PDB 1.10.155)
TESPackage* AIProcess_GetRunOncePackage(AIProcess* process);

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20); the other slots of the form and its component base by
// their offset (slot 1 as unknownVirtual008, the name of the field at 08)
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
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, GetPackType)
class TESPackage : public TESForm
{
public:
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }

private:
    PACKAGE_DATA PackData;
};

// src: PDB 1.10.155 (member)
struct OBJ_REFR
{
    uint8_t unknown000[0x10];
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (bases, member; the size, 0x110); its slots by their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetMovementSpeed in slot 5, DoGetSprinting in slot 31,
// GetMovementSpeed, GetSprinting); the other slots by their offset
struct IMovementState
{
    virtual ~IMovementState();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual float DoGetMovementSpeed() const = 0;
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
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual bool DoGetSprinting() const = 0;

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }
    bool GetSprinting() const { return DoGetSprinting(); }
};

// src: PDB 1.10.155 (base; the size, 0x10)
class ActorState : public IMovementState
{
private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member, GetHeading in slot 199, ShouldRespondToActorCollision in slot 304, OnActorCollision
// and the methods it calls); the other slots by their offset; the size, 0x490
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void unknown630();
    virtual float GetHeading() const;
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual void unknown7A8();
    virtual void unknown7B0();
    virtual void unknown7B8();
    virtual void unknown7C0();
    virtual void unknown7C8();
    virtual void unknown7D0();
    virtual void unknown7D8();
    virtual void unknown7E0();
    virtual void unknown7E8();
    virtual void unknown7F0();
    virtual void unknown7F8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual void unknown850();
    virtual void unknown858();
    virtual void unknown860();
    virtual void unknown868();
    virtual void unknown870();
    virtual void unknown878();
    virtual void unknown880();
    virtual void unknown888();
    virtual void unknown890();
    virtual void unknown898();
    virtual void unknown8A0();
    virtual void unknown8A8();
    virtual void unknown8B0();
    virtual void unknown8B8();
    virtual void unknown8C0();
    virtual void unknown8C8();
    virtual void unknown8D0();
    virtual void unknown8D8();
    virtual void unknown8E0();
    virtual void unknown8E8();
    virtual void unknown8F0();
    virtual void unknown8F8();
    virtual void unknown900();
    virtual void unknown908();
    virtual void unknown910();
    virtual void unknown918();
    virtual void unknown920();
    virtual void unknown928();
    virtual void unknown930();
    virtual void unknown938();
    virtual void unknown940();
    virtual void unknown948();
    virtual void unknown950();
    virtual void unknown958();
    virtual void unknown960();
    virtual void unknown968();
    virtual void unknown970();
    virtual void unknown978();
    virtual bool ShouldRespondToActorCollision(
        const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;

    BSContainer::ForEachResult OnActorCollision(const MovementMessageActorCollision& arCollision);

    bool IsBeingRidden() const;
    bool GetMount(NiPointer<Actor>&) const;
    bool IsEscortingPlayer();
    bool IsFollowing(Actor*);
    void InitiateBumpReactionPackage(TESObjectREFR*, bool, bool);

private:
    uint8_t unknown138[0x1C8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// src: PDB 1.10.155 (base, members)
class PlayerCharacter : public Actor
{
public:
    uint8_t unknown490[0x96E];
    bool bAiControlledFromPos : 1;  // DFE
    bool bAiControlledPackage : 1;
};

extern NiPointer<PlayerCharacter> pPlayer_f;  // pPlayer (src: PDB 1.10.155)

extern SettingT<GameSettingCollection> fBigBumpSpeed;

// Another actor ran into this one. When this actor responds to it and the two positions differ in the plane, the AI
// process records a small bump (unless a bump is already set), the bump's direction relative to this actor's heading
// and the collision as the player's action. If the other actor is the player (not on an AI-controlled package, with
// this actor not escorting the player) or the player's mount: when this actor moves at the big-bump speed or faster,
// or the other sprints, and this actor does not follow the player, it starts the large bump reaction; otherwise it
// responds to a small bump, unless it already runs the bump reaction package. The memory context's other arguments
// do not reach the code: written false, __FILE__ and __LINE__.
BSContainer::ForEachResult Actor::OnActorCollision(const MovementMessageActorCollision& arCollision)
{
    AutoMemContext memContext(MC_GAME_ACTOR, false, __FILE__, __LINE__);
    BSPointerHandle<Actor> hotherActor = arCollision.QOtherActor();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spotherActor(hotherActor);
    if (spotherActor)
    {
        if (ShouldRespondToActorCollision(arCollision, spotherActor))
        {
            NiPoint3 deltaVec = spotherActor->data.Location - data.Location;
            if (deltaVec.x != 0.0f || deltaVec.y != 0.0f)
            {
                float bumpDirection = deltaVec.GetZAngleFromVector() - GetHeading();
                if (pCurrentProcess)
                {
                    TESPackage* runOncePackage = AIProcess_GetRunOncePackage(pCurrentProcess);
                    if (pCurrentProcess->GetBumped() == BUMP_TYPE_NONE)
                        pCurrentProcess->SetBumped(BUMP_TYPE_SMALL);
                    pCurrentProcess->SetLastBumpDirection(bumpDirection);
                    pCurrentProcess->SetPlayerActionReactionType(PLAYER_ACTION_ACTOR_COLLISION);

                    NiPointer<Actor> spplayerMount;
                    if (spotherActor->IsBeingRidden())
                        pPlayer_f->GetMount(spplayerMount);

                    if ((spotherActor == pPlayer_f && !pPlayer_f->bAiControlledPackage && !IsEscortingPlayer()) ||
                        spotherActor == spplayerMount)
                    {
                        if ((GetMovementSpeed() >= fBigBumpSpeed.uValue.f || spotherActor->GetSprinting()) &&
                            !IsFollowing(pPlayer_f))
                        {
                            pCurrentProcess->SetBumped(BUMP_TYPE_LARGE);
                            InitiateBumpReactionPackage(spotherActor, true, false);
                        }
                        else if (!runOncePackage || runOncePackage->GetPackType() != PTYPE_BUMP_REACTION)
                        {
                            pCurrentProcess->RespondToSmallBump(this, spotherActor);
                        }
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140db1730

// @f4 0x140db2470
// Actor::SetPathfindingGoalWithEvent   actor.cpp:32950
namespace f4m_140db2480 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class BSPathEventManager;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;   // 0x8
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& o) : pPtr(o.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
    BSTSmartPointer& operator=(const BSTSmartPointer& o)
    {
        T* pOld = pPtr;
        if (o.pPtr != pOld)
        {
            if (o.pPtr) _InterlockedIncrement((long*)&o.pPtr->uiRefCount);
            pPtr = o.pPtr;
            if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class MovementParameters : public BSIntrusiveRefCounted
{
public:
    MovementParameters(float afSpeed, float af20, float af24, float af28)
    {
        fSpeed[0] = afSpeed;
        fSpeed[1] = afSpeed;
        fSpeed[2] = afSpeed;
        fSpeed[3] = afSpeed;
        fScale[0] = af20;
        fScale[1] = af24;
        fScale[2] = af28;
    }
    virtual ~MovementParameters();
    unsigned int uiPad0c;
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    float fSpeed[4];   // 0x10
    float fScale[3];   // 0x20
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    unsigned char pad_0010[0x100 - 0x10];
    BSTSmartPointer<MovementParameters> spMovementParameters;   // 0x100
    __forceinline void SetMovementParameters(BSTSmartPointer<MovementParameters> aspParams) { spMovementParameters = aspParams; }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    unsigned char pad_0108[0x140 - 0x108];
};

class TESRace
{
public:
    unsigned char pad_0000[0x1a4];
    float f1a4;   // 0x1a4
    float f1a8;   // 0x1a8
    unsigned char pad_01ac[0x1d0 - 0x1ac];
    float f1d0;   // 0x1d0
};

inline float Inv1a4(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1a4 != 0.0f) f = 1.0f / apRace->f1a4; return f; }
inline float Inv1a8(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1a8 != 0.0f) f = 1.0f / apRace->f1a8; return f; }
inline float Inv1d0(const TESRace* apRace) { float f = 1.0f; if (apRace && apRace->f1d0 != 0.0f) f = 1.0f / apRace->f1d0; return f; }

class TESObjectREFR
{
public:
    unsigned char pad_0000[0xb8];
    TESObjectCELL* pParentCell;   // 0xb8
    unsigned char pad_00c0[0x10];
    NiPoint3 kLocation;           // 0xd0
};

class Actor : public TESObjectREFR
{
public:
    unsigned int SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent);
    unsigned char pad_00e0[0x418 - 0xe0];
    TESRace* pRace;   // 0x418
};

extern BSPathEventManager* DAT_145aa4700;
extern const float DAT_142c4b1f0;
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apThis);
bool Actor_SetPathfindingGoal(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest);
void Actor_BuildRequest(Actor* apThis, const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFurniture);
unsigned int BSPathEventManager_AddRequest(BSPathEventManager* apThis, const BSPathingRequest* apRequest);

inline float InvScale(float af)
{
    float f = 1.0f;
    if (af != 0.0f)
        f = 1.0f / af;
    return f;
}

// src: PC_PDB_2019 0x140db2480
unsigned int Actor::SetPathfindingGoalWithEvent(TESObjectREFR& arReference, float afSpeedPercent)
{
    unsigned int uiResult = 0xFFFFFFFF;
    BSTSmartPointer<PathingRequest> spRequest(new PathingRequest);
    {
        BSTSmartPointer<BSPathingRequest> spBase(spRequest);
        TESObjectCELL* pCell = arReference.pParentCell;
        Actor_BuildRequest(this, spBase, arReference.kLocation, pCell, TESObjectREFR_GetWorldSpace(&arReference), DAT_142c4b1f0, 0, false);
    }
    if (afSpeedPercent >= 0.0f && afSpeedPercent <= 1.0f)
    {
        BSTSmartPointer<MovementParameters> spParams(new MovementParameters(afSpeedPercent,
            Inv1a4(pRace), Inv1a8(pRace), Inv1d0(pRace)));
        spRequest->SetMovementParameters(spParams);
        if (Actor_SetPathfindingGoal(this, spRequest))
            uiResult = BSPathEventManager_AddRequest(DAT_145aa4700, spRequest.pPtr);
    }
    return uiResult;
}
}   // namespace f4m_140db2480

// @f4 0x140db49b0
// Actor::DoApplyCriticalStage   actor.cpp:14703
namespace f4m_140db49c0 {
class Actor;
class ActorValueInfo;
class BSExtraData;
class BSFaceGenNiNode;
class ExtraDataList;
class NiNode;
class TaskQueueInterface;
class TESObjectCELL;
class bhkWorld;
class hknpBSWorld;

class NiNode : public NiAVObject {};

// Actor values are kept in a singleton table of ActorValueInfo pointers.
class ActorValue {
public:
    char pad000[0x320];
    ActorValueInfo* Paralysis;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSBodyPartDefs {
public:
    enum LIMB_ENUM : int { kLimbNone = 0 };
};

namespace bhkUtilFunctions {
struct DetachCollisionObjectsMassMode {
    enum Enum { kKeepMass = 0, kMassFromRoot = 1 };
};
void DetachCollisionObjects(NiAVObject* root, DetachCollisionObjectsMassMode::Enum mode);
}

// One dismembered limb of an actor.
struct DismemberedLimbData {
    char pad00[0x24];
    uint8_t limb;
    bool bDamaged;
    char pad26[2];
    bool bDismembered;
};

// The extra data that lists an actor's dismembered limbs.
class ExtraDismemberedLimbs {
public:
    char pad00[0x20];
    BSTArrayHeapAllocator limbStorage;
    BSTArrayBase limbs;
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* extraList);

class AIProcess {
public:
    void SetFaceSkinnedNode(BSFaceGenNiNode* node);
    void ClearNodes();
    void ClearFaceAnimationData();
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
    void FinishDying(Actor* actor);
};

class TaskQueueInterface {
public:
    void QueueActorKnockParalyze(Actor* __restrict actor, bool paralyze);
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;
};

extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);
extern "C" void hknpBSWorld_markForRead(hknpBSWorld* world);

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Holds a Havok world's read or write lock for the lifetime of the object (kNone while locking is disabled).
class bhkWorldLock {
public:
    enum Mode { kRead = 0, kWrite = 1, kNone = 2 };

    bhkWorldLock(bhkWorld* world, Mode mode) : eMode(mode) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world) {
                pWorld = world->pWorld;
                if (pWorld) {
                    if (eMode == kRead) {
                        hknpBSWorld_markForRead(pWorld);
                    } else {
                        hknpBSWorld_markForWrite(pWorld);
                    }
                }
            } else {
                pWorld = nullptr;
            }
        } else {
            eMode = kNone;
            pWorld = nullptr;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eMode == kRead) {
                hknpBSWorld_unmarkForRead(pWorld);
            } else {
                hknpBSWorld_unmarkForWrite(pWorld);
            }
        }
    }

    hknpBSWorld* pWorld;
    Mode eMode;
};

// The actor-value interface of a reference.
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo* info);
    virtual float GetPermanentActorValue(const ActorValueInfo* info);
    virtual float GetBaseActorValue(const ActorValueInfo* info);
    virtual void SetBaseActorValue(const ActorValueInfo* info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo* info, float delta);
    virtual void ModActorValue(int modifier, const ActorValueInfo* info, float delta);
};

enum ACTOR_CRITICAL_STAGE {
    CRITICAL_STAGE_NONE = 0,
    CRITICAL_STAGE_GOO_START = 1,
    CRITICAL_STAGE_GOO_END = 2,
    CRITICAL_STAGE_DISINTEGRATE_START = 3,
    CRITICAL_STAGE_DISINTEGRATE_END = 4,
    CRITICAL_STAGE_FREEZE_START = 5,
    CRITICAL_STAGE_FREEZE_END = 6
};

// The part of a reference that precedes its actor-value interface.
class TESObjectREFRBase {
public:
    virtual ~TESObjectREFRBase();
    char pad008[0x58 - 0x08];
};

class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
    void DoDeathStuff();
    NiAVObject* GetRoot3D() const;

    // Virtual functions of the reference, called through their vtable slots; the names are reasoned from use.

    void* GetCurrent3D() {
        typedef void* (*Fn)(Actor*);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x460 / 8](this);
    }
    void UpdateCritical(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x600 / 8](this, flags);
    }
    void Set3DCulled(int flags, bool culled) {
        typedef void (*Fn)(Actor*, int, bool);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x440 / 8](this, flags, culled);
    }
    void Update3D(int flags) {
        typedef void (*Fn)(Actor*, int);
        reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x420 / 8](this, flags);
    }
    NiAVObject* Get3D(bool firstPerson) {
        typedef NiAVObject* (*Fn)(Actor*, bool);
        return reinterpret_cast<Fn*>(*reinterpret_cast<void***>(this))[0x458 / 8](this, firstPerson);
    }

    char pad060[0xb8 - 0x60];
    TESObjectCELL* parentCell;
    char pad0c0[0x100 - 0xc0];
    ExtraDataList* extraList;
    char pad108[0x130 - 0x108];
    uint32_t uiStateFlags;
    char pad134[0x300 - 0x134];
    AIProcess* pCurrentProcess;
    char pad308[0x378 - 0x308];
    ACTOR_CRITICAL_STAGE eCriticalStage;

protected:
    void DoApplyCriticalStage();
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" Actor* pPlayer_f;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 0x140db49c0
void Actor::DoApplyCriticalStage() {
    if (!GetCurrent3D()) {
        return;
    }
    UpdateCritical(0);

    switch (eCriticalStage) {
    case CRITICAL_STAGE_GOO_END:
    case CRITICAL_STAGE_DISINTEGRATE_END: {
        NiNode* damageNode = nullptr;
        ExtraDismemberedLimbs* dismembered =
            reinterpret_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(extraList));
        if (dismembered && pCurrentProcess) {
            uint32_t count = dismembered->limbs.size;
            for (uint32_t i = 0; i < count; ++i) {
                if (damageNode) {
                    break;
                }
                DismemberedLimbData* limb = static_cast<DismemberedLimbData**>(dismembered->limbStorage.data)[i];
                if (limb->bDismembered) {
                    limb->bDamaged = true;
                    damageNode = pCurrentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb->limb));
                }
            }
        }
        if (damageNode) {
            damageNode->SetAppCulled(true);
            eCriticalStage = CRITICAL_STAGE_NONE;
            return;
        }
        if (pCurrentProcess) {
            pCurrentProcess->SetFaceSkinnedNode(nullptr);
            pCurrentProcess->ClearNodes();
            pCurrentProcess->ClearFaceAnimationData();
        }
        if (this == TESObjectREFR_pPlayerRefr) {
            pPlayer_f->Get3D(true)->SetAppCulled(true);
            pPlayer_f->Get3D(false)->SetAppCulled(true);
        } else {
            Set3DCulled(0, true);
        }
        Update3D(0);
        if ((uiStateFlags & 0x1e0000) == 0x20000) {
            DoDeathStuff();
            if (pCurrentProcess) {
                pCurrentProcess->FinishDying(this);
            }
        }
        return;
    }
    case CRITICAL_STAGE_FREEZE_START:
    {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, 1.0f);
        TaskQueueInterface_pInstance->QueueActorKnockParalyze(this, true);
        return;
    }
    case CRITICAL_STAGE_FREEZE_END: {
        ActorValue& actorValues = BSTSingletonImplicit<ActorValue>::QInstance();
        ModActorValue(1, actorValues.Paralysis, -1.0f);
        ActorValue& actorValuesAgain = BSTSingletonImplicit<ActorValue>::QInstance();
        if (GetActorValue(actorValuesAgain.Paralysis) == 0.0f) {
            bhkWorldLock lock(parentCell ? parentCell->GetHavokWorld() : nullptr, bhkWorldLock::kWrite);
            bhkUtilFunctions::DetachCollisionObjects(GetRoot3D(),
                                                     bhkUtilFunctions::DetachCollisionObjectsMassMode::kMassFromRoot);
        }
        eCriticalStage = CRITICAL_STAGE_NONE;
        return;
    }
    default:
        return;
    }
}
}   // namespace f4m_140db49c0
