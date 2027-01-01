#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1412965e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412965f0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412965f0

// @f4 0x141296650
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141296660 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141296660 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141296660 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141296660* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141296660* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry141296660** item)
{
    EntryManager141296660* manager = DAT_1458cd0a0;
    Entry141296660* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141296660

// @f4 0x141296f50
// LoadingMenu::ProcessMessage   loadingmenu.cpp:454
namespace f4m_141296f60 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BGSLocation;

// What the loading menu is told about the load.  src: reasoned (an event name, the location loaded, whether it is
// an interior)
class LoadingMenuData : public IUIMessageData {
public:
    BSFixedString eventName;      // +18
    BGSLocation* location;        // +20
    bool interior;                // +28
};

// The names of the game's menus and UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QLoadingMenu();
    const BSFixedString& QLoadingMenuNewLocation();
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void KillScreenEffects();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_MainGameplay = 0,
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound names)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The loading menu was closed before it showed, and it shows its minimal form.  src: reasoned
extern bool LoadingMenu_bLoadingToNewGame_S;
extern bool LoadingMenu_bSetToSpinnerOnly_S;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

class BGSLocation;
class TESLoadScreen;

// The loading screen.  src: PC_PDB_2019 (class name and layout)
class LoadingMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void PopulateLoadScreens();
    void SendLoadingText();

public:
    BGSLocation* pLoadLocation;          // +E0
    TESLoadScreen* pArtScreen;           // +E8
    uint8_t padF0[0xa8];
    unsigned int uiNumNonDefaultScreens; // +198
    uint8_t pad19C[0xd4];
    bool bLoadingIntoInterior;           // +270
    uint8_t pad271[7];
    bool bLoadScreenShown;               // +278
};

// Handles a message to the loading menu: opening it (screen effects off, its state reset, the gameplay input contexts
// removed), closing it, and the update that names the location being loaded and fills the loading screens.
// src: PC_PDB_2019 0x141296f60
UI_MESSAGE_RESULTS LoadingMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        UIUtils::KillScreenEffects();
        if (LoadingMenu_bLoadingToNewGame_S) {
            LoadingMenu_bLoadingToNewGame_S = false;
            return kMessageResult_Ignore;
        }
        pLoadLocation = 0;
        bLoadingIntoInterior = false;
        uiNumNonDefaultScreens = 0;
        pArtScreen = 0;
        while (DAT_1459da210->PopInputContext(UserEvents::kContext_MainGameplay)) {
        }
    case kMessage_Update:
        if (!menuObj.IsUndefined() && arMessage.Menu == InterfaceStrings::QLoadingMenu()) {
            if (arMessage.QData()) {
                LoadingMenuData* data = static_cast<LoadingMenuData*>(arMessage.QData());
                if (data->eventName == InterfaceStrings::QLoadingMenuNewLocation() && !pLoadLocation && !LoadingMenu_bLoadingToNewGame_S
                    && !bLoadScreenShown) {
                    pLoadLocation = data->location;
                    bLoadingIntoInterior = data->interior;
                }
                if (!bLoadScreenShown) {
                    PopulateLoadScreens();
                    SendLoadingText();
                }
                bLoadScreenShown = true;
            } else if (!LoadingMenu_bSetToSpinnerOnly_S) {
                menuObj.Invoke("SetMinimalMode");
            }
        }
        break;
    case kMessage_Hide:
        DAT_1459da210->PushInputContext(UserEvents::kContext_MainGameplay);
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_141296f60

// @f4 0x141297740
// LoadingMenu::ShouldHandleEvent   loadingmenu.cpp:739
namespace f4m_141297750 {
extern "C" {
    extern uint8_t LoadingMenu_bInitForegroundModel;
    extern uint8_t LoadingMenu_bTestingLoadingMenu_S;
}

extern "C" uint8_t LoadingMenu_ShouldHandleEvent()
{
    if (LoadingMenu_bInitForegroundModel != 0 || LoadingMenu_bTestingLoadingMenu_S != 0)
    {
        return 1;
    }

    return 0;
}
}   // namespace f4m_141297750

// @f4 0x141297ad0
// LoadingMenu::MapCodeObjectFunctions   loadingmenu.cpp:311
namespace f4m_141297ae0 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "requestLoadingText" and 0.  src: STRING "requestLoadingText"
void CallRequestLoadingText(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "requestLoadingText", 0);
}
}   // namespace f4m_141297ae0

// @f4 0x141297af0
// LoadingMenu::Call   loadingmenu.cpp:319
namespace f4m_141297b00 {
struct FUN_141297b00_Item
{
    uint8_t unk00[0x30];
    int32_t count; // 0x30
};

// Reasoned: handles the item only while its count is 0.
struct FUN_141297b00_Owner
{
    void LoadingMenu_SendLoadingText(FUN_141297b00_Item* item);
    void LoadingMenu_Call(FUN_141297b00_Item* item);
};

void FUN_141297b00_Owner::LoadingMenu_Call(FUN_141297b00_Item* item)
{
    if (item->count == 0)
        LoadingMenu_SendLoadingText(item);
}
}   // namespace f4m_141297b00

// @f4 0x141297b10
// LoadingMenu::IsValidLoadScreen   loadingmenu.cpp:688
namespace f4m_141297b20 {
struct FUN_141297b20_Settings
{
    uint8_t unk00[0x25];
    bool    enabled; // 0x25
};

extern FUN_141297b20_Settings* appMain;

struct FUN_141297b20_Form
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 10;
    uint32_t flag   : 1;
    uint32_t unkHigh : 21;
};

bool TESLoadScreen_CanDisplay(FUN_141297b20_Form* form);

// Reasoned: the form's flag (bit 10 at 0x10) when enabled, else the general check.
struct FUN_141297b20_Object
{
    bool LoadingMenu_IsValidLoadScreen(FUN_141297b20_Form* form) const;
};

bool FUN_141297b20_Object::LoadingMenu_IsValidLoadScreen(FUN_141297b20_Form* form) const
{
    if (appMain->enabled)
        return form->IsFlag();
    return TESLoadScreen_CanDisplay(form);
}
}   // namespace f4m_141297b20

