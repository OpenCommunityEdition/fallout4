#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiTransform.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x14129ccb0
// LockpickingMenu::Init3DElements   lockpickingmenu.cpp:303
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14129ccc0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiColor {
  public:
    float r, g, b;
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor(const NiColor &c) : r(c.r), g(c.g), b(c.b) {}
};

struct NiUpdateData {
    float fTime;
    void *pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

struct NiNode {
    struct Dispatch {
        void *inherited[58];
        void (*AttachChild)(NiNode *, NiNode *, bool);
    } *methods;
    char objectState[0x28];
    NiTransform local;
    void SetTranslate(const NiPoint3 &p) {
        local.m_Translate.x = p.x;
        local.m_Translate.y = p.y;
        local.m_Translate.z = p.z;
    }
};

struct ModelEntry {
    char entryState[0x20];
    NiNode *pRoot;
};

struct NiControllerSequence {
    struct Dispatch {
        void *inherited[40];
        void (*Deactivate)(NiControllerSequence *, float, bool);
    } *methods;
    char sequenceState[0x38];
    unsigned m_eCycleType;
};

class NiControllerManager {
  public:
    char controllerState[0x60];
    struct ActiveSequences {
        NiControllerSequence **array;
        unsigned capacity, size;
    } m_kActiveSequences;
    void DeactivateAll(float easeOutTime) {
        for (unsigned i = 0; i < m_kActiveSequences.size; ++i) {
            NiControllerSequence *seq = m_kActiveSequences.array[i];
            seq->methods->Deactivate(seq, easeOutTime, false);
        }
    }
};

// Both load settings are cleared together before the six option bits are set.
struct ModelArgs {
    int iLODFadeMult;
    struct LoadLevel {
        unsigned value;
    } loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
        createFadeNode : 1, loadTextures : 1;
    ModelArgs()
        : iLODFadeMult(0), loadLevel(), prepareAfterLoad(1), faceGenModel(0), useErrorMarker(1),
          performProcess(1), createFadeNode(1), loadTextures(1) {}
};

struct ModelHandle {
    ModelEntry *pEntry;
    NiNode *Get() const { return pEntry->pRoot; }
};

class TESBoundObject;
class TESObjectREFR;
struct BGSDefaultObjectManager {
    char precedingObjects[0x48];
    TESBoundObject *skeletonKey;
};

class GameMenuBase {
  public:
    virtual ~GameMenuBase();

  private:
    char menuState[0xe0 - 8];
};

extern float DAT_143808820, DAT_143808808, DAT_1438087d8, DAT_1438087f0, DAT_143808838, DEG_TO_RAD,
    DAT_143808850;

class LockpickingMenu : public GameMenuBase {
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
    // Each resource handle supplies an entry pointer. The root follows its entry header.
    ModelHandle hLockModel;
    ModelHandle hPickModel;
    // Both attachments borrow the root without changing its reference count.
    NiNode *spLockRoot;
    float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle, fLockAngle;
    char lockAndPickState[0x20];
    bool bModelsInit;

  protected:
    NiPoint3 GetLockCenterOffset() {
        float radians = (DAT_1438087d8 - fLockAngle) * DEG_TO_RAD;
        NiPoint3 direction(cosf(radians), 0.0f, sinf(radians));
        return direction * DAT_143808850;
    }

    void Init3DElements();
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_QInstance();
extern TESObjectREFR *pPlayer;
extern unsigned TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR *, const TESBoundObject *);
// Demand takes the handle and the options by address. Its error code is unused.
extern int BSModelDB_Demand(const char *, ModelHandle &, const ModelArgs &);
extern void AppResourceCaching_Pause();
extern unsigned DAT_146541f68, DAT_146541f6c;
extern float DAT_1438088b0, DAT_1438088c8, DAT_1438088e0, DAT_1438088f8, DAT_143808910, DAT_143808928,
    DAT_143808940, DAT_143808958;
// Update receives the model root directly as its scene object.
extern void NiAVObject_Update(NiNode *, NiUpdateData &);
struct NiRTTI;
extern NiRTTI NiControllerManager_ms_RTTI;
// The root supplies the object base and the type filter selects a controller manager.
extern NiControllerManager *NiObjectNET_GetController(const NiNode *, const NiRTTI *);
extern NiControllerSequence *NiControllerManager_GetSequenceByName(NiControllerManager *, const BSFixedString &);
// StartAnimations receives the same root without a base adjustment.
extern void NiTimeController_StartAnimations(NiNode *);
extern const BSFixedString &InterfaceStrings_QLockpickingMenu3D();
// Create returns the same renderer pointer passed to all four methods.
namespace Interface3D {
class Renderer;
}
extern Interface3D::Renderer *Interface3D_Renderer_Create(const BSFixedString &, int, float, bool);
extern void Interface3D_Renderer_Enable(Interface3D::Renderer *, bool);
extern void Interface3D_Renderer_MainScreen_SetBackgroundMode(Interface3D::Renderer *, int);
// The attached scene object is the root used for both child calls.
extern void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Interface3D::Renderer *, NiNode *);
extern void Interface3D_Renderer_MainScreen_AddPointLight(Interface3D::Renderer *, NiPoint3, NiColor, float, float);

