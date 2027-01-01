#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <atomic>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <windows.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>

// @f4 0x14005dd20
// `anonymous namespace'::hknpBSHeightFieldShape::hknpBSHeightFieldShape   cellhfcollision.cpp:33
namespace f4m_14005dd20 {
extern "C" {
void hknpHeightFieldShape_ctor(void* shape, const void* config);
void hknpHeightFieldShape_buildMinMaxTree(void* shape);
extern const uintptr_t DAT_142c4cc98[];
}

// src: hknpBSHeightFieldShape vtable; initializes the height field shape.
void* InitializeBSHeightFieldShape(void* shape, const void* config,
                                   const void* heights, const void* materials,
                                   float heightScale)
{
    uint8_t* object = static_cast<uint8_t*>(shape);
    const uint8_t* settings = static_cast<const uint8_t*>(config);

    hknpHeightFieldShape_ctor(shape, config);
    const uintptr_t* vtable = DAT_142c4cc98;
    *reinterpret_cast<float*>(object + 0x104) = heightScale;
    *reinterpret_cast<const uintptr_t**>(object) = vtable;
    *reinterpret_cast<const void**>(object + 0xf0) = heights;
    *reinterpret_cast<const void**>(object + 0xf8) = materials;
    *reinterpret_cast<uint32_t*>(object + 0x108) =
        *reinterpret_cast<const uint32_t*>(settings + 0x20);
    *reinterpret_cast<uint32_t*>(object + 0x100) =
        *reinterpret_cast<const uint32_t*>(settings + 0x24) - 1;
    hknpHeightFieldShape_buildMinMaxTree(shape);
    return shape;
}
}   // namespace f4m_14005dd20
