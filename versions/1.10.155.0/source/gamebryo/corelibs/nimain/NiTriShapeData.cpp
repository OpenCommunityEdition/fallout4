#include <string.h>
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

#undef BS_FILE
#define BS_FILE "NiTriShapeData.cpp"

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
    NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short *pusTriList) : NiTriBasedGeomData(usVertices,
    pkVertex, pkNormal, pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, auiTriangles),
    m_uiTriListLength(3 *auiTriangles), m_pusTriList(pusTriList) {
}

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles,
    unsigned short *pusTriList) : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor,
    NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NBT_METHOD_NONE, auiTriangles), m_uiTriListLength(auiTriangles *3),
    m_pusTriList(pusTriList) {
}

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles,
    unsigned short *pusTriList) : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, NiGeometryData::TPtrAllocation<NiColorA>(),
    NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, auiTriangles), m_uiTriListLength(auiTriangles *3),
    m_pusTriList(pusTriList) {
}

NiTriShapeData::NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles,
    unsigned short *pusTriList) : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(),
    NiGeometryData::TPtrAllocation<NiColorA>(), NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NBT_METHOD_NONE, auiTriangles),
    m_uiTriListLength(auiTriangles *3), m_pusTriList(pusTriList) {
}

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

NiObject *NiTriShapeData::CreateObject() {
    AutoMemContext tempMemContext(MC_GB_SYSTEM, true, BS_FILE, 197);
    return new NiTriShapeData;
}

void NiTriShapeData::LoadBinary(NiStream &kStream) {
    NiTriBasedGeomData::LoadBinary(kStream);
    NiBinaryStream *reader = &kStream.Istr();
    NiStreamLoadBinary(kStream, m_uiTriListLength);
    unsigned char bHasList;
    reader = &kStream.Istr();
    NiStreamLoadBinary(kStream, bHasList);
    if (bHasList && m_uiTriListLength) {
        unsigned short *buffer = static_cast<unsigned short *>(_NiMalloc(static_cast<unsigned __int64>(m_uiTriListLength) * 2));
        m_pusTriList = buffer;
        reader = &kStream.Istr();
        NiStreamLoadBinary(kStream, buffer, static_cast<unsigned __int64>(m_uiTriListLength));
    }
    unsigned short usnormals;
    reader = &kStream.Istr();
    NiStreamLoadBinary(kStream, usnormals);
    if (usnormals) {
        for (unsigned short usI = 0; usI < usnormals; ++usI) {
            unsigned short usCount;
            NiStreamLoadBinary(kStream, usCount);
            if (usCount)
                kStream.Istr().Seek(static_cast<unsigned __int64>(usCount) * 2);
        }
    }
}

void NiTriShapeData::LinkObject(NiStream &kStream) {
    NiTriBasedGeomData::LinkObject(kStream);
}

bool NiTriShapeData::RegisterStreamables(NiStream &kStream) {
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

void NiTriShapeData::SaveBinary(NiStream &kStream) {
    NiTriBasedGeomData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiTriListLength);
    bool bHasList = m_pusTriList != 0;
    NiStreamSaveBinary(kStream, bHasList);
    if (bHasList) {
        unsigned short *list = m_pusTriList;
        unsigned int len = m_uiTriListLength;
        NiStreamSaveBinary(kStream, list, len);
    }
    unsigned short usnormals = 0;
    NiStreamSaveBinary(kStream, usnormals);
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
