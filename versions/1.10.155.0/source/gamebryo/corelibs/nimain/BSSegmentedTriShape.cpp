#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bssegmentedtrishape.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niskininstance.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"

#undef BS_FILE
#define BS_FILE "BSSegmentedTriShape.cpp"

BSSegmentedTriShape::BSSegmentedTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles,
    unsigned short *pusTriList, unsigned int auiNumSegments,
    const BSTSmartPointer<BSGeometrySegmentSharedData> &arspSharedData) : NiTriShape(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
    eNBTMethod, usTriangles, pusTriList), SegmentData(auiNumSegments, usTriangles, arspSharedData) {
}

BSSegmentedTriShape::BSSegmentedTriShape() {
}

BSSegmentedTriShape::~BSSegmentedTriShape() {
}

NiObject *BSSegmentedTriShape::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 68);
    return new BSSegmentedTriShape;
}

namespace CreateNS_BSSegmentedTriShape {

NiObject *Create() {
    return BSSegmentedTriShape::CreateObject();
}

}  // namespace CreateNS_BSSegmentedTriShape

void BSSegmentedTriShape::LoadBinary(NiStream &kStream) {
    NiTriShape::LoadBinary(kStream);
    SegmentData.LoadBinary(kStream);
}

void BSSegmentedTriShape::LinkObject(NiStream &kStream) {
    NiTriShape::LinkObject(kStream);
}

bool BSSegmentedTriShape::RegisterStreamables(NiStream &kStream) {
    return NiTriShape::RegisterStreamables(kStream);
}

void BSSegmentedTriShape::SaveBinary(NiStream &kStream) {
    NiTriShape::SaveBinary(kStream);
    SegmentData.SaveBinary(kStream);
}

bool BSSegmentedTriShape::IsEqual(NiObject *pkObject) {
    return NiTriShape::IsEqual(pkObject);
}

void BSSegmentedTriShape::CopyMembers(BSSegmentedTriShape *pkDest, NiCloningProcess &kCloning) {
    NiTriShape::CopyMembers(pkDest, kCloning);
    pkDest->SegmentData.CopyMembers(&pkDest->SegmentData, kCloning);
}
