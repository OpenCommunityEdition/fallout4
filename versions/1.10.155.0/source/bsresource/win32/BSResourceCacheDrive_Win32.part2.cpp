#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8f5f0
// BSResource::CacheDrive::Task::InfoEqual   bsresourcecachedrive_win32.cpp:34
namespace f4m_141b8f600 {
namespace BSResource
{
struct Info
{
    uint8_t ModifyTime[8];
    uint8_t CreateTime[8];
    uint64_t uiFileSize;
};

namespace CacheDrive
{
class Task
{
public:
    static bool InfoEqual(const Info& arLhs, const Info& arRhs);
};
}
}

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const void* lpFileTime, void* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const void* lpFileTime, void* lpSystemTime);

struct CacheDriveLocalSystemTime
{
    uint16_t wYear;
    uint16_t wMonth;
    uint16_t wDayOfWeek;
    uint16_t wDay;
    uint16_t wHour;
    uint16_t wMinute;
    uint16_t wSecond;
    uint16_t wMilliseconds;
};

// src: PC_PDB_2019 0x141b8f600
bool BSResource::CacheDrive::Task::InfoEqual(const BSResource::Info& arLhs, const BSResource::Info& arRhs)
{
    const BSResource::Info* rhs = &arRhs;
    uint8_t localTime[8];
    CacheDriveLocalSystemTime lhsTime;
    CacheDriveLocalSystemTime rhsTime;

    FileTimeToLocalFileTime(&arLhs.ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &lhsTime);
    FileTimeToLocalFileTime(&rhs->ModifyTime, localTime);
    FileTimeToSystemTime(localTime, &rhsTime);

    if (lhsTime.wYear == rhsTime.wYear &&
        lhsTime.wMonth == rhsTime.wMonth &&
        lhsTime.wDay == rhsTime.wDay &&
        lhsTime.wHour == rhsTime.wHour &&
        lhsTime.wMinute == rhsTime.wMinute)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141b8f600
