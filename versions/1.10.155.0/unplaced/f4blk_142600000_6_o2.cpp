#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"


// 1.10.163: 0x142606200
namespace f4m_142606200 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142606200(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142606200

// 1.10.163: 0x142606210
namespace f4m_142606210 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_142606210(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_142606210
