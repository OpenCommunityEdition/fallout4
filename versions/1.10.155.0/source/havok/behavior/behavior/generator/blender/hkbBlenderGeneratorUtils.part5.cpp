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
