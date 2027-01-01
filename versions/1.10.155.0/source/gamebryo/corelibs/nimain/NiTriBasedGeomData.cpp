#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"

NiTriBasedGeomData::NiTriBasedGeomData() {
    m_usTriangles = 0;
}

NiTriBasedGeomData::~NiTriBasedGeomData() {
}

void NiTriBasedGeomData::GetTriangleIndices(unsigned short __formal, unsigned short &__formal_, unsigned short &__formal__,
    unsigned short &__formal___) const {
}

void NiTriBasedGeomData::GetStripData(unsigned short &__formal, const unsigned short *&__formal_, const unsigned short *&__formal__,
    unsigned int &__formal___) const {
}

void NiTriBasedGeomData::LinkObject(NiStream &kStream) {
    NiGeometryData::LinkObject(kStream);
}

bool NiTriBasedGeomData::RegisterStreamables(NiStream &kStream) {
    return NiGeometryData::RegisterStreamables(kStream);
}
