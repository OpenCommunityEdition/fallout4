#include <intrin.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsparticleshaderproperty.h"
#include "bsshader/shaders/bsskyshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/skyobject.h"
#include "shared/sky/sun.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Sky\\Sun.cpp"

SettingT<GameSettingCollection> Sun::fSunMinimumGlareScale("fSunMinimumGlareScale", 0.25f);
SettingT<GameSettingCollection> Sun::fSunReduceGlareSpeed("fSunReduceGlareSpeed", 4.0f);
SettingT<GameSettingCollection> Sun::fSunAlphaTransTime("fSunAlphaTransTime", 2.0f);
SettingT<GameSettingCollection> Sun::fSunXExtreme("fSunXExtreme", 400.0f);
SettingT<GameSettingCollection> Sun::fSunYExtreme("fSunYExtreme", 25.0f);
SettingT<GameSettingCollection> Sun::fSunZExtreme("fSunZExtreme", -100.0f);
SettingT<GameSettingCollection> Sun::fSunShadowMinAngle("fSunShadowMinAngle", 30.0f);
SettingT<GameSettingCollection> Sun::fSunShadowScale("fSunShadowScale", 0.0f);
SettingT<INISettingCollection> Sun::fSunBaseSize("fSunBaseSize:Weather", 425.0f);
SettingT<INISettingCollection> Sun::fSunGlareSize("fSunGlareSize:Weather", 600.0f);

Sun::Sun() {
    NiNode *ptmp = spRoot;
    if (ptmp)
        spRoot = 0;
    NiBillboardNode *old = spSunBaseNode;
    if (old)
        spSunBaseNode = 0;
    NiBillboardNode *pBillboardNode = spSunGlareNode;
    if (pBillboardNode)
        spSunGlareNode = 0;
    BSTriShape *pTriShape = spSunBase;
    if (pTriShape)
        spSunBase = 0;
    BSTriShape *otherOld = spSunQuery;
    if (otherOld)
        spSunQuery = 0;
    BSTriShape *newOld = spSunGlare;
    if (newOld)
        spSunGlare = 0;
    NiDirectionalLight *pDirectionalLight = spLight;
    if (pDirectionalLight)
        spLight = 0;
    NiDirectionalLight *nextOld = spCloudLight;
    if (nextOld)
        spCloudLight = 0;
    fGlareScale = 0.0f;
    bDoOcclusionTests = false;
}

void Sun::CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator *apAccumulator, NiCamera *apCamera) {
    AutoMemContext tempMemContext(MC_GAME_SKY, true, BS_FILE, 559);
    if (spSunQuery && bDoOcclusionTests && apAccumulator) {
        spSunAccumulator = apAccumulator;
        BSTriShape *pgeometry = spSunQuery;
        pgeometry->SetAppCulled(false);
        apAccumulator->DoSunOcclusionQueury(pgeometry, aiTestNumber, apCamera);
        pgeometry->SetAppCulled(true);
    }
}

void Sun::StartSunOcclusion() {
    bDoOcclusionTests = true;
    if (spSunAccumulator)
        spSunAccumulator->ResetSunOcclusion();
}

void Sun::StopSunOcclusion() {
    bDoOcclusionTests = false;
}

float Sun::GetIntensity() {
    if (spSunGlare->QShaderProperty() && spSunGlare->QShaderProperty()->GetRTTI() == &BSSkyShaderProperty::ms_RTTI &&
        spSunGlare->QShaderProperty())
        return static_cast<BSParticleShaderProperty *>(spSunGlare->QShaderProperty())->GetNormalSpeed();
    return 0.0f;
}

void Sun::SetAccumulator(BSShaderAccumulator *apAccum) {
    spSunAccumulator = apAccum;
}
