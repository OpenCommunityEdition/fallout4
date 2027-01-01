#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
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

extern char g_pLoadingMenuNameA[];

class LoadingMenu : public GameMenuBase {
public:
    LoadingMenu(const UIMessage &);
    virtual ~LoadingMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ThumbstickEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual void MapCodeObjectFunctions();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &params);

    static void SetLoadGamePlayerInfo(unsigned int auiLevel, float afProgress, float afThreshold) {
        uiLoadGameLevel = auiLevel;
        fLoadGameLevelProgress = afProgress;
        fLoadGameLevelThreshold = afThreshold;
    }

    bool IsValidLoadScreen(TESLoadScreen *apScreen) const;
    static void SetLoadingToMainMenu(bool abFlag) { bLoadingToMainMenu_S = abFlag; }
    static void SetLoadingNewGame(bool abFlag) { bLoadingToNewGame_S = abFlag; }
    static void SetToSpinnerOnly(bool abFlag) { bSetToSpinnerOnly_S = abFlag; }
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
    void AdjustPan(const NiPoint2 &arDelta);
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
    BGSLocation *pLoadLocation;
    TESLoadScreen *pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen *> ValidScreensA;
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hForegroundModel;
    NiAVObject *pZoomTarget;
    ImageSpaceLUTData LUT;
    unsigned int uiNumNonDefaultScreens;
    float fModelAggregateRotation;
    float fModelMinAggregateRotation;
    float fModelMaxAggregateRotation;
    float fFrameTimeDelta;
    float CurrentZoom;
    float MinZoom;
    float MaxZoom;
    float HorizontalBound;
    float VerticalBound;
    float VerticalBoundOffset;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima;
    NiPoint2 CalcedPanMinima;
    unsigned __int64 LastAdvanceMovieTime;
    unsigned __int64 LastUserInteractTime;
    unsigned __int64 LastPanTime;
    unsigned __int64 LastRotationTime;
    unsigned __int64 LastZoomTime;
    BSSoundHandle hRotationSoundLoop;
    BSSoundHandle hZoomSoundLoop;
    const BGSModelMaterialSwap *pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    unsigned int NumFrames;
    bool bLoadingIntoInterior;
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;
    bool ModelRequested;
    bool PCKeysDebounced;
};
