#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140f49150
// AttackBlockHandler::HandleEvent   playercontrols.cpp:1090
namespace f4m_140f49160 {
// src: PC_PDB_2019 0x140f49160
// AttackBlockHandler::HandleEvent: feeds one button event into the attack handlers. A debounced release is
// swallowed, a forced release ends every held attack, and any other event is checked for a dual attack and then
// dispatched to the left and the right attack handler.

namespace BSStringPool {
    class Entry;
}

// The members of the engine's interned string handle that this function uses.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arRHS);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;   // 0x0
};

extern const char DAT_142c4bb83[];   // ""

// The empty string the default input event starts with.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

namespace UserEvents
{
    const BSFixedString& QForceRelease();
    const BSFixedString& QPrimaryAttack();
    const BSFixedString& QSecondaryAttack();
}

// File-scope statics of the inlined UserEvents accessors this function uses.
extern BSFixedString DAT_145ad42c0;   // UserEvents::QDualAttack's "DualAttack"
extern unsigned int DAT_145ad42c8;    // init guard of that string
extern BSFixedString DAT_145ad42f0;   // UserEvents::QPrimaryAttack's "PrimaryAttack"
extern unsigned int DAT_145ad42f8;    // init guard of that string
extern BSFixedString DAT_145ad4310;   // UserEvents::QSecondaryAttack's "SecondaryAttack"
extern unsigned int DAT_145ad4318;    // init guard of that string
extern const char DAT_142d490a0[];    // "DualAttack"
extern const char DAT_142d490c8[];    // "PrimaryAttack"
extern const char DAT_142d490d8[];    // "SecondaryAttack"
void QDualAttack_2_destroy_DualAttackStr();   // dynamic atexit destructor for "DualAttack"
void QPrimaryAttack_2_destroy_PrimaryAttackStr();   // dynamic atexit destructor for "PrimaryAttack"
void QSecondaryAttack_2_destroy_SecondaryAttackStr();   // dynamic atexit destructor for "SecondaryAttack"

extern BSFixedString IDEvent_DisabledEventSC;   // IDEvent::DisabledEventSC, the user event of a disabled event

// The values the attack code stores in an input event (src: PDB 1.10.155).
enum INPUT_DEVICE_ID
{
    ID_NONE = -1
};

enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_NONE = 7
};

enum HANDLED_RESULT
{
    HR_UNHANDLED = 0,
    HR_HANDLED_CONTINUE = 1,
    HR_HANDLED_STOP = 2
};

class InputEvent
{
public:
    InputEvent()
        : eDevice(ID_NONE), deviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(0xFFFFFFFF),
          eHandled(HR_UNHANDLED)
    {
    }
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled(HANDLED_RESULT aeResult) const { eHandled = aeResult; }   // src: reasoned

    int eDevice;                       // 0x08
    int deviceID;                      // 0x0C
    int eEventType;                    // 0x10
    InputEvent* pNext;                 // 0x18
    unsigned int uiTimeCode;           // 0x20
    mutable HANDLED_RESULT eHandled;   // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}
    virtual bool HasIDCode() const { return true; }
    virtual const BSFixedString& QUserEvent() const { return bDisabled ? IDEvent_DisabledEventSC : strUserEvent; }

    BSFixedString strUserEvent;   // 0x28
    int iIDCode;                  // 0x30
    bool bDisabled;               // 0x34
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = IET_BUTTON; }
    ButtonEvent(const ButtonEvent& arEvent);

    bool IsDown() const { return fValue != 0.0f; }   // src: reasoned
    bool IsPressed() const { return IsDown() || fHeldDownSecs < 0.0f; }   // src: reasoned
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }   // src: reasoned

    float fValue;         // 0x38
    float fHeldDownSecs;  // 0x3C
};

// The handler state HandleEvent reads, on top of the input user and held state bases (src: PDB 1.10.155).
class BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;   // 0x08
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    void* pData;               // 0x10
    bool bInQuickContainer;    // 0x18
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bHeldStateActive;       // 0x20
    bool bTriggerReleaseEvent;   // 0x21
};