// @f4 0x141297b40
// LoadingMenu::StartTestingLoadingMenu   loadingmenu.cpp:895
namespace f4m_141297b50 {
void TES_ShowLoadingMenu(char*, char*, uint32_t, uint32_t);
void Main_Run_WindowsMessageLoop(char*);
void TES_HideLoadingMenu(char*, uint32_t, uint32_t, float, uint8_t);
extern char* appMain;
extern char* tes_f;
extern char* pPlayer;
extern float DAT_142c4b1f0;
extern uint8_t LoadingMenu_bTestingLoadingMenu_S;
extern void* imp_Sleep;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoadingMenu_StartTestingLoadingMenu()
{
    char* value1 = pPlayer;
    char* value2 = tes_f;
    LoadingMenu_bTestingLoadingMenu_S = 1;
    char* value3 = *reinterpret_cast<char**>((value1 + 0xCC8));
    TES_ShowLoadingMenu(value2, value3, 0, 0);
    uint8_t value5 = LoadingMenu_bTestingLoadingMenu_S;
    if (value5 != 0) {
        for (;;) {
            char* value6 = appMain;
            Main_Run_WindowsMessageLoop(value6);
            reinterpret_cast<void (*)(uint32_t)>(imp_Sleep)(0x32);
            uint8_t value9 = LoadingMenu_bTestingLoadingMenu_S;
            if (value9 == 0) {
                break;
            }
            continue;
        }
    }
    char* value10 = tes_f;
    float value11 = DAT_142c4b1f0;
    TES_HideLoadingMenu(value10, 0, 0, value11, 0x0);
}
}   // namespace f4m_141297b50

// @f4 0x141297bd0
// LoadingMenu::Render   loadingmenu.cpp:918
namespace f4m_141297be0 {
class NiCamera;
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};
struct NiColor {
  float r, g, b;
  NiColor &operator=(const NiColor &c) {
    r = c.r;
    g = c.g;
    b = c.b;
    return *this;
  }
};
namespace BSGraphics {
struct FogStateType {
  NiPoint4 rangeData;
  NiColor nearLowColor;
  float power;
  NiColor nearHighColor;
  float clamp;
  NiColor farLowColor;
  float highDensityScale;
  NiColor farHighColor;
  float padding;
  NiPoint4 highLowRangeData;
};
class State {
public:
  unsigned frameData[5];
  FogStateType FogState;
  char screenData[0x34];
  unsigned TaaState;
  void SetCameraData(NiCamera const *, bool, float, float);
  void UpdateTemporalData();
};
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void ResetState();
};
enum SetRenderTargetMode { Default = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentViewportForceToRenderTargetDimensions();
  void SetCurrentViewportDefault();
};
} // namespace BSGraphics
namespace Interface3D {
class Renderer {
public:
  char renderData[0x56];
  bool bDefRenderMainScreen, EnableAO;
  char cameraData[0x158];
  NiCamera *spCamera_NativeAspect;
  void Enable(bool);
  void Disable();
};
} // namespace Interface3D
class BackgroundScreenModel {
public:
  Interface3D::Renderer *GetRenderer();
};
class UI {
public:
  void ScreenSpace_SetRenderTarget();
  void BeginRender();
  void EndRender();
  void ScreenSpace_RenderMenus();
};
class BSScaleformRenderer {
public:
  char rendererData[0x390];
  bool bInitialized;
  void Initialize();
};
struct BSScaleformManager {
  char managerData[0x18];
  BSScaleformRenderer *renderer;
};
struct ShadowSceneNode {
  char sceneData[0x2f8];
  float fWorldWetnessLevel;
};
class Main {
public:
  void DrawWorld_And_UI(bool);
};
class ImageSpaceManager;
class ImageSpaceEffectParam;
struct LightRoot {
  struct Methods {
    void *nodeMethods[45];
    void (*setHidden)(LightRoot *, bool);
  } *methods;
};
namespace BSDFCompositeShaderEnvmapAccumulator {
void CopyPendingTexturesToArray();
}
class VatsEffectControl {
public:
  static void RenderQueriesAndMask(NiCamera *);
};
extern void Interface3D_Renderer_RenderPreAA(unsigned);
extern void Interface3D_Renderer_RenderPostAA(unsigned);
extern void ImageSpaceManager_RenderEffect(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::State BSGraphics_gState;
extern BSScaleformManager *DAT_1458de410;
extern UI *DAT_1458d0898;
extern Main *appMain;
extern ShadowSceneNode *BSShaderManager_St;
extern bool LoadingMenu_bSetToSpinnerOnly_S, DAT_1438086a8;
extern unsigned DAT_1458df4d8;
extern unsigned char DAT_146721c19;
extern bool ImageSpaceEffectModMenu_LoadingMenu, ImageSpaceEffectModMenu_bHighlightAll;
extern BackgroundScreenModel *DAT_145a5f890;
extern LightRoot *LoadingMenu_spModel;
extern ImageSpaceManager *ImageSpaceManager_pInstance;

class LoadingMenu {
public:
  static void Render();
};

// src: PC_PDB_2019 0x141297be0
void LoadingMenu::Render() {
  if (BSShaderManager_St)
    BSShaderManager_St->fWorldWetnessLevel = 0.0f;
  if (!DAT_1458de410->renderer->bInitialized) {
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0, BSGraphics::Default);
    DAT_1458d0898->ScreenSpace_SetRenderTarget();
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    DAT_1458de410->renderer->Initialize();
    return;
  }
  BSGraphics::FogStateType fst;
  memset(&fst, 0, sizeof(fst));
  fst.rangeData.x = 1.0e9f;
  fst.rangeData.y = 1.0e9f;
  fst.rangeData.z = 0.0f;
  fst.rangeData.w = 1.0f;
  fst.highLowRangeData.x = fst.highLowRangeData.y = fst.highLowRangeData.z =
      fst.highLowRangeData.w = 0.0f;
  BSGraphics_gState.FogState = fst;
  BSDFCompositeShaderEnvmapAccumulator::CopyPendingTexturesToArray();
  if (LoadingMenu_bSetToSpinnerOnly_S) {
    appMain->DrawWorld_And_UI(true);
    return;
  }
  BSGraphics_gRenderer.SetClearColor(0, 0, 0, 1);
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 2, BSGraphics::Default);
  BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
  BSGraphics_gRenderer.Flush();
  DAT_1458d0898->BeginRender();
  Interface3D::Renderer *renderer = DAT_145a5f890->GetRenderer();
  if (renderer) {
    BSGraphics_gRenderer.ResetState();
    renderer->bDefRenderMainScreen = DAT_1438086a8;
    renderer->EnableAO = DAT_1458df4d8 <= 0;
    if (DAT_1458df4d8 > 0) {
      DAT_146721c19 = 4;
      BSGraphics_gState.SetCameraData(renderer->spCamera_NativeAspect, false, 0, 1);
      BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
      BSGraphics_gRenderer.Flush();
      VatsEffectControl::RenderQueriesAndMask(renderer->spCamera_NativeAspect);
    }
    BSGraphics_gState.UpdateTemporalData();
    renderer->Enable(false);
    if (LoadingMenu_spModel && DAT_1458df4d8 > 0) {
      LoadingMenu_spModel->methods->setHidden(LoadingMenu_spModel, true);
      Interface3D_Renderer_RenderPreAA(37);
      LoadingMenu_spModel->methods->setHidden(LoadingMenu_spModel, false);
    }
    Interface3D_Renderer_RenderPreAA(2);
    renderer->Disable();
    renderer->bDefRenderMainScreen = false;
    renderer->EnableAO = false;
  }
  bool temporalAA = BSGraphics_gState.TaaState == 1;
  if (DAT_1458df4d8 > 0) {
    ImageSpaceEffectModMenu_LoadingMenu = true;
    ImageSpaceEffectModMenu_bHighlightAll = true;
    ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 68, 26, 2, 0);
    if (temporalAA) {
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 15, 2, 1, 0);
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 18, 1, 0, 0);
    } else {
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 15, 2, 0, 0);
    }
    ImageSpaceEffectModMenu_LoadingMenu = false;
  } else {
    if (temporalAA) {
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 15, 2, 1, 0);
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 18, 1, 0, 0);
    } else {
      ImageSpaceManager_RenderEffect(ImageSpaceManager_pInstance, 15, 2, 0, 0);
    }
  }
  BSGraphics_gRenderer.SetClearColor(0, 0, 0, 1);
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 32, BSGraphics::Default);
  BSGraphics_gRenderer.Flush();
  Interface3D_Renderer_RenderPostAA(0);
  DAT_1458d0898->ScreenSpace_RenderMenus();
  DAT_1458d0898->EndRender();
}
}   // namespace f4m_141297be0

