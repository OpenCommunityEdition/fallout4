#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicstypes.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/imagespaceeffectvatstarget.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/oldscreeneffectcontrol.h"
#include "shared/misc/vatseffectcontrol.h"

extern SettingT<INISettingCollection> fVatsEffectFlickerBrightness;
extern SettingT<INISettingCollection> fVatsEffectFlickerDelayMax;
extern SettingT<INISettingCollection> fVatsEffectFlickerDelayMin;
extern SettingT<INISettingCollection> fVatsEffectFlickerDurationMax;
extern SettingT<INISettingCollection> fVatsEffectFlickerDurationMin;
extern SettingT<INISettingCollection> fVatsEffectFlickerFrequency;
extern SettingT<INISettingCollection> fVatsEffectPulseIntensity;
extern SettingT<INISettingCollection> fVatsEffectPulseRate;
extern SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax;
extern SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin;
extern SettingT<INISettingCollection> fVatsEffectVerticalScanRate;
namespace { extern bool ClearMaskRequested; }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern Renderer gRenderer; }
#undef BS_FILE
#define BS_FILE "..\\Shared\\misc\\VatsEffectControl.cpp"
namespace { extern NiPointer<NiCamera> spCustomCamera; }
namespace { unsigned int GetMaxSegmentCount(NiAVObject *apObject); }
namespace { unsigned int GetMaxSegmentCount(VatsEffectTarget &arTarget); }

BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> VatsEffectControl::Targets;

BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>,
    BSTArrayHeapAllocator> VatsEffectControl::OcclusionQueryTargets;

BSTArray<BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>,
    BSTArrayHeapAllocator> VatsEffectControl::RenderedOcclusionTargets;

BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> VatsEffectControl::EffectOccluders;
OldScreenEffectControl VatsEffectControl::ScreenEffects;
SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);
BSFixedString strLimbNodeName("Severed Limbs");

namespace {

BSSpinLock TargetArrayLock;

unsigned int GetMaxSegmentCount(NiAVObject *apObject) {
    unsigned int uimaxSegmentCount = 0;
    if (apObject) {
        BSVisit::TraverseScenegraphGeometries(apObject, [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
            BSGeometrySegmentData *psegmentData = apGeometry ? apGeometry->GetSegmentData() : nullptr;
            if (psegmentData)
                uimaxSegmentCount = BSMAX(uimaxSegmentCount, psegmentData->GetNumSegments());
            return BSVisit::Continue;
        });
    }
    return uimaxSegmentCount;
}

}  // namespace

VatsEffectTarget::VatsEffectTarget(NiAVObject *apObject) : bPartiallyLit(false) {
    if (apObject)
        Objects.Add(apObject);
    Parts.SetAllSegmentBoneNames(BSGeometrySegmentFlagData::SegmentBoneDefaultC);
    for (unsigned int i = 0; i < 2; ++i) {
        OcclusionQueries[i] = 0;
        QueryResults[i] = 0xFFFFFFFF;
    }
}

void VatsEffectTarget::AddTargetObject(const NiPointer<NiAVObject> &aspObj) {
    BSASSERT(260, Objects.QSize() < 4, "Adding too many objects to target. Increase size of small array.");
    Objects.Add(aspObj);
}

void VatsEffectTarget::CreateOcclusionQueries() {
    for (unsigned int i = 0; i < 2; ++i) {
        OcclusionQueries[i] = BSGraphics::gRenderer.CreateOcclusionQuery();
        QueryResults[i] = 0xFFFFFFFF;
    }
}

void VatsEffectTarget::RetrieveOcclusionResults() {
    for (unsigned int i = 0; i < 2; ++i) {
        if (OcclusionQueries[i])
            QueryResults[i] = BSGraphics::gRenderer.GetOcclusionQueryResults(OcclusionQueries[i], false, false);
        if (QueryResults[i] < 0xFFFFFFFF) {
            BSGraphics::gRenderer.DestroyOcclusionQuery(OcclusionQueries[i]);
            OcclusionQueries[i] = 0;
        }
    }
}

