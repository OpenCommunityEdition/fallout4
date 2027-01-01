#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141b8ce60
// BSResource::Archive2::ReaderStream::CreatePlatformContext   bsresourcearchive_win32.cpp:39
namespace f4m_141b8ce70 {
uint32_t Archive2_ReaderStream_CreatePlatformContext()
{
    return 8;
}
}   // namespace f4m_141b8ce70

// @f4 0x141b8ce70
// BSResource::Archive2::ReaderStream::PlatformRead   bsresourcearchive_win32.cpp:43
namespace f4m_141b8ce80 {
// src: REASONED clears the output field and returns the constant result.
uint32_t ClearQwordOutputAt0AndReturn8_141b8ce80(const void*, const void*, const void*, uint64_t* output) {
    output[0] = 0;
    return 0x8;
}
}   // namespace f4m_141b8ce80

// @f4 0x141b8ce90
// BSResource::Archive2::ReaderStream::PlatformSeek   bsresourcearchive_win32.cpp:48
namespace f4m_141b8cea0 {
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};



unsigned int Archive2_ReaderStream_PlatformSeek(void*, void*, Arg2* apArg2)
{
	apArg2->u0 = 0;
	return 8;
}
}   // namespace f4m_141b8cea0

// @f4 0x141b8ceb0
// BSResource::Archive2::ReaderStream::DestroyPlatformContext   bsresourcearchive_win32.cpp:54
namespace f4m_141b8cec0 {
// Does nothing (an empty override or callback).
void Archive2_ReaderStream_DestroyPlatformContext()
{
}
}   // namespace f4m_141b8cec0
