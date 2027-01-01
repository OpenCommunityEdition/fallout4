#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include <new>
#include <limits.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSFaceGenAnimationData.h"

// @f4 0x14010d7b0
// BSTaskThread::SetUpdateSleepEnabled   iomanager.h:108
namespace f4m_14010d7c0 {
// mov byte ptr [rip -> BSTaskThread_sDoUpdateSleep], cl. // src: reasoned name

extern "C" { extern unsigned char BSTaskThread_sDoUpdateSleep; }

void BSTaskThread_SetUpdateSleepEnabled(char v)
{
    BSTaskThread_sDoUpdateSleep = v;
}
}   // namespace f4m_14010d7c0

// @f4 0x14010d800
// BSPerformanceTimer::Start   bsperformancetimer.h:131
namespace f4m_14010d810 {
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Start()
{
}
}   // namespace f4m_14010d810

// @f4 0x14010d810
// BSPerformanceTimer::Stop   bsperformancetimer.h:132
namespace f4m_14010d820 {
// Does nothing (an empty override or callback).
void BSPerformanceTimer_Stop()
{
}
}   // namespace f4m_14010d820
