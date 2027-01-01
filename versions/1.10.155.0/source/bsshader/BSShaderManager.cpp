#include <math.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsshader/bsbatchrenderer.h"
#include "bsshader/bseffectshaderpropertycolorcontroller.h"
#include "bsshader/bseffectshaderpropertyfloatcontroller.h"
#include "bsshader/bseyecenterextradata.h"
#include "bsshader/bsfogproperty.h"
#include "bsshader/bsinstancegroup.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bslightingshaderpropertycolorcontroller.h"
#include "bsshader/bslightingshaderpropertyfloatcontroller.h"
#include "bsshader/bslightingshaderpropertyushortcontroller.h"
#include "bsshader/bsmeshcombinercomputeshader.h"
#include "bsshader/bsmeshlodtrishape.h"
#include "bsshader/bsnialphapropertytestrefcontroller.h"
#include "bsshader/bsorderednode.h"
#include "bsshader/bspackedcombinedgeomdataextra.h"
#include "bsshader/bspsyslodmodifier.h"
#include "bsshader/bspsyssimplecolormodifier.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshadermanager.local.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/bsshaderutil.h"
#include "bsshader/bsshadowlight.h"
#include "bsshader/bstreenode.h"
#include "bsshader/imagespacemanager.h"
#include "bsshader/shaders/bseffectshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bsshader/shaders/bsparticleshader.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "bsshader/shaders/bswatershaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#ifdef BETAVERSION
#include "bsshader/debugtextureviewer.h"
#endif

namespace CreateNS_BSEffectShaderPropertyColorController { NiObject *Create(); }
namespace CreateNS_BSEffectShaderPropertyFloatController { NiObject *Create(); }
namespace CreateNS_BSEyeCenterExtraData { NiObject *Create(); }
namespace CreateNS_BSLeafAnimNode { NiObject *Create(); }
namespace CreateNS_BSLightingShaderPropertyColorController { NiObject *Create(); }
namespace CreateNS_BSLightingShaderPropertyFloatController { NiObject *Create(); }
namespace CreateNS_BSLightingShaderPropertyUShortController { NiObject *Create(); }
namespace CreateNS_BSMeshLODTriShape { NiObject *Create(); }
namespace CreateNS_BSNiAlphaPropertyTestRefController { NiObject *Create(); }
namespace CreateNS_BSOrderedNode { NiObject *Create(); }
namespace CreateNS_BSPSysLODModifier { NiObject *Create(); }
namespace CreateNS_BSPSysSimpleColorModifier { NiObject *Create(); }
namespace CreateNS_BSPackedCombinedGeomDataExtra { NiObject *Create(); }
namespace CreateNS_BSPackedCombinedSharedGeomDataExtra { NiObject *Create(); }
namespace CreateNS_BSShaderTextureSet { NiObject *Create(); }
namespace CreateNS_BSSkyShaderProperty { NiObject *Create(); }
namespace CreateNS_BSTreeNode { NiObject *Create(); }
namespace CreateNS_BSWaterShaderProperty { NiObject *Create(); }
void RegisterBSFadeNode();
namespace BSTextureDB { BSResource::ErrorCode Reload(const char *apNameText); }
#undef BS_FILE
#define BS_FILE "BSShaderManager.cpp"
namespace BSSystemFileStreamer { void UncacheAll(bool); }
namespace BSDFDecals_Compute { void ReloadShaders(); }
namespace BSDismemberCompute { void ReloadShaders(); }
namespace BSSkinnedDecalCompute { void ReloadShaders(); }

#ifdef BETAVERSION
namespace { extern __declspec(thread) const char *pLoadWarningFileName; }
#endif

SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
SettingT<INISettingCollection> iTrilinearThreshold("iTrilinearThreshold:Display", 3);
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);
BSTArray<NiPointer<BSInstanceGroup>, BSTArrayHeapAllocator> BSShaderManager::InstanceGroups;

BSShaderManager::State::~State() {}