// @f4 0x141298020
// LoadingMenu::InitLighting   loadingmenu.cpp:721
namespace f4m_141298030 {
struct Scene;
struct MenuInterface;
struct SceneNode;

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct NiColor {
    float red, green, blue;
    NiColor(float r, float g, float b) : red(r), green(g), blue(b) {}
};

extern bool LoadingMenu_bInitForegroundModel;
extern MenuInterface* DAT_145a5f890;
extern SceneNode* LoadingMenu_spModel;
extern NiPoint3 NiPoint3_ZERO;  // Common target for all three spotlights.

Scene* BackgroundScreenModel_GetRenderer(MenuInterface* menus);
void Interface3D_Renderer_MainScreen_AddSpotLight(Scene* scene, NiPoint3 position, NiPoint3 target, SceneNode* parent,
                   float fieldOfView, NiColor diffuse, float radius, float dimmer, bool enabled);

extern float DAT_143808420;  // fLoadingMenuSceneLightX
extern float DAT_143808438;  // fLoadingMenuSceneLightY
extern float DAT_143808450;  // fLoadingMenuSceneLightZ
extern float DAT_143808468;  // fLoadingMenuSceneLightDiffuseColorR
extern float DAT_143808480;  // fLoadingMenuSceneLightDiffuseColorG
extern float DAT_143808498;  // fLoadingMenuSceneLightDiffuseColorB
extern float DAT_1438084b0;  // fLoadingMenuSceneLightRadius
extern float DAT_1438084c8;  // fLoadingMenuSceneLightDimmerValue
extern float DAT_1438084e0;  // fLoadingMenuSceneLightSpotFOV
extern float DAT_1438084f8;  // fLoadingMenuSceneLight2X
extern float DAT_143808510;  // fLoadingMenuSceneLight2Y
extern float DAT_143808528;  // fLoadingMenuSceneLight2Z
extern float DAT_143808540;  // fLoadingMenuSceneLight2DiffuseColorR
extern float DAT_143808558;  // fLoadingMenuSceneLight2DiffuseColorG
extern float DAT_143808570;  // fLoadingMenuSceneLight2DiffuseColorB
extern float DAT_1438085a0;  // fLoadingMenuSceneLight2DimmerValue
extern float DAT_1438085b8;  // fLoadingMenuSceneLight2SpotFOV
extern float DAT_1438085d0;  // fLoadingMenuSceneLight3X
extern float DAT_1438085e8;  // fLoadingMenuSceneLight3Y
extern float DAT_143808600;  // fLoadingMenuSceneLight3Z
extern float DAT_143808618;  // fLoadingMenuSceneLight3DiffuseColorR
extern float DAT_143808630;  // fLoadingMenuSceneLight3DiffuseColorG
extern float DAT_143808648;  // fLoadingMenuSceneLight3DiffuseColorB
extern float DAT_143808678;  // fLoadingMenuSceneLight3DimmerValue
extern float DAT_143808690;  // fLoadingMenuSceneLight3SpotFOV

// src: fLoadingMenuSceneLight settings supply the position and diffuse color for each of three lights.
// All three lights use the first light radius setting.
void ConfigureLoadingMenuLights()
{
    if (!LoadingMenu_bInitForegroundModel)
        return;

    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(DAT_145a5f890),
                  NiPoint3(DAT_143808420, DAT_143808438, DAT_143808450),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  DAT_1438084e0, NiColor(DAT_143808468, DAT_143808480, DAT_143808498),
                  DAT_1438084b0, DAT_1438084c8, true);
    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(DAT_145a5f890),
                  NiPoint3(DAT_1438084f8, DAT_143808510, DAT_143808528),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  DAT_1438085b8, NiColor(DAT_143808540, DAT_143808558, DAT_143808570),
                  DAT_1438084b0, DAT_1438085a0, true);
    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(DAT_145a5f890),
                  NiPoint3(DAT_1438085d0, DAT_1438085e8, DAT_143808600),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  DAT_143808690, NiColor(DAT_143808618, DAT_143808630, DAT_143808648),
                  DAT_1438084b0, DAT_143808678, true);
}
}   // namespace f4m_141298030

// @f4 0x1412982c0
// LoadingMenu::InitializeSounds   loadingmenu.cpp:1125
namespace f4m_1412982d0 {
class BSSoundHandle {
public:
    uint64_t handle;
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle& handle, const char* name, float volume, unsigned int flags,
                              BSISoundDescriptor::ExtraResolutionData* extra);
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

class LoadingMenu {
protected:
    void InitializeSounds();
};

// src: PC_PDB_2019 0x1412982d0
void LoadingMenu::InitializeSounds() {
    BSSoundHandle* rotationLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x238);
    BSSoundHandle* zoomLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x240);
    BSAudioManager_QInstance()->GetSoundHandleByName(*rotationLoop, "UILoadScreenRotateHorizontalLP", 0.0f, 0, nullptr);
    BSAudioManager_QInstance()->GetSoundHandleByName(*zoomLoop, "UILoadScreenZoomLP", 0.0f, 0, nullptr);
}
}   // namespace f4m_1412982d0

