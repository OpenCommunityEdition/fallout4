#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/imagespacedata.h"
#include "game/gameenums.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "scaleform/gfx/gfx_player.h"

class BGSLocation;
class BGSModelMaterialSwap;
class BSTArrayHeapAllocator;
class ButtonEvent;
class InputEvent;
class NiAVObject;
class NiNode;
class TESLoadScreen;
class TESModel;
class ThumbstickEvent;
class UIMessage;
template <class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class LoadingMenu : public GameMenuBase {
public:
    LoadingMenu(const UIMessage &);
    virtual ~LoadingMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage & arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ThumbstickEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params & params);
    static void SetLoadGamePlayerInfo(unsigned int auiLevel, float afProgress, float afThreshold);
    bool IsValidLoadScreen(TESLoadScreen * apScreen) const;
    static void SetLoadingToMainMenu(bool abFlag);
    static void SetLoadingNewGame(bool abFlag);
    static void SetToSpinnerOnly(bool abFlag);
    static void StartTestingLoadingMenu();
    static void StopTestingLoadingMenu();
    static void Render();
protected:
    void InitForegroundModel();
    void InitLighting();
    void InitializeSounds();
    void UpdateSounds(unsigned __int64 aTime, bool aAutoRotating);
    void ReleaseSounds();
    void SetForegroundModel(const TESModel *, float, NiPoint3, NiPoint3, const char *, float, float);
    void SendLoadingText();
    void PopulateLoadScreens();
    void RotateModel(float afDelta);
    void AdjustPan(const NiPoint2 & arDelta);
    void AdjustZoom(float aDelta);
    void InitModel();
    void ToggleHoloMode();
private:
    static unsigned int uiLoadGameLevel;
    static float fLoadGameLevelProgress;
    static float fLoadGameLevelThreshold;
    static bool bTestingLoadingMenu_S;
    static bool bLoadingToMainMenu_S;
    static bool bLoadingToNewGame_S;
    static bool bSetToSpinnerOnly_S;
    static bool bInitForegroundModel;
    static NiPointer<NiAVObject> spModel;
    BGSLocation * pLoadLocation;  // 0xe0
    TESLoadScreen * pArtScreen;  // 0xe8
    ProcessObjectsCheck Upgrader;  // 0xf0
    BSTArray<TESLoadScreen *, BSTArrayHeapAllocator> ValidScreensA;  // 0x100
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hForegroundModel;  // 0x118
    NiAVObject * pZoomTarget;  // 0x120
    ImageSpaceLUTData LUT;  // 0x128
    unsigned int uiNumNonDefaultScreens;  // 0x198
    float fModelAggregateRotation;  // 0x19c
    float fModelMinAggregateRotation;  // 0x1a0
    float fModelMaxAggregateRotation;  // 0x1a4
    float fFrameTimeDelta;  // 0x1a8
    float CurrentZoom;  // 0x1ac
    float MinZoom;  // 0x1b0
    float MaxZoom;  // 0x1b4
    float HorizontalBound;  // 0x1b8
    float VerticalBound;  // 0x1bc
    float VerticalBoundOffset;  // 0x1c0
    NiMatrix3 InitialRotation;  // 0x1d0
    NiPoint2 CalcedPanMaxima;  // 0x200
    NiPoint2 CalcedPanMinima;  // 0x208
    unsigned __int64 LastAdvanceMovieTime;  // 0x210
    unsigned __int64 LastUserInteractTime;  // 0x218
    unsigned __int64 LastPanTime;  // 0x220
    unsigned __int64 LastRotationTime;  // 0x228
    unsigned __int64 LastZoomTime;  // 0x230
    BSSoundHandle hRotationSoundLoop;  // 0x238
    BSSoundHandle hZoomSoundLoop;  // 0x240
    const BGSModelMaterialSwap * pModelMaterialSwap;  // 0x248
    NiPoint3 ModelInitialRotation;  // 0x250
    NiPoint3 ModelTranslationOffset;  // 0x25c
    float ModelScale;  // 0x268
    unsigned int NumFrames;  // 0x26c
    bool bLoadingIntoInterior;  // 0x270
    bool bMenuAdded;  // 0x271
    bool LeftButtonDown;  // 0x272
    bool RightButtonDown;  // 0x273
    bool AllowRotation;  // 0x274
    bool AutoRotate;  // 0x275
    bool AutoRotateInvert;  // 0x276
    bool HoloMode;  // 0x277
    bool bLoadScreenShown;  // 0x278
    bool LeftStickReady;  // 0x279
    bool RightStickReady;  // 0x27a
    bool LeftStickWasPreviouslyActive;  // 0x27b
    bool RightStickWasPreviouslyActive;  // 0x27c
    bool ModelRequested;  // 0x27d
    bool PCKeysDebounced;  // 0x27e
};
