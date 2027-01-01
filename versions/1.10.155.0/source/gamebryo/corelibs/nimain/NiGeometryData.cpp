#include "bscore/bsassert.h"
#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

#undef BS_FILE
#define BS_FILE "NiGeometryData.cpp"

void NiGeometryData::SetConsistency(NiGeometryData::Consistency eConsistency) {
    NiAdditionalGeometryData *record = m_spAdditionalGeomData;
    if (!record || !record->GetVBReady()) {
        m_usDirtyFlags &= ~0x7000;
        m_usDirtyFlags |= static_cast<unsigned short>(eConsistency);
    }
}

void NiGeometryData::MarkAsChanged(unsigned short usFlags) {
    if (!m_spAdditionalGeomData || !m_spAdditionalGeomData->GetVBReady())
        m_usDirtyFlags |= usFlags & 0xFFF;
}

void NiGeometryData::ReplaceData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets,
                                 NiGeometryData::DataFlags eNBTMethod) {
    BSASSERT(322, usNumTextureSets <= 1, "Only one texture set is supported");
    m_usVertices = usVertices;
    ColorA = pkColor;
    VertexA = pkVertex;
    NormalA = pkNormal;
    TextureA = pkTexture;
    m_usDataFlags &= ~0xF001;
    m_usDataFlags |= (usNumTextureSets & 1) | static_cast<unsigned short>(eNBTMethod);
}

void NiGeometryData::SetAdditionalGeometryData(NiAdditionalGeometryData *pkAddData) {
    m_spAdditionalGeomData = pkAddData;
}

void NiGeometryData::IndexQSort(unsigned short *pusIndex, int l, int r, const NiPoint3 *apVertices, const NiPoint3 *apNormals,
    const NiColorA *apColors, const NiPoint2 *apTextures) const {
    if (r > l) {
        int j = l - 1;
        int iPivot = r + 1;
        int i = const_cast<NiGeometryData *>(this)->ChoosePivot(pusIndex, l, r, apVertices, apNormals, apColors, apTextures);
        for (; ;) {
            do {
                --iPivot;
            } while (const_cast<NiGeometryData *>(this)->VertexCompare(i, pusIndex[iPivot], apVertices, apNormals, apColors,
                apTextures) < 0);
            do {
                ++j;
            } while (const_cast<NiGeometryData *>(this)->VertexCompare(pusIndex[j], i, apVertices, apNormals, apColors, apTextures) < 0);
            if (j >= iPivot)
                break;
            unsigned short usTmp = pusIndex[j];
            pusIndex[j] = pusIndex[iPivot];
            pusIndex[iPivot] = usTmp;
        }
        if (iPivot == r)
            const_cast<NiGeometryData *>(this)->IndexQSort(pusIndex, l, iPivot - 1, apVertices, apNormals, apColors, apTextures);
        const_cast<NiGeometryData *>(this)->IndexQSort(pusIndex, l, iPivot, apVertices, apNormals, apColors, apTextures);
        const_cast<NiGeometryData *>(this)->IndexQSort(pusIndex, iPivot + 1, r, apVertices, apNormals, apColors, apTextures);
    }
}

void NiGeometryData::LinkObject(NiStream &kStream) {
    NiObject::LinkObject(kStream);
    NiObject *pObjectFromLinkID = kStream.GetObjectFromLinkID();
    m_spAdditionalGeomData = static_cast<NiAdditionalGeometryData *>(pObjectFromLinkID);
}

bool NiGeometryData::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    if (m_spAdditionalGeomData && !m_spAdditionalGeomData->RegisterStreamables(kStream))
        return false;
    return true;
}