// @f4 0x141298340
// LoadingMenu::UpdateSounds   loadingmenu.cpp:1149
namespace f4m_141298350 {
extern uint32_t DAT_143808330;
extern uint8_t DAT_143808348;
uint64_t BSSoundHandle_IsValid(uint64_t);
void BSSoundHandle_Play(uint64_t);
void BSSoundHandle_Stop(uint64_t);

void LoadingMenu_UpdateSounds(int64_t argument1,int64_t argument2,char argument3)

{
  char value1;
  
  value1 = (char)(BSSoundHandle_IsValid((uint64_t)(argument1 + 0x238)));
  if (value1 != '\0') {
    if (((argument3 == '\0') || (DAT_143808348 != '\0')) &&
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x228)) < (uint64_t)DAT_143808330)) {
      BSSoundHandle_Play((uint64_t)(argument1 + 0x238));
    }
    else {
      BSSoundHandle_Stop((uint64_t)(argument1 + 0x238));
    }
  }
  value1 = (char)(BSSoundHandle_IsValid((uint64_t)(argument1 + 0x240)));
  if (value1 != '\0') {
    if (((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x230)) < (uint64_t)DAT_143808330) ||
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x220)) < (uint64_t)DAT_143808330)) {
      BSSoundHandle_Play((uint64_t)(argument1 + 0x240));
    }
    else {
      BSSoundHandle_Stop((uint64_t)(argument1 + 0x240));
    }
  }
  return;
}
}   // namespace f4m_141298350

// @f4 0x141298420
// LoadingMenu::ReleaseSounds   loadingmenu.cpp:1132
namespace f4m_141298430 {
struct Object;

struct Member238_Object
{
	char data[0x8];
};

struct Member240_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x238];
	Member238_Object k238;
	Member240_Object k240;
};

unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Stop(void*);
void BSSoundHandle_Release(void*, unsigned char);

void LoadingMenu_ReleaseSounds(Object* apThis)
{
	unsigned char r0 = BSSoundHandle_IsValid(&apThis->k238);
	if ((unsigned char)r0)
	{
	BSSoundHandle_Stop(&apThis->k238);
	BSSoundHandle_Release(&apThis->k238, 1);
	}
	unsigned char r3 = BSSoundHandle_IsValid(&apThis->k240);
	if ((unsigned char)r3)
	{
	BSSoundHandle_Stop(&apThis->k240);
	BSSoundHandle_Release(&apThis->k240, 1);
	}
}
}   // namespace f4m_141298430

// @f4 0x1412984a0
// LoadingMenu::SetForegroundModel   loadingmenu.cpp:696
namespace f4m_1412984b0 {
class QueuedFile;
class BGSModelMaterialSwap;
struct NodeWrapper;

namespace BSResource {
    enum ErrorCode { ERR_NONE };
}

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual void CopyComponent2(BaseFormComponent* apCopy);
    virtual void CopyComponent3(BaseFormComponent* apCopy);
    virtual void CopyComponent4(BaseFormComponent* apCopy);
    virtual void CopyComponent5(BaseFormComponent* apCopy);
    virtual void CopyComponent6(BaseFormComponent* apCopy);
    virtual const BGSModelMaterialSwap* GetMaterialSwap() const;
};

class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apFile, unsigned int auiPriority) const;
    BSFixedString cModel;
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            void* pExtra;
            unsigned char bFlagA : 1;
            unsigned char bFlagB : 1;
            unsigned char bFlagC : 1;
            unsigned char bFlagD : 1;
            unsigned char bFlagE : 1;
            unsigned char bFlagF : 1;
        };
    };
}

class NiNode;

template <class T> class NiPointer {};

namespace BSResource {
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class Args> class Entry {};

    template <class E, class DB> class RHandleType {
        void* pEntry;
    };
}

namespace BSModelDB {
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiNode>,
            typename BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> > ModelHandle;

    BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}
void NodeWrapper_SetValue(NodeWrapper* apWrapper, void* apValue);
void ThreadFlag_Set(unsigned char aucFlag);

class GameMenuBase {
public:
    virtual ~GameMenuBase();
    char base[0xd8];
};

extern "C" __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;
extern "C" uint8_t LoadingMenu_bInitForegroundModel;

class LoadingMenu : public GameMenuBase {
public:
    void* pLoadLocation;
    void* pArtScreen;
    NodeWrapper* Upgrader[2];
    char pad100[0x18];
    BSModelDB::ModelHandle hForegroundModel;
    char pad11c[0x128];
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    char pad26c[0x11];
    bool ModelRequested;

protected:
    void SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float);
};

// src: PC_PDB_2019 0x1412984b0
void LoadingMenu::SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float)
{
    NodeWrapper_SetValue((NodeWrapper*)&Upgrader, 0);
    if (apNIFModel) {
        BSModelDB::DBTraits::ArgsType args;
        memset(&args, 0, 8);
        args.bFlagA = 1; args.bFlagB = 0; args.bFlagC = 1;
        args.bFlagD = 1; args.bFlagE = 1; args.bFlagF = 1;

        unsigned int uiPriority = ModelLoader_uiTextureLoadLevel;
        apNIFModel->QueueChildData(0, uiPriority);
        ThreadFlag_Set(0);
        pModelMaterialSwap = apNIFModel->GetMaterialSwap();
        ModelScale = afScale;
        ModelInitialRotation = akInitialRotation;
        ModelTranslationOffset = akTranslationOffset;
        BSModelDB::Request(apNIFModel->cModel.QString(), hForegroundModel, args, 0);
        ModelRequested = true;
        LoadingMenu_bInitForegroundModel = 1;
        ThreadFlag_Set(1);
    }
}
}   // namespace f4m_1412984b0

// @f4 0x14129a130
// <lambda_bb8dd45615410954c645db4d6534654d>::operator()   loadingmenu.cpp:1294
namespace f4m_14129a140 {
extern const float DAT_142c89518;
extern float DAT_1438083c0;

struct NiPoint3_14129a140
{
    float x;
    float y;
    float z;
};

struct Source_14129a140
{
    char pad00[0x1b8];
    volatile float offset;
};

struct Inner_14129a140
{
    char pad00[0x1b0];
    void* camera;
};

struct Holder_14129a140
{
    Inner_14129a140* inner;
};

void NiCamera_WorldPtToScreenPtNoClip(void* camera, const NiPoint3_14129a140* point, float* outX, float* outY, float tolerance);

struct LoadingProbe
{
    NiPoint3_14129a140* position;
    Source_14129a140* source;
    Holder_14129a140* holder;

