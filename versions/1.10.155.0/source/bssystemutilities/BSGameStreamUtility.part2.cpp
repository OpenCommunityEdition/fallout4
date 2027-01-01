#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d7a0
// BSGameStreamUtility::doGetAllGameDataAvailable   bsgamestreamutility.cpp:120
namespace f4m_14292d7b0 {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual float unknown020();
};

struct Object : Interface
{
    uint8_t unknown008[1];
    uint8_t flag009;
};

extern float DAT_142c48d60;

uint8_t BSGameStreamUtility_doGetAllGameDataAvailable(Object* object)
{
    if (object->flag009 != 0)
        return 1;
    return object->unknown020() >= DAT_142c48d60;
}
}   // namespace f4m_14292d7b0
