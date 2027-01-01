#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>


// 1.10.163: 0x142b50320
namespace f4m_142b50320 {
extern __m128 DAT_1430a0900;
extern __m128 DAT_146733700;

// src: REASONED; Copies the static scalar value.
void FUN_142b50320() {
    DAT_146733700 = DAT_1430a0900;
}
}   // namespace f4m_142b50320

// 1.10.163: 0x142b50330
namespace f4m_142b50330 {
extern const __m128i DAT_1430a0b80;
extern __m128i DAT_146733720;

// Copies the 16-byte constant at 0x1430a0b80 into 0x146733720.
void FUN_142b50330()
{
    DAT_146733720 = DAT_1430a0b80;
}
}   // namespace f4m_142b50330

// 1.10.163: 0x142b50350
namespace f4m_142b50350 {
extern __m128 DAT_1430a0900;
extern __m128 DAT_146733710;

// src: REASONED; Copies the static scalar value.
void FUN_142b50350() {
    DAT_146733710 = DAT_1430a0900;
}
}   // namespace f4m_142b50350

// 1.10.163: 0x142b50360
namespace f4m_142b50360 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50360: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733730;

void FUN_142b50360()
{
    DAT_146733730 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, 0));
}
}   // namespace f4m_142b50360

// 1.10.163: 0x142b50370
namespace f4m_142b50370 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50370: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733760;

void FUN_142b50370()
{
    DAT_146733760 = _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, 0));
}
}   // namespace f4m_142b50370

// 1.10.163: 0x142b50380
namespace f4m_142b50380 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50380: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733750;

void FUN_142b50380()
{
    DAT_146733750 = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, 0));
}
}   // namespace f4m_142b50380

// 1.10.163: 0x142b50390
namespace f4m_142b50390 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50390: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733740;

void FUN_142b50390()
{
    DAT_146733740 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1));
}
}   // namespace f4m_142b50390

// 1.10.163: 0x142b503a0
namespace f4m_142b503a0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b503a0: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733780;

void FUN_142b503a0()
{
    DAT_146733780 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, -1));
}
}   // namespace f4m_142b503a0

// 1.10.163: 0x142b503b0
namespace f4m_142b503b0 {
extern __m128i DAT_142ea1ca0;
extern __m128 DAT_146733770;

void FUN_142b503b0() {
  __m128i value = _mm_load_si128(&DAT_142ea1ca0);
  _mm_store_ps(reinterpret_cast<float *>(&DAT_146733770),
               _mm_castsi128_ps(value));
}
}   // namespace f4m_142b503b0

// 1.10.163: 0x142b503c0
namespace f4m_142b503c0 {
extern __m128 DAT_1430a1b70;
extern __m128 DAT_146733810;

// src: REASONED; Copies the static scalar value.
void FUN_142b503c0() {
    DAT_146733810 = DAT_1430a1b70;
}
}   // namespace f4m_142b503c0

// 1.10.163: 0x142b503d0
namespace f4m_142b503d0 {
extern __m128 DAT_1430a1ba0;
extern __m128 DAT_1467337c0;

// src: REASONED; Copies the static scalar value.
void FUN_142b503d0() {
    DAT_1467337c0 = DAT_1430a1ba0;
}
}   // namespace f4m_142b503d0

// 1.10.163: 0x142b503e0
namespace f4m_142b503e0 {
extern __m128 DAT_1430a1bb0;
extern __m128 DAT_1467337d0;

// src: REASONED; Copies the static scalar value.
void FUN_142b503e0() {
    DAT_1467337d0 = DAT_1430a1bb0;
}
}   // namespace f4m_142b503e0

// 1.10.163: 0x142b503f0
namespace f4m_142b503f0 {
extern __m128 DAT_1430a1b80;
extern __m128 DAT_146733800;

// src: REASONED; Copies the static scalar value.
void FUN_142b503f0() {
    DAT_146733800 = DAT_1430a1b80;
}
}   // namespace f4m_142b503f0

// 1.10.163: 0x142b50400
namespace f4m_142b50400 {
extern __m128 DAT_142c66af0;
extern __m128 DAT_1467337f0;

// src: REASONED; Copies the static scalar value.
void FUN_142b50400() {
    DAT_1467337f0 = DAT_142c66af0;
}
}   // namespace f4m_142b50400

// 1.10.163: 0x142b50410
namespace f4m_142b50410 {
extern __m128 DAT_1430a1b90;
extern __m128 DAT_146733820;

// src: REASONED; Copies the static scalar value.
void FUN_142b50410() {
    DAT_146733820 = DAT_1430a1b90;
}
}   // namespace f4m_142b50410

// 1.10.163: 0x142b50420
namespace f4m_142b50420 {
// Static initializer: copies the 16-byte vector constant DAT_142d55230 into DAT_1467337e0.

extern const __m128 DAT_142d55230;
extern __m128 DAT_1467337e0;

void FUN_142b50420()
{
	DAT_1467337e0 = DAT_142d55230;
}
}   // namespace f4m_142b50420