class AttackBlockHandler : public HeldStateHandler
{
public:
    void HandleEvent(const ButtonEvent* apEvent) override;

protected:
    void CheckForDualAttackInput(const ButtonEvent* apEvent, ButtonEvent& arOutEvent);
    void HandleDualAttackEvent(const ButtonEvent& arEvent);
    void HandleLeftAttackEvent(const ButtonEvent& arEvent);
    void HandleRightAttackEvent(const ButtonEvent& arEvent);
    bool PerformDualAttackCheck() const;

public:
    unsigned __int64 uiDualAttackStartTime;    // 0x28
    BSFixedString strDebounceEvent;            // 0x30
    int eCheckForPowerAttack;                  // 0x38
    unsigned int uiNumPowerAttacks;            // 0x3C
    void* pInitialDelay;                       // 0x40
    void* pSubsequentDelay;                    // 0x48
    float fAttackTimer;                        // 0x50
    unsigned __int64 uiRightAttackTimestamp;   // 0x58
    float fRightAttackHeldSeconds;             // 0x60
    float fRightAttackLastHeldSeconds;         // 0x64
    float fRightAttackLatchEngage;             // 0x68
    float fRightAttackLatchRelease;            // 0x6C
    bool bDebounce;                            // 0x70
    bool bCastAttemptMade;                     // 0x71
    bool bLeftAttackButtonHeld;                // 0x72
    bool bRightAttackButtonHeld;               // 0x73
    bool bRightAttackQueued;                   // 0x74
    bool bRightAttackPrevFrame;                // 0x75
    bool bSetAttackTimer;                      // 0x76
    bool bCheckPostMeleeActions;               // 0x77
    bool bCheckPostThrowActions;               // 0x78
};

void AttackBlockHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (bDebounce)
    {
        if (apEvent->IsPressed())
        {
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        if (apEvent->QUserEvent().pData == strDebounceEvent.pData)
        {
            bDebounce = false;
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        apEvent->SetHandled(HR_HANDLED_STOP);
        return;
    }

    if (bHeldStateActive)
    {
        const BSFixedString& rForceRelease = UserEvents::QForceRelease();
        if (apEvent->QUserEvent().pData == rForceRelease.pData)
        {
            {
                ButtonEvent dummyEvent;
                CheckForDualAttackInput(apEvent, dummyEvent);
                HandleDualAttackEvent(*apEvent);
                HandleLeftAttackEvent(*apEvent);
                HandleRightAttackEvent(*apEvent);
                bLeftAttackButtonHeld = false;
                bRightAttackButtonHeld = false;
            }
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }
    }

    {
        ButtonEvent attackEvent(*apEvent);

        if (PerformDualAttackCheck())
            CheckForDualAttackInput(apEvent, attackEvent);

        if ((DAT_145ad42c8 & 1) == 0)
        {
            DAT_145ad42c8 |= 1;
            new (&DAT_145ad42c0) BSFixedString(DAT_142d490a0);
            atexit(QDualAttack_2_destroy_DualAttackStr);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad42c0.pData)
        {
            bLeftAttackButtonHeld = bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleDualAttackEvent(attackEvent);
            if (attackEvent.IsReleased())
            {
                bDebounce = true;
                const BSFixedString& rSecondaryAttack = UserEvents::QSecondaryAttack();
                strDebounceEvent = apEvent->QUserEvent().pData == rSecondaryAttack.pData
                                       ? UserEvents::QPrimaryAttack()
                                       : UserEvents::QSecondaryAttack();
            }
        }

        if ((DAT_145ad4318 & 1) == 0)
        {
            DAT_145ad4318 |= 1;
            new (&DAT_145ad4310) BSFixedString(DAT_142d490d8);
            atexit(QSecondaryAttack_2_destroy_SecondaryAttackStr);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad4310.pData)
        {
            bLeftAttackButtonHeld = !attackEvent.IsReleased();
            HandleLeftAttackEvent(attackEvent);
        }

        if ((DAT_145ad42f8 & 1) == 0)
        {
            DAT_145ad42f8 |= 1;
            new (&DAT_145ad42f0) BSFixedString(DAT_142d490c8);
            atexit(QPrimaryAttack_2_destroy_PrimaryAttackStr);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad42f0.pData)
        {
            bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleRightAttackEvent(attackEvent);
        }
    }

    apEvent->SetHandled(HR_HANDLED_STOP);
}
}   // namespace f4m_140f49160

// @f4 0x140f4a120
// SneakHandler::HandleEvent   playercontrols.cpp:2218
namespace f4m_140f4a130 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

