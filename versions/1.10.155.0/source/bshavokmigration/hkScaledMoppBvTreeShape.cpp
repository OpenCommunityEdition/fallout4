#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavokmigration/hkscaledmoppbvtreeshape.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/internal/collide/mopp/code/hkpmoppcode.h"

#undef BS_FILE
#define BS_FILE "hkScaledMoppBvTreeShape.cpp"

hkScaledMoppBvTreeShape::~hkScaledMoppBvTreeShape() {
    AutoMemContext memContext(MC_HAVOK_SYSTEM, true, BS_FILE, 21);
    if (pOriginalCode)
        pOriginalCode->removeReference();
}
