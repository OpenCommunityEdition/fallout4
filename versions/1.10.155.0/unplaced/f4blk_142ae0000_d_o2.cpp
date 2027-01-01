#include "f4_common.h"
#include <stdint.h>


// 1.10.163: 0x142aeddd0
namespace f4m_142aeddd0 {
void DAT_142bfdcc0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aeddd0()
{
    return FUN_142936bcc(DAT_142bfdcc0);
}
}   // namespace f4m_142aeddd0

// 1.10.163: 0x142aedde0
namespace f4m_142aedde0 {
void DAT_142bfdcd0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aedde0()
{
    return FUN_142936bcc(DAT_142bfdcd0);
}
}   // namespace f4m_142aedde0

// 1.10.163: 0x142aeddf0
namespace f4m_142aeddf0 {
void DAT_142bfdce0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aeddf0()
{
    return FUN_142936bcc(DAT_142bfdce0);
}
}   // namespace f4m_142aeddf0
