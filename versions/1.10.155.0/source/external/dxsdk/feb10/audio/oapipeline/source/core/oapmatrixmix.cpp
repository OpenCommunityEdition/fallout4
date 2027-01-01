#include "f4_common.h"
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141b05820
// OAPIPELINE::ConvertFromInt32   oapmatrixmix.cpp:5190
namespace f4m_141b05830 {
extern const float DAT_142dcaa74;

float OAPIPELINE_ConvertFromInt32(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value)) * DAT_142dcaa74;
}
}   // namespace f4m_141b05830

// @f4 0x141b05830
// OAPIPELINE::ConvertFromInt24In32   oapmatrixmix.cpp:5185
namespace f4m_141b05840 {
extern const float DAT_142c4b18c;

float OAPIPELINE_ConvertFromInt24In32(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value >> 8)) * DAT_142c4b18c;
}
}   // namespace f4m_141b05840

// @f4 0x141b05850
// OAPIPELINE::ConvertFromInt20In32   oapmatrixmix.cpp:5180
namespace f4m_141b05860 {
extern const float DAT_142e0a4e4;

float OAPIPELINE_ConvertFromInt20In32(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value >> 12)) * DAT_142e0a4e4;
}
}   // namespace f4m_141b05860

// @f4 0x141b05870
// OAPIPELINE::ConvertFromInt24In24   oapmatrixmix.cpp:5174
namespace f4m_141b05880 {
// Sample reader of the integer matrix mix: packed 24 bit samples, scaled by 2^-23.
float OAPIPELINE_ConvertFromInt24In24(const void* sample)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(sample);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 8)) * 1.1920928955078125e-07f;
}
}   // namespace f4m_141b05880

// @f4 0x141b058a0
// OAPIPELINE::ConvertFromInt20In24   oapmatrixmix.cpp:5168
namespace f4m_141b058b0 {
// Sample reader of the integer matrix mix: 20 bit samples in packed 24 bits, scaled by 2^-19.
float OAPIPELINE_ConvertFromInt20In24(const void* sample)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(sample);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 12)) * 1.9073486328125e-06f;
}
}   // namespace f4m_141b058b0

// @f4 0x141b058d0
// OAPIPELINE::ConvertFromInt16   oapmatrixmix.cpp:5163
namespace f4m_141b058e0 {
// Sample reader of the integer matrix mix: 16 bit samples, scaled by 2^-15.
float OAPIPELINE_ConvertFromInt16(const void* sample)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const short*>(sample))) * 3.0517578125e-05f;
}
}   // namespace f4m_141b058e0

// @f4 0x141b058e0
// OAPIPELINE::ConvertFromInt8   oapmatrixmix.cpp:5159
namespace f4m_141b058f0 {
// Sample reader of the integer matrix mix: unsigned 8 bit samples, centred on 128 and scaled by 2^-7.
float OAPIPELINE_ConvertFromInt8(const void* sample)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return (_mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const unsigned char*>(sample))) - 128.0f) * 0.0078125f;
}
}   // namespace f4m_141b058f0