unsigned int VatsEffectControl::EnableVatsSegments(VatsEffectTarget &arTarget, NiAVObject &arCurrentObject) {
    unsigned int uidrawCount = 0;
    BSScrapArray<NiPointer<BSGeometrySegmentData> > targetSegmentData(4);
    BSVisit::TraverseScenegraphGeometries(&arCurrentObject, [&](BSGeometry *apGeometry) -> BSVisit::BSVisitControl {
        BSGeometrySegmentData *psegData = apGeometry ? apGeometry->GetSegmentData() : nullptr;
        if (psegData)
            targetSegmentData.Add(psegData);
        return BSVisit::Continue;
    });

    BSTArray<VatsEffectTarget::GeometrySegmentState> &rsegmentStates = arTarget.QSavedSegmentStates();
    rsegmentStates.Clear(false);
    if (arTarget.QPartiallyLit())
        rsegmentStates.SetAllocSize(targetSegmentData.QSize());

    targetSegmentData.ForEach([&](NiPointer<BSGeometrySegmentData> &aspSegment) -> BSContainer::ForEachResult {
        if (arTarget.QPartiallyLit()) {
            unsigned int uistateIndex = rsegmentStates.Add();
            rsegmentStates[uistateIndex].spGeometrySegment = aspSegment;
            rsegmentStates[uistateIndex].SavedSegmentState.SetAllSegmentBoneNames(BSGeometrySegmentFlagData::SegmentBoneDefaultC);
            aspSegment->StoreSegmentState(rsegmentStates[uistateIndex].SavedSegmentState);

            BSGeometrySegmentFlagData newMask(arTarget.QEnabledParts());

            unsigned int uisegCount = aspSegment->GetNumSegments();
            for (unsigned int uiseg = 0; uiseg < uisegCount; ++uiseg) {
                const unsigned int uisegIndex = static_cast<unsigned char>(uiseg) << 16 | 0xFF00;
                unsigned int uisubsegCount = aspSegment->GetSubSegmentCount(uiseg);
                if (uisubsegCount > 0) {
                    bool benableChildren = newMask.GetEnabled(uisegIndex);
                    newMask.DisableSegment(uisegIndex);
                    for (unsigned int uisubSeg = 0; uisubSeg < uisubsegCount; ++uisubSeg) {
                        const unsigned int uisubSegIndex = (static_cast<unsigned char>(uiseg) << 8 | static_cast<unsigned char>(uisubSeg)) << 8;
                        if (!aspSegment->GetSegmentEnabled(uiseg, uisubSeg))
                            newMask.SetSegmentBoneName(uisubSegIndex, BSGeometrySegmentFlagData::SegmentBoneDisabledC);
                        else if (benableChildren)
                            newMask.SetSegmentBoneName(uisubSegIndex, BSGeometrySegmentFlagData::SegmentBoneDefaultC);
                    }
                }
            }
            newMask.ApplyTo(*aspSegment);
        }
        uidrawCount += aspSegment->QNumDraws();
        return BSContainer::Continue;
    });
    return uidrawCount;
}

void VatsEffectControl::FindAvailableParts(BSTArray<unsigned int> &auiParts_out, NiAVObject *apObject) {
    BSVisit::TraverseScenegraphGeometries(apObject, [&](BSGeometry *apGeom) -> BSVisit::BSVisitControl {
        BSTriShape *pshape = apGeom->IsTriShape();
        if (pshape) {
            BSGeometrySegmentData *psegdata = pshape->GetSegmentData();
            if (psegdata) {
                for (unsigned int i = 0; i < psegdata->GetNumSegments(); ++i) {
                    if (psegdata->GetNumPrimitives(i, 0xFF) > 0) {
                        if (!IsInArray(auiParts_out, i))
                            auiParts_out.Add(i);
                    }
                }
            }
        }
        return BSVisit::Continue;
    });
}

void VatsEffectControl::Update() {
    ScreenEffects.SetVScanRate(fVatsEffectVerticalScanRate.uValue.f);
    ScreenEffects.SetVScanDelay(fVatsEffectVerticalScanDelayMin.uValue.f, fVatsEffectVerticalScanDelayMax.uValue.f);
    ScreenEffects.SetPulseParameters(fVatsEffectPulseIntensity.uValue.f, fVatsEffectPulseRate.uValue.f);
    ScreenEffects.SetFlickerParameters(fVatsEffectFlickerFrequency.uValue.f, fVatsEffectFlickerBrightness.uValue.f);
    ScreenEffects.SetFlickerDelay(fVatsEffectFlickerDelayMin.uValue.f, fVatsEffectFlickerDelayMax.uValue.f);
    ScreenEffects.SetFlickerDuration(fVatsEffectFlickerDurationMin.uValue.f, fVatsEffectFlickerDurationMax.uValue.f);
    ScreenEffects.Update();
    ImageSpaceEffectVatsTarget::fBrightness = ScreenEffects.QBrightness();
    ImageSpaceEffectVatsTarget::fBurstAmount = ScreenEffects.QBurstAmount();
    ImageSpaceEffectVatsTarget::fVScanState = ScreenEffects.QVerticalScanPosition();
}

namespace {

void ClearMask() {
    BSGraphics::gRenderTargetManager.SetCurrentRenderTarget(0, 15, BSGraphics::SRTM_CLEAR);
    BSGraphics::gRenderer.ClearColor();
    BSGraphics::gRenderer.Flush();
    ClearMaskRequested = false;
}

}  // namespace

void VatsEffectControl::RequestClearMask() {
    ClearMaskRequested = true;
}

void VatsEffectControl::SetCustomCamera(NiCamera *apCamera) {
    spCustomCamera = apCamera;
}
