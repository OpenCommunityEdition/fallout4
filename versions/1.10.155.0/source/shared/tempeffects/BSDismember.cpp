#include <math.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bshavok/bhkautoworldmark.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bscloningprocess.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderdismembermentdata.h"
#include "bsshader/bsshadermaterial.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadertextureset.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niintegerextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismember.local.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TempEffects\\BSDismember.cpp"
namespace BSGraphics { extern Renderer gRenderer; }
namespace BSDismember { void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot); }
namespace BSDismember { void AttachSkinPart(NiNode *apSource, NiNode *apParent); }
namespace BSDismember { void Dismember(NiAVObject *apObject, BSDismember::Blade &arHitData, const DISMEMBERMENT_CREATION_DATA &arShaderData, bool abMeatCollar); }
namespace { bool RemoveCollisionFromChildren(const bhkWorld *apWorld, NiNode &arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb); }
namespace bhkUtilFunctions { bool RemovePhysicsSubSystemFromWorld(NiAVObject &); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace { bool ApplyCachedHavokPhysicsLoadData(TESObjectREFR &arRefr, BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> &arLimbPhysicsLoadData); }
namespace { void FinalizeDismembermentForActor(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahActor, FinalizeDismembermentData *apFinalizeData); }

SettingT<INISettingCollection> BGSDismembermentManager::iNumSteps("iNumSteps:Dismemberment", 8);
SettingT<INISettingCollection> BGSDismembermentManager::bDisplayCutPlanes("bDisplayCutPlanes:Dismemberment", false);

namespace BSDismember {

VertexData::~VertexData() {}

SettingT<INISettingCollection> bDebugDismemberments("bDebugDismemberments:General", false);

BoneMapEntry::BoneMapEntry() : pKey(0) {}

BoneMapEntry::BoneMapEntry(const BoneMapEntry &arRhs) : pKey(arRhs.pKey) {}

BoneMapEntry::~BoneMapEntry() {}

const BoneMapEntry &BoneMapEntry::operator=(const BoneMapEntry &arRhs) {
    pKey = arRhs.pKey;
    return *this;
}

const BSFixedString &BoneMapEntry::QKey() const {
    return pKey;
}

unsigned int BoneMapEntry::QValue() const {
    return 0;
}

void BoneMapEntry::Set(const BSFixedString &arFixedString, unsigned int auiValue) {
    pKey = arFixedString;
}

void BoneMapEntry::SetValue(unsigned int auiValue) {}

void AttachSkinPart(BSGeometry *apGeom, NiNode *apRoot) {
    BSSkin::Instance *pskin = apGeom->QSkinInstance();

    if (pskin) {
        NiCloningProcess proc;
        pskin = pskin->MakeClone(proc);
        apGeom->SetSkinInstance(pskin);

        unsigned int m = 0;
        pskin->ForEachBone([&](const NiAVObject *const &apBone) -> BSContainer::ForEachResult {
            BSFlattenedBoneRef foundBone;
            if (apBone) {
                const BSFixedString &rname = apBone->GetName();
                if (BSFlattenedBoneTree::GetBoneByName(apRoot, rname, foundBone)) {
                    if (foundBone.QIsRealObject()) {
                        pskin->SetBone(m, foundBone.QBaseObject());
                    } else {
                        pskin->SetBone(m, nullptr);
                        pskin->SetBoneWorldTransform(m, &foundBone.GetWorldTransform());
                    }
                } else {
                    pskin->SetBone(m, apRoot);
                }
            } else {
                pskin->SetBone(m, apRoot);
            }
            ++m;
            return BSContainer::Continue;
        });
        pskin->SetRootParent(apRoot);
        apRoot->AttachChild(apGeom, true);
    }
}

NiNode *CloneBone(NiNode *apBone, BSCloningProcess &arCProc, bool abCollisionNeeded) {
    NiNode *pclonebone = new NiNode(0);
    pclonebone->SetName(apBone->GetName());
    pclonebone->SetTranslate(apBone->GetTranslate());
    pclonebone->SetRotate(apBone->GetRotate());
    pclonebone->SetScale(apBone->GetScale());
    if (abCollisionNeeded && apBone->GetCollisionObject())
        pclonebone->SetCollisionObject(static_cast<NiCollisionObject *>(apBone->GetCollisionObject()->Clone(arCProc)));
    return pclonebone;
}

void Dismember(NiAVObject *apObject, Blade &arHitData, const DISMEMBERMENT_CREATION_DATA &arShaderData, bool abMeatCollar) {
    if (apObject) {
        BSVisit::TraverseScenegraphGeometries(apObject, [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
            BSShaderDismembermentExtraData *pextra = apGeometry->GetOrCreateExtraDataType<BSShaderDismembermentExtraData>();
            pextra->AddHitData(arHitData);

            BSShaderProperty *pprop = apGeometry->QShaderProperty();
            if (pprop && pprop->IsExactKindOf(&BSLightingShaderProperty::ms_RTTI)) {
                pprop->GetOrCreateExtraData(BSShaderMaterialExtraData::Tag(), [&]() -> BSShaderMaterialExtraData * {
                    BSLightingShaderMaterialDismemberment *pmat = new BSLightingShaderMaterialDismemberment;
                    pmat->LoadTextureSet(nullptr, abMeatCollar ? arShaderData.spMeatCollarTexSet : arShaderData.spDismemberTexSet, false);
                    return new BSShaderMaterialExtraData(pmat);
                });
            }
            return BSVisit::Continue;
        });
    }
}

FindRootFunctor::FindRootFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap) :
                                 rMap(arMap), pRoot(0), RootCount(0) {}

NiNode *FindRootFunctor::Find(NiNode *apNode) {
    if (apNode)
        DoFind(apNode);
    return pRoot;
}

CloneBoneFunctor::CloneBoneFunctor(BSTBTree<BSFixedString, unsigned int, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> &arMap,
                                   const DISMEMBERMENT_CREATION_DATA &arInput, BSCloningProcess &arProc, NiNode *apRoot) : rMap(arMap),
                                   rInput(arInput), rProc(arProc), pRoot(apRoot), pHitBone(0), bStopCloning(false), bFoundHavok(false) {}

NiNode *CloneBoneFunctor::Clone() {
    return DoClone(rInput.spModelRoot, false, false);
}

NiNode *CloneBoneFunctor::QHitBone() const {
    return pHitBone;
}

void DismemberCSData::ClearBuffers() {
    BSGraphics::gRenderer.DecRef(pOutputStructuredBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewVertexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewBodyIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewStumpIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbStumpIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewBodyMeatCuffIndexBuffer);
    BSGraphics::gRenderer.ClearBufferUAVSRV(pNewLimbMeatCuffIndexBuffer);
}

void DismemberCSData::DeleteBuffers() {
    BSGraphics::gRenderer.DecRef(pNewVertexBuffer);
    BSGraphics::gRenderer.DecRef(pNewBodyIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewStumpIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbStumpIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewBodyMeatCuffIndexBuffer);
    BSGraphics::gRenderer.DecRef(pNewLimbMeatCuffIndexBuffer);
}

}  // namespace BSDismember

