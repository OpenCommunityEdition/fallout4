#pragma once
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#endif
#include <directxmath.h>
#include <xmmintrin.h>

class BSCullingProcess;
class BSFixedString;
class BSGeometry;
class BSGeometryListCullingProcess;
class BSMultiBound;
class BSMultiBoundShape;
class BSSceneGraph;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiCamera;
class NiColorA;
class NiCullingProcess;
class NiFrustumPlanes;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiPoint3A;
class NiTransform;
class ShadowSceneNode;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;
template <class T> class NiPointer;

class BSShaderUtil {
    BSShaderUtil();
    ~BSShaderUtil();
public:
    static void SetMaterialAlpha(NiAVObject * apAVObj, float afAlpha, bool abOnlyFade);
    static void RecursiveSetPropertyWireframe(NiAVObject * apObject, bool abWireframe);
    static void InitSDM();
    static void KillSDM();
    static void SetShadowFlags(NiAVObject * apObject);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 & akViewPoint, NiCullingProcess & akCuller, BSMultiBoundShape * apMultiBound);
    static bool GetMultiBoundVisibleAgainstActiveOccluders(const NiPoint3 & akViewPoint, NiCullingProcess & akCuller, BSMultiBound * apMultiBound);
    static NiColorA GetMultiBoundDebugColor(NiCullingProcess & akCuller, BSMultiBound * apMultiBound);
    static void AccumulateScene(NiCamera * apCamera, NiAVObject * apScene, BSCullingProcess & aCuller, bool abFadeNodeOnVisible);
    static void AccumulateSceneArray(NiCamera * apCamera, const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & arSceneA, BSCullingProcess & aCuller, bool abCheckAppCull);
    static void CullCollectedObjects(BSGeometryListCullingProcess & aListCuller, BSCullingProcess & aCuller);
    static void RenderScene(NiCamera * apCamera, BSShaderAccumulator * apAccumulator, bool abAddTemporalAAJitter);
    static void RenderSceneDeferred(NiCamera * apCamera, BSShaderAccumulator * apAccumulator, NiCullingProcess & aCuller, ShadowSceneNode * apSSN, int auiOutputTarget, int auiDepthBuffer, bool aRenderAlphaMask, bool aCameraJitter);
    static void RenderScenePreResolveDepth(NiCamera * apCamera, BSShaderAccumulator * apAccumulator, bool abAddTemporalAAJitter);
    static void RenderScenePostResolveDepth(NiCamera *, BSShaderAccumulator *);
    static void EnableBloodDecalGeometry(NiAVObject * apRoot, bool abEnable);
    static NiAVObject * FindBloodDecalGeometry(NiAVObject * apRoot);
    static void SetWeaponBloodAmount(NiAVObject * apRoot, float afAmount);
    static void SetEditorAlphaTestRef(NiAVObject * apRoot, unsigned short ausTestRef);
    static short GetEditorAlphaTestRef(NiAVObject * apRoot);
    static void SetTexturesCanDegrade(NiAVObject * apRoot, bool aCanDegrade);
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A & avWorldVec, const NiMatrix3 & aObjectWorldRot, NiPoint3A & arvOutModelVec);
    static void GenerateWorldSpaceProjectionFromWorldSpaceVector(const NiPoint3 & avWorldVec, const NiTransform & aObjectWorldTrans, DirectX::XMFLOAT4X4A & arOutProjection);
    static DirectX::XMMATRIX GenerateWorldSpaceProjectionFromWorldSpaceVector(const NiPoint3 & avWorldVec, const NiTransform & aObjectWorldTrans);
    static void GetCompressedNormal(unsigned int auiCompressed, NiPoint3 & arNormal);
    static bool IsCulled(NiAVObject * apObject);
    static NiNode * GenerateSphere(float, NiColorA, NiColorA, int, int);
    static BSGeometry * GenerateEllipsoid(const NiPoint3 & aRadius);
    static BSGeometry * GenerateHemisphere(float afRadius, NiColorA akSphereColor);
    static BSGeometry * GenerateCone(float afRadiusNear, float afRadiusFar, float afLength, unsigned short aiSegments, NiColorA akConeColor, bool abWireframe);
    static BSGeometry * GenerateBox(float afLength, float afWidth, float afHeight, NiColorA akBoxColor, bool abWireframe);
    static BSGeometry * GenerateUnscaledBox();
    static void MakePlanesForMinMaxBox(NiFrustumPlanes & akPlanes, NiPoint3 aBoxMin, NiPoint3 aBoxMax, NiTransform & aTransform);
    static void RecursiveSetModelSpaceProjection(NiAVObject * apObject);
    static void RecursiveSetProjectedData(NiAVObject * apObject, const NiColorA & arParams, const NiColorA & arColor);
    static void RecursiveSetProjectedUVParams(NiAVObject * apObject, const NiColorA & arParams);
    static void RecursiveSetProjectedUVColor(NiAVObject * apObject, const NiColorA & arColor);
    static void InvalidateRenderPasses(NiAVObject * apRoot);
    static void ClearRenderPasses(NiAVObject * apRoot);
    static void SetCameraFOV(NiCamera * apCamera, float afFOV, float afFar, float afNear);
    static void SetCameraFOV(BSSceneGraph * apSceneGraph, float afFOV, bool abForce, NiCamera * apCamera, bool abSetLODMult);
    static void GetD3DFromNi(DirectX::XMFLOAT4X4 & kD3D, const NiMatrix3 & kNiRot, const NiPoint3 & kNiTrans, float fNiScale);
    static void GetD3DFromNi(DirectX::XMFLOAT4X4 & kD3D, const NiTransform & kNi);
    static void GetD3DFromNiNoAdjust(DirectX::XMFLOAT4X4 & kD3D, const NiMatrix3 & kNiRot, const NiPoint3 & kNiTrans, float fNiScale);
    static void GetD3DFromNiNoAdjust(DirectX::XMFLOAT4X4 & kD3D, const NiTransform & kNi);
    static void GetD3DTransposeFromNi(DirectX::XMFLOAT4X4 & kD3D, const NiMatrix3 & kNiRot, const NiPoint3 & kNiTrans, float fNiScale);
    static void GetD3DTransposeFromNi(DirectX::XMFLOAT4X4 & kD3D, const NiTransform & kNi);
    static void GetD3DTransposeFromNiNoAdjust(DirectX::XMFLOAT4X4 & kD3D, const NiMatrix3 & kNiRot, const NiPoint3 & kNiTrans, float fNiScale);
    static void GetD3DTransposeFromNiNoAdjust(DirectX::XMFLOAT4X4 & kD3D, const NiTransform & kNi);
    static DirectX::XMMATRIX GetXMFromNi(const NiTransform & kNi);
    static DirectX::XMMATRIX GetXMFromNiPreviousAdjust(const NiTransform & kNi);
    static DirectX::XMMATRIX GetXMFromNiNoAdjust(const NiTransform & kNi);
    static DirectX::XMMATRIX GetXMTransposeFromNi(const NiTransform &);
    static DirectX::XMMATRIX GetXMTransposeFromNiNoAdjust(const NiTransform & kNi);
    static DirectX::XMMATRIX ApplyPosAdjust(const DirectX::XMMATRIX & aMatrix, const __m128 & aPosAdjust);
    static __m128 SetW(const __m128 & aXYZ, const __m128 & aW);
    static void CombineObjects(NiNode * apParent, BSScrapArray<BSTriShape *> & apGeoms, unsigned int auiCount, bool aDetachGeometries, unsigned int uiOffset);
    static void CombineSortedObjects(NiNode * apParent, BSTriShape ** apGeoms, unsigned int auiCount, bool aDetachGeometries);
    static void CombineObjectsTint(BSTriShape ** apGeoms, unsigned int auiCount, bool abUndo);
    static void TintGeometry(BSGeometry * apGeom, const NiColorA & arColor, bool abKeepTexture);
    static void UndoTintGeometry(BSGeometry * apGeom);
    static void AddNoLightingPropertyRecurse(NiAVObject * apObject);
    static void PrepareObjectWithNoLightingRecurse(NiAVObject * apObject);
    static const unsigned int MAX_ARRAY_SIZE;
    static bool bTintMipMaps;
#ifdef BETAVERSION
    static BSTHashMap<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable> lDebugBoundVisMap;
    static BSTHashMap<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable> lDebugBoundRefMap;
    static bool bDebugCombine;
#endif
    static BSFixedString * pConvertedTextureName;
    static BSFixedString * pBGConvertedTextureName;
#ifdef BETAVERSION
private:
    static bool DisplayCombinedBoundsS;
public:
#endif
#ifdef BETAVERSION
public:
    static void RecursiveClearWorldBoundChange(NiAVObject *apObject);
    static bool ToggleDebugBoundVis(NiAVObject *apObj);
    static void UpdateDebugBoundVis(NiAVObject *apObj, NiNode *apDebugVisNode);
    static void UpdateDebugBoundVis();
    static void ClearDebugBoundVis();
    static void RunShaderMaterialsAnalysis(NiAVObject *ap3D, const char *apName);
    static void SSGStdout(NiAVObject *apObject, char *apPrefix, unsigned __int64 auiPrefixSize);
    static bool QDisplayCombinedBoundsS() { return DisplayCombinedBoundsS; }
    static void SetDisplayCombinedBoundsS(bool val) { DisplayCombinedBoundsS = val; }
#endif
};