    int lambda_bb8dd456_op_call(float a2);
};

int LoadingProbe::lambda_bb8dd456_op_call(float a2)
{
    float offset = a2 + source->offset;
    float extentY = position->y;
    float extentX = offset + position->x;
    float extentZ = position->z;

    NiPoint3_14129a140 extentTest;
    extentTest.y = extentY;
    extentTest.x = extentX;
    extentTest.z = extentZ;

    float screenX = 0.0f;
    float screenY = 0.0f;

    NiCamera_WorldPtToScreenPtNoClip(holder->inner->camera, &extentTest, &screenX, &screenY, DAT_142c89518);

    if (!(screenX >= DAT_1438083c0))
        return -1;
    return screenX > DAT_1438083c0;
}
}   // namespace f4m_14129a140

// @f4 0x14129a390
// <lambda_8039c3bcdf9e07b3c2237fca55ec0b56>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129a3a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8039c3bc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a3a0

// @f4 0x14129a410
// <lambda_2ba19e671a93e2e52e3511ec01272eb1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129a420 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2ba19e67_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a420

// @f4 0x14129a490
// <lambda_dcf53a69482979d96ddb672c58f69d61>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129a4a0 {
extern void* DAT_1458d0800;
extern void BSResource_Streamer_RescheduleEntry_3(void*, void*, int);

bool lambda_dcf53a69_op_call(int* p1, void** p2)
{
    void* v = *p2;
    if (v) {
        BSResource_Streamer_RescheduleEntry_3((char*)DAT_1458d0800 + 0x200, v, *p1);
    }
    return false;
}
}   // namespace f4m_14129a4a0

// @f4 0x14129a510
// <lambda_45f6a9a236c2234602b62e8f644e9db7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129a520 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_45f6a9a2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a520

// @f4 0x14129a590
// <lambda_e3efac60884f257999551bde4a4a8dcc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14129a5a0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e3efac60_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14129a5a0

// @f4 0x14129a620
// <lambda_fb00cc7db1c8054b720e5ed24b5745ac>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129a630 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_fb00cc7d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14129a630

// @f4 0x14129a640
// <lambda_fb00cc7db1c8054b720e5ed24b5745ac>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129a650 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_fb00cc7d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14129a650

// @f4 0x14129a670
// <lambda_3b5c02a52be7694fc2d4ed094cf2b047>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129a680 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14129a680 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14129a680 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14129a680* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14129a680* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3b5c02a5_op_call(void* context, Entry14129a680** item)
{
    EntryManager14129a680* manager = DAT_1458cd0a0;
    Entry14129a680* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14129a680

// @f4 0x14129a6c0
// <lambda_3b5c02a52be7694fc2d4ed094cf2b047>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129a6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3b5c02a5(ManagedObject* const& object)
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
}   // namespace f4m_14129a6d0

// @f4 0x14129a720
// <lambda_33ab9c549e7b42b78b3427ce0ba1e213>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129a730 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_33ab9c54_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14129a730

// @f4 0x14129a740
// <lambda_33ab9c549e7b42b78b3427ce0ba1e213>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129a750 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_33ab9c54(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_14129a750

// @f4 0x14129a770
// <lambda_90fcb259ddd19f571368cee7ed50e29c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129a780 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_90fcb259_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14129a780

// @f4 0x14129a790
// <lambda_90fcb259ddd19f571368cee7ed50e29c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129a7a0 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* owner, void* entry);

bool lambda_90fcb259(void* entry)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_14129a7a0

// @f4 0x14129a7e0
// <lambda_a61e22a475de7bea702f212fb606ff01>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14129a7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a61e22a4_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14129a7f0

// @f4 0x14129a830
// <lambda_a61e22a475de7bea702f212fb606ff01>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14129a840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a61e22a4(ManagedObject* const& object)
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
}   // namespace f4m_14129a840

