#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1429bd180
// NVFlex::`dynamic initializer for 'default_collisionDistance''   defaults.h:22
namespace f4m_1429bd190 {
extern float default_radius_f;
extern float DAT_142c4b1a0;
extern float default_collisionDistance_f;

void NVFlex_init_default_collisionDistance()
{
	default_collisionDistance_f = DAT_142c4b1a0 * default_radius_f;
}
}   // namespace f4m_1429bd190

// @f4 0x1429bd1a0
// NVFlex::`dynamic initializer for 'default_gravity''   defaults.h:37
namespace f4m_1429bd1b0 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c20;
extern float default_gravity_f;

void NVFlex_init_default_gravity()
{
	default_gravity_f = DAT_142c66c20 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1b0

// @f4 0x1429bd1c0
// NVFlex::`dynamic initializer for 'default_maxSpeed''   defaults.h:28
namespace f4m_1429bd1d0 {
extern float fHk2BSScaleSC;
extern float DAT_142c66c1c;
extern float default_maxSpeed_f;

void NVFlex_init_default_maxSpeed()
{
	default_maxSpeed_f = DAT_142c66c1c * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1d0

// @f4 0x1429bd1e0
// NVFlex::`dynamic initializer for 'default_radius''   defaults.h:20
namespace f4m_1429bd1f0 {
extern float fHk2BSScaleSC;
extern float DAT_142c54428;
extern float default_radius_f;

void NVFlex_init_default_radius()
{
	default_radius_f = DAT_142c54428 * fHk2BSScaleSC;
}
}   // namespace f4m_1429bd1f0

// @f4 0x1429bd200
// NVFlex::`dynamic initializer for 'default_sleepThreshold''   defaults.h:32
namespace f4m_1429bd210 {
extern float default_radius_f;
extern float DAT_142c56178;
extern float default_sleepThreshold_f;

void NVFlex_init_default_sleepThreshold()
{
	default_sleepThreshold_f = DAT_142c56178 * default_radius_f;
}
}   // namespace f4m_1429bd210

// @f4 0x1429bd220
// NVFlex::`dynamic initializer for 'default_solidRestDistance''   defaults.h:33
namespace f4m_1429bd230 {
extern float default_radius_f;
extern float default_solidRestDistance_f;

void NVFlex_init_default_solidRestDistance()
{
    default_solidRestDistance_f = default_radius_f;
}
}   // namespace f4m_1429bd230
