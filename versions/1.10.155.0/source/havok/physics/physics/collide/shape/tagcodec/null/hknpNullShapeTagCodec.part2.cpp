#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14176a6c0
// hknpNullShapeTagCodec::hknpNullShapeTagCodec   hknpnullshapetagcodec.cpp:14
namespace f4m_14176a6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142dc4808[];

Object* hknpNullShapeTagCodec_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = DAT_142dc4808;
    return apArg1;
}
}   // namespace f4m_14176a6d0
