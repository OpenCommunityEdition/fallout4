#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4550
// hkbTransformVectorModifierUtils::modifyInternal   hkbtransformvectormodifierutils.cpp:14
namespace f4m_141fd4560 {
// src: PC_PDB_2019 0x141fd4560
class hkQuaternionf;
class hkQsTransformf;

class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    void setRotatedDir(const hkQuaternionf& quat, const hkVector4f& vec);
    void setRotatedInverseDir(const hkQuaternionf& quat, const hkVector4f& vec);
    void setTransformedPos(const hkQsTransformf& a, const hkVector4f& b);
    void setTransformedInversePos(const hkQsTransformf& a, const hkVector4f& b);
};

class hkQuaternionf { public: hkVector4f m_vec; void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; } };

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern hkVector4f DAT_142c66aa0; // (1,1,1,1)

struct hkBool { char m_bool; operator bool() const { return m_bool != 0; } };

class hkbTransformVectorModifier
{
public:
    char pad[0x60];
    hkQuaternionf m_rotation;
    hkVector4f m_translation;
    hkVector4f m_vectorIn;
    hkVector4f m_vectorOut;
    hkBool m_rotateOnly;
    hkBool m_inverse;
    hkBool m_computeOnActivate;
    hkBool m_computeOnModify;
};

class hkbTransformVectorModifierUtils
{
public:
    static void modifyInternal(hkbTransformVectorModifier& mod);
};

void hkbTransformVectorModifierUtils::modifyInternal(hkbTransformVectorModifier& mod)
{
    if (mod.m_rotateOnly)
    {
        if (mod.m_inverse)
            mod.m_vectorOut.setRotatedInverseDir(mod.m_rotation, mod.m_vectorIn);
        else
            mod.m_vectorOut.setRotatedDir(mod.m_rotation, mod.m_vectorIn);
    }
    else
    {
        hkQsTransformf qst;
        qst.m_translation = mod.m_translation;
        qst.m_rotation = mod.m_rotation;
        qst.m_scale = DAT_142c66aa0;
        if (mod.m_inverse)
            mod.m_vectorOut.setTransformedInversePos(qst, mod.m_vectorIn);
        else
            mod.m_vectorOut.setTransformedPos(qst, mod.m_vectorIn);
    }
}
}   // namespace f4m_141fd4560