// src: PC_PDB_2019 0x14129ccc0
void LockpickingMenu::Init3DElements() {
    if (bModelsInit)
        return;
    TESBoundObject *key = BSTSingletonImplicit_QInstance().skeletonKey;
    ModelArgs dbArgs;
    const char *path = key && TESObjectREFR_GetInventoryObjectCount(pPlayer, key)
                           ? "Interface/Lockpicking/LockPickSkeletonKey01.nif"
                           : "Interface/Lockpicking/LockPick01.nif";
    BSModelDB_Demand(path, hPickModel, dbArgs);
    BSModelDB_Demand("Interface/Lockpicking/LockPickLock01.nif", hLockModel, dbArgs);
    AppResourceCaching_Pause();

    const float screenY =
        float(DAT_146541f68) / float(DAT_146541f6c) > 4.0f / 3.0f ? DAT_143808820 : DAT_143808808;
    const NiPoint3 origin(DAT_1438087f0, screenY, DAT_143808838);
    NiUpdateData UpdateData1;
    const NiPoint3 &center = GetLockCenterOffset();
    const NiPoint3 &xAdjusted = NiPoint3(origin.x - center.x, origin.y, origin.z);
    const float depth = xAdjusted.y - center.y;
    const NiPoint3 &pivot = NiPoint3(xAdjusted.x, depth, xAdjusted.z - center.z);
    OrigPickTranslate.x = pivot.x;
    OrigPickTranslate.y = pivot.y;
    OrigPickTranslate.z = pivot.z;

    const NiPoint3 delta = GetLockCenterOffset();
    NiPoint3 position;
    position.x = pivot.x + delta.x;
    position.z = pivot.z + delta.z;
    position.y = depth + delta.y;

    hPickModel.Get()->SetTranslate(position);
    NiAVObject_Update(hPickModel.Get(), UpdateData1);
    hLockModel.Get()->SetTranslate(origin);
    NiUpdateData UpdateData2;
    NiAVObject_Update(hLockModel.Get(), UpdateData2);

    NiControllerManager *manager = NiObjectNET_GetController(hLockModel.Get(), &NiControllerManager_ms_RTTI);
    if (manager) {
        pLockAnimManager = manager;
        pLockIntroAnim = NiControllerManager_GetSequenceByName(pLockAnimManager, BSFixedString("Intro"));
        pLockRotateAnim = NiControllerManager_GetSequenceByName(pLockAnimManager, BSFixedString("Rotate"));
        if (pLockRotateAnim)
            pLockRotateAnim->m_eCycleType = 2;
        pLockAnimManager->DeactivateAll(0.0f);
        NiTimeController_StartAnimations(hLockModel.Get());
    }

    manager = NiObjectNET_GetController(hPickModel.Get(), &NiControllerManager_ms_RTTI);
    if (manager) {
        pPickAnimManager = manager;
        pPickIntroAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("Intro"));
        pPickBendAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("PickDamage"));
        pPickBreakAnim = NiControllerManager_GetSequenceByName(pPickAnimManager, BSFixedString("PickBreak"));
        if (pPickBreakAnim)
            pPickBreakAnim->m_eCycleType = 2;
        pPickAnimManager->DeactivateAll(0.0f);
        NiTimeController_StartAnimations(hPickModel.Get());
    }

    Interface3D::Renderer *renderer = Interface3D_Renderer_Create(InterfaceStrings_QLockpickingMenu3D(), 6, 0.0f, false);
    if (renderer) {
        Interface3D_Renderer_Enable(renderer, false);
        Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, 1);
        spLockRoot->methods->AttachChild(spLockRoot, hPickModel.Get(), true);
        spLockRoot->methods->AttachChild(spLockRoot, hLockModel.Get(), true);
        Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, spLockRoot);
        const NiPoint3 translation(DAT_1438088b0, DAT_1438088c8, DAT_1438088e0);
        const NiColor diffuse(DAT_1438088f8, DAT_143808910, DAT_143808928);
        Interface3D_Renderer_MainScreen_AddPointLight(renderer, translation, diffuse, DAT_143808940, DAT_143808958);
    }
    bModelsInit = true;
}
}   // namespace f4m_14129ccc0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
