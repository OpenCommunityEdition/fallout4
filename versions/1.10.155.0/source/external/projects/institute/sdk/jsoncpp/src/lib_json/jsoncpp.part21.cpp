#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf670
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:590
namespace f4m_142adf680 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142adf680()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142adf680

// @f4 0x142adf680
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:590
namespace f4m_142adf690 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142adf690()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142adf690

// @f4 0x142adf690
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:590
namespace f4m_142adf6a0 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142adf6a0()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142adf6a0

// @f4 0x142adf6a0
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142adf6b0 {
extern void* std_num_put_id;

void init_id()
{
    std_num_put_id = 0;
}
}   // namespace f4m_142adf6b0

// @f4 0x142adf6b0
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xlocmon:232
namespace f4m_142adf6c0 {
extern void* std_num_put_id_2;

void init_id_2()
{
    std_num_put_id_2 = 0;
}
}   // namespace f4m_142adf6c0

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
