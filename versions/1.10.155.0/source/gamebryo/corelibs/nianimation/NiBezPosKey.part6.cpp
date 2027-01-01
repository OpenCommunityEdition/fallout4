#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c4c360
// NiBezPosKey::FillDerivedVals   nibezposkey.cpp:105
namespace f4m_141c4c370 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

class NiAnimationKey {
public:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
};

class NiBezPosKey : public NiPosKey {
public:
protected:
    static void FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char ucSize);
public:
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c4c370
void NiBezPosKey::FillDerivedVals(NiAnimationKey* pkKeys, unsigned int uiNumKeys, unsigned char)
{
    NiBezPosKey* pkBezKeys = (NiBezPosKey*)pkKeys;
    for (unsigned int i = 0; i < uiNumKeys - 1; i++) {
        NiBezPosKey* pkBez0 = &pkBezKeys[i];
        NiBezPosKey* pkBez1 = &pkBezKeys[i + 1];
        pkBez0->m_A = (pkBez1->m_Pos - pkBez0->m_Pos) * 3.0f - (pkBez0->m_OutTan * 2.0f + pkBez1->m_InTan);
        pkBez0->m_B = pkBez0->m_OutTan + pkBez1->m_InTan - (pkBez1->m_Pos - pkBez0->m_Pos) * 2.0f;
    }
}
}   // namespace f4m_141c4c370
