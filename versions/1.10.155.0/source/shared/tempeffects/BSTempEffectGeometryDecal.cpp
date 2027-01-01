#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"

namespace BSGraphics { extern Renderer gRenderer; }
void _NiAlignedFree(void *);

SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);

void BSTempEffectGeometryDecal::Setup() {
    Initialize();
}

void SkinnedDecalCSData::DeleteBuffers() {
    BSGraphics::gRenderer.DecRef(pSBOutputSkinnedData);
    _NiAlignedFree(pOutputSkinnedData);
    BSGraphics::gRenderer.DecRef(pSBOutputIndexData);
    _NiAlignedFree(pOutputIndexData);
    BSGraphics::gRenderer.DecRef(pSBOutputPackedData);
    _NiAlignedFree(pOutputPackedData);
}

bool BSTempEffectGeometryDecal::GetWaitingOnCSWrite() {
    return pCSData && BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputSkinnedData) &&
        BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputIndexData) &&
        BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputPackedData);
}

void BSTempEffectGeometryDecal::StartFading() {
    fAge = 0.0f;
    fLifetime = 1.0f;
    bFading = true;
}

NiAVObject *BSTempEffectGeometryDecal::Get3D() const {
    return spDecalGeometry;
}
