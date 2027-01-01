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

extern char g_pLockpickingMenuNameA[];

class LockpickingMenu : public GameMenuBase {
public:
    LockpickingMenu(const UIMessage &);
    virtual ~LockpickingMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual bool OnButtonEventRelease(const BSFixedString &arEventName);
    static void OpenLockpickingMenu(TESObjectREFR *apLockedRef);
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
    void PlayAnimation(NiControllerManager *apAnimManager, NiControllerSequence *apAnim);
    void UpdateAnimations();
    void OnAnimationFinished(NiControllerSequence *apAnimComplete);
    void CalculateDamagePickAngle();
    void DamageLockpick();
    void RotateLockpick(float afAngleDelta);
    void RotateLockpickModel(float afAngle);
    void RotateLock(float afAngleDelta);
    void RotateLockModel(float afAngle);
    void RotateLockInputHelper(float afInputVal);
    bool CheckForLockpickingCrime();
private:
    static TESObjectREFR *pLockTarget_S;
    static LOCK_LEVEL eLockLevel_S;
    static float fPickHealth_S;
    static unsigned int uiRotateLockRumbleID_S;
    static unsigned int uiPickDamageRumbleID_S;
    NiMatrix3 OrigPickRotate;
    NiPoint3 OrigPickTranslate;
    NiControllerManager *pLockAnimManager;
    NiControllerSequence *pLockIntroAnim;
    NiControllerSequence *pLockRotateAnim;
    NiControllerManager *pPickAnimManager;
    NiControllerSequence *pPickIntroAnim;
    NiControllerSequence *pPickBendAnim;
    NiControllerSequence *pPickBreakAnim;
    NiControllerSequence *pCurrPickAnim;
    NiControllerSequence *pCurrLockAnim;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hLockModel;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hPickModel;
    NiPointer<NiNode> spLockRoot;
    float fCurrPickAnimElapsedSecs;
    float fCurrLockAnimElapsedSecs;
    float fPickAngle;
    float fLockAngle;
    float fLockDamagePickAngle;
    float fPickBreakSecs;
    BSSoundHandle hPickTensionSound;
    float fSweetSpotCenter;
    float fSweetSpotLength;
    float fPartialPickLength;
    unsigned int uiPicksBroken;
    bool bModelsInit;
    bool bAnimating;
    bool bTurningLock;
    bool bMenuCleanedUp;
    bool bTutorialMenuOpening;
    bool bCrimeDetected;
    bool VATSWasEnabled;
    bool VATSDepthTestMask;
};
