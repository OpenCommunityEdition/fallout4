#include <string.h>
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

NiTriShapeData::NiTriShapeData() {
    m_uiTriListLength = 0;
    m_pusTriList = 0;
}

NiTriShapeData::~NiTriShapeData() {
    unsigned short *ptr = m_pusTriList;
    if (ptr)
        _NiFree(ptr);
}

void NiTriShapeData::SetData(unsigned int auiTriangles, unsigned short *pusTriList) {
    m_usTriangles = auiTriangles;
    m_pusTriList = pusTriList;
    m_uiTriListLength = auiTriangles * 3;
}

void NiTriShapeData::GetStripData(unsigned short &usStrips, const unsigned short *&pusStripLengths, const unsigned short *&pusTriList,
    unsigned int &uiStripLengthSum) const {
    usStrips = m_usTriangles;
    pusStripLengths = 0;
    pusTriList = m_pusTriList;
    uiStripLengthSum = m_usTriangles * 3;
}

namespace CreateNS_NiTriShapeData {

NiObject *Create() {
    return NiTriShapeData::CreateObject();
}

}  // namespace CreateNS_NiTriShapeData

void NiTriShapeData::LinkObject(NiStream &kStream) {
    NiTriBasedGeomData::LinkObject(kStream);
}

bool NiTriShapeData::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

bool NiTriShapeData::IsEqual(NiObject *pkObject) {
    if (!NiTriBasedGeomData::IsEqual(pkObject))
        return false;
    if (m_uiTriListLength != static_cast<NiTriShapeData *>(pkObject)->m_uiTriListLength)
        return false;
    return !memcmp(m_pusTriList, static_cast<NiTriShapeData *>(pkObject)->m_pusTriList, m_uiTriListLength * 2);
}

unsigned short *NiTriShapeData::GetTriList() {
    return m_pusTriList;
}

const unsigned short *NiTriShapeData::GetTriList() const {
    return m_pusTriList;
}