// @f4 0x14129a890
// ArrayPartitionRecursive<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_14129a8a0 {
class ScrapHeap;
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool TESLoadScreen_IsDefaultLoadScreen(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (TESLoadScreen_IsDefaultLoadScreen(item) && !TESLoadScreen_IsDefaultLoadScreen(pivot))
            return 1;
        if (!TESLoadScreen_IsDefaultLoadScreen(item) && TESLoadScreen_IsDefaultLoadScreen(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a8a0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14129a8a0

// @f4 0x14129a9c0
// ArrayPartitionRecursive<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_14129a9d0 {
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool TESLoadScreen_IsDefaultLoadScreen(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (TESLoadScreen_IsDefaultLoadScreen(item) && !TESLoadScreen_IsDefaultLoadScreen(pivot))
            return 1;
        if (!TESLoadScreen_IsDefaultLoadScreen(item) && TESLoadScreen_IsDefaultLoadScreen(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a9d0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_14129a9d0

// @f4 0x14129aaf0
// ArrayQuickSortRecursive<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14129ab00 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14129ab00

// @f4 0x14129ab80
// ArrayQuickSortRecursive<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_14129ab90 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14129ab90

// @f4 0x14129b210
// Find<TESLoadScreen *,ArrayEqualFunctor<TESLoadScreen *,TESLoadScreen *>,BSTArrayHeapAllocator,TESLoadScreen *>   bstarrayalg.h:197
namespace f4m_14129b220 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14129b220

// @f4 0x14129b260
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::CollectGoodLoadingScreensFunctor>   tesdatahandler.h:384
namespace f4m_14129b270 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int CollectGoodLoadingScreensFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && CollectGoodLoadingScreensFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_14129b270

// @f4 0x14129b2d0
// QuickSort<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_14129b2e0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14129b2e0

// @f4 0x14129b350
// QuickSort<TESLoadScreen *,`anonymous namespace'::LoadScreenSortFunc,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_14129b360 {
struct SortContext;

// Array sorted in place by index range.
struct SortArray
{
    uint8_t pad00[0x10];
    uint32_t size;  // 0x10
};

uint32_t ArrayPartitionRecursive_2(SortArray* array, SortContext* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_2(SortArray* array, SortContext* context, uint32_t low, uint32_t high);

// Sorts the whole array: one quick sort step, then the halves through the recursive routine.
void QuickSort_2(SortArray* array, SortContext* context)
{
    uint32_t size = array->size;
    if (size > 1)
    {
        uint32_t low = 0;
        uint32_t high = size - 1;
        if (low < high)
        {
            uint32_t pivot = ArrayPartitionRecursive_2(array, context, low, high);
            if (pivot)
                ArrayQuickSortRecursive_2(array, context, low, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_2(array, context, pivot + 1, high);
        }
    }
}
}   // namespace f4m_14129b360

// @f4 0x14129b3d0
// RemoveFirstEqual<TESLoadScreen *,ArrayEqualFunctor<TESLoadScreen *,TESLoadScreen *>,BSTArrayHeapAllocator,TESLoadScreen *>   bstarrayalg.h:409
namespace f4m_14129b3e0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_f(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14129b3e0

// @f4 0x14129b470
// RemoveFirstEqual<TESLoadScreen *,BSTArrayHeapAllocator,TESLoadScreen *>   bstarrayalg.h:417
namespace f4m_14129b480 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14129b480

// @f4 0x14129b510
// BSVisit::TraverseScenegraphGeometries<<lambda_b09249c7945b48cf74419cd051b556d6> >   bsnodevisitation.h:165
namespace f4m_14129b520 {
struct Node_14129b520;
struct Leaf_14129b520;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14129b520 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14129b520* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14129b520* AsLeaf();
};

struct Node_14129b520 {
    uint8_t unk00[0x128];
    Object_14129b520** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_b09249c7_op_call(void* visitor, Leaf_14129b520* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_14129b520* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14129b520* leaf = object->AsLeaf()) {
            result = lambda_b09249c7_op_call(visitor, leaf);
        } else if (Node_14129b520* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14129b520* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14129b520

// @f4 0x14129b5d0
// BSScrapArray<TESLoadScreen *>::BSScrapArray<TESLoadScreen *>   bsscraparray.inl:23
namespace f4m_14129b5e0 {
struct InitializedOwner14129b5e0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14129b5e0* BSScrapArray_ctor(InitializedOwner14129b5e0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14129b5e0

// @f4 0x14129b600
// BSTArray<TESLoadScreen *,BSScrapArrayAllocator>::BSTArray<TESLoadScreen *,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_14129b610 {
struct InitializedOwner14129b610 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner14129b610* BSTArray_ctor(InitializedOwner14129b610* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_14129b610

// @f4 0x14129b630
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14129b640 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14129b640

// @f4 0x14129b650
// TMenuFactory<LoadingMenu,&g_pLoadingMenuNameA>::TMenuFactory<LoadingMenu,&g_pLoadingMenuNameA>   tmenufactory.h:39
namespace f4m_14129b660 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LoadingMenu creator with the UI, creating the UI on first use.  src: STRING "LoadingMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "LoadingMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_14129b660

// @f4 0x14129b6d0
// BSScrapArray<TESLoadScreen *>::~BSScrapArray<TESLoadScreen *>
namespace f4m_14129b6e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14129b6e0

// @f4 0x14129b700
// BSTArray<TESLoadScreen *,BSScrapArrayAllocator>::~BSTArray<TESLoadScreen *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14129b710 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14129b710

// @f4 0x14129b730
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::~BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14129b740 {
struct TESLoadScreen;  // TESLoadScreen
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESLoadScreenPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14129b740

// @f4 0x14129b7b0
// `anonymous namespace'::CollectGoodLoadingScreensFunctor::operator()   loadingmenu.cpp:600
namespace f4m_14129b7c0 {
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142c4a948[];
extern unsigned char appMain[];
unsigned char TESLoadScreen_CanDisplay(__int64);
unsigned char TESLoadScreen_IsDefaultLoadScreen(__int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int CollectGoodLoadingScreensFunctor_op_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    unsigned int v1044;
    unsigned int v1049;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    
    unsigned int v1065;
    __int64 v1066;
    unsigned int v1067;
    unsigned int v1072;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1087;
    __int64 v1088;
    unsigned int v1089;
    unsigned int v1094;
    __int64 v1104;
    __int64 v1105;
    __int64 v1106;
    unsigned int v1107;
    __int64 t13;
    __int64 t22;
    __int64 t29;
    v1004 = (__int64)((__int64)(*(__int64*)appMain));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 37) != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 16));
        v1008 = (unsigned int)(v1007 >> (unsigned char)10);
        v1009 = (unsigned char)((unsigned char)(v1008) & (unsigned char)1);
    } else {
        v1010 = (__int64)((__int64)(a1));
        v1009 = (unsigned char)TESLoadScreen_CanDisplay((__int64)(v1010));
    }
    __int64 v1064;
    if (v1009 != (unsigned char)0) {
        v1023 = (__int64)(v1005);
        v1028 = (unsigned char)TESLoadScreen_IsDefaultLoadScreen((__int64)(v1023));
        if (v1028 == (unsigned char)0) {
            v1037 = (__int64)(*(__int64*)((char*)(v1006) + 8));
            *(int*)((char*)(v1037)) += (int)1;
            v1038 = (__int64)(*(__int64*)((char*)(v1005) + 40));
            if (v1038 == (__int64)0) goto L14129b8c1;
            if ((__int64)*(__int64*)((char*)(v1038)) == (__int64)0) goto L14129b8c1;
            v1039 = (__int64)(*(__int64*)((char*)(v1006) + 16));
            v1040 = (__int64)((__int64)DAT_142c49db8);
            v1041 = (__int64)((__int64)&lframe);
            v1042 = (unsigned int)(*(int*)((char*)(v1039) + 16));
            v1043 = (__int64)(v1039 + (__int64)24);
            v1044 = (unsigned int)((int)8);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1040);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1039);
            v1049 = (int)BSTArrayBase_AddUninitialized((__int64)(v1043), (__int64)(v1041), (int)((int)(v1042)), (int)((int)(v1044)));
            if (v1049 != (unsigned int)(-1)) {
                v1058 = (unsigned int)(v1049);
                v1059 = (__int64)(*(__int64*)((char*)(v1039) + 8));
                t13 = (__int64)(v1058 << (int)3);
                v1060 = (__int64)(v1059 + t13);
                if (v1060 != (__int64)0) {
                    *(__int64*)((char*)(v1060)) = (__int64)(v1005);
                }
            }
            *(int*)((char*)(v1006) + 32) += (int)1;
            goto L14129b8c1;
        }
        v1061 = (__int64)(*(__int64*)((char*)(v1005) + 40));
        if (v1061 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1061)) != (__int64)0) {
                v1062 = (__int64)(*(__int64*)((char*)(v1006) + 16));
                v1063 = (__int64)((__int64)DAT_142c49db8);
                v1064 = (__int64)((__int64)&lframe);
                v1065 = (unsigned int)(*(int*)((char*)(v1062) + 16));
                v1066 = (__int64)(v1062 + (__int64)24);
                v1067 = (unsigned int)((int)8);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
                v1072 = (int)BSTArrayBase_AddUninitialized((__int64)(v1066), (__int64)(v1064), (int)((int)(v1065)), (int)((int)(v1067)));
                if (v1072 != (unsigned int)(-1)) {
                    v1081 = (unsigned int)(v1072);
                    v1082 = (__int64)(*(__int64*)((char*)(v1062) + 8));
                    t22 = (__int64)(v1081 << (int)3);
                    v1083 = (__int64)(v1082 + t22);
                    if (v1083 != (__int64)0) {
                        *(__int64*)((char*)(v1083)) = (__int64)(v1005);
                    }
                }
            }
        }
        L14129b8c1:;
        v1084 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1085 = (__int64)((__int64)DAT_142c4a948);
        v1086 = (__int64)((__int64)&lframe);
        v1087 = (unsigned int)(*(int*)((char*)(v1084) + 8));
        v1088 = (__int64)(v1084 + (__int64)16);
        v1089 = (unsigned int)((int)8);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1085);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1084);
        v1094 = (int)BSTArrayBase_AddUninitialized((__int64)(v1088), (__int64)(v1086), (int)((int)(v1087)), (int)((int)(v1089)));
        if (v1094 != (unsigned int)(-1)) {
            v1104 = (unsigned int)(v1094);
            v1105 = (__int64)(*(__int64*)((char*)(v1084)));
            t29 = (__int64)(v1104 << (int)3);
            v1106 = (__int64)(v1105 + t29);
            v1107 = (unsigned int)((int)1);
            if (v1106 == (__int64)0) {
              ;
      return (int)((int)(v1107));
            }
            *(__int64*)((char*)(v1106)) = (__int64)(v1005);
            return (int)((int)(v1107));
        }
    }
    v1107 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1107));
}
}   // namespace f4m_14129b7c0

// @f4 0x14129b920
// `anonymous namespace'::LoadScreenSortFunc::operator()   loadingmenu.cpp:586
namespace f4m_14129b930 {
extern "C" bool TESLoadScreen_IsDefaultLoadScreen(void* self);

extern "C" int LoadScreenSortFunc_op_call(void* self, void** a, void** b)
{
    if (TESLoadScreen_IsDefaultLoadScreen(*a)) {
        if (!TESLoadScreen_IsDefaultLoadScreen(*b)) {
            return 1;
        }
    }
    if (!TESLoadScreen_IsDefaultLoadScreen(*a)) {
        if (TESLoadScreen_IsDefaultLoadScreen(*b)) {
            return -1;
        }
    }
    return 0;
}
}   // namespace f4m_14129b930

// @f4 0x14129b9a0
// LoadingMenu::`scalar deleting destructor'
namespace f4m_14129b9b0 {
extern "C" void LoadingMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LoadingMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::LoadingMenu_scalar_deleting_destructor(unsigned int flag)
{
    LoadingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_14129b9b0

// @f4 0x14129b9e0
// BSTArray<TESLoadScreen *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_14129b9f0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14129b9f0

// @f4 0x14129ba40
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14129ba50 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14129ba50

// @f4 0x14129baa0
// BSTArray<TESLoadScreen *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14129bab0 {
struct TESLoadScreen;  // TESLoadScreen
class ScrapHeap;

// BSTArray<TESLoadScreen*, BSScrapArrayAllocator>
struct TESLoadScreenPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129bab0

// @f4 0x14129bae0
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14129baf0 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129baf0

// @f4 0x14129bb20
// BSTArray<TESLoadScreen *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14129bb30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14129bb30

// @f4 0x14129bb50
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14129bb60 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESLoadScreenPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14129bb60

// @f4 0x14129bc80
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14129bc90 {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESLoadScreenPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESLoadScreen*));
}
}   // namespace f4m_14129bc90

