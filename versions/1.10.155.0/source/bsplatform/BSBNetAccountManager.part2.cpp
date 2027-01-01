#include "f4_common.h"
#include <cstdint>
#include <cstddef>
#include <functional>
#include <new>
#include "BSTArray_inst.h"
#include <memory>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <vector>
#include <type_traits>
#include <utility>
#include <windows.h>
#include <typeinfo>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <xutility>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142b428d0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b428e0 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b428e0

// @f4 0x142b428f0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b42900 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b42900

// @f4 0x142b42910
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b42920 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b42920

// @f4 0x142b42930
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b42940 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b42940

// @f4 0x142b42950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b42960 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b42960

// @f4 0x142b42970
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b42980 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b42980

// @f4 0x142b42990
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b429a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b429a0

// @f4 0x142b429b0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b429c0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b429c0

// @f4 0x142b429d0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b429e0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b429e0

// @f4 0x142b429f0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b42a00 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b42a00

// @f4 0x142b42a10
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b42a20 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b42a20

// @f4 0x142b42a30
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b42a40 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b42a40

// @f4 0x142b42a50
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b42a60 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b42a60

// @f4 0x142b42a70
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b42a80 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b42a80

// @f4 0x142b42a90
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b42aa0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b42aa0
