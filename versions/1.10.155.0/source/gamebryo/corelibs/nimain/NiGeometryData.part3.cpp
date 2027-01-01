#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141bb0030
// NiGeometryData::ChoosePivot   nigeometrydata.cpp:435
namespace f4m_141bb0040 {
class NiColorA;
class NiPoint2;

// src: PC_PDB_2019 0x141bb0040
class NiGeometryData
{
public:
    // src: PC_PDB_2019 0x141baf750
    int VertexCompare(unsigned short first, unsigned short second, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;

protected:
    int ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;
};

// src: PC_PDB_2019 0x141bb0040
int NiGeometryData::ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
    const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const
{
    const size_t middlePosition = (l + r) >> 1;
    const unsigned short middle = pusIndex[middlePosition];
    const unsigned short left = pusIndex[l];

    if (VertexCompare(left, middle, apVertices, apNormals, apColors, apTextures) < 0)
    {
        const unsigned short right = pusIndex[r];
        if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
            return middle;
        if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
            return right;
        return left;
    }

    const unsigned short right = pusIndex[r];
    if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
        return left;
    if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
        return right;
    return middle;
}
}   // namespace f4m_141bb0040
