#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

BSTriShape::BSTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount) : BSGeometry(apRendererData, auiVertexDesc) {
    TriangleCount = auiTriangleCount;
    VertexCount = auiVertexCount;
    ucType = 3;
}

BSTriShape::BSTriShape() {
    ucType = 3;
    TriangleCount = 0;
    VertexCount = 0;
}

BSTriShape::~BSTriShape() {
    void *rdx = QRendererData();
    if (rdx) {
        IRendererResourceManager *rcx = IRendererResourceManager::pInstance;
        rcx->DecRefTriShape(rdx);
        SetRendererData(0);
    }
}

void BSTriShape::CopyMembers(BSTriShape *pkDest, NiCloningProcess &kCloning) {
    BSGeometry::CopyMembers(pkDest, kCloning);
    if (QRendererData() != pkDest->QRendererData()) {
        if (QRendererData())
            IRendererResourceManager::pInstance->IncRefTriShape(QRendererData());
        if (pkDest->QRendererData())
            IRendererResourceManager::pInstance->DecRefTriShape(pkDest->QRendererData());
        pkDest->SetRendererData(QRendererData());
    }
    pkDest->TriangleCount = TriangleCount;
    pkDest->VertexCount = VertexCount;
}

namespace CreateNS_BSTriShape {

NiObject *Create() {
    return BSTriShape::CreateObject();
}

}  // namespace CreateNS_BSTriShape

void BSTriShape::LinkObject(NiStream &kStream) {
    BSGeometry::LinkObject(kStream);
}

bool BSTriShape::RegisterStreamables(NiStream &kStream) {
    return BSGeometry::RegisterStreamables(kStream);
}

bool BSTriShape::IsEqual(NiObject *pkObject) {
    return false;
}