class IDEvent
{
public:
    virtual ~IDEvent();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t uiUnknown20;   // meaning unknown
    uint32_t uiUnknown24;   // set to 2 once the event is handled (meaning is a guess)
    BSFixedString strUserEvent;
    uint64_t uiUnknown30;   // meaning unknown
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

class TutorialEvent
{
public:
    TutorialEvent(const BSFixedString& arEventName) : strEventName(arEventName), uiUnknown08(0) {}

    BSFixedString strEventName;
    uint64_t uiUnknown08;   // meaning unknown
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_SNEAK = 0x30 };

struct ActionInput
{
    enum ACTIONPRIORITY { kPriority2 = 2 };
};

class PlayerCharacterState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint32_t uiUnknown130;   // meaning unknown
    uint32_t uiMoveFlags;   // bits 0x3800 hold the sneak state (guess)

    bool IsSneaking() const { return (uiMoveFlags & 0x3800) == 0x800; }
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class UI
{
public:

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    BSTEventSource<TutorialEvent> kTutorialEventSource;
};

class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();

    uint64_t uiUnknown08;   // meaning unknown
};

class SneakHandler : public PlayerInputHandler
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

extern PlayerCharacterState* pPlayer;

extern PlayerControls* DAT_1459da218; // PlayerControls::pinstanceS (unbound in the map)
extern UI* DAT_1458d0898; // UI::pinstanceS (unbound in the map)

// src: PC_PDB_2019 0x140f4a130
void SneakHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        if (DAT_1459da218->DoAction(DEFAULT_OBJECT_SNEAK, ActionInput::kPriority2))
        {
            DAT_1458d0898->kTutorialEventSource.Notify(TutorialEvent(BSFixedString(pPlayer->IsSneaking() ? "SneakModeExited" : "SneakModeEntered")));
        }
    }
    const_cast<ButtonEvent*>(apEvent)->uiUnknown24 = 2;
}
}   // namespace f4m_140f4a130

// @f4 0x140f4aab0
// ActivateHandler::HandleNormalActivate   playercontrols.cpp:1931
namespace f4m_140f4aac0 {
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledResult { HR_UNHANDLED, HR_HANDLED_CONTINUE, HR_HANDLED_STOP };

    unsigned eDevice;
    int deviceID;
    unsigned eEventType;
    InputEvent* pNext;
    unsigned uiTimeCode;
    mutable HandledResult eHandled;

    void SetHandled(HandledResult result) const { eHandled = result; }
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;

    bool IsDown() const { return fValue != 0.0f; }
    bool IsPressed() const { return IsDown() && fHeldDownSecs == 0.0f; }
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }
    bool IsHeld(float seconds) const { return IsDown() && fHeldDownSecs >= seconds; }
};

class BSInputEnableLayer;
class PlayerCharacter;
struct PlayerControlsData;

struct ActivateHandler
{
    unsigned char inputEventUser[0x10];
    PlayerControlsData* rData;
    bool InQuickContainer;
    unsigned char heldState[0xF];
    BSInputEnableLayer* spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;

    void HandleNormalActivate(const ButtonEvent* apEvent);
    void DisableInput();
    bool CanActivateRegisteredPress(const PlayerCharacter& player) const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned iBits;
};

template<class T, class Handle>
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ReferenceHandle GetHandle();

    template<class T>
    T* As()
    {
        return cFormType == T::FORM_TYPE ? static_cast<T*>(this) : nullptr;
    }

    unsigned char referenceData[0xe0];
};

enum GunState : unsigned { GUN_STATE_SIGHTED = 6, GUN_STATE_FIRING_SIGHTED = 8 };

class ActorState
{
public:
    virtual ~ActorState();
    unsigned nMoveMode : 14;
    unsigned nFlyState : 3;
    unsigned nLifeState : 4;
    unsigned movementFlags : 11;
    unsigned combatFlags : 14;
    GunState nGunState : 4;
    unsigned interactionFlags : 14;

    GunState GetGunState() const
    {
        return nGunState;
    }

    bool IsSighting() const
    {
        // Q14: A single offset mask recognizes both sighted gun states.
        const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
        const unsigned stateOffset = GetGunState() - GUN_STATE_SIGHTED;
        return (stateOffset & ~firingOffset) == 0;
    }
};

struct MagicTarget
{
    virtual ~MagicTarget();
    void* postUpdateDispelList;
    unsigned char ucFlags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    enum { FORM_TYPE = 0x41 };