const NiRTTI BSDismembermentExtraData::ms_RTTI("BSDismembermentExtraData", &NiIntegerExtraData::ms_RTTI);
const BSFixedString BSDismembermentExtraData::sTag("BDY");
const NiRTTI BSDismembermentLimbExtraData::ms_RTTI("BSDismembermentLimbExtraData", &NiIntegerExtraData::ms_RTTI);
const BSFixedString BSDismembermentLimbExtraData::sTag("LMB");

BSDismembermentLimbExtraData::BSDismembermentLimbExtraData(int aiValue, BSDismembermentLimbExtraData::GEOMETRY_TYPE aeGeometryType) :
                                                           iValue(aiValue), eGeometryType(aeGeometryType) {
    SetName(sTag);
}

BSDismembermentLimbExtraData::~BSDismembermentLimbExtraData() {}

namespace {

bool RemoveCollisionFromChildren(const bhkWorld *apWorld, NiNode &arParent, BGSBodyPartDefs::LIMB_ENUM aeLimb) {
    bool bretVal = false;

    if (aeLimb != 0) {
        arParent.ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
            if (apChild->GetCollisionObject()) {
                bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(*apChild);
                bretVal = true;
            }
            return BSContainer::Continue;
        });

        bhkAutoWorldMark writeMark(apWorld, bhkAutoWorldMark::Write);
        BSVisit::TraverseScenegraphNPCollision(&arParent, [](bhkNPCollisionObject *apObject) -> BSVisit::BSVisitControl {
            if (apObject && apObject->HasInstance()) {
                CFilter filter = apObject->GetCollisionFilterInfo();
                filter.SetNoCollision(true);
                apObject->SetCollisionFilterInfo(filter);
            }
            return BSVisit::Continue;
        });
    }
    return bretVal;
}

}  // namespace

