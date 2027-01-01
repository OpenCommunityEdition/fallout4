#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141f89d80
// hclAction::hclAction   hclaction.cpp:13
namespace f4m_141f89d90 {
struct Object
{
	void** pVtable;
	unsigned int u8;
};
extern void* DAT_142e8c368[];

Object* hclAction_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e8c368;
	return apThis;
}
}   // namespace f4m_141f89d90

// @f4 0x141f89da0
// hclAction::getSpuDispatchId   hclaction.cpp:18
namespace f4m_141f89db0 {
class hclAction;

int hclAction_getSpuDispatchId(const hclAction*)
{
    return 0;
}
}   // namespace f4m_141f89db0

// @f4 0x141f89db0
// hclAction::isActive   hclaction.cpp:23
namespace f4m_141f89dc0 {
unsigned char* hclAction_isActive(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f89dc0
