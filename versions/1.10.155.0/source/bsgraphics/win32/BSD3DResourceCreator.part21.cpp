#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7270
// `anonymous namespace'::`dynamic initializer for 'pDeviceProxy''   bsd3dresourcecreator.cpp:67
namespace f4m_142af7280 {
void destroy_pDeviceProxy();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pDeviceProxy()
{
    atexit_f(destroy_pDeviceProxy);
}
}   // namespace f4m_142af7280
