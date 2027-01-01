#include "f4_common.h"


// @f4 0x142b0e460
// `dynamic initializer for 'hknpShapeTagCodecClass''   hknpshapetagcodecreflection.cpp:75
namespace f4m_142b0e470 {
extern unsigned char hknpShapeTagCodecEnums[];
extern unsigned char hknpShapeTagCodecClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpShapeTagCodecClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeTagCodecClass()
{
    hkClass_ctor(hknpShapeTagCodecClass_f, "hknpShapeTagCodec", hkReferencedObjectClass_f, 24, 0, 0, hknpShapeTagCodecEnums, 1, hknpShapeTagCodecClass_Members_f, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b0e470

// @f4 0x142b0e4d0
// `dynamic initializer for 'hknpShapeTagCodecClass_Members''   hknpshapetagcodecreflection.cpp:58
namespace f4m_142b0e4e0 {
extern uint64_t hknpShapeTagCodecTypeEnum;
extern uint64_t DAT_143860f88;

// src: REASONED; Copies the static scalar value.
void init_hknpShapeTagCodecClass_Members() {
    DAT_143860f88 = hknpShapeTagCodecTypeEnum;
}
}   // namespace f4m_142b0e4e0
