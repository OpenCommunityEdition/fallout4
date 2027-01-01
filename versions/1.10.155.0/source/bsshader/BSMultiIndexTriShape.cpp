#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

namespace BSGraphics { extern Renderer gRenderer; }

void BSMultiIndexTriShape::CopyMembers(BSMultiIndexTriShape *pkDest, NiCloningProcess &kCloning) {
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pkDest->pAltIndexBuffer)
        BSGraphics::gRenderer.DecRef(pkDest->pAltIndexBuffer);
    if (pAltIndexBuffer)
        BSGraphics::gRenderer.IncRef(pAltIndexBuffer);
    pkDest->pAltIndexBuffer = pAltIndexBuffer;
    pkDest->fMaterialParams = fMaterialParams;
}

BSMultiIndexTriShape::BSMultiIndexTriShape() : pAltIndexBuffer(0), uiAltPrimCount(0), bUseAdditionalTriList(false), fMaterialScale(0.0f),
                                           fNormalDampener(0.0f) {
    spAdditionalShaderProperty = 0;
    ucType = 7;
}

BSMultiIndexTriShape::~BSMultiIndexTriShape() {
    if (pAltIndexBuffer) {
        BSGraphics::gRenderer.DecRef(pAltIndexBuffer);
        pAltIndexBuffer = 0;
    }
}

BSMultiIndexTriShape *BSMultiIndexTriShape::IsMultiIndexTriShape() {
    return this;
}

void BSMultiIndexTriShape::RemoveAdditionalTriList() {
    if (pAltIndexBuffer) {
        BSGraphics::gRenderer.DecRef(pAltIndexBuffer);
        pAltIndexBuffer = 0;
    }
}

void BSMultiIndexTriShape::AddAdditionalTriList(unsigned int aiPrimitiveCount, BSGraphics::IndexBuffer *apIndexBuffer) {
    if (pAltIndexBuffer)
        BSGraphics::gRenderer.DecRef(pAltIndexBuffer);
    BSGraphics::gRenderer.IncRef(apIndexBuffer);
    uiAltPrimCount = aiPrimitiveCount;
    pAltIndexBuffer = apIndexBuffer;
}

void BSMultiIndexTriShape::SetAdditionalShaderProperty(BSShaderProperty *apProperty) {
    spAdditionalShaderProperty = apProperty;
}

void BSMultiIndexTriShape::SetFadeNode(BSFadeNode *apFadeNode) {
    if (spAdditionalShaderProperty)
        spAdditionalShaderProperty->SetFadeNode(apFadeNode);
}
