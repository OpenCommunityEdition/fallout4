#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <float.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"

// @f4 0x141e17e20
// bhkQuadOrientationController::operator delete   bhkquadorientationcontroller.h:26
namespace f4m_141e17e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkQuadOrientationController_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141e17e30
