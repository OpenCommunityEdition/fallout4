#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/niunionbv.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiUnionBV::NiUnionBV() : m_kBoundingVolume(2, 1), m_uiWhichObjectIntersect(0) {
}

NiUnionBV::NiUnionBV(const NiUnionBV &kABV) {
    m_kBoundingVolume.SetSize(kABV.m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < kABV.m_kBoundingVolume.GetSize(); ++i) {
        if (kABV.m_kBoundingVolume.GetAt(i))
            m_kBoundingVolume.SetAt(i, kABV.m_kBoundingVolume.GetAt(i)->Clone());
    }
}

bool NiUnionBV::operator==(const NiBoundingVolume &kABV) const {
    if (kABV.Type() != 4)
        return false;
    if (m_kBoundingVolume.GetSize() != static_cast<const NiUnionBV &>(kABV).m_kBoundingVolume.GetSize())
        return false;
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); ++i) {
        if (*m_kBoundingVolume.GetAt(i) != *static_cast<const NiUnionBV &>(kABV).m_kBoundingVolume.GetAt(i))
            return false;
    }
    return true;
}

bool NiUnionBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*const_cast<NiUnionBV *>(this) == kABV);
}

void NiUnionBV::UpdateWorldData(const NiBoundingVolume &kModelABV, const NiTransform &kWorld) {
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); ++i)
        m_kBoundingVolume.GetAt(i)->UpdateWorldData(*static_cast<const NiUnionBV &>(kModelABV).m_kBoundingVolume.GetAt(i), kWorld);
}

NiBoundingVolume *NiUnionBV::Clone() const {
    return new NiUnionBV(*this);
}

NiBoundingVolume *NiUnionBV::CreateFromStream(NiStream &stream) {
    NiUnionBV *pkABV = new NiUnionBV;
    pkABV->LoadBinary(stream);
    return pkABV;
}

void NiUnionBV::LoadBinary(NiStream &stream) {
    NiBoundingVolume::LoadBinary(stream);
    unsigned int uiSize;
    NiStreamLoadBinary(stream, uiSize);
    for (unsigned int i = 0; i < uiSize; ++i)
        AddBoundingVolume(NiBoundingVolume::CreateFromStream(stream));
}

void NiUnionBV::SaveBinary(NiStream &stream) {
    NiBoundingVolume::SaveBinary(stream);
    NiStreamSaveBinary(stream, m_kBoundingVolume.GetSize());
    for (unsigned int i = 0; i < m_kBoundingVolume.GetSize(); ++i) {
        NiBoundingVolume *pkABV = m_kBoundingVolume.GetAt(i);
        if (pkABV)
            pkABV->SaveBinary(stream);
    }
}
