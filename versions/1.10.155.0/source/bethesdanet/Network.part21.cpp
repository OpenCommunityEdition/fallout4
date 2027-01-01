#include "f4_common.h"
#include <chrono>

// @f4 0x1425ef730
// ??$_To_xtime@_JU?$ratio@$00$0DOI@@std@@@std@@YA?AUxtime@@AEBV?$duration@_JU?$ratio@$00$0DOI@@std@@@chrono@0@@Z
namespace f4m_1425ef740 {
// The Visual C++ 2012 standard library's conversion of a relative time in milliseconds to an absolute xtime, as used by
// std::this_thread::sleep_for and the timed waits.  src: Visual C++ 2012 <chrono> (std::_To_xtime)
template xtime std::_To_xtime<long long, std::milli>(const std::chrono::duration<long long, std::milli>& relativeTime);
}   // namespace f4m_1425ef740