    bool IsOnMount() const;
    bool IsJumping();
    bool IsFalling();
    bool GetCanDoFavor(bool) const;
    void SetCommandState(bool, bool);
};

enum GrabType { GRAB_NONE, GRAB_NORMAL };

class PlayerCharacter : public Actor
{
public:
    unsigned char playerState[0xbb0];
    GrabType eGrabType;

    GrabType GetGrabType() const { return eGrabType; }

    Actor* GetActorDoingPlayerCommand();
    void GetAutoAimActor(NiPointer<Actor>&) const;
    bool ActivatePickRef();
    void StartGrabObject();
    void EndGrabObject();
};

template<class T>
struct HandleSmartPointer : NiPointer<T>
{
    using NiPointer<T>::m_pObject;

    explicit HandleSmartPointer(T* object)
    {
        m_pObject = object;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~HandleSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    void AssignTo(NiPointer<T>& destination) const
    {
        T* oldObject = destination.m_pObject;
        if (oldObject != m_pObject)
        {
            if (m_pObject)
                m_pObject->IncRefCount();
            destination.m_pObject = m_pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }
};

struct VATS
{
    unsigned char targetingState[0x40];
    unsigned eMode;
};

struct MenuTopicManager
{
    unsigned char topicState[0x4c];
    bool bMenuOpen;
};

class PlayerControls
{
public:
    unsigned char controlState[0x8a];
    bool bTogglePOV;
};

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ReferenceHandle&, NiPointer<T>&);

    static NiPointer<T> Resolve(const ReferenceHandle& handle, NiPointer<T>& pointer)
    {
        pointer.m_pObject = nullptr;
        GetSmartPointer(handle, pointer);
        return pointer;
    }
};

class ViewCasterBase
{
public:
    ReferenceHandle QActivatePickRef() const;
};

class ViewCaster : public ViewCasterBase
{
};

class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
};

class BGSSoundDescriptorForm;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor&);
    bool IsExitLocationClear(const Actor&, TESObjectREFR**);
    void SwitchFromPowerArmorStart(Actor&);
}

namespace ActorUtils
{
    bool PlayerCanCommandHealTarget(const Actor&);
}

namespace TESAudio
{
    BGSSoundDescriptorForm* GetNoActivationSound();
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm*, bool);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char*, const char*, bool, bool);
}

extern unsigned DAT_145ad42d8;
extern BSFixedString DAT_145ad42d0;
extern const char DAT_142d490b0[];  // "ForceRelease"
extern float DAT_14379a840;
extern float DAT_14379a8e8;
extern ReferenceHandle BSUntypedPointerHandle_hNull;
extern const char* DAT_143730d00;
extern MenuTopicManager* DAT_1458ceb30;
extern BSInputEnableManager* DAT_1458d0780;
extern VATS* DAT_1458e2a30;
extern ViewCaster* DAT_1458e2b30;
extern PlayerControls* DAT_1459da218;
extern bool CompanionListener_CompanionModeActiveS;
extern unsigned CompanionListener_CurrCompanion;
extern NiPointer<PlayerCharacter> pPlayer;

void BSFixedString_ctor(BSFixedString*, const char*);
void QForceRelease_2_destroy_ForceReleaseStr();
int atexit_f(void (*)());

inline bool ActivateHandler::CanActivateRegisteredPress(const PlayerCharacter& player) const
{
    // Q14: Keep the gun-state snapshot separate from the registration test.
    const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
    const unsigned stateOffset = player.GetGunState() - GUN_STATE_SIGHTED;
    return bPressRegistered && (stateOffset & ~firingOffset) != 0;
}

