#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsgeometrylistcullingprocess.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nicamera.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"

BSGeometryListCullingProcess::~BSGeometryListCullingProcess() {}

void BSGeometryListCullingProcess::AppendNonAccum(NiAVObject &arVisible) {
    BSGeometry *pGeometry = arVisible.IsGeometry();
    if (pGeometry)
        AppendVirtual(*pGeometry);
    else
        pObjectA.Add(&arVisible);
}

void BSGeometryListCullingProcess::ClearCollectedGeometry() {
    pObjectA.Clear();
    AlphaGroupStartIndexA.Clear();
    AlphaGroupStopIndexA.Clear();
    AlphaGroupBoundA.Clear();
    AlphaGroupZPrePassA.Clear();
}

void BSGeometryListCullingProcess::RegisterCollectedGeometry(NiAccumulator *apAccumulator) const {
    unsigned int uicurAlphaGroup = 0;
    for (unsigned int igeom = 0; igeom < pObjectA.QSize(); ++igeom) {
        if (uicurAlphaGroup < AlphaGroupStartIndexA.QSize() && igeom == (&AlphaGroupStartIndexA.GetFirst())[uicurAlphaGroup])
            apAccumulator->StartGroupingAlphas(*(&AlphaGroupBoundA.GetFirst())[uicurAlphaGroup],
                (&AlphaGroupZPrePassA.GetFirst())[uicurAlphaGroup]);
        apAccumulator->RegisterObject(static_cast<BSGeometry *>((&pObjectA.GetFirst())[igeom]));
        if (uicurAlphaGroup < AlphaGroupStartIndexA.QSize() && igeom == (&AlphaGroupStopIndexA.GetFirst())[uicurAlphaGroup]) {
            apAccumulator->StopGroupingAlphas();
            ++uicurAlphaGroup;
        }
    }
}

void BSGeometryListCullingProcess::CullCollectedGeometry(BSCullingProcess *apCuller) const {
    unsigned int uigeomAsize = pObjectA.QSize();
    if (uigeomAsize) {
        BSCullingProcess *c = apCuller;
        NiAVObject *pavobj = pObjectA.GetFirst();
        const NiCamera *pCamera = c->GetCamera();
        c->Process(pCamera, pavobj, 0);
        for (unsigned int iobj = 1; iobj < uigeomAsize; ++iobj) {
            BSCullingProcess *cv = apCuller;
            NiAVObject *obj = pObjectA[iobj];
            cv->Process(obj);
        }
    }
}
