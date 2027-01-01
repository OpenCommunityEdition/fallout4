#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSFadeNode.cpp"
extern SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist;
extern SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist;
extern SettingT<INISettingCollection> fMeshLODFadeTimeDefault;
extern SettingT<INISettingCollection> bMeshLODRenderAllLevels;

SettingT<INISettingCollection> BSFadeNode::iMinNearDistance("iFadeNodeMinNearDistance:LOD", 500);
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
SettingT<INISettingCollection> fMeshLODFadeTimeDefault("fMeshLODFadeTime:Display", 1.0f);
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
SettingT<INISettingCollection> bMeshLODRenderAllLevels("bMeshLODRenderAllLevels:LOD", false);
SettingT<INISettingCollection> BSFadeNode::fLODMultTrees("fLODMultTrees:LOD", 0.5f);

BSFadeNode::BSFadeNode() : NiNode(0) {
    Init();
}

BSFadeNode::~BSFadeNode() {
    ClearGeomArray();
}

void BSFadeNode::Init() {
    fNearDistSqr = FLT_MAX;
    fFarDistSqr = FLT_MAX;
    eMultType = 0;
    if (bFadeEnabled) {
        fCurrentFade = 0.0f;
        fCurrentDecalFade = 0.0f;
        m_uFlags.SetBit(false, 0x2000000000);
        ucCurrentMeshLODLevel = bMeshLODRenderAllLevels.Bool() ? 3 : 1;
    } else {
        fCurrentDecalFade = 1.0f;
        fCurrentFade = 1.0f;
        m_uFlags.SetBit(true, 0x2000000000);
        ucCurrentMeshLODLevel = 3;
    }
    fBoundRadius = 0.0f;
    fTimeSinceUpdate = 0.0f;
    m_uFlags.SetBit(false, 0x2000000008000);
    fCurrentShaderLODLevel = 0.0f;
    fPreviousShaderLODLevel = 0.0f;
    fMeshLODFadeAmount = 1.0f;
    ucPreviousMeshLODLevel = 15;
    cMeshLODFadingLevel = 2;
    iFrameCounter = 0;
    fPreviousMaxA = 1.0f;
    m_uFlags.SetBit(true, 0x100004000);
}

void BSFadeNode::AddMovingSoundCallback(NiAVObject *apObj) {
    if (apObj && apObj->QTopFadeNode()) {
        BSFadeNode *pFadeNode = apObj->IsFadeNode();
        if (pFadeNode)
            pFadeNode->SetHasMovingSound(true);
    }
}

void BSFadeNode::InitSDM() {
    AutoMemContext tempMemContext(MC_RENDER_SYSTEM, true, BS_FILE, 289);
    spFadeAlpha = new NiAlphaProperty;
    spFadeAlpha->SetAlphaBlending(true);
    pFadeNodeAnimName = new BSFixedString("FadeNode Anim");
    spNullFadeNode = new BSFadeNode;
    BSFadeNode *ptmp = spNullFadeNode;
    ptmp->m_uFlags = ptmp->m_uFlags | 0x8000;
    ptmp->fCurrentFade = 1.0f;
    spNullFadeNode->fCurrentFade = 1.0f;
    spNullFadeNode->fCurrentDecalFade = 1.0f;
}

void BSFadeNode::CopyMembers(BSFadeNode *pDest, NiCloningProcess &arCloneData) {
    NiNode::CopyMembers(pDest, arCloneData);
    pDest->m_uFlags.SetBit(false, 0x2002000008000);
    pDest->fNearDistSqr = fNearDistSqr;
    pDest->fFarDistSqr = fFarDistSqr;
    pDest->eMultType = eMultType;
    pDest->m_uFlags.SetBit(true, 0x20004000);
}

void BSFadeNode::OnVisibleFrameOnly() {
    iFrameCounter = iFadeCounter;
}

