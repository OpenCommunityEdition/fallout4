#include "bscore/bsassert.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsshaderproperty.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSMergeInstancedTriShape.cpp"
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
namespace BSGraphics { extern Renderer gRenderer; }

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

NiObject *BSMergeInstancedTriShape::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 62);
    BSMergeInstancedTriShape *pkObject = new BSMergeInstancedTriShape;
    BSTriShape::CopyMembers(pkObject, kCloning);
    if (pShapeDataBuffer) {
        BSGraphics::gRenderer.IncRef(pShapeDataBuffer);
        pkObject->pShapeDataBuffer = pShapeDataBuffer;
    }
    if (pLookupTableBuffer) {
        BSGraphics::gRenderer.IncRef(pLookupTableBuffer);
        pkObject->pLookupTableBuffer = pLookupTableBuffer;
    }
    return pkObject;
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

void BSMergeInstancedTriShape::OnVisible(NiCullingProcess &kCuller) {
    AutoMemContext tempMemContext(MC_GB_MESH, false, __FILE__, __LINE__);
    const BSFadeNode *pfadenode = static_cast<BSShaderProperty *>(spProperties[1].getPtr())->QFadeNode();
    unsigned int uiValue = pfadenode->QCurrentMeshLODLevel();
    bool bmeshlodtorender = pfadenode->IsMeshLODFading();
    bool first = GetNumPrimitivesAtLodMode(uiValue) != 0;
    if (bmeshlodtorender)
        bmeshlodtorender = GetNumPrimitivesAtLodMode(uiValue | 0x80) != 0;
    if (first || bmeshlodtorender)
        BSGeometry::OnVisible(kCuller);
}

bool BSMergeInstancedTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade) {
    bool bmeshlodtorender = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeRenderable = abMeshLODFade;
    if (abMeshLODFade)
        fadeRenderable = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return bmeshlodtorender || fadeRenderable;
}
