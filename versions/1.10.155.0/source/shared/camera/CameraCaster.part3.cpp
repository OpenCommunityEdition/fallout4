#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "havok_base.h"
#include <limits.h>

// @f4 0x1408246c0
// CameraCollisionRig::CalculateAdjustment   cameracaster.cpp:743
namespace f4m_1408246d0 {
extern uint64_t NiPoint2_ZERO;  // the current time stamp

// src: reasoned name. What the object hands back the stamp through.
struct StampScratch {
    uint64_t value;  // 00
};

class StampedThing;
const uint64_t* CameraCollisionRigImpl_CalculateAdjustment(StampedThing* thing, StampScratch* scratch);  // the thing's stamp

// src: reasoned name. A handle holding the thing (may be empty).
struct StampedThingHandle {
    StampedThing* thing;  // 00
};

// src: reasoned name. The held thing's stamp, or now when there is none.
uint64_t* CameraCollisionRig_CalculateAdjustment(StampedThingHandle* handle, uint64_t* stamp)
{
    StampedThing* thing = handle->thing;
    *stamp = NiPoint2_ZERO;
    if (thing) {
        StampScratch scratch;
        *stamp = *CameraCollisionRigImpl_CalculateAdjustment(thing, &scratch);
    }
    return stamp;
}
}   // namespace f4m_1408246d0
