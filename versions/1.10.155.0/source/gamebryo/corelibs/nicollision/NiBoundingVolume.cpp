#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiBoundingVolume::TestIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiBoundingVolume &kBV1,
    const NiPoint3 &kVel1) {
    bool (*pFunc)(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &,
        const NiPoint3 &) = ms_pfnTestFuncTable[kBV0.Type() * 6 + kBV1.Type()];
    if (pFunc)
        return pFunc(fTime, kBV0, kVel0, kBV1, kVel1);
    pFunc = ms_pfnTestFuncTable[kBV1.Type() * 6 + kBV0.Type()];
    return pFunc(fTime, kBV1, kVel1, kBV0, kVel0);
}

bool NiBoundingVolume::FindIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiBoundingVolume &kBV1,
    const NiPoint3 &kVel1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals, NiPoint3 &kNormal0, NiPoint3 &kNormal1) {
    __int64 firstRow = static_cast<__int64>(kBV0.Type()) * 6;
    bool (*pFunc)(float, const NiBoundingVolume &, const NiPoint3 &, const NiBoundingVolume &, const NiPoint3 &, float &, NiPoint3 &,
        bool, NiPoint3 &, NiPoint3 &) = ms_pfnFindFuncTable[firstRow + kBV1.Type()];
    if (pFunc) {
        return pFunc(fTime, kBV0, kVel0, kBV1, kVel1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
    } else {
        __int64 secondRow = static_cast<__int64>(kBV1.Type()) * 6;
        pFunc = ms_pfnFindFuncTable[secondRow + kBV0.Type()];
        return pFunc(fTime, kBV1, kVel1, kBV0, kVel0, fIntrTime, kIntrPt, bCalcNormals, kNormal1, kNormal0);
    }
}

bool NiBoundingVolume::TestTriIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiPoint3 &kVert0,
    const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kVel1) {
    bool (*pFunc)(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
        const NiPoint3 &) = ms_pfnTriTestFuncTable[kBV0.Type()];
    return pFunc(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1);
}

bool NiBoundingVolume::FindTriIntersect(float fTime, const NiBoundingVolume &kBV0, const NiPoint3 &kVel0, const NiPoint3 &kVert0,
    const NiPoint3 &kVert1, const NiPoint3 &kVert2, const NiPoint3 &kVel1, float &fIntrTime, NiPoint3 &kIntrPt, bool bCalcNormals,
    NiPoint3 &kNormal0, NiPoint3 &kNormal1) {
    bool (*pFunc)(float, const NiBoundingVolume &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
        const NiPoint3 &, float &, NiPoint3 &, bool, NiPoint3 &, NiPoint3 &) = ms_pfnTriFindFuncTable[kBV0.Type()];
    return pFunc(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
}

NiBoundingVolume *NiBoundingVolume::ConvertToSphereBV_Fast(const NiBound &kBound) {
    if (ms_pfnConvertToSphereBV_Fast)
        return ms_pfnConvertToSphereBV_Fast(kBound.m_fRadius, kBound.m_kCenter);
    return 0;
}

NiBoundingVolume *NiBoundingVolume::ConvertToSphereBV_Safe(const NiBound &kBound) {
    if (ms_pfnConvertToSphereBV_Safe)
        return ms_pfnConvertToSphereBV_Safe(kBound.m_fRadius, kBound.m_kCenter);
    return 0;
}

NiBoundingVolume *NiBoundingVolume::ConvertToBoxBV(unsigned short usQuantity, const NiPoint3 *pkVertex) {
    if (ms_pfnConvertToBoxBV)
        return ms_pfnConvertToBoxBV(usQuantity, pkVertex);
    return 0;
}

void NiBoundingVolume::LoadBinary(NiStream &) {
}

void NiBoundingVolume::SaveBinary(NiStream &kStream) {
    int iType = Type();
    NiStreamSaveBinary(kStream, iType);
}
