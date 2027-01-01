#include "f4_common.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x141f34780
// hkcdShape::hkcdShape   hkcdshape.cpp:19
namespace f4m_141f34790 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2060[];

Object* hkcdShape_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea2060;
    return apArg1;
}
}   // namespace f4m_141f34790
