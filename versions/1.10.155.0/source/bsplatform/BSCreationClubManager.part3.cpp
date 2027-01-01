#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include <functional>
#include <vector>
#include <new>
#include <xutility>
#include <atomic>
#include <cstring>
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "MemoryManager.h"
#include <xmemory>
#include <utility>
#include <memory>
#include "Setting.h"

// @f4 0x142b42d20
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b42d30 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b42d30

// @f4 0x142b42d40
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b42d50 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b42d50

// @f4 0x142b42d60
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b42d70 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b42d70

// @f4 0x142b42d80
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b42d90 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b42d90

// @f4 0x142b42da0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b42db0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b42db0

// @f4 0x142b42dc0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b42dd0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b42dd0

// @f4 0x142b42de0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b42df0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b42df0

// @f4 0x142b42e00
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b42e10 {
extern float DEG_1_f;
extern float DEG_270_f;

// Dynamic initializer: derives the scaled value from its base (times 270).
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b42e10

// @f4 0x142b42e20
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b42e30 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b42e30

// @f4 0x142b42e40
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b42e50 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b42e50

// @f4 0x142b42e60
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b42e70 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b42e70

// @f4 0x142b42e80
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b42e90 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b42e90

// @f4 0x142b42ea0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b42eb0 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b42eb0

// @f4 0x142b42ec0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b42ed0 {
// dynamic initializer for 'DEG_75' // src: PDB 1.10.155
extern float DEG_1_f;
extern float DEG_75_f;

void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b42ed0

// @f4 0x142b42ee0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b42ef0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b42ef0