// @f4 0x14129bd60
// UserEvents::QVATS   usereventdefines.h:212
namespace f4m_14129bd70 {
extern int DAT_145adbe98;
extern unsigned char DAT_145adbe90[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QVATS_2_destroy_VATSStr();

void* UserEvents_QVATS()
{
    if ((DAT_145adbe98 & 1) == 0)
    {
        DAT_145adbe98 = DAT_145adbe98 | 1;
        BSFixedString_ctor(DAT_145adbe90, "VATS");
        atexit_f(QVATS_2_destroy_VATSStr);
    }
    return DAT_145adbe90;
}
}   // namespace f4m_14129bd70

// @f4 0x14129bdc0
// BSTArray<TESLoadScreen *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_14129bdd0 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14129bdd0

// @f4 0x142acb650
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142acb660 {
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
}   // namespace f4m_142acb660

// @f4 0x142acb680
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142acb690 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142acb690

// @f4 0x142acb690
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142acb6a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acb6a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142acb6a0

// @f4 0x142acb6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142acb6f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142acb6f0

// @f4 0x142acb6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142acb700 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142acb700

// @f4 0x142acb700
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142acb710 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142acb710

// @f4 0x142acb710
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142acb720 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142acb720

// @f4 0x142acb720
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142acb730 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142acb730

// @f4 0x142acb730
// `dynamic initializer for 'LoadingMenu::spModel''   loadingmenu.cpp:71
namespace f4m_142acb740 {
void destroy_spModel();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spModel()
{
    atexit_f(destroy_spModel);
}
}   // namespace f4m_142acb740

// @f4 0x142acb740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142acb750 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142acb750

// @f4 0x142acb760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142acb770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142acb770

// @f4 0x142acb780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142acb790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142acb790

// @f4 0x142acb790
// `dynamic initializer for 'LoadingMenuZoomTargetName''   loadingmenu.cpp:73
namespace f4m_142acb7a0 {
class BSFixedString;

extern BSFixedString LoadingMenuZoomTargetName_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_LoadingMenuZoomTargetName();
extern int atexit_f(void (*cleanup)());

void init_LoadingMenuZoomTargetName()
{
    BSFixedString_ctor(&LoadingMenuZoomTargetName_f, "LoadingMenuZoomTarget");
    atexit_f(destroy_LoadingMenuZoomTargetName);
}
}   // namespace f4m_142acb7a0

// @f4 0x142acb8e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142acb8f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142acb8f0

// @f4 0x142accb60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142accb70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142accb70

// @f4 0x142accb80
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142accb90 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142accb90

// @f4 0x142accba0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142accbb0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142accbb0

// @f4 0x142accbc0
// `dynamic initializer for 'g_LoadingMenuFactory''   loadingmenu.cpp:145
namespace f4m_142accbd0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_LoadingMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "LoadingMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142accbd0

// @f4 0x142acccc0
// nsLoadingMenu::`dynamic initializer for 'strBackPCKey''   loadingmenu.cpp:139
namespace f4m_142acccd0 {
struct FixedString;

extern FixedString nsLoadingMenu_strBackPCKey;
extern void nsLoadingMenu_destroy_strBackPCKey();

FixedString* BSFixedStringCS_ctor(FixedString* destination);
int atexit_f(void (*cleanup)());

int nsLoadingMenu_init_strBackPCKey()
{
    BSFixedStringCS_ctor(&nsLoadingMenu_strBackPCKey);
    return atexit_f(nsLoadingMenu_destroy_strBackPCKey);
}
}   // namespace f4m_142acccd0

// @f4 0x142accce0
// nsLoadingMenu::`dynamic initializer for 'strForwardPCKey''   loadingmenu.cpp:138
namespace f4m_142acccf0 {
extern unsigned char nsLoadingMenu_strForwardPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_f(void (*)());
void nsLoadingMenu_destroy_strForwardPCKey();

void nsLoadingMenu_init_strForwardPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strForwardPCKey);
    atexit_f(nsLoadingMenu_destroy_strForwardPCKey);
}
}   // namespace f4m_142acccf0