void BSFadeNode::SetRange(float afNearDist, float afFarDist) {
    float minDist = iMinNearDistance.uValue.i;
    if (afNearDist < minDist) {
        float farLimit = 2.0f * minDist;
        fNearDistSqr = minDist;
        if (afFarDist < farLimit)
            fFarDistSqr = farLimit;
        else
            fFarDistSqr = afFarDist;
    } else {
        fNearDistSqr = afNearDist;
        fFarDistSqr = afFarDist;
    }
}

void BSFadeNode::SetLODMultType(ENUM_LOD_MULT aeMultType) {
    eMultType = static_cast<unsigned char>(aeMultType);
}

void BSFadeNode::UpdateUpwardPass(NiUpdateData &arUpdateData) {
    if (QTopFadeNode())
        UpdateWorldBound();
    else
        NiNode::UpdateUpwardPass(arUpdateData);
}

void RegisterBSFadeNode() {
    NiStream::RegisterLoader("BSFadeNode", NiNode::CreateObject);
}

void UnregisterBSFadeNode() {
    NiStream::UnregisterLoader("BSFadeNode");
}

namespace {

const float fInvLog2 = 1.0f / logf(2.0f);

}  // namespace

void BSFadeNode::SetMeshLODLevel1Fade(float afFade, ENUM_LOD_MULT aeType) {
    float *slot = &fMeshLODLevel1Fade[aeType];
    if (afFade == -1.0f)
        afFade = fMeshLODLevel1FadeDist.uValue.f;
    *slot = afFade;
}

void BSFadeNode::SetMeshLODLevel2Fade(float afFade, ENUM_LOD_MULT aeType) {
    float *slot = &fMeshLODLevel2Fade[aeType];
    if (afFade == -1.0f)
        afFade = fMeshLODLevel2FadeDist.uValue.f;
    *slot = afFade;
}

void BSFadeNode::SetMeshLODFadeTime(float afTime) {
    float fValue = afTime == -1.0f ? fMeshLODFadeTimeDefault.Float() : afTime;
    fMeshLODFadeTime = fValue;
    if (fValue <= 0.0f)
        fMeshLODFadeTime = 0.001f;
}

void BSFadeNode::SetFadeDistanceOverride(float afDistance) {
    if (afDistance == -1.0f)
        fFadeDistanceOverride = -1.0f;
    else
        fFadeDistanceOverride = afDistance;
}

float BSFadeNode::QMeshLODLevel1Fade(ENUM_LOD_MULT aeType) {
    if (BSShaderManager::QState().bInterior)
        return fInteriorMeshLODLevel1Fade[aeType];
    return fMeshLODLevel1Fade[aeType];
}

float BSFadeNode::QMeshLODLevel2Fade(ENUM_LOD_MULT aeType) {
    if (BSShaderManager::QState().bInterior)
        return fInteriorMeshLODLevel2Fade[aeType];
    return fMeshLODLevel2Fade[aeType];
}

BSFadeNode *BSFadeNode::FindParentFadeNode(NiAVObject *apObject) {
    BSFadeNode *pfn = 0;
    while (apObject) {
        pfn = apObject->IsTopFadeNode();
        apObject = pfn ? 0 : apObject->GetParent();
    }
    return pfn;
}

bool CheckFlag(unsigned int aFlag, unsigned int aCheck) {
    return (aCheck & aFlag) != 0;
}

unsigned int SetFlag(unsigned int aFlag, unsigned int aSet, bool abTF) {
    if (abTF)
        return aFlag | aSet;
    return ~aSet & aFlag;
}

bool BSFadeNode::UpdateGeomArray(unsigned int aRenderObjects) {
    if (aRenderObjects == kGeomArray.QSize() && !QScenegraphChange())
        return false;
    if (aRenderObjects != 0) {
        ComputeGeomArray();
    } else {
        ClearGeomArray();
        MergeWorldBounds();
    }
    return true;
}
