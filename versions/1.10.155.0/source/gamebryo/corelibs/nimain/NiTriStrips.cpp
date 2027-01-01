#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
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
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitristrips.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"

#undef BS_FILE
#define BS_FILE "NiTriStrips.cpp"

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                         NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, NiGeometryData::DataFlags eNBTMethod,
                         unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths,
                         unsigned short *pusStripLists) : NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkNormal, pkColor,
                         pkTexture, eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                         unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths,
                         unsigned short *pusStripLists) : NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkColor, pkTexture,
                         usTriangles, usStrips, pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                         NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                         unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, usStrips,
                         pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips,
                         unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkTexture, usTriangles, usStrips, pusStripLengths,
                         pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkTexture,
                         NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                         unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkNormal, pkTexture, eNBTMethod, usTriangles, usStrips,
                         pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiColorA> pkTexture, unsigned short usTriangles, unsigned short usStrips,
                         unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkTexture, usTriangles, usStrips, pusStripLengths,
                         pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkColor, NiGeometryData::DataFlags pkTexture, unsigned short usTriangles,
                         unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, pkColor, pkTexture, usTriangles, usStrips,
                         pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned short usTriangles,
                         unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists) :
                         NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex, usTriangles, usStrips, pusStripLengths, pusStripLists)) {}

NiTriStrips::NiTriStrips(NiTriStripsData *pkModelData) : NiTriBasedGeom(pkModelData) {
}

NiTriStrips::NiTriStrips() {
}

NiObject *NiTriStrips::CreateClone(NiCloningProcess &kCloning) {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 116);
    NiTriStrips *pkObject = new NiTriStrips;
    NiTriBasedGeom::CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiTriStrips::CopyMembers(NiTriStrips *pkDest, NiCloningProcess &kCloning) {
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

namespace CreateNS_NiTriStrips {

NiObject *Create() {
    return NiTriStrips::CreateObject();
}

}  // namespace CreateNS_NiTriStrips

void NiTriStrips::LoadBinary(NiStream &kStream) {
    NiTriBasedGeom::LoadBinary(kStream);
}

void NiTriStrips::LinkObject(NiStream &kStream) {
    NiTriBasedGeom::LinkObject(kStream);
}

bool NiTriStrips::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

void NiTriStrips::SaveBinary(NiStream &kStream) {
    NiTriBasedGeom::SaveBinary(kStream);
}

bool NiTriStrips::IsEqual(NiObject *pObject) {
    return NiTriBasedGeom::IsEqual(pObject);
}