BSShaderManager::State BSShaderManager::St;
BSShaderManager BSShaderManager::Instance;
NiPointer<BSShader> BSShaderManager::pspShader[13];
BSTArray<BSShaderTextureSet *, BSTArrayHeapAllocator> BSShaderManager::DismembermentTextureArray;
NiColor BSShaderManager::kBackgroundColor = NiColor::BLACK;
NiColorA BSShaderManager::fpInterfaceTint = NiColorA::BLACK;
NiColor BSShaderManager::DirectionalAmbientColorsA[3][2];
NiColor BSShaderManager::LocalDirectionalAmbientColorsA[3][2];

BSShaderManager::BSShaderManager() {
    pTimerFunction = 0;
    bInitialized = false;
    for (int i = 0; i < 13; ++i)
        pspShader[i] = 0;
    St.cSceneGraph = 0;
    bImageSpaceEffects = true;
    iSelfIllumCount = 0;
    bOcclusionQuery = false;
    BSParticleShader::SetFOVAdjust(NiSin(0.654498f) / NiCos(0.654498f) / (NiSin(0.65449846f) / NiCos(0.65449846f)));
    spCamera = 0;
    ImageSpaceManager::pInstance = 0;
    SetFlatAmbientColor(NiColor::WHITE);
}

void BSShaderManager::SetInterior(bool abIsInterior) {
    St.bInterior = abIsInterior;
    BSShadowLight::fFadeDistance = 200000.0f;
    BSShadowLight::fFadeDistanceSquared = 4e+10f;
}

void BSShaderManager::Reinitialize() {
    if (!bInitialized) {
        Initialize();
        return;
    }
    BSBatchRenderer::InitSDM();
    ImageSpaceManager *old = ImageSpaceManager::pInstance;
    if (old) {
        delete old;
        ImageSpaceManager::pInstance = 0;
    }
    ImageSpaceManager::pInstance = new ImageSpaceManager;
}

void BSShaderManager::RegisterStreamables() {
    NiStream::RegisterLoader("BSLightingShaderProperty", BSLightingShaderProperty::CreateObject);
    NiStream::RegisterLoader("BSWaterShaderProperty", CreateNS_BSWaterShaderProperty::Create);
    NiStream::RegisterLoader("BSEffectShaderProperty", BSEffectShaderProperty::CreateObject);
    NiStream::RegisterLoader("BSSkyShaderProperty", CreateNS_BSSkyShaderProperty::Create);
    NiStream::RegisterLoader("BSGrassShaderProperty", BSGrassShaderProperty::CreateObject);
    NiStream::RegisterLoader("BSShaderTextureSet", CreateNS_BSShaderTextureSet::Create);
    RegisterBSFadeNode();
    NiStream::RegisterLoader("BSTreeNode", CreateNS_BSTreeNode::Create);
    NiStream::RegisterLoader("BSLightingShaderPropertyFloatController", CreateNS_BSLightingShaderPropertyFloatController::Create);
    NiStream::RegisterLoader("BSLightingShaderPropertyUShortController", CreateNS_BSLightingShaderPropertyUShortController::Create);
    NiStream::RegisterLoader("BSLightingShaderPropertyColorController", CreateNS_BSLightingShaderPropertyColorController::Create);
    NiStream::RegisterLoader("BSEffectShaderPropertyFloatController", CreateNS_BSEffectShaderPropertyFloatController::Create);
    NiStream::RegisterLoader("BSEffectShaderPropertyColorController", CreateNS_BSEffectShaderPropertyColorController::Create);
    NiStream::RegisterLoader("BSNiAlphaPropertyTestRefController", CreateNS_BSNiAlphaPropertyTestRefController::Create);
    NiStream::RegisterLoader("BSPSysSimpleColorModifier", CreateNS_BSPSysSimpleColorModifier::Create);
    NiStream::RegisterLoader("BSPSysLODModifier", CreateNS_BSPSysLODModifier::Create);
    NiStream::RegisterLoader("BSOrderedNode", CreateNS_BSOrderedNode::Create);
    NiStream::RegisterLoader("BSLeafAnimNode", CreateNS_BSLeafAnimNode::Create);
    NiStream::RegisterLoader("BSMeshLODTriShape", CreateNS_BSMeshLODTriShape::Create);
    NiStream::RegisterLoader("BSPackedCombinedGeomDataExtra", CreateNS_BSPackedCombinedGeomDataExtra::Create);
    NiStream::RegisterLoader("BSEyeCenterExtraData", CreateNS_BSEyeCenterExtraData::Create);
    NiStream::RegisterLoader("BSPackedCombinedSharedGeomDataExtra", CreateNS_BSPackedCombinedSharedGeomDataExtra::Create);
}

