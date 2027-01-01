#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>
#include "hkPlanarPrelude.h"

// @f4 0x141af1130
// BSNullImplAudio::GetSystemName   bsnullimplaudio.cpp:38
namespace f4m_141af1140 {
extern char NullAudioName_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetSystemName() const
{
    return &NullAudioName_f;
}
}   // namespace f4m_141af1140

// @f4 0x141af1140
// BSNullImplAudio::GetNullImplSystemName   bsnullimplaudio.cpp:31
namespace f4m_141af1150 {
extern char NullAudioName_f;

class BGSProcedureRangeExecState
{
public:
    const void* BSNullImplAudio_GetNullImplSystemName() const;
};

const void* BGSProcedureRangeExecState::BSNullImplAudio_GetNullImplSystemName() const
{
    return &NullAudioName_f;
}
}   // namespace f4m_141af1150

// @f4 0x142aebd80
// `anonymous namespace'::`dynamic initializer for 'NullAudioName''   bsnullimplaudio.cpp:21
namespace f4m_142aebd90 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString NullAudioName_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void destroy_NullAudioName();

// Dynamic initializer: interns "NullAudio" into the global string and registers its release at exit.
void init_NullAudioName()
{
    BSFixedString_ctor(&NullAudioName_f, "NullAudio");
    atexit_f(destroy_NullAudioName);
}
}   // namespace f4m_142aebd90

// @f4 0x142bfcde0
// `anonymous namespace'::`dynamic atexit destructor for 'NullAudioName''
namespace f4m_142bfcdf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NullAudioName_f;
void BSFixedString_dtor(void *object);

void destroy_NullAudioName_2() { BSFixedString_dtor(&NullAudioName_f); }
}   // namespace f4m_142bfcdf0
