#include <intrin.h>
#include <math.h>
#include <windows.h>
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bsmain/bscullingprocess.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niambientlight.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidirectionallight.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipointlight.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

#undef BS_FILE
#define BS_FILE "BSLight.cpp"

void BSLight::AddObjectCullVis(NiAVObject *apAVObject, BSCullingProcess *apCullingProcess, bool abActiveOnly) {
    if (!(abActiveOnly && !apAVObject->QAccumulated() && !apAVObject->QAlwaysDraw())) {
        if (apAVObject) {
            NiNode *pnode = apAVObject->IsNode();
            if (!(!pnode || !apCullingProcess->TestBaseVisibility(apAVObject->GetWorldBound()))) {
                unsigned int iarraycount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < iarraycount; ++i) {
                    NiAVObject *pchild = pnode->GetAt(i);
                    if (!pchild)
                        continue;
                    if (pchild->QTopFadeNode()) {
                        BSFadeNode *pfn = pchild->IsFadeNode();
                        if (pfn) {
                            if (apCullingProcess->TestBaseVisibility(apAVObject->GetWorldBound()))
                                AddFadeNode(pfn);
                            continue;
                        }
                    }
                    AddObjectCullVis(pchild, apCullingProcess, abActiveOnly);
                }
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}

void BSLight::AddFadeNodeLocked(BSFadeNode *apFadeNode) {
    while (BSAtomicCompareExchange(reinterpret_cast<int *>(&uiAddFadeNodeLock), 0, 1) == 1)
        SwitchToThread();
    _mm_mfence();
    AddFadeNode(apFadeNode);
    uiAddFadeNodeLock = 0;
}

void BSLight::RemoveObject(NiAVObject *apAVObject) {
    if (apAVObject) {
        NiNode *pNode = apAVObject->IsNode();
        if (pNode)
            ParseObjectRemove(pNode);
    }
}

void BSLight::SetPointLight(bool abPointLight) {
    bPointLight = abPointLight;
}

bool BSLight::BoundWithinLightRadius(const NiBound &apBound, NiLight *apLight, float afRadiusScale) const {
    if (!apLight)
        apLight = spLight;
    if (apLight->GetRTTI() == &NiDirectionalLight::ms_RTTI)
        return true;
    NiPoint3 objtolight = apLight->GetWorldTranslate();
    objtolight -= apBound.m_kCenter;
    objtolight -= BSShaderManager::QState().pShadowSceneNode[0]->QLightingOffset();
    return objtolight.Length() - apBound.m_fRadius * afRadiusScale < apLight->GetSpecularColor().r;
}

void BSLight::KillSDM() {
    spFadeNodeListFenceObject = 0;
}

float BSLight::UpdateLuminance(NiCamera *apCamera) {
    float plightRadius = spLight->GetSpecularColor().r;
    fLuminance = 1.0f;
    if (bPointLight) {
        float fdistance = (apCamera->GetWorldTranslate() - spLight->GetWorldTranslate()).Length();
        fdistance /= plightRadius;
        fdistance = BSMIN(1.0f, BSMAX(0.0f, fdistance));
        fLuminance = 1.0f - fdistance * fdistance;
    }
    fLuminance *= BSMAX(spLight->GetDiffuseColor().r, BSMAX(spLight->GetDiffuseColor().g, spLight->GetDiffuseColor().b));
    return fLuminance;
}

float BSLight::CalculateLuminanceToBound(const NiBound *apBound) const {
    NiPoint3 ktemp = spLight->GetWorldTranslate();
    ktemp -= apBound->m_kCenter;
    return (ktemp.Length() - apBound->m_fRadius) / spLight->GetSpecularColor().r;
}

float BSLight::GetLuminanceToBound(NiBound *apBound) {
    float dx = spLight->GetWorldTranslate().x - apBound->m_kCenter.x;
    float dy = spLight->GetWorldTranslate().y - apBound->m_kCenter.y;
    float dz = spLight->GetWorldTranslate().z - apBound->m_kCenter.z;
    float distSq = dx * dx;
    distSq += dy * dy;
    distSq += dz * dz;
    fLuminance = (NiSqrt(distSq) - apBound->m_fRadius) / spLight->GetSpecularColor().r;
    return fLuminance;
}

void BSLight::SetLight(NiLight *apLight) {
    spLight = apLight;
    bPointLight = NiObject::IsKindOf(&NiPointLight::ms_RTTI, apLight);
    bool bResult = bPointLight && bDynamicLight;
    if (bResult)
        bPointPosition = apLight->GetWorldTranslate();
    if (!bPointLight)
        fLODDimmer = 1.0f;
    if (!apLight) {
        bAmbientLight = false;
        return;
    }
    bAmbientLight = apLight->IsKindOf(&NiAmbientLight::ms_RTTI);
}

void BSLight::RemoveUnusedGeom() {
    BSASSERT(1294, kGeomListFence != 0, "BSLight::RemoveUnusedGeom missing fence");
    BSAutoLock<BSSpinLock> autoLock(FadeNodeListLock);
    lFadeNodeList.DeleteAfterFence(kGeomListFence, this);
}