BSShaderAccumulator *BSShaderManager::GetCurrentAccumulator() {
    return pCurrentShaderAccumulator;
}

void BSShaderManager::SetCurrentAccumulator(BSShaderAccumulator *apAccum) {
    pCurrentShaderAccumulator = apAccum;
}

SetEmittanceFunctor::SetEmittanceFunctor(const NiColor &arEmitColor) : EmitColor(arEmitColor) {}

SetExternalEmittanceFunctor::SetExternalEmittanceFunctor(NiColor *apExternalEmitColor) : pEmitColor(apExternalEmitColor) {}

void BSShaderManager::SetShadowSceneNode(int aiIndex, ShadowSceneNode *apSSN) {
    St.pShadowSceneNode[aiIndex] = apSSN;
}

BSFogProperty *BSShaderManager::GetFogProperty(int aiShadowSceneNode) {
    return St.pShadowSceneNode[aiShadowSceneNode]->GetFogProperty();
}

void BSShaderManager::SetFogProperty(int aiShadowSceneNode, BSFogProperty *apFog) {
    St.pShadowSceneNode[aiShadowSceneNode]->SetFogProperty(apFog);
}

BSShader *BSShaderManager::GetShader(int aiShaderIndex) {
    BSASSERT(809, aiShaderIndex >= 0 && aiShaderIndex <= 12, "Index out of bounds");
    return pspShader[aiShaderIndex];
}

void BSShaderManager::ReloadShaders(bool abClear) {
    BSSystemFileStreamer::UncacheAll(true);
    for (unsigned int i = 0; i < 13; ++i) {
        if (pspShader[i])
            pspShader[i]->ReloadShaders(abClear);
    }
    ImageSpaceManager::pInstance->ReloadShaders();
    BSDFDecals_Compute::ReloadShaders();
    BSDismemberCompute::ReloadShaders();
    BSSkinnedDecalCompute::ReloadShaders();
    BSMeshCombinerComputeShader::ReloadShaders();
}

void BSShaderManager::ReloadShaders(const char *abClear) {}

void BSShaderManager::RegisterShaderLoader(const char *apFXPFilename, BSReloadShaderI *apShaderLoader) {}

void BSShaderManager::UnregisterShaderLoader(const char *apFXPFilename) {}

void BSShaderManager::SetLoadedRange(tagRECT *apLoadedRect) {
    long halfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    long halfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;
    St.LoadedRange.r = static_cast<float>(apLoadedRect->left) + halfWidth;
    St.LoadedRange.g = static_cast<float>(apLoadedRect->bottom) + halfHeight;
    St.LoadedRange.b = halfWidth;
    St.LoadedRange.a = halfHeight;
}

#ifdef BETAVERSION
const char *BSShaderManager::QLoadWarningFile() {
    return pLoadWarningFileName;
}

void BSShaderManager::SetLoadWarningFile(const char *apFilename) {
    pLoadWarningFileName = apFilename;
}
#endif

bool BSShaderManager::ReloadTexture(const char *apFilename) {
    if (apFilename && *apFilename)
        return BSTextureDB::Reload(apFilename) != BSResource::EC_FILE_ERROR;
    return true;
}

