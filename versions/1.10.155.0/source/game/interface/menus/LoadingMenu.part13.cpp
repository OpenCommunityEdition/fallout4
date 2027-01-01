// @f4 0x1412966a0
// LoadingMenu::LoadingMenu   loadingmenu.cpp:190
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Scaleform_GFx_Value.h"
#include <math.h>
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>

using Scaleform::GFx::Value;
using Scaleform::GFx::Movie;
class BSGFxShaderFXTarget;
class BSScaleformManager;
class BackgroundScreenModel;
class ImageSpaceManager;
class ControlMap;
class HUDModeType;
class UIMessage;
class BGSLocation;
class TESLoadScreen;
class NiAVObject;
class BGSModelMaterialSwap;
class BSFixedStringCS;

namespace Scaleform {
    template<class T> class Ptr {
    public:
        T* pObject;
        T& operator*() const { return *pObject; }
    };
    namespace GFx { class Movie { public: enum ScaleModeType : int; }; }
}
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    unsigned refCount;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEnabled;
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Value menuObj;
    Scaleform::Ptr<Movie> uiMovie;
    char menuNames[0x10];
    unsigned menuFlags;
    unsigned menuState[2];
    unsigned char depthPriority;
    unsigned inputContext;
};
class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
public:
    virtual ~GameMenuBase();
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    char displayState[0x50];
};
class ProcessObjectsCheck {
public:
    ProcessObjectsCheck();
    void* state[2];
};
struct ImageSpaceLUTData {
    ImageSpaceLUTData();
    BSFixedString name;
    char lutSettings[0x18];
    float weight;
    char colorSettings[0x4c];
};
class BSSoundHandle {
public:
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    void Reset() { iSoundID = ~0u; bAssumeSuccess = false; eState = 0; }
};
class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class Resource, class Args> class Entry;
    template<class EntryType, class DB> class RHandleType {
    public:
        RHandleType() : entry(0) {}
        EntryType* entry;
    };
}
typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;
class LoadingMenu : public GameMenuBase {
public:
    LoadingMenu(const UIMessage&);
    virtual ~LoadingMenu();
    BGSLocation* pLoadLocation;
    TESLoadScreen* pArtScreen;
    ProcessObjectsCheck Upgrader;
    BSTArray<TESLoadScreen*, BSTArrayHeapAllocator> ValidScreensA;
    ModelHandle hForegroundModel;
    NiAVObject* pZoomTarget;
    ImageSpaceLUTData LUT;
    unsigned uiNumNonDefaultScreens;
    float fModelAggregateRotation, fModelMinAggregateRotation, fModelMaxAggregateRotation, fFrameTimeDelta;
    float CurrentZoom, MinZoom, MaxZoom, HorizontalBound, VerticalBound, VerticalBoundOffset;
    NiMatrix3 InitialRotation;
    NiPoint2 CalcedPanMaxima, CalcedPanMinima;
    unsigned __int64 LastAdvanceMovieTime, LastUserInteractTime, LastPanTime, LastRotationTime, LastZoomTime;
    BSSoundHandle hRotationSoundLoop, hZoomSoundLoop;
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation, ModelTranslationOffset;
    float ModelScale;
    unsigned NumFrames;
    bool bLoadingIntoInterior, bMenuAdded, LeftButtonDown, RightButtonDown, AllowRotation;
    bool AutoRotate, AutoRotateInvert, HoloMode, bLoadScreenShown, LeftStickReady, RightStickReady;
    bool LeftStickWasPreviouslyActive, RightStickWasPreviouslyActive, ModelRequested, PCKeysDebounced;
};

