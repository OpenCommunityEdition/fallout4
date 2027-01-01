#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/bsdynposdata.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bspositiondata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/irendererresourcemanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

#undef BS_FILE
#define BS_FILE "BSTriShape.cpp"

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

NiObject *BSTriShape::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 58);
    BSTriShape *pkObject = new BSTriShape;
    CopyMembers(pkObject, kCloning);
    return pkObject;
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

void BSTriShape::LoadBinary(NiStream &kStream) {
    AutoMemContext tempMemContext(MC_RESOURCE_GEOMETRY, false, BS_FILE, 86);
    BSGeometry::LoadBinary(kStream);
    if (kStream.m_BSStreamHeader.uiVersion < 129) {
        unsigned short loadedTriangles = 0;
        NiStreamLoadBinary(kStream, loadedTriangles);
        TriangleCount = loadedTriangles;
    } else {
        NiStreamLoadBinary(kStream, TriangleCount);
    }
    NiStreamLoadBinary(kStream, VertexCount);
    unsigned int uidatasize;
    NiStreamLoadBinary(kStream, uidatasize);
    if (uidatasize) {
        char *pdyndata = 0;
        SetRendererData(IRendererResourceManager::pInstance->CreateTriShape(kStream, GetVertexDesc(), VertexCount,
            (ucType == 15 ? 2 : 1) * TriangleCount * 3, pdyndata));
        if (pdyndata)
            AddExtraData(new BSDynPosData(pdyndata));
    } else {
        SetRendererData(0);
    }
    if (kStream.m_BSStreamHeader.uiVersion < 112)
        BSPositionData::CreateFromEarlyVersion(*this, kStream);
}

void BSTriShape::LinkObject(NiStream &kStream) {
    BSGeometry::LinkObject(kStream);
}

bool BSTriShape::RegisterStreamables(NiStream &kStream) {
    return BSGeometry::RegisterStreamables(kStream);
}

bool BSTriShape::IsEqual(NiObject *pkObject) {
    return false;
}
