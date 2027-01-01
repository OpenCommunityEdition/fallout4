#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x14077bed0
// PathingStreamMasterFileRead::GetType   pathingstreammasterfile.cpp:342
namespace f4m_14077bee0 {
extern int DAT_145a060e8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetType()
{
    if (DAT_145a060e8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a060e8, "PathingStreamMasterFileRead", 0, 0);
    }
    return DAT_145a060e8;
}
}   // namespace f4m_14077bee0

// @f4 0x14077c330
// MasterFilePathingStreamWriteToBuffer::GetType   pathingstreammasterfile.cpp:343
namespace f4m_14077c340 {
extern int DAT_145a0744c;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamWriteToBuffer_GetType()
{
    if (DAT_145a0744c == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a0744c, "MasterFilePathingStreamWriteToBuffer", 0, 0);
    }
    return DAT_145a0744c;
}
}   // namespace f4m_14077c340

// @f4 0x14077c6a0
// MasterFilePathingStreamGetSize::GetType   pathingstreammasterfile.cpp:344
namespace f4m_14077c6b0 {
extern int DAT_145a07450;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MasterFilePathingStreamGetSize_GetType()
{
    if (DAT_145a07450 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a07450, "MasterFilePathingStreamGetSize", 0, 0);
    }
    return DAT_145a07450;
}
}   // namespace f4m_14077c6b0
