#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradataobjects.h"

class BSFixedString;
class ButtonEvent;
class InputEvent;
class MouseMoveEvent;
class NiControllerManager;
class NiControllerSequence;
class NiNode;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

namespace LocksPicked {

struct Event {
};

}  // namespace LocksPicked

class LockpickingMenu : public GameMenuBase {
public:
    LockpickingMenu(const UIMessage &);
    virtual ~LockpickingMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString & arEventName);
    static void OpenLockpickingMenu(TESObjectREFR * apLockedRef);
protected:
    void Init3DElements();
    void CleanupMenu();
    NiPoint3 GetLockCenterOffset();
    void SendLockInfoToMenu();
    void CreateSweetSpot();
    void ResetLock();
    static unsigned int GetNumLockpicks();
    void PlayPickIntroAnimation();
    void OnLockOpen();
    void PlayAnimation(NiControllerManager * apAnimManager, NiControllerSequence * apAnim);
    void UpdateAnimations();
    void OnAnimationFinished(NiControllerSequence * apAnimComplete);
    void CalculateDamagePickAngle();
    void DamageLockpick();
    void RotateLockpick(float afAngleDelta);
    void RotateLockpickModel(float afAngle);
    void RotateLock(float afAngleDelta);
    void RotateLockModel(float afAngle);
    void RotateLockInputHelper(float afInputVal);
    bool CheckForLockpickingCrime();
private:
    static TESObjectREFR * pLockTarget_S;
    static LOCK_LEVEL eLockLevel_S;
    static float fPickHealth_S;
    static unsigned int uiRotateLockRumbleID_S;
    static unsigned int uiPickDamageRumbleID_S;
    NiMatrix3 OrigPickRotate;  // 0xe0
    NiPoint3 OrigPickTranslate;  // 0x110
    NiControllerManager * pLockAnimManager;  // 0x120
    NiControllerSequence * pLockIntroAnim;  // 0x128
    NiControllerSequence * pLockRotateAnim;  // 0x130
    NiControllerManager * pPickAnimManager;  // 0x138
    NiControllerSequence * pPickIntroAnim;  // 0x140
    NiControllerSequence * pPickBendAnim;  // 0x148
    NiControllerSequence * pPickBreakAnim;  // 0x150
    NiControllerSequence * pCurrPickAnim;  // 0x158
    NiControllerSequence * pCurrLockAnim;  // 0x160
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hLockModel;  // 0x168
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hPickModel;  // 0x170
    NiPointer<NiNode> spLockRoot;  // 0x178
    float fCurrPickAnimElapsedSecs;  // 0x180
    float fCurrLockAnimElapsedSecs;  // 0x184
    float fPickAngle;  // 0x188
    float fLockAngle;  // 0x18c
    float fLockDamagePickAngle;  // 0x190
    float fPickBreakSecs;  // 0x194
    BSSoundHandle hPickTensionSound;  // 0x198
    float fSweetSpotCenter;  // 0x1a0
    float fSweetSpotLength;  // 0x1a4
    float fPartialPickLength;  // 0x1a8
    unsigned int uiPicksBroken;  // 0x1ac
    bool bModelsInit;  // 0x1b0
    bool bAnimating;  // 0x1b1
    bool bTurningLock;  // 0x1b2
    bool bMenuCleanedUp;  // 0x1b3
    bool bTutorialMenuOpening;  // 0x1b4
    bool bCrimeDetected;  // 0x1b5
    bool VATSWasEnabled;  // 0x1b6
    bool VATSDepthTestMask;  // 0x1b7
};