class BSScaleformManager {
public:
    bool LoadMovie(IMenu& arMenu, Scaleform::Ptr<Movie>& aspMovie, const char* apMenuName,
                  const char* apMenuObjPath, Movie::ScaleModeType aeScaleMode, float afBackgroundAlpha);
};
extern bool Value_ObjectInterface_GetMember(Value::ObjectInterface*, void*, const char*, Value*, bool);
extern bool Value_ObjectInterface_SetMember(Value::ObjectInterface*, void*, const char*, const Value&, bool);
extern void Value_ObjectInterface_ObjectRelease(Value::ObjectInterface*, Value*, void*);
// The call takes the address of the owning pointer slot and fills it in place.
extern void BSGFxObject_make_unique_ptr(BSGFxShaderFXTarget*&, Movie&, const char (&)[22]);
// The filter takes its HUD color selector in a 32-bit argument.
extern void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(BSGFxShaderFXTarget*, int, float);
extern const HUDModeType& HUDMode_QLoading();
extern void SendHUDMessage_PushHudMode(const HUDModeType&);
extern void BackgroundScreenModel_Show(BackgroundScreenModel*, bool, bool);
extern void LoadingMenu_InitializeSounds(LoadingMenu*);
extern void ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager*, const ImageSpaceLUTData*);
extern void DrawWorld_SetDoTiledLighting(bool);
extern bool Value_ObjectInterface_Invoke(Value::ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
// Each button lookup passes the input device as a 32-bit value.
extern bool ControlMap_GetButtonNameFromUserEvent(ControlMap*, const BSFixedString&, int, unsigned, BSFixedStringCS&);
extern const char DAT_142d1b420[], DAT_142d8a388[];
extern BSScaleformManager* DAT_1458de410;
extern unsigned DAT_146541f68, DAT_146541f6c;
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const float DAT_142c48d60, DAT_142d13540;
extern bool LoadingMenu_bSetToSpinnerOnly_S, ImageSpaceEffectTemporalAA_HandleSceneChangeS, Main_bGameDataLoaded;
extern const char* DAT_1438086c0;
extern BackgroundScreenModel* DAT_145a5f890;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern ControlMap* DAT_1459da210;
extern BSFixedStringCS nsLoadingMenu_strForwardPCKey, nsLoadingMenu_strBackPCKey, nsLoadingMenu_strStrafeLeftPCKey, nsLoadingMenu_strStrafeRightPCKey, nsLoadingMenu_strVATSPCKey;

static inline bool displayObject(const Value& value) {
    return (value.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject;
}
struct ScopedValue : Value {
    ScopedValue() { pObjectInterface = 0; Type = VT_Undefined; }
    ScopedValue(double number) { pObjectInterface = 0; Type = VT_Number; mValue.NValue = number; }
    inline bool isManaged() const { return (static_cast<unsigned>(Type) >> 6) & 1; }
    ~ScopedValue() {
        if (isManaged())
            Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    }
    void setNumber(const char* name, double number) {
        ScopedValue value(number);
        Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, displayObject(*this));
    }
};

static inline void addShaderTarget(BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>& targets,
                                  BSGFxShaderFXTarget* target) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&targets);
    unsigned index = targets.AddUninitialized(allocator, targets.capacity, sizeof(target));
    BSGFxShaderFXTarget** slot = static_cast<BSGFxShaderFXTarget**>(targets.data) + index;
    if (slot)
        *slot = target;
}

extern BSFixedString DAT_145a591d0;
extern unsigned DAT_145a591d8;
extern void QForward_2_destroy_ForwardStr();
extern BSFixedString DAT_145a591c0;
extern unsigned DAT_145a591c8;
extern void QBack_2_destroy_BackStr();
extern BSFixedString DAT_145a59200;
extern unsigned DAT_145a59208;
extern void QStrafeLeft_2_destroy_StrafeLeftStr();
extern BSFixedString DAT_145a59210;
extern unsigned DAT_145a59218;
extern void QStrafeRight_2_destroy_StrafeRightStr();
extern BSFixedString DAT_145adbe90;
extern unsigned DAT_145adbe98;
extern void QVATS_2_destroy_VATSStr();

namespace UserEvents {
inline const BSFixedString& QForward() {
    if (!(DAT_145a591d8 & 1)) {
        DAT_145a591d8 |= 1;
        new (&DAT_145a591d0) BSFixedString("Forward");
        atexit(QForward_2_destroy_ForwardStr);
    }
    return DAT_145a591d0;
}
inline const BSFixedString& QBack() {
    if (!(DAT_145a591c8 & 1)) {
        DAT_145a591c8 |= 1;
        new (&DAT_145a591c0) BSFixedString("Back");
        atexit(QBack_2_destroy_BackStr);
    }
    return DAT_145a591c0;
}
inline const BSFixedString& QStrafeLeft() {
    if (!(DAT_145a59208 & 1)) {
        DAT_145a59208 |= 1;
        new (&DAT_145a59200) BSFixedString("StrafeLeft");
        atexit(QStrafeLeft_2_destroy_StrafeLeftStr);
    }
    return DAT_145a59200;
}
inline const BSFixedString& QStrafeRight() {
    if (!(DAT_145a59218 & 1)) {
        DAT_145a59218 |= 1;
        new (&DAT_145a59210) BSFixedString("StrafeRight");
        atexit(QStrafeRight_2_destroy_StrafeRightStr);
    }
    return DAT_145a59210;
}
inline const BSFixedString& QVATS() {
    if (!(DAT_145adbe98 & 1)) {
        DAT_145adbe98 |= 1;
        new (&DAT_145adbe90) BSFixedString("VATS");
        atexit(QVATS_2_destroy_VATSStr);
    }
    return DAT_145adbe90;
}
}

