#include "f4_common.h"
#include <thread>
#include <chrono>

// @f4 0x1425f0470
// ??$sleep_for@_JU?$ratio@$00$0DOI@@std@@@this_thread@std@@YAXAEBV?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@1@@Z
namespace f4m_1425f0480 {
// Sleeps the calling thread; emitted by the game's calls to sleep_for with a millisecond duration.
// src: reasoned name (imports _Thrd_sleep, Concurrency::wait and _Xtime_diff_to_millis2 match the VS2012 <thread> sleep_for template)
template void std::this_thread::sleep_for<__int64, std::milli>(const std::chrono::milliseconds& kDuration);
}   // namespace f4m_1425f0480
