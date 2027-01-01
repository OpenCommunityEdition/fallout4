#include "bscore/bsassert.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

namespace BSGraphics { extern Renderer gRenderer; }
#undef BS_FILE
#define BS_FILE "BSMergeInstancedTriShape.cpp"

BSMergeInstancedTriShape::BSMergeInstancedTriShape() : pShapeDataBuffer(0), pLookupTableBuffer(0) {}

BSMergeInstancedTriShape::~BSMergeInstancedTriShape() {
    if (pShapeDataBuffer) {
        BSGraphics::gRenderer.DecRef(pShapeDataBuffer);
        pShapeDataBuffer = 0;
    }
    if (pLookupTableBuffer) {
        BSGraphics::gRenderer.DecRef(pLookupTableBuffer);
        pLookupTableBuffer = 0;
    }
}

void BSMergeInstancedTriShape::CopyMembers(BSMergeInstancedTriShape *pkDest, NiCloningProcess &kCloning) {
    BSTriShape::CopyMembers(pkDest, kCloning);
    if (pShapeDataBuffer) {
        BSGraphics::gRenderer.IncRef(pShapeDataBuffer);
        pkDest->pShapeDataBuffer = pShapeDataBuffer;
    }
    if (pLookupTableBuffer) {
        BSGraphics::gRenderer.IncRef(pLookupTableBuffer);
        pkDest->pLookupTableBuffer = pLookupTableBuffer;
    }
}

namespace CreateNS_BSMergeInstancedTriShape {

NiObject *Create() {
    return BSMergeInstancedTriShape::CreateObject();
}

}  // namespace CreateNS_BSMergeInstancedTriShape

void BSMergeInstancedTriShape::LoadBinary(NiStream &kStream) {
    BSASSERT(88, false, "Trying to load a type that can't be saved : BSMergeInstancedTriShape");
}

void BSMergeInstancedTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
}

bool BSMergeInstancedTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSMergeInstancedTriShape::SaveBinary(NiStream &kStream) {
    BSASSERT(104, false, "Trying to save a type that can't be saved : BSMergeInstancedTriShape");
}

bool BSMergeInstancedTriShape::IsEqual(NiObject *pkObject) {
    return false;
}

void BSMergeInstancedTriShape::SetupShapeDataBuffer(BSMergeInstancedTriShape::ShapeData *apShapeData, unsigned int aShapeCount) {
    pShapeDataBuffer = BSGraphics::gRenderer.CreateStructuredBuffer(80, aShapeCount, false, false, apShapeData, false, false);
}

void BSMergeInstancedTriShape::SetupShapeIdLookupTable(void *apLookupTableData, unsigned int aDataSize) {
    pLookupTableBuffer = BSGraphics::gRenderer.CreateByteBuffer(aDataSize, apLookupTableData);
}
