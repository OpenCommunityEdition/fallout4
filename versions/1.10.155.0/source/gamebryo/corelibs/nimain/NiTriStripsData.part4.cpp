#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x141bd6f90
// NiTriStripsData::GetTriangleIndices   nitristripsdata.cpp:199
namespace f4m_141bd6fa0 {
// src: RTTI (.?AVNiTriStripsData@@); fields from this function, names from the modding community (Gamebryo)
class NiTriStripsData {
public:
    virtual ~NiTriStripsData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint16_t* stripLengths;  // 88
    uint16_t* stripLists;    // 90
};

// src: modding community (NiTriBasedGeomData::GetTriangleIndices, overridden by NiTriStripsData) and RTTI. Finds the
// strip that holds triangle index and returns its three vertex indices, swapping the first two on odd triangles so
// every triangle keeps the same winding.
void GetTriangleIndices(NiTriStripsData* data, uint16_t index, uint16_t& i0, uint16_t& i1, uint16_t& i2)
{
    uint16_t* strip = data->stripLists;
    uint16_t triangles;
    uint16_t j = 0;
    while (index >= (triangles = data->stripLengths[j] - 2)) {
        index -= triangles;
        strip += data->stripLengths[j++];
    }
    if (index & 1) {
        i0 = strip[index + 1];
        i1 = strip[index];
    } else {
        i0 = strip[index];
        i1 = strip[index + 1];
    }
    i2 = strip[index + 2];
}
}   // namespace f4m_141bd6fa0
