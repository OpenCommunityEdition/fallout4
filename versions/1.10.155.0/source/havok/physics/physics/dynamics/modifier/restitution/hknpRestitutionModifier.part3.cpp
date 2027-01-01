#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>
#include "hknpSolverInfo.h"
#include <type_traits>

// @f4 0x14177eeb0
// hknpRestitutionModifier::manifoldCreatedCallback   hknprestitutionmodifier.cpp:28
namespace f4m_14177eec0 {
extern __m128 DAT_143828470;

void* hknpManifoldCollisionCache_allocateProperty(void* allocator, uint32_t count, uint32_t size, uint32_t alignment);

void hknpRestitutionModifier_manifoldCreatedCallback(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4, void** holder)
{
    void** slot = holder;
    void* alloc = *slot;
    uint32_t count = 1;
    void* buffer = hknpManifoldCollisionCache_allocateProperty(alloc, count, count + 0x1f, count + 0xf);
    __m128 value = DAT_143828470;
    __m128* values = static_cast<__m128*>(buffer);
    values[0] = value;
    values[1] = value;
}
}   // namespace f4m_14177eec0

// @f4 0x14177f3a0
// hkShuffleById<unsigned int,float>   hknprestitutionmodifier.cpp:52
namespace f4m_14177f3b0 {
// Reorders values keyed by id: each output slot takes the value whose old id
// matches the new id at that slot, or the default when the id is not found.
// src: PC_PDB_2019 0x14177f3b0
void hkShuffleById_f(int numIds, const unsigned int* oldIds, const float* oldValues,
                   const unsigned int* newIds, const float& defaultValue, float* newValuesOut)
{
    for (int i = 0; i < numIds; i++)
    {
        unsigned int id = newIds[i];
        if (oldIds[i] == id)
        {
            newValuesOut[i] = oldValues[i];
            continue;
        }
        newValuesOut[i] = defaultValue;
        for (int j = 0; j < numIds; j++)
        {
            if (oldIds[j] == id)
            {
                newValuesOut[i] = oldValues[j];
                break;
            }
        }
    }
}
}   // namespace f4m_14177f3b0
