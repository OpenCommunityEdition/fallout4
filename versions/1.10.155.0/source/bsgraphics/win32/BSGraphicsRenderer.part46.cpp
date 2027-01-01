#include "f4_common.h"
#include <comdef.h>

// @f4 0x141d1f2e0
// _com_error::ErrorMessage   comdef.h:371
namespace f4m_141d1f2f0 {
// src: PC_PDB_2019 0x141d1f2f0, compiler COM support header
const char* (_com_error::*errorMessageAccessor)() const = &_com_error::ErrorMessage;
}   // namespace f4m_141d1f2f0
