#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1416a38e0
// hkRotationf::setAxisAngle   hkrotationf.cpp:18
namespace f4m_1416a38f0 {
struct LocalBuffer_1416a38f0 {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle(LocalBuffer_1416a38f0* buffer);
void hkRotationf_set(void* object, LocalBuffer_1416a38f0* buffer);

void hkRotationf_setAxisAngle(void* object)
{
    LocalBuffer_1416a38f0 buffer;
    hkQuaternionf_setAxisAngle(&buffer);
    hkRotationf_set(object, &buffer);
}
}   // namespace f4m_1416a38f0

// @f4 0x1416a3910
// hkRotationf::setAxisAngle   hkrotationf.cpp:25
namespace f4m_1416a3920 {
struct LocalBuffer_1416a38f0;

struct LocalBuffer_1416a3920 {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle_2(LocalBuffer_1416a3920* buffer);
void hkRotationf_set(void*,LocalBuffer_1416a38f0*);

void hkRotationf_setAxisAngle_2(void* object)
{
    LocalBuffer_1416a3920 buffer;
    hkQuaternionf_setAxisAngle_2(&buffer);
    hkRotationf_set(object, (LocalBuffer_1416a38f0*)&buffer);
}
}   // namespace f4m_1416a3920

// @f4 0x1416a3a40
// hkRotationf::isOk   hkrotationf.cpp:68
namespace f4m_1416a3a50 {
uint8_t hkMatrix3f_isOk(void*);
uint8_t hkRotationf_isOrthonormal(void*, float);

bool hkRotationf_isOk(void* object)
{
    if (hkRotationf_isOrthonormal(object, 0.000011f) != 0) {
        if (hkMatrix3f_isOk(object) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1416a3a50