// src: PC_PDB_2019 0x140f4aac0
void ActivateHandler::HandleNormalActivate(const ButtonEvent* apEvent)
{
    if (!(DAT_145ad42d8 & 1))
    {
        DAT_145ad42d8 |= 1;
        BSFixedString_ctor(&DAT_145ad42d0, DAT_142d490b0);
        atexit_f(QForceRelease_2_destroy_ForceReleaseStr);
    }

    if (apEvent->QUserEvent().pData == DAT_145ad42d0.pData)
        return;

    if (apEvent->IsPressed())
    {
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
    }

    if (apEvent->IsPressed() && !InQuickContainer)
    {
        bPressRegistered = true;
    }
    else if (!bButtonHoldDebounceGrab && apEvent->IsHeld(DAT_14379a840) &&
        !pPlayer->GetActorDoingPlayerCommand() && DAT_1458d0780->OtherEventEnabled(0x80))
    {
        if (pPlayer->eGrabType == GRAB_NONE)
        {
            pPlayer->StartGrabObject();
            bHeldButtonActionSuccess = pPlayer->eGrabType != GRAB_NONE;
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        bButtonHoldDebounceGrab = true;
    }

    NiPointer<TESObjectREFR> sppickRef;
    auto pickedObject = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Resolve(
        DAT_1458e2b30->QActivatePickRef(), sppickRef);

    if (!bButtonHoldDebounceExitPowerArmor && apEvent->IsHeld(DAT_14379a8e8) &&
        !pPlayer->GetActorDoingPlayerCommand())
    {
        const bool canExitWithTarget =
            DAT_1458e2b30->QActivatePickRef().iBits == BSUntypedPointerHandle_hNull.iBits ||
            pickedObject.m_pObject->As<Actor>() != nullptr;

        if (pPlayer->eGrabType == GRAB_NONE && canExitWithTarget && !bHeldButtonActionSuccess &&
            PowerArmor::QActorInPowerArmor(*pPlayer) && !pPlayer->IsJumping() &&
            !pPlayer->IsFalling() && !pPlayer->IsOnMount() &&
            DAT_1458e2a30->eMode == 0)
        {
            if (!pPlayer->IsSighting() && !DAT_1459da218->bTogglePOV)
            {
                if (PowerArmor::IsExitLocationClear(*pPlayer, nullptr))
                {
                    PowerArmor::SwitchFromPowerArmorStart(*pPlayer);
                    bPressRegistered = false;
                }
                else
                {
                    UIUtils::PlayMenuSound(TESAudio::GetNoActivationSound(), true);
                    SendHUDMessage::ShowHUDMessage(DAT_143730d00, nullptr, true, true);
                }
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            bHeldButtonActionSuccess = true;
        }
        bButtonHoldDebounceExitPowerArmor = true;
    }

    if (apEvent->IsReleased())
    {
        NiPointer<Actor> spCompanionActor = { nullptr };
        pPlayer->GetAutoAimActor(spCompanionActor);
        if (!spCompanionActor.m_pObject && pickedObject.m_pObject)
        {
            Actor* actor = pickedObject.m_pObject->As<Actor>();
            if (actor)
            {
                HandleSmartPointer<Actor>(actor).AssignTo(spCompanionActor);
                pickedObject = sppickRef;
            }
        }
        const bool commandCompanion = spCompanionActor.m_pObject &&
            spCompanionActor.m_pObject->GetCanDoFavor(true) &&
            pickedObject.m_pObject == spCompanionActor.m_pObject &&
            !ActorUtils::PlayerCanCommandHealTarget(*spCompanionActor.m_pObject);

        if (pPlayer->GetActorDoingPlayerCommand() && pPlayer->ActivatePickRef())
        {
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (commandCompanion)
        {
            if (spCompanionActor.m_pObject->nLifeState != 7 &&
                !DAT_1458ceb30->bMenuOpen)
            {
                spCompanionActor.m_pObject->SetCommandState(true, false);
                const ReferenceHandle companionHandle = spCompanionActor.m_pObject->GetHandle();
                CompanionListener_CurrCompanion = companionHandle.iBits;
                CompanionListener_CompanionModeActiveS = true;
                bHeldButtonActionSuccess = pPlayer->GetActorDoingPlayerCommand() != nullptr;
                if (pPlayer->eGrabType == GRAB_NORMAL)
                    pPlayer->EndGrabObject();
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (!bHeldButtonActionSuccess)
        {
            const NiPointer<PlayerCharacter> player = pPlayer;
            if (player->GetGrabType() == GRAB_NORMAL)
            {
                player->EndGrabObject();
                apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            }
            else if (CanActivateRegisteredPress(*player))
            {
                DisableInput();
                apEvent->SetHandled(pPlayer->ActivatePickRef() ?
                    InputEvent::HR_HANDLED_STOP : InputEvent::HR_HANDLED_CONTINUE);
            }
        }
        bPressRegistered = false;
        if (spCompanionActor.m_pObject)
        {
            spCompanionActor.m_pObject->DecRefCount();
            pickedObject = sppickRef;
        }
    }
    if (pickedObject.m_pObject)
        pickedObject.m_pObject->DecRefCount();
}
}   // namespace f4m_140f4aac0
