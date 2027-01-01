#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbf40
// `anonymous namespace'::`dynamic atexit destructor for 'registerProjectDBData''
namespace f4m_142bfbf50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerProjectDBData_f;

void destroy_registerProjectDBData()
{
    registerProjectDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfbf50

// @f4 0x142bfbf50
// `anonymous namespace'::`dynamic atexit destructor for 'registerhkxDBData''
namespace f4m_142bfbf60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142db9b48;
extern void* registerhkxDBData_f;

void destroy_registerhkxDBData()
{
    registerhkxDBData_f = &DAT_142db9b48;
}
}   // namespace f4m_142bfbf60
