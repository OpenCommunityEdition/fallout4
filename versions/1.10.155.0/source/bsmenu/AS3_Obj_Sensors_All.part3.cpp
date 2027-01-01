#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x142418740
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer>   as3_value.h:712
namespace f4m_142418750 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_142418750

// @f4 0x142418770
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_sensors::Accelerometer>   as3_value.h:675
namespace f4m_142418780 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142418780 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142418780 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_142418780 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142418780
