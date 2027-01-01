#include "f4_common.h"
#include <math.h>

// @f4 0x142937e24
// _matherr   merr.c:37
namespace f4m_142937e34 {
// src: reasoned name (the default math error handler of the C runtime, passed to __setusermatherr at startup)
int __cdecl _matherr(struct _exception* errorInfo)
{
    return 0;     // the runtime reports the error itself
}
}   // namespace f4m_142937e34