BGSDismembermentManager::DismemberStateRing::~DismemberStateRing() {}

unsigned __int64 BGSDismembermentManager::DismemberStateRing::RingPos(unsigned __int64 aAbsolutePos) {
    return static_cast<unsigned char>(aAbsolutePos);
}

const BGSDismembermentManager::DismemberState *BGSDismembermentManager::DismemberStateRing::GetStateAt(unsigned __int64 aAbsolutePosition) const {
    BGSDismembermentManager::DismemberState *pDismemberState = PendingA[static_cast<unsigned char>(aAbsolutePosition)];
    BSASSERT(856, pDismemberState != 0, "Null state in ring.");
    return pDismemberState;
}

BGSDismembermentManager::DismemberState *BGSDismembermentManager::DismemberStateRing::GetStateAt(unsigned __int64 aAbsolutePosition) {
    BGSDismembermentManager::DismemberState *pDismemberState = PendingA[static_cast<unsigned char>(aAbsolutePosition)];
    BSASSERT(866, pDismemberState != 0, "Null state in ring.");
    return pDismemberState;
}

void BGSDismembermentManager::DismemberStateRing::AdvanceProcessCursor() {
    ++ProcessCursor;
}

void BGSDismembermentManager::DismemberStateRing::DeallocateState(BGSDismembermentManager::DismemberState *apState) {
    apState->~DismemberState();
    Free.Add(apState);
}

void BGSDismembermentManager::QueueDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) {
    if (arInput.eLimb <= BGSBodyPartDefs::LIMB_RIGHT_LEG_3 || arInput.bModelSwapDismemberment)
        StateRing.TryPush(arInput);
}

void BGSDismembermentManager::AddDismemberment(const DISMEMBERMENT_CREATION_DATA &arInput) {
    if (arInput.eLimb <= BGSBodyPartDefs::LIMB_RIGHT_LEG_3 || arInput.bModelSwapDismemberment)
        StateRing.TryPush(arInput);
}

namespace {

void FinalizeDismembermentForActor(BSPointerHandle<TESObjectREFR> ahActor, FinalizeDismembermentData *apFinalizeData) {
    if (apFinalizeData) {
        apFinalizeData->DetachObjects.ForEach([&](const BSTTuple<NiPointer<NiAVObject>, bool> &aDetachObj) -> BSContainer::ForEachResult {
            BSVisit::TraverseScenegraphGeometries(aDetachObj.First, [](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
                BSDismembermentExtraData *pdismembermentExtra = apGeometry ? static_cast<BSDismembermentExtraData *>(apGeometry->GetExtraData(BSDismembermentExtraData::Tag())) : nullptr;
                if (pdismembermentExtra) {
                    for (unsigned int i = 0; i < 16; ++i)
                        pdismembermentExtra->ClearAndDetachAllObjectsForBodyPart(static_cast<BGSBodyPartDefs::LIMB_ENUM>(i));
                }
                return BSVisit::Continue;
            });

            TaskQueueInterface::GetInstance()->QueueBiped3DDetach(ahActor, aDetachObj.First, aDetachObj.Second);
            return BSContainer::Continue;
        });

        apFinalizeData->UncullObjects.ForEach([](NiAVObject *pobj) -> BSContainer::ForEachResult {
            pobj->SetAppCulled(false);
            return BSContainer::Continue;
        });

        if (apFinalizeData->CachedHavokPhysicsSaveLoadData.QSize() != 0) {
            TESObjectREFRPtr sprefr(ahActor);
            if (sprefr)
                ApplyCachedHavokPhysicsLoadData(*sprefr, apFinalizeData->CachedHavokPhysicsSaveLoadData);
        }
    }
}

}  // namespace
