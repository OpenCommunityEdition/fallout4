#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf6c0
// `dynamic initializer for 'Json::Value::null''   jsoncpp.cpp:2414
namespace f4m_142adf6d0 {
extern uint64_t Json_kNullRef;
extern uint64_t Json_Value_null;

void init_null()
{
    Json_Value_null = Json_kNullRef;
}
}   // namespace f4m_142adf6d0

// @f4 0x142adf6d0
// `dynamic initializer for 'Json::Value::nullRef''   jsoncpp.cpp:2415
namespace f4m_142adf6e0 {
extern uint64_t Json_Value_null;
extern uint64_t Json_Value_nullRef;

void init_nullRef()
{
    Json_Value_nullRef = Json_Value_null;
}
}   // namespace f4m_142adf6e0
