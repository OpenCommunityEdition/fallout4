#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bscombinedtrishape.h"
#include "bsmain/bsmergeinstancedtrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void BSGeometry::LoadBinary(NiStream &kStream) {
    NiAVObject::LoadBinary(kStream);
    kModelBound.LoadBinary(kStream);
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    kStream.ReadLinkID();
    NiBinaryStream *pBinaryStream = &kStream.Istr();
    pBinaryStream->Read(&uiVertexDesc, 8);
}

bool BSGeometry::IsEqual(NiObject *pkObject) {
    return false;
}

void BSGeometry::SetVertexDesc(unsigned __int64 auiVertexDesc) {
    void *m = QRendererData();
    uiVertexDesc = auiVertexDesc;
    if (m)
        static_cast<BSGraphics::TriShape *>(m)->uiVertexDesc = auiVertexDesc;
}

unsigned __int64 BSGeometry::GetVertexDesc() const {
    if (QRendererData())
        return static_cast<BSGraphics::TriShape *>(QRendererData())->uiVertexDesc;
    return uiVertexDesc;
}

BSGeometry *BSGeometry::IsGeometry() {
    return this;
}

BSCombinedTriShape *BSGeometry::IsBSCombinedTriShape() {
    return 0;
}

BSMergeInstancedTriShape *BSGeometry::IsBSMergeInstancedTriShape() {
    return 0;
}