// @f4 0x142accd00
// nsLoadingMenu::`dynamic initializer for 'strStrafeLeftPCKey''   loadingmenu.cpp:140
namespace f4m_142accd10 {
extern unsigned char nsLoadingMenu_strStrafeLeftPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_f(void (*)());
void nsLoadingMenu_destroy_strStrafeLeftPCKey();

void nsLoadingMenu_init_strStrafeLeftPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strStrafeLeftPCKey);
    atexit_f(nsLoadingMenu_destroy_strStrafeLeftPCKey);
}
}   // namespace f4m_142accd10

// @f4 0x142accd20
// nsLoadingMenu::`dynamic initializer for 'strStrafeRightPCKey''   loadingmenu.cpp:141
namespace f4m_142accd30 {
extern unsigned char nsLoadingMenu_strStrafeRightPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_f(void (*)());
void nsLoadingMenu_destroy_strStrafeRightPCKey();

void nsLoadingMenu_init_strStrafeRightPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strStrafeRightPCKey);
    atexit_f(nsLoadingMenu_destroy_strStrafeRightPCKey);
}
}   // namespace f4m_142accd30

// @f4 0x142accd40
// nsLoadingMenu::`dynamic initializer for 'strVATSPCKey''   loadingmenu.cpp:142
namespace f4m_142accd50 {
extern unsigned char nsLoadingMenu_strVATSPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_f(void (*)());
void nsLoadingMenu_destroy_strVATSPCKey();

void nsLoadingMenu_init_strVATSPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strVATSPCKey);
    atexit_f(nsLoadingMenu_destroy_strVATSPCKey);
}
}   // namespace f4m_142accd50

// @f4 0x142acce20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142acce30 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adbe84;
extern float DAT_145adbe88;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adbe84 = fBS2HkScaleSC_f;
	DAT_145adbe88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142acce30

// @f4 0x142acce50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142acce60 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adbe74;
extern float DAT_145adbe78;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adbe74 = fHk2BSScaleSC;
	DAT_145adbe78 = fHk2BSScaleSC;
}
}   // namespace f4m_142acce60

// @f4 0x142bf3300
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf3310 {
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
void DestroyNiPtrArray_142bf3310() {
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
}   // namespace f4m_142bf3310

// @f4 0x142bf3360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf3370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf3370

// @f4 0x142bf3370
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf3380 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf3380

// @f4 0x142bf3380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bf3390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf3390

// @f4 0x142bf3390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf33a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf33a0

// @f4 0x142bf33a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf33b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf33b0

// @f4 0x142bf33b0
// `dynamic atexit destructor for 'LoadingMenu::spModel''
namespace f4m_142bf33c0 {
struct RefObject_142bf33c0
{
    virtual ~RefObject_142bf33c0();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject_142bf33c0* LoadingMenu_spModel;

void destroy_spModel()
{
    RefObject_142bf33c0* object = LoadingMenu_spModel;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace f4m_142bf33c0

// @f4 0x142bf33d0
// `dynamic atexit destructor for 'LoadingMenuZoomTargetName''
namespace f4m_142bf33e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuZoomTargetName_f;
void BSFixedString_dtor(void *object);

void destroy_LoadingMenuZoomTargetName() { BSFixedString_dtor(&LoadingMenuZoomTargetName_f); }
}   // namespace f4m_142bf33e0

// @f4 0x142bf33e0
// `UserEvents::QVATS'::`2'::`dynamic atexit destructor for 'VATSStr''
namespace f4m_142bf33f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adbe90;
void BSFixedString_dtor(void *object);

void QVATS_2_destroy_VATSStr() { BSFixedString_dtor(&DAT_145adbe90); }
}   // namespace f4m_142bf33f0

// @f4 0x142bf3fb0
// nsLoadingMenu::`dynamic atexit destructor for 'strBackPCKey''
namespace f4m_142bf3fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strBackPCKey;
void BSFixedStringCS_dtor(void *object);

void nsLoadingMenu_destroy_strBackPCKey_2() { BSFixedStringCS_dtor(&nsLoadingMenu_strBackPCKey); }
}   // namespace f4m_142bf3fc0

// @f4 0x142bf3fc0
// nsLoadingMenu::`dynamic atexit destructor for 'strForwardPCKey''
namespace f4m_142bf3fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strForwardPCKey;
void BSFixedStringCS_dtor(void *object);

void nsLoadingMenu_destroy_strForwardPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strForwardPCKey); }
}   // namespace f4m_142bf3fd0

// @f4 0x142bf3fd0
// nsLoadingMenu::`dynamic atexit destructor for 'strStrafeLeftPCKey''
namespace f4m_142bf3fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strStrafeLeftPCKey;
void BSFixedStringCS_dtor(void *object);

void nsLoadingMenu_destroy_strStrafeLeftPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strStrafeLeftPCKey); }
}   // namespace f4m_142bf3fe0

// @f4 0x142bf3fe0
// nsLoadingMenu::`dynamic atexit destructor for 'strStrafeRightPCKey''
namespace f4m_142bf3ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strStrafeRightPCKey;
void BSFixedStringCS_dtor(void *object);

void nsLoadingMenu_destroy_strStrafeRightPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strStrafeRightPCKey); }
}   // namespace f4m_142bf3ff0

// @f4 0x142bf3ff0
// nsLoadingMenu::`dynamic atexit destructor for 'strVATSPCKey''
namespace f4m_142bf4000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strVATSPCKey;
void BSFixedStringCS_dtor(void *object);

void nsLoadingMenu_destroy_strVATSPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strVATSPCKey); }
}   // namespace f4m_142bf4000
