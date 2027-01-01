#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsshader/bslight.h"
#include "bsshader/bsmaterialmanager.h"
#include "bsshader/bsrenderpass.h"
#include "bsshader/bsshader.h"
#include "bsshader/bsshaderaccumulator.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsutilityshader.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nishadeproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#ifdef BETAVERSION
#include <windows.h>
#endif

#undef BS_FILE
#define BS_FILE "BSShaderProperty.cpp"

#ifdef BETAVERSION
extern const char *pcflagnames[64];
#endif

void BSShaderProperty::LoadBinary(NiStream &kStream) {
    LoadBinary(kStream, pMaterial);
}

void BSShaderProperty::LoadBinary(NiStream &kStream, BSShaderMaterial *apMaterial) {
    NiShadeProperty::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, ulFlags);
    if (kStream.m_BSStreamHeader.uiVersion < 109) {
        if (ulFlags & 0x2000000)
            iLastRenderPassState = 0x7FFFFFFF;
        ulFlags &= ~0x2000000;
        if (ulFlags & 0x800000000000)
            iLastRenderPassState = 0x7FFFFFFF;
        ulFlags &= ~0x800000000000;
    }
    apMaterial->kTexCoordOffset[0].LoadBinary(kStream);
    apMaterial->kTexCoordScale[0].LoadBinary(kStream);
    apMaterial->kTexCoordOffset[1] = apMaterial->kTexCoordOffset[0];
    apMaterial->kTexCoordScale[1] = apMaterial->kTexCoordScale[0];
}

void BSShaderProperty::LinkObject(NiStream &kStream) {
    NiShadeProperty::LinkObject(kStream);
}

bool BSShaderProperty::RegisterStreamables(NiStream &kStream) {
    return NiShadeProperty::RegisterStreamables(kStream);
}

void BSShaderProperty::SaveBinary(NiStream &kStream) {
    NiShadeProperty::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, ulFlags);
    pMaterial->kTexCoordOffset[0].SaveBinary(kStream);
    pMaterial->kTexCoordScale[0].SaveBinary(kStream);
}

bool BSShaderProperty::IsEqual(NiObject *apObject) {
    return false;
}

void BSShaderProperty::PostLinkObject(NiStream &kStream) {
    NiObjectNET::PostLinkObject(kStream);
}

BSShaderProperty::RenderPassArray *BSShaderProperty::GetSilhouetteRenderPass(BSGeometry *apGeom) {
    AutoMemContext tempMemContext(MC_RENDER_PROPERTY, false, __FILE__, __LINE__);
    unsigned int uiutilitytechnique = DetermineUtilityShaderDecl();
    if (uiutilitytechnique) {
        if (kDebugRenderPassList.IsEmpty())
            kDebugRenderPassList.Add(0, 0, 0, 0, 0, 0, 0, 0, 0);
        BSRenderPass *ppass = kDebugRenderPassList.QHead();
        if (ppass->pShader != BSUtilityShader::pInstance) {
            ppass->pShader = BSUtilityShader::pInstance;
            ppass->pShaderProperty = this;
            ppass->uiPassEnum = uiutilitytechnique | 0x80000;
            ppass->pGeometry = apGeom;
        }
    }
    return &kDebugRenderPassList;
}

BSShaderProperty::RenderPassArray *BSShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry *apGeometry, unsigned int auiValue,
                                                                                     BSShaderAccumulator *apShaderAccumulator) {
    return 0;
}

BSShaderProperty::RenderPassArray *BSShaderProperty::GetRenderPasses_LocalMap(BSGeometry *apGeometry, unsigned int auiValue,
                                                                              BSShaderAccumulator *apShaderAccumulator) {
    return 0;
}

void BSShaderProperty::DoClearRenderPasses() {}

void BSShaderProperty::ClearRenderPasses() {
    BSNonReentrantSpinLock *pLock = &ClearRenderPassesLock;
    BSAutoLock<BSNonReentrantSpinLock> lock(*pLock);
    DoClearRenderPasses();
    kRenderPassList.Clear();
    iLastRenderPassState = 0x7FFFFFFF;
    if (pLock)
        ;
}

NiObject *BSShaderProperty::CreateClone(NiCloningProcess &arCloneData) {
    BSASSERT(464, false, "BSShaderProperty::CreateClone(): Trying to clone an abstract class.");
    return 0;
}

void BSShaderProperty::SetMotionBlurRecurse(NiAVObject *apObject, bool abMotionBlur) {
    if (apObject) {
        if (!apObject->IsGeometry()) {
            NiNode *pnode = apObject->IsNode();
            if (pnode) {
                unsigned int ucount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < ucount; ++i) {
                    NiAVObject *pchild = pnode->GetAt(i);
                    if (pchild)
                        SetMotionBlurRecurse(pchild, abMotionBlur);
                }
            }
        }
    }
}

void BSShaderProperty::SetMotionBlurred(bool abIsMotionBlurred) {
    BSASSERT(629, false, "Motion blur feature not supported");
}

