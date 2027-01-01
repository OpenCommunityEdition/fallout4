#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nifrustum.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSCullingProcess;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class INISettingCollection;
class ImageSpaceModifierInstance;
class MenuLight;
class NiAVObject;
class NiCamera;
class NiNode;
class NiPoint2;
class NiUpdateData;
class ShadowSceneNode;
class UI3DSceneManager;
template <class T> class SettingT;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class UI3DSceneManager : public BSTSingletonSDM<UI3DSceneManager, BSTSingletonSDMOpStaticBuffer> {
public:
    UI3DSceneManager();
    ~UI3DSceneManager();
    void CreateUICamera();
    void AttachChild(NiAVObject *apNewChild, INTERFACE_LIGHT_SCHEME aeLightScheme);
    void AttachChild(NiAVObject *apNewChild);
    void Update(NiUpdateData &arUpdateData);
    void DetachChild(NiAVObject *apDetachChild, INTERFACE_LIGHT_SCHEME aeLightScheme);
    void DetachChild(NiAVObject *apDetachChild);
    void PushLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);
    void PopLightScheme(INTERFACE_LIGHT_SCHEME aeScheme);
    NiNode *QLightSchemeParentNode(INTERFACE_LIGHT_SCHEME) const;
    void CacheCamera();
    void RestoreCamera();
    void SetCameraPosition(const NiPoint3 &akPos);
    void SetCameraLookAt(const NiPoint3 &akPos);
    void SetCameraRotate(const NiMatrix3 &akRot);
    void SetCameraFOV(float afFOV);
    void QCameraPosition(NiPoint3 &akPos) const;
    void QCameraRotate(NiMatrix3 &akRot) const;
    void SetCameraFrustumForPipboy();
    void SetVatsEffectCamera(bool abReset);
    void GetRayFromScreenPoint(NiPoint3 &arDir, NiPoint3 &arOrig, NiPoint2 &arPoint);
    void GetScreenPointFromWorldPoint(NiPoint3 &arOutPoint, NiPoint3 &arWorldLocation);
    void AddImageSpaceMod(NiPointer<ImageSpaceModifierInstance> &aspMod);
    void RemoveImageSpaceMod(NiPointer<ImageSpaceModifierInstance> &aspMod);
    void AttachLightingToNode(NiNode *apNode);
    void RefreshSchemeLights(INTERFACE_LIGHT_SCHEME aeScheme);
protected:
    void InitLightingSchemes();
    static SettingT<INISettingCollection> fBookLightX;
    static SettingT<INISettingCollection> fBookLightY;
    static SettingT<INISettingCollection> fBookLightZ;
    static SettingT<INISettingCollection> fBookLightDiffuseColorR;
    static SettingT<INISettingCollection> fBookLightDiffuseColorG;
    static SettingT<INISettingCollection> fBookLightDiffuseColorB;
    static SettingT<INISettingCollection> fBookLightRadius;
    static SettingT<INISettingCollection> fBookLightDimmerValue;
    static SettingT<INISettingCollection> fBookLight2X;
    static SettingT<INISettingCollection> fBookLight2Y;
    static SettingT<INISettingCollection> fBookLight2Z;
    static SettingT<INISettingCollection> fBookLight2DiffuseColorR;
    static SettingT<INISettingCollection> fBookLight2DiffuseColorG;
    static SettingT<INISettingCollection> fBookLight2DiffuseColorB;
    static SettingT<INISettingCollection> fBookLight2Radius;
    static SettingT<INISettingCollection> fBookLight2DimmerValue;
    BSCullingProcess *p3dInterfaceCullingProcess;
    NiPointer<BSShaderAccumulator> sp3dInterfaceAccum;
    NiPointer<NiCamera> spUICamera;
    BSSpinLock ScenegraphLock;
    ShadowSceneNode *pShadowNode;
    NiNode *pSchemeParentNodesA[8];
    BSTArray<MenuLight *, BSTArrayHeapAllocator> LightingSchemes;
    INTERFACE_LIGHT_SCHEME eLightScheme;
    BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator> LightSchemeStackA;
    BSTArray<NiPointer<ImageSpaceModifierInstance>, BSTArrayHeapAllocator> ImageSpaceMods;
    NiPoint3 kLastCameraTranslate;
    NiMatrix3 kLastCameraRotate;
    NiFrustum kLastCameraFrustum;
};
