#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bssubindextrishape.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

#undef BS_FILE
#define BS_FILE "BSSubIndexTriShape.cpp"
namespace BSGraphics { extern Renderer gRenderer; }

BSSubIndexTriShape::BSSubIndexTriShape(void *apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, unsigned int auiSegmentCount) : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount,
    auiTriangleCount), spSegmentData(new BSGeometrySegmentData(auiSegmentCount, auiTriangleCount)), pCustomIndexBuffer(0),
    uiNumCustomIndices(0) {
    ucType = 8;
}

BSSubIndexTriShape::BSSubIndexTriShape() {
    spSegmentData = 0;
    pCustomIndexBuffer = 0;
    uiNumCustomIndices = 0;
    ucType = 8;
}

BSSubIndexTriShape::~BSSubIndexTriShape() {
    if (pCustomIndexBuffer) {
        BSGraphics::gRenderer.DecRef(pCustomIndexBuffer);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
}

void BSSubIndexTriShape::CreateCustomIndexBuffer(BSScrapArray<unsigned short> &arBuffer) {
    BSGraphics::IndexBuffer *pCustomIndexBuffer2 = pCustomIndexBuffer;
    if (pCustomIndexBuffer2) {
        BSGraphics::gRenderer.DecRef(pCustomIndexBuffer2);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
    pCustomIndexBuffer = BSGraphics::gRenderer.CreateIndexBuffer(arBuffer.QSize(), &arBuffer[0]);
    uiNumCustomIndices = arBuffer.QSize();
}

void BSSubIndexTriShape::SetCustomIndexBuffer(unsigned int aNewNumCustomIndices, BSGraphics::IndexBuffer &arNewCustomIndexBuffer) {
    if (pCustomIndexBuffer) {
        BSGraphics::gRenderer.DecRef(pCustomIndexBuffer);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
    pCustomIndexBuffer = &arNewCustomIndexBuffer;
    BSGraphics::gRenderer.IncRef(&arNewCustomIndexBuffer);
    uiNumCustomIndices = aNewNumCustomIndices;
}

void BSSubIndexTriShape::KillCustomIndexBuffer() {
    if (pCustomIndexBuffer) {
        BSGraphics::gRenderer.DecRef(pCustomIndexBuffer);
        pCustomIndexBuffer = 0;
        uiNumCustomIndices = 0;
    }
}

NiObject *BSSubIndexTriShape::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 128);
    return new BSSubIndexTriShape;
}

namespace CreateNS_BSSubIndexTriShape {

NiObject *Create() {
    return BSSubIndexTriShape::CreateObject();
}

}  // namespace CreateNS_BSSubIndexTriShape

void BSSubIndexTriShape::LinkObject(NiStream &kStream) {
    BSTriShape::LinkObject(kStream);
    spSegmentData->ClampTotalNumPrimitives(TriangleCount);
}

bool BSSubIndexTriShape::RegisterStreamables(NiStream &kStream) {
    return BSTriShape::RegisterStreamables(kStream);
}

void BSSubIndexTriShape::SaveBinary(NiStream &kStream) {
    BSTriShape::SaveBinary(kStream);
    spSegmentData->SaveBinary(kStream);
}

bool BSSubIndexTriShape::IsEqual(NiObject *pkObject) {
    return BSTriShape::IsEqual(pkObject);
}

void BSSubIndexTriShape::CopyMembers(BSSubIndexTriShape *pkDest, NiCloningProcess &kCloning) {
    BSTriShape::CopyMembers(pkDest, kCloning);
    NiObject *pClone = spSegmentData->Clone();
    pkDest->spSegmentData = static_cast<BSGeometrySegmentData *>(pClone);
}
