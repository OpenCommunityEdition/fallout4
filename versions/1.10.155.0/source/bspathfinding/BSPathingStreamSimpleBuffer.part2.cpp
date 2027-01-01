#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1424f9350
// BSPathingStreamSimpleBufferRead::GetType   bspathingstreamsimplebuffer.cpp:58
namespace f4m_1424f9360 {
extern int DAT_1465947b4;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetType()
{
    if (DAT_1465947b4 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9360

// @f4 0x1424f9680
// BSPathingStreamSimpleBufferWrite::GetType   bspathingstreamsimplebuffer.cpp:257
namespace f4m_1424f9690 {
extern int DAT_1465947b8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetType()
{
    if (DAT_1465947b8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9690

// @f4 0x1424f9ca0
// BSPathingStreamSimpleBufferRead::GetClassType   bspathingstreamsimplebuffer.h:61
namespace f4m_1424f9cb0 {
extern int DAT_1465947b4;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferRead_GetClassType()
{
    if (DAT_1465947b4 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b4, "BSPathingStreamSimpleBufferRead", 0, 0);
    }
    return DAT_1465947b4;
}
}   // namespace f4m_1424f9cb0

// @f4 0x1424f9ce0
// BSPathingStreamSimpleBufferWrite::GetClassType   bspathingstreamsimplebuffer.h:134
namespace f4m_1424f9cf0 {
extern int DAT_1465947b8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BSPathingStreamSimpleBufferWrite_GetClassType()
{
    if (DAT_1465947b8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1465947b8, "BSPathingStreamSimpleBufferWrite", 0, 0);
    }
    return DAT_1465947b8;
}
}   // namespace f4m_1424f9cf0
