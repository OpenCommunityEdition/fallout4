#include "bscore/bstarray.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/nibslodnodeenums.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern SettingT<INISettingCollection> fMeshLODFadeTimeDefault;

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

void BSFadeNode::AddMovingSoundCallback(NiAVObject *apObj) {
    if (apObj && apObj->QTopFadeNode()) {
        BSFadeNode *pFadeNode = apObj->IsFadeNode();
        if (pFadeNode)
            pFadeNode->SetHasMovingSound(true);
    }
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
