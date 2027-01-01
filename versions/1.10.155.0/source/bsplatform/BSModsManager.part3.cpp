#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <cstdint>
#include <cstddef>
#include <functional>
#include <memory>
#include "BSFixedString.h"
#include <chrono>
#include <new>
#include <cstring>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <utility>
#include <string.h>
#include <algorithm>
#include <type_traits>
#include <atomic>
#include <xutility>
#include <stdexcept>
#include <stdarg.h>
#include <string>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142b41450
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b41460 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b41460

// @f4 0x142b41470
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b41480 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b41480

// @f4 0x142b41490
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b414a0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b414a0

// @f4 0x142b414b0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b414c0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b414c0

// @f4 0x142b414d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b414e0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b414e0

// @f4 0x142b414f0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b41500 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b41500

// @f4 0x142b41510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b41520 {
extern "C" float DEG_TO_RAD;
extern "C" float DEG_1_f;

void init_DEG_1()
{
    float val = DEG_TO_RAD;
    DEG_1_f = val;
}
}   // namespace f4m_142b41520

// @f4 0x142b41530
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b41540 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b41540

// @f4 0x142b41550
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b41560 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142b41560

// @f4 0x142b41570
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b41580 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142b41580

// @f4 0x142b41590
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b415a0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b415a0

// @f4 0x142b415b0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b415c0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142b415c0

// @f4 0x142b415d0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b415e0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b415e0

// @f4 0x142b415f0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b41600 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b41600

// @f4 0x142b41610
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b41620 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142b41620
