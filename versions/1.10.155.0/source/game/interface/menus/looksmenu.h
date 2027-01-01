#pragma once
#include <memory>
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputevent.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/misc/chargenutils.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/character/bgsheadpart.h"

class BSFixedString;
class BSGFxShaderFXTarget;
class BSInputEnableLayer;
class ButtonEvent;
class InputEvent;
class LooksMenuEventHelper;
class MouseMoveEvent;
class NiTexture;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;
struct ChargenCharacterUpdateEvent;
struct LooksInputRepeatHandler;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
namespace Scaleform { namespace GFx { class Value; }}

struct LooksInputRepeatHandler : public BSInputEventUser {
    enum InputSource {
        IS_BUTTON,
        IS_DPAD_X,
        IS_DPAD_Y,
        IS_COUNT,
    };
protected:
    LooksInputRepeatHandler(const LooksInputRepeatHandler &);
public:
    LooksInputRepeatHandler();
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    void SetProcessInputEvent(LooksInputRepeatHandler::InputSource aSource, bool aSetting) { ProcessInputEventA[aSource] = aSetting; }
    bool QProcessInputEvent(LooksInputRepeatHandler::InputSource aSource) { return ProcessInputEventA[aSource]; }
    const BSFixedString &QLastButtonPressed(LooksInputRepeatHandler::InputSource aSource) const { return *pLastEventA[aSource]; }
    void SetSculptMode(bool abVal);
    bool QInSculptMode() const { return SculptMode; }
    void SetFeatureMode(bool abVal);
    void SetBumpersRepeat(bool abVal);
protected:
    LooksInputRepeatHandler &operator=(const LooksInputRepeatHandler &);
    float RepeatTimerA[3];
    const float fLongRepeatRate;
    const float fShortRepeatRate;
    const BSFixedString *pLastEventA[3];
    bool ProcessInputEventA[3];
    bool SculptMode;
    bool FeatureMode;
    bool BumpersRepeat;
};

class LooksMenuEventHelper : public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
        public BSTEventSource<LooksMenuEvent> {
public:
    void SendEvent(LooksMenuEvent::EventType aeType) { Notify(LooksMenuEvent(aeType)); }
};

extern char g_pLooksMenuNameA[];

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        QueuedPresetIntensityChangeData() : uiRegion(UINT_MAX), fIntensity(0.0f) {}

        void Clear() {
            uiRegion = UINT_MAX;
            fIntensity = 0.0f;
        }

        unsigned int uiRegion;
        float fIntensity;
    };
    struct QueuedSaveData {
        QueuedSaveData() : Type(BGSChargenUtils::UNDO_NONE), Region(0) {}

        void Clear() {
            Type = BGSChargenUtils::UNDO_NONE;
            Region = 0;
        }

        BGSChargenUtils::UndoType Type;
        unsigned int Region;
    };
    LooksMenu(const UIMessage &);
    virtual ~LooksMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void HandleEvent(const MouseMoveEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual BSEventNotifyControl ProcessEvent(const ChargenCharacterUpdateEvent &, BSTEventSource<ChargenCharacterUpdateEvent> *);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &aParams);
    void ClearBoneRegionTint();
    void CommitCharacterPresetChange(unsigned int aNewPreset);
    static void ThrowPick();
protected:
    void InitializeControls();
    void AddControl(Scaleform::GFx::Value &entryList, const char *pLabel, unsigned int uiChangeType);
    void InitializeBoneRegions();
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, unsigned int aNewIndex);
    void ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity);
    void UpdateLookTarget();
    void ComputeWeightPoint(const NiPoint2 &arCurrLoc);
    void MoveAroundBody(float aDelta);
    void MoveHead(float aDeltaYaw, float aDeltaPitch);
    void MoveSculptCursor(float aX, float aY);
private:
    static unsigned int uiSelectedCharacter;
    static unsigned int uiPickedRegionMask;
    static NiPoint2 CursorLocation;
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;
    LooksInputRepeatHandler InputRepeatHandler;
    std::unique_ptr<BSGFxShaderFXTarget> pBracketExtents;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hFacePickMask[2];
    unsigned int uiCurrentRegionID;
    unsigned int uiLastRegionID;
    LooksMenu::QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int> QueuedHeadPartChange[2];
    unsigned int QueuedEyeColorChange[2];
    unsigned int QueuedHairColorChange[2];
    unsigned int QueuedSkinColorChange[2];
    LooksMenu::QueuedSaveData QueuedSave;
    NiPointer<TESObjectREFR> spLookTarget;
    NiPointer<TESObjectREFR> spMirrorTarget;
    unsigned __int64 LastFaceUpdateTime;
    float fLookAtOnGain;
    bool DirtyA[2];
    bool ChangesCanceled;
    bool QueueHeadtracking;
    bool MotionBlurActive;
    bool LeftMouseDrag;
    bool RightMouseDrag;
    NiPoint2 OldMousePosition;
};

namespace LooksMenuUtils {

void PreCacheCharGenData();
void ClearCachedCharGenData();
void ShowLooksMenu(TESObjectREFR *apTarget, unsigned int aMode, TESObjectREFR *apFemaleSpouse, TESObjectREFR *apMaleSpouse,
                   TESObjectREFR *apVendor);

}  // namespace LooksMenuUtils
