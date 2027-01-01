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
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    void SetProcessInputEvent(LooksInputRepeatHandler::InputSource aSource, bool aSetting);
    bool QProcessInputEvent(LooksInputRepeatHandler::InputSource aSource);
    const BSFixedString & QLastButtonPressed(LooksInputRepeatHandler::InputSource aSource) const;
    void SetSculptMode(bool abVal);
    bool QInSculptMode() const;
    void SetFeatureMode(bool abVal);
    void SetBumpersRepeat(bool abVal);
protected:
    LooksInputRepeatHandler & operator=(const LooksInputRepeatHandler &);
    float RepeatTimerA[3];  // 0x10
    const float fLongRepeatRate;  // 0x1c
    const float fShortRepeatRate;  // 0x20
    const BSFixedString * pLastEventA[3];  // 0x28
    bool ProcessInputEventA[3];  // 0x40
    bool SculptMode;  // 0x43
    bool FeatureMode;  // 0x44
    bool BumpersRepeat;  // 0x45
};

class LooksMenuEventHelper : public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<LooksMenuEvent> {
public:
    void SendEvent(LooksMenuEvent::EventType aeType);
};

class LooksMenu : public GameMenuBase, public BSTEventSink<ChargenCharacterUpdateEvent> {
public:
    struct QueuedPresetIntensityChangeData {
        QueuedPresetIntensityChangeData();
        void Clear();
        unsigned int uiRegion;  // 0x0
        float fIntensity;  // 0x4
    };
    struct QueuedSaveData {
        QueuedSaveData();
        void Clear();
        BGSChargenUtils::UndoType Type;  // 0x0
        unsigned int Region;  // 0x4
    };
    LooksMenu(const UIMessage &);
    virtual ~LooksMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const MouseMoveEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual BSEventNotifyControl ProcessEvent(const ChargenCharacterUpdateEvent &, BSTEventSource<ChargenCharacterUpdateEvent> *);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & aParams);
    void ClearBoneRegionTint();
    void CommitCharacterPresetChange(unsigned int aNewPreset);
    static void ThrowPick();
protected:
    void InitializeControls();
    void AddControl(Scaleform::GFx::Value & entryList, const char * pLabel, unsigned int uiChangeType);
    void InitializeBoneRegions();
    bool ChangeHeadPart(BGSHeadPart::HeadPartType aeType, unsigned int aNewIndex);
    void ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity);
    void UpdateLookTarget();
    void ComputeWeightPoint(const NiPoint2 & arCurrLoc);
    void MoveAroundBody(float aDelta);
    void MoveHead(float aDeltaYaw, float aDeltaPitch);
    void MoveSculptCursor(float aX, float aY);
private:
    static unsigned int uiSelectedCharacter;
    static unsigned int uiPickedRegionMask;
    static NiPoint2 CursorLocation;
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> spInputLayer;  // 0xe8
    LooksInputRepeatHandler InputRepeatHandler;  // 0xf0
    std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> > pBracketExtents;  // 0x138
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hFacePickMask[2];  // 0x140
    unsigned int uiCurrentRegionID;  // 0x150
    unsigned int uiLastRegionID;  // 0x154
    LooksMenu::QueuedPresetIntensityChangeData QueuedPresetIntensityChange[2];  // 0x158
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> QueuedHeadPartChange[2];  // 0x168
    unsigned int QueuedEyeColorChange[2];  // 0x1c8
    unsigned int QueuedHairColorChange[2];  // 0x1d0
    unsigned int QueuedSkinColorChange[2];  // 0x1d8
    LooksMenu::QueuedSaveData QueuedSave;  // 0x1e0
    NiPointer<TESObjectREFR> spLookTarget;  // 0x1e8
    NiPointer<TESObjectREFR> spMirrorTarget;  // 0x1f0
    unsigned __int64 LastFaceUpdateTime;  // 0x1f8
    float fLookAtOnGain;  // 0x200
    bool DirtyA[2];  // 0x204
    bool ChangesCanceled;  // 0x206
    bool QueueHeadtracking;  // 0x207
    bool MotionBlurActive;  // 0x208
    bool LeftMouseDrag;  // 0x209
    bool RightMouseDrag;  // 0x20a
    NiPoint2 OldMousePosition;  // 0x20c
};
