#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418023e0
// hkFourTransposedPointsf::setTransformedInverseDir   hkfourtransposedpointsf.cpp:17
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418023f0 {
// hkFourTransposedPointsf::setTransformedInverseDir  // src: PC_PDB_2019 0x1418023f0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkFourTransposedPointsf.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.h (the members this file uses); a private
// stand-in until include/ has the class
class hkFourTransposedPointsf
{
public:
    void setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void _setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void dot3(hkVector4fParameter a, hkVector4f& dotOut) const;

    hkVector4f m_vertices[3];
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// The dot3 of each of the four points with a.
inline void hkFourTransposedPointsf::dot3(hkVector4fParameter a, hkVector4f& dotOut) const
{
    hkVector4f ax; ax.setBroadcast<0>(a);
    hkVector4f ay; ay.setBroadcast<1>(a);
    hkVector4f az; az.setBroadcast<2>(a);

    ax.mul(m_vertices[0]);
    ay.mul(m_vertices[1]);
    az.mul(m_vertices[2]);

    dotOut.setAdd(ax, ay);
    dotOut.add(az);
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// Sets this = Transpose(m) * v.
inline void hkFourTransposedPointsf::_setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    hkVector4f vDots0; v.dot3(m.getColumn<0>(), vDots0);
    hkVector4f vDots1; v.dot3(m.getColumn<1>(), vDots1);
    hkVector4f vDots2; v.dot3(m.getColumn<2>(), vDots2);

    m_vertices[0] = vDots0;
    m_vertices[1] = vDots1;
    m_vertices[2] = vDots2;
}

void hkFourTransposedPointsf::setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    _setTransformedInverseDir(m, v);
}
}   // namespace f4m_1418023f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418024c0
// hkFourTransposedPointsf::setTransformedInversePos   hkfourtransposedpointsf.cpp:25
namespace f4m_1418024d0 {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct Vec_1418024d0
{
    __declspec(align(16)) float components[4];
};

struct Object_1418024d0
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos(void* object, Object_1418024d0* actor, Vec_1418024d0* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, actor, result);
}
}   // namespace f4m_1418024d0

// @f4 0x1418027c0
// hkFourTransposedPointsf::getOriginalVertices   hkfourtransposedpointsf.cpp:74
namespace f4m_1418027d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_intVectorConstants g_intVectorConstants_f

class hkcdVertex : public hkVector4f {};

class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // The four X, Y and Z coordinates.
    static void getOriginalVertices(const hkFourTransposedPointsf* verts4in, int numVertices, hkcdVertex* verticesOut);
};

// src: PC_PDB_2019 0x1418027d0
void hkFourTransposedPointsf::getOriginalVertices(const hkFourTransposedPointsf* verts4in, int numVertices, hkcdVertex* verticesOut)
{
    const int groups = (unsigned(numVertices) + 3) >> 2;
    hkVector4f ids;
    hkIntVector::getConstant<HK_QUADINT_0123>().storeAsFloat32BitRepresentation(ids);
    hkLong remaining = groups;
    if (remaining > 0)
    {
        hkIntVector step;
        step.m_quad = _mm_load_si128(&hkIntVector::getConstant<HK_QUADINT_4>().m_quad);

        hkcdVertex* out = verticesOut;
        int i = 0;
        do
        {
            hkVector4f& v0 = out[0];
            hkVector4f& v1 = out[1];
            hkVector4f& v2 = out[2];
            hkVector4f& v3 = out[3];

            const hkVector4f x = verts4in[i].m_vertices[0];
            const hkVector4f y = verts4in[i].m_vertices[1];
            v0 = x;
            const hkVector4f z = verts4in[i].m_vertices[2];
            v1 = y;
            v2 = z;
            v3 = ids;
            hkVector4fUtil::transpose(v0, v1, v2, v3);

            hkIntVector nextIds;
            nextIds.loadAsFloat32BitRepresentation(ids);
            nextIds.setAddU32(nextIds, step);
            nextIds.storeAsFloat32BitRepresentation(ids);

            ++i;
            out += 4;
        } while (--remaining != 0);
    }

    for (int i = numVertices; i < groups * 4; ++i)
        verticesOut[i] = verticesOut[numVertices - 1];
}
}   // namespace f4m_1418027d0

// @f4 0x141802a50
// hkFourTransposedPointsf::_setTransformedInverseDir   hkfourtransposedpointsf.inl:504
namespace f4m_141802a60 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // Three coordinate vectors holding four points.
    void _setTransformedInverseDir(hkMatrix3f const&, hkFourTransposedPointsf const&);
};

// src: PC_PDB_2019 0x141802a60
void hkFourTransposedPointsf::_setTransformedInverseDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    hkVector4f xX, xY, xZ;
    xX.setMul(v.m_vertices[0], m.getColumn<0>().getComponent<0>());
    xY.setMul(v.m_vertices[1], m.getColumn<0>().getComponent<1>());
    xZ.setMul(v.m_vertices[2], m.getColumn<0>().getComponent<2>());

    hkVector4f yX, yY, yZ;
    yX.setMul(v.m_vertices[0], m.getColumn<1>().getComponent<0>());
    yY.setMul(v.m_vertices[1], m.getColumn<1>().getComponent<1>());
    yZ.setMul(v.m_vertices[2], m.getColumn<1>().getComponent<2>());

    hkVector4f zX, zY, zZ;
    zX.setMul(v.m_vertices[0], m.getColumn<2>().getComponent<0>());
    zY.setMul(v.m_vertices[1], m.getColumn<2>().getComponent<1>());
    zZ.setMul(v.m_vertices[2], m.getColumn<2>().getComponent<2>());

    xX.add(xY);
    m_vertices[0].setAdd(xX, xZ);
    yX.add(yY);
    m_vertices[1].setAdd(yX, yZ);
    zX.add(zY);
    m_vertices[2].setAdd(zX, zZ);
}
}   // namespace f4m_141802a60

// @f4 0x141802b20
// hkFourTransposedPointsf::_setTransformedInversePos   hkfourtransposedpointsf.inl:518
namespace f4m_141802b30 {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct Vec_141802b30
{
    __declspec(align(16)) float components[4];
};

struct Actor_141802b30
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos_2(void* object, Actor_141802b30* actor, Vec_141802b30* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, actor, result);
}
}   // namespace f4m_141802b30
