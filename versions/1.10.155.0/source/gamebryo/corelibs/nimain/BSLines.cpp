#include <string.h>
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"

BSLines::BSLines() {
    ucType = 12;
    memset(&usLineCount, 0, 4);
}
