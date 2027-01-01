#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142a67d10
// `dynamic initializer for 'BGSTerrainUtils::LandMutex''   bgsterrainutils.cpp:23
namespace f4m_142a67d20 {
extern unsigned char BGSTerrainUtils_LandMutex[];
extern unsigned char destroy_LandMutex[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_LandMutex()
{
    InitializeCriticalSection(&BGSTerrainUtils_LandMutex);
    atexit_f((void (*)())&destroy_LandMutex);
}
}   // namespace f4m_142a67d20

// @f4 0x142a67d70
// `anonymous namespace'::`dynamic initializer for 'ToggleRefExtraName''   bgsterrainutils.cpp:530
namespace f4m_142a67d80 {
struct BSFixedString;
extern BSFixedString DAT_145a545a0;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_ToggleRefExtraName();
int atexit_f(void (*function)());

// Builds the global "ToggleRefID" string and schedules its release.  src: STRING "ToggleRefID"
int init_ToggleRefExtraName()
{
    BSFixedString_ctor(&DAT_145a545a0, "ToggleRefID");
    return atexit_f(destroy_ToggleRefExtraName);
}
}   // namespace f4m_142a67d80

// @f4 0x142bbf1d0
// `dynamic atexit destructor for 'BGSTerrainUtils::LandMutex''
namespace f4m_142bbf1e0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BGSTerrainUtils_LandMutex;

void destroy_LandMutex_2()
{
    DeleteCriticalSection(&BGSTerrainUtils_LandMutex);
}
}   // namespace f4m_142bbf1e0

// @f4 0x142bbf210
// `anonymous namespace'::`dynamic atexit destructor for 'ToggleRefExtraName''
namespace f4m_142bbf220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a545a0;
void BSFixedString_dtor(void *object);

void destroy_ToggleRefExtraName() { BSFixedString_dtor(&DAT_145a545a0); }
}   // namespace f4m_142bbf220
