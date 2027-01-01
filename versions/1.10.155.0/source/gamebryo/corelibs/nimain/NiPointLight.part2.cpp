#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141ba8670
// NiPointLight::IsEqual   nipointlight.cpp:92
namespace f4m_141ba8680 {
// src: RTTI (.?AVNiPointLight@@); fields from this function, names from the modding community (Gamebryo)
class NiPointLight {
public:
    virtual ~NiPointLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    float constantAttenuation;   // 170
    float linearAttenuation;     // 174
    float quadraticAttenuation;  // 178
};

bool NiLight_IsEqual(NiPointLight* light, NiPointLight* other);  // NiLight::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiPointLight) and RTTI. Equal when the base light is equal
// and all three attenuation terms are the same.
bool IsEqual(NiPointLight* light, NiPointLight* other)
{
    if (!NiLight_IsEqual(light, other)) {
        return false;
    }
    if (light->constantAttenuation != other->constantAttenuation ||
        light->linearAttenuation != other->linearAttenuation ||
        light->quadraticAttenuation != other->quadraticAttenuation) {
        return false;
    }
    return true;
}
}   // namespace f4m_141ba8680

// @f4 0x142aeee30
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aeee40 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    ISQRT_ADDITIVE_CONSTANT_f = factor / sqrtf(divisor);
}
}   // namespace f4m_142aeee40

// @f4 0x142aeee50
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aeee60 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aeee60