static inline void copyRotation(NiMatrix3& dest, const NiMatrix3& identity) {
    _mm_store_ps(dest.m_pEntry[0].m_pt, _mm_load_ps(identity.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_pEntry[1].m_pt, _mm_load_ps(identity.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_pEntry[2].m_pt, _mm_load_ps(identity.m_pEntry[2].m_pt));
}

// src: PC_PDB_2019 0x1412966b0
LoadingMenu::LoadingMenu(const UIMessage&)
    : pLoadLocation(0), pArtScreen(0), pZoomTarget(0),
      uiNumNonDefaultScreens(0), fModelAggregateRotation(0), fModelMinAggregateRotation(-180),
      fModelMaxAggregateRotation(180), fFrameTimeDelta(0), CurrentZoom(0), MinZoom(-1), MaxZoom(1),
      HorizontalBound(0), VerticalBound(0), VerticalBoundOffset(0) {
    copyRotation(InitialRotation, NiMatrix3_IDENTITY);
    CalcedPanMaxima.x = 0.0f;
    CalcedPanMaxima.y = 0.0f;
    CalcedPanMinima.x = 0.0f;
    CalcedPanMinima.y = 0.0f;
    LastAdvanceMovieTime = 0;
    LastUserInteractTime = 0;
    LastPanTime = 0;
    LastRotationTime = 0;
    LastZoomTime = 0;
    hRotationSoundLoop.Reset();
    hZoomSoundLoop.Reset();
    pModelMaterialSwap = 0;
    ModelInitialRotation = NiPoint3::ZERO;
    ModelTranslationOffset = NiPoint3::ZERO;
    ModelScale = 0;
    NumFrames = 0;
    bLoadingIntoInterior = false;
    LeftButtonDown = false;
    RightButtonDown = false;
    AllowRotation = false;
    AutoRotate = false;
    AutoRotateInvert = false;
    HoloMode = false;
    bLoadScreenShown = false;
    LeftStickReady = false;
    RightStickReady = false;
    LeftStickWasPreviouslyActive = false;
    RightStickWasPreviouslyActive = false;
    ModelRequested = false;
    PCKeysDebounced = true;
    menuFlags |= 0x8a81;
    inputContext = 3;
    depthPriority = 14;
    if (DAT_1458de410->LoadMovie(*this, uiMovie, DAT_142d8a388, DAT_142d1b420, static_cast<Movie::ScaleModeType>(1), 0.0f)) {
        if (fabsf(DAT_142d13540 - float(DAT_146541f68) / float(DAT_146541f6c)) <= 0.0001f) {
            ScopedValue rect;
            if (Value_ObjectInterface_GetMember(menuObj.pObjectInterface, menuObj.mValue.pData, "BlackRect_mc", &rect, displayObject(menuObj))) {
                rect.setNumber("height", 800.0);
                rect.setNumber("y", -40.0);
            }
        }
        BSGFxObject_make_unique_ptr(filterHolder, *uiMovie, "root1.FilterHolder_mc");
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(filterHolder, 3, DAT_142c48d60);
        addShaderTarget(shaderFXObjects, filterHolder);
    }
    SendHUDMessage_PushHudMode(HUDMode_QLoading());
    ImageSpaceEffectTemporalAA_HandleSceneChangeS = true;
    if (!LoadingMenu_bSetToSpinnerOnly_S)
        BackgroundScreenModel_Show(DAT_145a5f890, false, true);
    LoadingMenu_InitializeSounds(this);
    if (Main_bGameDataLoaded && !LoadingMenu_bSetToSpinnerOnly_S) {
        LUT.name = BSFixedString(DAT_1438086c0);
        LUT.weight = 1.0f;
        ImageSpaceManager_SetOverrideLUTData(ImageSpaceManager_pInstance, &LUT);
    }
    DrawWorld_SetDoTiledLighting(false);
    if (LoadingMenu_bSetToSpinnerOnly_S)
        Value_ObjectInterface_Invoke(menuObj.pObjectInterface, menuObj.mValue.pData, 0, "SpinnerOnly", 0, 0, displayObject(menuObj));
    ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, UserEvents::QForward(), 0, 0, nsLoadingMenu_strForwardPCKey);
    ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, UserEvents::QBack(), 0, 0, nsLoadingMenu_strBackPCKey);
    ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, UserEvents::QStrafeLeft(), 0, 0, nsLoadingMenu_strStrafeLeftPCKey);
    ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, UserEvents::QStrafeRight(), 0, 0, nsLoadingMenu_strStrafeRightPCKey);
    ControlMap_GetButtonNameFromUserEvent(DAT_1459da210, UserEvents::QVATS(), 0, 0, nsLoadingMenu_strVATSPCKey);
}
