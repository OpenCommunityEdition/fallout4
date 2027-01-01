#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod,
                       unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, eNBTMethod, usTriangles,
                       pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkColor, pkTexture, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkTexture, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture,
                       NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned short usTriangles, unsigned short *pusTriList) :
                       NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkTexture, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned short usTriangles,
                       unsigned short *pusTriList) : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkColor, pkTexture,
                       usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned short usTriangles,
                       unsigned short *pusTriList) : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, usTriangles, pusTriList)) {}

NiTriShape::NiTriShape(NiTriShapeData *pkModelData) : NiTriBasedGeom(pkModelData) {
}

NiTriShape::NiTriShape() {
}

NiTriShape::~NiTriShape() {
}

void NiTriShape::CopyMembers(NiTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

void NiTriShape::CopyTo(NiTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiTriShape {

NiObject *Create() {
    return NiTriShape::CreateObject();
}

}  // namespace CreateNS_NiTriShape

void NiTriShape::LoadBinary(NiStream &kStream) {
    NiTriBasedGeom::LoadBinary(kStream);
}

void NiTriShape::LinkObject(NiStream &kStream) {
    NiTriBasedGeom::LinkObject(kStream);
}

bool NiTriShape::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

void NiTriShape::SaveBinary(NiStream &kStream) {
    NiTriBasedGeom::SaveBinary(kStream);
}

bool NiTriShape::IsEqual(NiObject *pkObject) {
    return NiTriBasedGeom::IsEqual(pkObject);
}
