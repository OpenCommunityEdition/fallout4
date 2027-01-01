#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"

NiTriStripsData::NiTriStripsData() {
    m_usStrips = 0;
    m_pusStripLengths = 0;
    m_pusStripLists = 0;
}

void NiTriStripsData::GetTriangleIndices(unsigned short i, unsigned short &i0, unsigned short &i1, unsigned short &i2) const {
    unsigned short *pusStripLists = m_pusStripLists;
    unsigned short usStrip;
    unsigned short j = 0;
    while (i >= (usStrip = m_pusStripLengths[j] - 2)) {
        i -= usStrip;
        pusStripLists += m_pusStripLengths[j++];
    }
    if (i & 1) {
        i0 = pusStripLists[i + 1];
        i1 = pusStripLists[i];
    } else {
        i0 = pusStripLists[i];
        i1 = pusStripLists[i + 1];
    }
    i2 = pusStripLists[i + 2];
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
