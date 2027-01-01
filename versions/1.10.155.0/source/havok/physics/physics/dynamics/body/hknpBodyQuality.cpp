#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418eecf0
// hknpBodyQuality::hknpBodyQuality   hknpbodyquality.cpp:14
namespace f4m_1418eed00 {
// src: PC_PDB_2019 0x1418eed00  hknpBodyQuality::hknpBodyQuality()
struct hknpBodyQuality_ctor
{
    hknpBodyQuality_ctor();
};

hknpBodyQuality_ctor::hknpBodyQuality_ctor()
{
}
}   // namespace f4m_1418eed00

// @f4 0x1418eed00
// hknpBodyQuality::initialize   hknpbodyquality.cpp:19
namespace f4m_1418eed10 {
extern "C" void hkString_memSet(void* self, int flags, int size);

// src: PC_PDB_2019 0x1418eed10
class hknpBodyQuality {
public:
    void initialize(float unitScale);

private:
    int m_priority;
    uint32_t m_supportedFlags;
    uint32_t m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

void hknpBodyQuality::initialize(float unitScale)
{
    hkString_memSet(this, 0, 0x10);
    m_supportedFlags = 0xffffffff;
    m_contactCachingRelativeMovementThreshold = 0.1f;
}
}   // namespace f4m_1418eed10
