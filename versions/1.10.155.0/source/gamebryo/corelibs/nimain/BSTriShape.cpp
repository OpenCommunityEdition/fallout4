#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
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
