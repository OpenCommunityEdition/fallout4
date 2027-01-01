#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiTriStripsData.cpp"

NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
    NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths,
    unsigned short *pusStripLists) : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor,
    NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, usTriangles), m_usStrips(usStrips), m_pusStripLengths(pusStripLengths),
    m_pusStripLists(pusStripLists) {
}

NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips,
    unsigned short *pusStripLengths, unsigned short *pusStripLists) : NiTriBasedGeomData(usVertices, pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NBT_METHOD_NONE, usTriangles),
    m_usStrips(usStrips), m_pusStripLengths(pusStripLengths), m_pusStripLists(pusStripLists) {
}

NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles,
    unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists) : NiTriBasedGeomData(usVertices, pkVertex,
    pkNormal, NiGeometryData::TPtrAllocation<NiColorA>(0), NiGeometryData::TPtrAllocation<NiPoint2>(0), 0, eNBTMethod, usTriangles),
    m_usStrips(usStrips), m_pusStripLengths(pusStripLengths), m_pusStripLists(pusStripLists) {
}

NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    unsigned short usTriangles, unsigned short usStrips, unsigned short *pusStripLengths,
    unsigned short *pusStripLists) : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(0),
    NiGeometryData::TPtrAllocation<NiColorA>(0), NiGeometryData::TPtrAllocation<NiPoint2>(0), 0, NBT_METHOD_NONE, usTriangles),
    m_usStrips(usStrips), m_pusStripLengths(pusStripLengths), m_pusStripLists(pusStripLists) {
}

NiTriStripsData::NiTriStripsData() {
    m_usStrips = 0;
    m_pusStripLengths = 0;
    m_pusStripLists = 0;
}

void NiTriStripsData::Replace(unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists) {
    if (GetGroup()) {
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    } else {
        if (pusStripLengths != m_pusStripLengths)
            _NiFree(m_pusStripLengths);
        if (pusStripLists != m_pusStripLists)
            _NiFree(m_pusStripLists);
    }
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
    m_usTriangles = 0;
    for (unsigned short i = 0; i < usStrips; ++i)
        m_usTriangles += pusStripLengths[i] - 2;
}

void NiTriStripsData::GetStripData(unsigned short &usStrips, const unsigned short *&pusStripLengths, const unsigned short *&pusTriList,
    unsigned int &uiStripLengthSum) const {
    usStrips = m_usStrips;
    pusStripLengths = m_pusStripLengths;
    pusTriList = m_pusStripLists;
    unsigned short a = m_usTriangles;
    unsigned short b = m_usStrips;
    uiStripLengthSum = static_cast<unsigned short>(a + b + b);
}

namespace CreateNS_NiTriStripsData {

NiObject *Create() {
    return NiTriStripsData::CreateObject();
}

}  // namespace CreateNS_NiTriStripsData

NiObject *NiTriStripsData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 250);
    return new NiTriStripsData;
}

void NiTriStripsData::LinkObject(NiStream &kStream) {
    NiTriBasedGeomData::LinkObject(kStream);
}

bool NiTriStripsData::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

bool NiTriStripsData::IsEqual(NiObject *pkObject) {
    if (!NiTriBasedGeomData::IsEqual(pkObject))
        return false;
    if (m_usStrips != static_cast<NiTriStripsData *>(pkObject)->m_usStrips)
        return false;
    for (unsigned int i = 0; i < m_usStrips; ++i) {
        if (m_pusStripLengths[i] != static_cast<NiTriStripsData *>(pkObject)->m_pusStripLengths[i])
            return false;
    }
    unsigned short total = m_usStrips + m_usStrips + m_usTriangles;
    unsigned int uiStripLengthSum = total;
    for (unsigned int i2 = 0; i2 < uiStripLengthSum; ++i2) {
        if (m_pusStripLists[i2] != static_cast<NiTriStripsData *>(pkObject)->m_pusStripLists[i2])
            return false;
    }
    return true;
}

unsigned int NiTriStripsData::GetBlockAllocationSize() const {
    unsigned short uSum = m_usStrips + m_usStrips + m_usTriangles;
    int uCount = (uSum + m_usStrips) * 2;
    return const_cast<NiTriStripsData *>(this)->NiObject::GetBlockAllocationSize() + uCount;
}

void NiTriStripsData::SetData(unsigned short usStrips, unsigned short *pusStripLengths, unsigned short *pusStripLists) {
    if (GetGroup())
        SetGroup(0);
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}

unsigned short *NiTriStripsData::GetStripLists() const {
    return m_pusStripLists;
}
