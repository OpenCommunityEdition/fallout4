#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiTriBasedGeomData::NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
                                       NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles) : NiGeometryData(usVertices,
                                       pkVertex, pkNormal, pkColor, pkTexture, usNumTextureSets, eNBTMethod), m_usTriangles(usTriangles) {}

NiTriBasedGeomData::NiTriBasedGeomData() {
    m_usTriangles = 0;
}

NiTriBasedGeomData::~NiTriBasedGeomData() {
}

void NiTriBasedGeomData::GetTriangleIndices(unsigned short, unsigned short &, unsigned short &, unsigned short &) const {
}

void NiTriBasedGeomData::GetStripData(unsigned short &, const unsigned short *&, const unsigned short *&, unsigned int &) const {
}

void NiTriBasedGeomData::LoadBinary(NiStream &kStream) {
    NiGeometryData::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(&m_usTriangles, 2);
}

void NiTriBasedGeomData::LinkObject(NiStream &kStream) {
    NiGeometryData::LinkObject(kStream);
}

bool NiTriBasedGeomData::RegisterStreamables(NiStream &kStream) {
    return NiGeometryData::RegisterStreamables(kStream);
}

void NiTriBasedGeomData::SaveBinary(NiStream &kStream) {
    NiGeometryData::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(&m_usTriangles, 2);
}
