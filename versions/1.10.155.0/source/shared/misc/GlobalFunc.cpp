#include <string.h>
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shaders/bsgrassshaderproperty.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niproperty.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/globalfunc.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

void GetCollisionObjectByIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
void GetCollisionObjectIndex(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
bool BoundInFrustum(const NiBound &, NiCamera *);
bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool);
NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *, int &, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, NiAVObject *, int &, bool, bool, bool);
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *, BSShaderProperty *, int &, bool, bool, bool);
NiAVObject *RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject *, int &, bool, bool, bool);

void RunOnPreDisplayOnAllControllers(NiObjectNET *apObj) {
    if (!apObj)
        return;
    for (NiTimeController *pcontroller = apObj->GetControllers(); pcontroller; pcontroller = pcontroller->GetNext())
        pcontroller->OnPreDisplay();
    NiNode *pnode = apObj->IsNode();
    if (pnode) {
        for (unsigned int n = 0; n < pnode->GetArrayCount(); ++n)
            RunOnPreDisplayOnAllControllers(pnode->GetAt(n));
    }
}

namespace {

bool EditorMarkerRemover::RemoveMarkersFromPalette() {
    bool bResult = false;
    if (spPalette)
        bResult = true;
    return bResult;
}

}  // namespace

bool NodeInFrustum(NiAVObject *apObject, NiCamera *apCamera) {
    if (apObject)
        return BoundInFrustum(apObject->GetWorldBound(), apCamera);
    return false;
}

int GetCollisionObjectIndexInSceneGraph(NiAVObject *apRoot, bhkNPCollisionObject *apCollision, bool abIgnoreWeaponBone,
    bool abIgnoreFadeNodes, bool abIgnoreArrows) {
    bhkWorldNS::ObjectRecData recData;
    recData.uDataA[1].p = apCollision;
    recData.uDataA[0].i = 0;
    recData.eAction = bhkWorldNS::OA_TOTAL;
    recData.bRecurse = true;
    recData.uDataA[2].i = 0xFFFFFFFF;
    unsigned int flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.uDataA[3].i = flags;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectIndex);
    if (recData.uDataA[2].i != 0xFFFFFFFF)
        return recData.uDataA[2].i;
    return -1;
}

bhkNPCollisionObject *GetCollisionObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreWeaponBone,
    bool abIgnoreFadeNodes, bool abIgnoreArrows) {
    bhkWorldNS::ObjectRecData recData;
    recData.uDataA[0].i = 0;
    recData.uDataA[1].p = 0;
    recData.uDataA[2].i = aiIndex;
    recData.eAction = bhkWorldNS::OA_TOTAL;
    recData.bRecurse = true;
    unsigned int flags = 0;
    if (abIgnoreWeaponBone)
        flags = 1;
    recData.uDataA[3].i = flags;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectByIndex);
    return static_cast<bhkNPCollisionObject *>(recData.uDataA[1].p);
}

int GetObjectCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    int icount = 0;
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
            && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 5))))
            icount = 1;
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
                icount += GetObjectCountInSceneGraph(pnode->GetAt(i), abIgnoreDecals, abIgnoreSkinnedDecals);
        }
    }
    return icount;
}

bool RecurseAndGetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals,
    bool abIgnoreSkinnedDecals) {
    if (apRoot == apObject)
        return true;
    if (apRoot) {
        if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
            && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13))))
            ++ariIndex;
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
                bool bresult = RecurseAndGetObjectIndexInSceneGraph(pnode->GetAt(i), apObject, ariIndex, abIgnoreDecals,
                    abIgnoreSkinnedDecals);
                if (bresult)
                    return bresult;
            }
        }
    }
    return false;
}

int GetObjectIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetObjectIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abIgnoreSkinnedDecals) ? iValue : -1;
}

NiAVObject *RecurseAndGetObjectByIndexInSceneGraph(NiAVObject *apRoot, int &ariIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    if (!apRoot)
        return 0;
    if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
        && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13)))) {
        if (!ariIndex)
            return apRoot;
        --ariIndex;
    }
    NiNode *pnode = apRoot->IsNode();
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
            NiAVObject *presult = RecurseAndGetObjectByIndexInSceneGraph(pnode->GetAt(i), ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
            if (presult)
                return presult;
        }
    }
    return 0;
}

NiAVObject *GetObjectByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetObjectByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abIgnoreSkinnedDecals);
}

int GetGeometryCountInSceneGraph(NiAVObject *apRoot, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    int icount = 0;
    if (apRoot) {
        if (apRoot->IsTriShape()) {
            if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5))) && (!abIgnoreSkinnedDecals
                || (apRoot->GetName() && strncmp(apRoot->GetName(), "Skinned Decal", 13))) && (!abRestrictToBlocks
                || !strncmp(apRoot->GetName(), "Block (", 7)))
                icount = 1;
        } else {
            NiNode *pnode = apRoot->IsNode();
            if (pnode) {
                for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i)
                    icount += GetGeometryCountInSceneGraph(pnode->GetAt(i), abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
            }
        }
    }
    return icount;
}

bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, int &ariIndex, bool abIgnoreDecals,
    bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;
    if (apRoot->IsTriShape()) {
        if (!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5))) {
            if (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal", 13))) {
                if (!abRestrictToBlocks || !strncmp(apRoot->GetName().QString(), "Block (", 7))
                    ++ariIndex;
            }
        }
    }
    NiNode *pnode = apRoot->IsNode();
    if (!pnode)
        return false;
    for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
        bool bresult = RecurseAndGetGeometryIndexInSceneGraph(pnode->GetAt(i), apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks,
            abIgnoreSkinnedDecals);
        if (bresult)
            return bresult;
    }
    return false;
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, NiAVObject *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex, bool abIgnoreDecals,
    bool abRestrictToBlocks, bool abIgnoreSkinnedDecals) {
    if (apRoot) {
        BSTriShape *pgeom = apRoot->IsTriShape();
        if (pgeom) {
            BSShaderProperty *pProp = static_cast<BSShaderProperty *>((pgeom->QProperty(1)
                && pgeom->QProperty(1)->IsExactKindOf(&BSLightingShaderProperty::ms_RTTI)) || (pgeom->QProperty(1)
                && pgeom->QProperty(1)->IsExactKindOf(&BSGrassShaderProperty::ms_RTTI)) ? pgeom->QProperty(1) : 0);
            if (pProp == apShaderProperty)
                return true;
            if ((!abIgnoreDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Decal", 5)))
                && (!abIgnoreSkinnedDecals || (apRoot->GetName().QString() && strncmp(apRoot->GetName().QString(), "Skinned Decal",
                13))) && (!abRestrictToBlocks || !strncmp(apRoot->GetName().QString(), "Block (", 7)))
                ++ariIndex;
        }
        NiNode *pnode = apRoot->IsNode();
        if (pnode) {
            for (unsigned int i = 0; i < pnode->GetArrayCount(); ++i) {
                bool bresult = RecurseAndGetGeometryIndexInSceneGraph(pnode->GetAt(i), apShaderProperty, ariIndex, abIgnoreDecals,
                    abRestrictToBlocks, abIgnoreSkinnedDecals);
                if (bresult)
                    return bresult;
            }
        }
        return false;
    }
    return false;
}

int GetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apObject, bool abIgnoreDecals, bool abRestrictToBlocks,
                                 bool abIgnoreSkinnedDecals) {
    int iValue = 0;
    return RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals) ?
        iValue : -1;
}

NiAVObject *GetGeometryByIndexInSceneGraph(NiAVObject *apRoot, int aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks,
                                           bool abIgnoreSkinnedDecals) {
    if (aiIndex == -1)
        return 0;
    int iValue = aiIndex;
    return RecurseAndGetGeometryByIndexInSceneGraph(apRoot, iValue, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
}

NiTimeController *FindFirstNiTimeControllerRecurse(NiAVObject *apObject) {
    NiTimeController *ptimeController = apObject->GetController(&NiTimeController::ms_RTTI);
    if (ptimeController)
        return ptimeController;
    NiNode *pnode = apObject->IsNode();
    if (pnode) {
        for (unsigned int i = 0; i < pnode->GetArrayCount() && !ptimeController; ++i) {
            NiAVObject *pchild = pnode->GetAt(i);
            if (pchild)
                ptimeController = FindFirstNiTimeControllerRecurse(pchild);
        }
    }
    return ptimeController;
}

void RemoveAlphaProperties(NiAVObject *apObject) {
    if (apObject)
        apObject->AttachProperty(0);
}

namespace {

BSVisit::BSVisitControl ResetParticleSystems(BSGeometry *apGeom) {
    if (!apGeom)
        return BSVisit::Continue;
    const NiRTTI *pkTmp = apGeom->GetRTTI();
    if (!pkTmp)
        return BSVisit::Continue;
    do {
        if (pkTmp == &NiParticleSystem::ms_RTTI) {
            static_cast<NiParticleSystem *>(apGeom)->ResetParticleSystem();
            return BSVisit::Continue;
        }
        pkTmp = pkTmp->GetBaseRTTI();
    } while (pkTmp);
    return BSVisit::Continue;
}

}  // namespace

void SetPhase(NiObjectNET *apObj, float afPhase) {
    if (apObj) {
        for (NiTimeController *pcont = apObj->GetControllers(); pcont; pcont = pcont->GetNext())
            pcont->SetPhase(afPhase);
        NiNode *pnode = apObj->IsNode();
        if (pnode) {
            for (unsigned int n = 0; n < pnode->GetArrayCount(); ++n)
                SetPhase(pnode->GetAt(n), afPhase);
        }
    }
}

bool GetLocationCellOrWorld(TESForm *apLocation, TESObjectCELL *&arpCell, TESWorldSpace *&arpWorld) {
    arpCell = 0;
    arpWorld = 0;
    if (apLocation) {
        if (apLocation->GetFormTypeAsChar() == 74) {
            arpWorld = static_cast<TESWorldSpace *>(apLocation);
            return true;
        }
        if (apLocation->GetFormTypeAsChar() == 63) {
            arpCell = static_cast<TESObjectCELL *>(apLocation);
            return true;
        }
        return false;
    }
    return false;
}

TESObjectCELL *GetLocationCell(TESForm *apLocationForm, const NiPoint3 &arLocation) {
    if (!apLocationForm)
        return 0;
    if (apLocationForm->GetFormTypeAsChar() == 63)
        return static_cast<TESObjectCELL *>(apLocationForm);
    return static_cast<TESWorldSpace *>(apLocationForm)->GetCellFromWorldCoord(arLocation);
}
