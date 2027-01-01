#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8d50
// hkTraceStream::Title::staticClass   hktracestreamreflection.cpp:61
namespace f4m_141de8d60 {
extern unsigned char hkTraceStreamTitleClass_f[];

void* hkTraceStream_Title_staticClass()
{
    return hkTraceStreamTitleClass_f;
}
}   // namespace f4m_141de8d60

// @f4 0x141de8d60
// cleanupLoadedObjecthkTraceStreamTitle   hktracestreamreflection.cpp:68
namespace f4m_141de8d70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkTraceStreamTitle_f() {
}
}   // namespace f4m_141de8d70

// @f4 0x142b00c90
// `dynamic initializer for 'hkTraceStreamTitleClass''   hktracestreamreflection.cpp:58
namespace f4m_142b00ca0 {
extern unsigned char hkTraceStream_TitleClass_Members[];
extern unsigned char hkTraceStreamTitleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, uint32_t, int);

void init_hkTraceStreamTitleClass()
{
    hkClass_ctor(hkTraceStreamTitleClass_f, "hkTraceStreamTitle", 0, 32, 0, 0, 0, 0, hkTraceStream_TitleClass_Members, 1, 0, 0, 1, 0);
}
}   // namespace f4m_142b00ca0