void BSShaderProperty::RenderPassArray::AddHead(BSRenderPass *apPass) {
    apPass->SetNext(pPassList);
    pPassList = apPass;
}

BSRenderPass *BSShaderProperty::RenderPassArray::Replace(BSRenderPass *apPass, BSShader *apShader, BSShaderProperty *apShaderProperty,
    BSGeometry *apGeometry, unsigned int auiPassEnum) {
    BSRenderPass *pret;
    if (!apPass) {
        pret = Add(apShader, apShaderProperty, apGeometry, auiPassEnum, 0, 0, 0, 0, 0);
    } else {
        BSRenderPass *data = apPass;
        data->pShader = apShader;
        data->pShaderProperty = apShaderProperty;
        data->pGeometry = apGeometry;
        data->uiPassEnum = auiPassEnum;
        data->eAccumulationHint = 0;
        data->ucExtraParam = 0;
        data->ucLODMode = 3;
        data->bFirstPerson = false;
        pret = apPass;
    }
    return pret;
}

BSRenderPass *BSShaderProperty::RenderPassArray::MoveHeadToOtherArray(BSShaderProperty::RenderPassArray *apOtherArray) {
    BSRenderPass *pPassList2 = pPassList;
    pPassList = pPassList2->GetNext();
    pPassList2->SetNext(apOtherArray->pPassList);
    apOtherArray->pPassList = pPassList2;
    return pPassList2;
}

bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd,
    float &afFadeAmount, int &aiLastRenderPassState) {
    bool bVisible = true;
    if (afCurrentLod > afFadeEnd) {
        if (!(afPreviousLOD > afFadeEnd))
            aiLastRenderPassState = 0x7FFFFFFF;
        bVisible = false;
    } else if (afCurrentLod > afFadeStart) {
        float a = (afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd);
        float fValue = a > 0.0f ? a : 0.0f;
        afFadeAmount = fValue >= 1.0f ? 1.0f : fValue;
        if (afPreviousLOD > afFadeEnd)
            aiLastRenderPassState = 0x7FFFFFFF;
    } else {
        afFadeAmount = 1.0f;
    }
    return bVisible;
}

bool BSShaderProperty::ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int &aiLastRenderPassState) {
    bool bResult;
    if (afEnd >= afPreviousLOD && !(afEnd > afCurrentLod)) {
        aiLastRenderPassState = 0x7FFFFFFF;
        bResult = false;
    } else if (afCurrentLod > afEnd) {
        bResult = false;
    } else {
        bResult = true;
        if (afEnd >= afCurrentLod && !(afEnd > afPreviousLOD))
            aiLastRenderPassState = 0x7FFFFFFF;
    }
    return bResult;
}

bool BSShaderProperty::SetupGeometry(BSGeometry *apGeometry) {
    return true;
}

bool BSShaderProperty::CanMerge(const BSShaderProperty *apProp) const {
    BSASSERT(844, pMaterial != 0, "Material nullptr");
    BSASSERT(845, apProp && apProp->pMaterial, "Material nullptr");
    return ulFlags == apProp->ulFlags && m_kName == apProp->m_kName && pMaterial->IsCopy(apProp->pMaterial);
}

void BSShaderProperty::SetPreRegisteredMaterial(BSShaderMaterial *apMaterial) {
    BSShaderMaterial *pMaterial2 = pMaterial;
    apMaterial->IncRef();
    if (pMaterial2)
        BSMaterialManager::QInstance().UnregisterMaterial(pMaterial2);
    pMaterial = apMaterial;
}

unsigned int BSShaderProperty::RenderPassArray::CountSize() const {
    unsigned int uiValue = 0;
    BSRenderPass *pPassList2 = pPassList;
    for (; pPassList2; ++uiValue)
        pPassList2 = pPassList2->GetNext();
    return uiValue;
}

bool BSShaderProperty::QCanBeAffectedByLight(BSLight *apLight) const {
    return apLight->QAffectLand() || ((ulFlags & 0x4000) <= 0 && (ulFlags & 0x400000000000) <= 0);
}

#ifdef BETAVERSION
const char *BSShaderProperty::GetFlagString(unsigned int auiFlagNum) {
    if (auiFlagNum < 64)
        return pcflagnames[auiFlagNum];
    return 0;
}

bool BSShaderProperty::DiffToString(const BSShaderProperty &arOther, unsigned __int64 aDifferences, char *apBuf,
                                    unsigned int aBufLen) const {
    if ((aDifferences & 0x100000000000000) != 0)
        strcat_s(apBuf, aBufLen, " - Different property flags.\n");
    BSASSERT(1145, pMaterial && arOther.pMaterial, "Null material pointer.");
    return pMaterial->DiffToString(*arOther.pMaterial, aDifferences, apBuf, aBufLen);
}
#endif

const BSFixedString &BSShaderProperty::GetRootName() const {
    static BSFixedString sNullRootName;
    return sNullRootName;
}
