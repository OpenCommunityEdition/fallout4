#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcb00
// `dynamic atexit destructor for 'hkThreadNumber''
namespace f4m_142bfcb10 {
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long);
extern unsigned long hkThreadNumber_f;

void destroy_hkThreadNumber()
{
    TlsFree(hkThreadNumber_f);
}
}   // namespace f4m_142bfcb10
