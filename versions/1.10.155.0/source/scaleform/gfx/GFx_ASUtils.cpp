#include "scaleform/gfx/gfx_asutils.local.h"

namespace Scaleform { namespace GFx { namespace ASUtils { namespace AS3 {

void Formatter::WriteHexNibble(unsigned char aucValue) {
    if (aucValue < 10)
        *pBuf = aucValue + 48;
    else
        *pBuf = aucValue + 55;
    ++pBuf;
}

}}}}  // namespace Scaleform::GFx::ASUtils::AS3
