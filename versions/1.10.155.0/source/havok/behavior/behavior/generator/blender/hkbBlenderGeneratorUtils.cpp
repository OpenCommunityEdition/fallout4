#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d1380
// hkArrayBase<hkbBlenderGenerator::ChildInternalState>::operator[]   hkarray.inl:20
namespace f4m_1418d1390 {
// src: PC_PDB_2019 0x1418d1390

class hkBool
{
public:
    char m_bool;
};

class hkbBlenderGenerator
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
};

template <typename T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template class hkArrayBase<hkbBlenderGenerator::ChildInternalState>;
}   // namespace f4m_1418d1390

// @f4 0x1418d1390
// hkQsTransformf::setMulEq   hkqstransformf.inl:322
namespace f4m_1418d13a0 {
#define g_vectorfConstants g_vectorfConstants_f
#define g_vectordConstants g_vectordConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
void (hkQsTransformf::*force_emit)(const hkQsTransformf&) = &hkQsTransformf::setMulEq;
}   // namespace f4m_1418d13a0
