#include "gamebryo/corelibs/nimain/niadditionalgeometrydata.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"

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
    m_usVertices = usVertices;
    VertexA = pkVertex;
    ColorA = pkColor;
    NormalA = pkNormal;
    TextureA = pkTexture;
    m_usDataFlags &= ~0xF001;
    m_usDataFlags |= (usNumTextureSets & 1) | eNBTMethod;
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

int NiGeometryData::ChoosePivot(unsigned short *pusIndex, int l, int r, const NiPoint3 *apVertices, const NiPoint3 *apNormals,
    const NiColorA *apColors, const NiPoint2 *apTextures) const {
    unsigned __int64 middlePosition = l + r >> 1;
    unsigned short middle = pusIndex[middlePosition];
    unsigned short left = pusIndex[l];
    if (VertexCompare(left, middle, apVertices, apNormals, apColors, apTextures) < 0) {
        unsigned short right = pusIndex[r];
        if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
            return middle;
        if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
            return right;
        return left;
    }
    unsigned short right2 = pusIndex[r];
    if (VertexCompare(left, right2, apVertices, apNormals, apColors, apTextures) < 0)
        return left;
    if (VertexCompare(middle, right2, apVertices, apNormals, apColors, apTextures) < 0)
        return right2;
    return middle;
}

bool NiGeometryData::RegisterStreamables(NiStream &kStream) {
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    if (m_spAdditionalGeomData && !m_spAdditionalGeomData->RegisterStreamables(kStream))
        return false;
    return true;
}