void BSShaderManager::SetRenderMode(unsigned int auiRenderMode) {
    usRenderMode = static_cast<BSShaderManager::etRenderMode>(auiRenderMode);
    BSShaderAccumulator::RegisterObjectCurrent = !BSShaderAccumulator::pRegisterObjectFunc[auiRenderMode] ?
        BSShaderAccumulator::pRegisterObjectFunc[0] : BSShaderAccumulator::pRegisterObjectFunc[auiRenderMode];
    BSShaderAccumulator::FinishAccumulatingCurrent = !BSShaderAccumulator::pFinishAccumulatingFunc[auiRenderMode] ?
        BSShaderAccumulator::pFinishAccumulatingFunc[0] : BSShaderAccumulator::pFinishAccumulatingFunc[auiRenderMode];
}

#ifdef BETAVERSION
void BSShaderManager::RenderDebugTexture() {
    if (pDebugTextureViewer)
        pDebugTextureViewer->RenderEffect(0);
}
#endif

void BSShaderManager::RecursiveSetForcedDarkness(NiAVObject *apObj, float afForcedDarkness) {
    BSGeometry *pgeom = apObj->IsGeometry();
    if (pgeom) {
        NiProperty *target = pgeom->QProperty(1);
        if (target) {
            if (target->IsExactKindOf(&BSLightingShaderProperty::ms_RTTI) || target->IsExactKindOf(&BSGrassShaderProperty::ms_RTTI))
                static_cast<BSLightingShaderProperty *>(target)->SetForcedDarkness(afForcedDarkness);
        }
    }
    if (apObj->IsNode()) {
        for (unsigned int i = 0; i < static_cast<NiNode *>(apObj)->GetArrayCount(); ++i) {
            NiAVObject *child = static_cast<NiNode *>(apObj)->GetAt(i);
            if (child)
                RecursiveSetForcedDarkness(child, afForcedDarkness);
        }
    }
}

void BSShaderManager::ClearAllShaderPassStages() {}

void BSShaderManager::SetFOV(float afFOV) {
    float a = afFOV * 0.5f * 0.01745328f;
    BSParticleShader::SetFOVAdjust(NiSin(a) / NiCos(a) / (NiSin(0.65449846f) / NiCos(0.65449846f)));
}

DoAddToInstanceMap::DoAddToInstanceMap(BSTHashMap<unsigned __int64, BSTArray<BSGeometry *, BSTArrayHeapAllocator> *,
                                       BSTDefaultScatterTable> *aInstanceMap) : pInstanceMap(aInstanceMap) {}

void BSShaderManager::SetFlatAmbientColor(const NiColor &arColor) {
    for (unsigned int axis = 0; axis < 3; ++axis) {
        for (unsigned int side = 0; side < 2; ++side)
            DirectionalAmbientColorsA[axis][side] = arColor;
    }
    St.DirectionalAmbientTransform.m_Rotate = NiMatrix3::ZERO;
    St.DirectionalAmbientTransform.m_Translate.x = arColor.r;
    St.DirectionalAmbientTransform.m_Translate.y = arColor.g;
    St.DirectionalAmbientTransform.m_Translate.z = arColor.b;
    St.DirectionalAmbientTransform.m_fScale = 1.0f;
    St.AmbientSpecular = NiColorA::BLACK;
    St.bAmbientSpecularEnabled = false;
}

void BSShaderManager::ClearAllRenderPasses() {
    BSShaderUtil::ClearRenderPasses(St.pShadowSceneNode[0]);
    if (St.pShadowSceneNode[0]->QPortalGraph()) {
        for (unsigned int i = 0; i < St.pShadowSceneNode[0]->QPortalGraph()->GetAlwaysRenderArrayCount(); ++i)
            BSShaderUtil::ClearRenderPasses(St.pShadowSceneNode[0]->QPortalGraph()->GetAlwaysRenderAt(i));
    }
}

void BSShaderManager::UpdateSLIMode() {}
