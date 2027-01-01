#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7020
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142af7030 {
extern float DEG_10_f;
extern float DEG_1_f;

void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 1e+01f;
}
}   // namespace f4m_142af7030

// @f4 0x142af7040
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142af7050 {
extern float DEG_120_f;
extern float DEG_1_f;

void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 1.2e+02f;
}
}   // namespace f4m_142af7050

// @f4 0x142af7060
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142af7070 {
extern float DEG_135_f;
extern float DEG_1_f;

void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142af7070

// @f4 0x142af7080
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142af7090 {
extern float DEG_150_f;
extern float DEG_1_f;

void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 1.5e+02f;
}
}   // namespace f4m_142af7090

// @f4 0x142af70a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142af70b0 {
extern float DEG_15_f;
extern float DEG_1_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142af70b0

// @f4 0x142af70c0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142af70d0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

// Scales the stored value by the constant factor.
void init_DEG_180()
{
    DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142af70d0

// @f4 0x142af70e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142af70f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142af70f0

// @f4 0x142af7100
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142af7110 {
extern float DEG_270_f;
extern float DEG_1_f;

void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 2.7e+02f;
}
}   // namespace f4m_142af7110

// @f4 0x142af7120
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142af7130 {
extern float DEG_30_f;
extern float DEG_1_f;

void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 3e+01f;
}
}   // namespace f4m_142af7130

// @f4 0x142af7140
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142af7150 {
extern float DEG_360_f;
extern float DEG_1_f;

void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 3.6e+02f;
}
}   // namespace f4m_142af7150

// @f4 0x142af7160
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142af7170 {
extern float DEG_45_f;
extern float DEG_1_f;

void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142af7170

// @f4 0x142af7180
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142af7190 {
extern float DEG_5_f;
extern float DEG_1_f;

void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142af7190

// @f4 0x142af71a0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142af71b0 {
extern float DEG_60_f;
extern float DEG_1_f;

void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 6e+01f;
}
}   // namespace f4m_142af71b0

// @f4 0x142af71c0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142af71d0 {
extern float DEG_75_f;
extern float DEG_1_f;

void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142af71d0

// @f4 0x142af71e0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142af71f0 {
extern float DEG_90_f;
extern float DEG_1_f;

void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 9e+01f;
}
}   // namespace f4m_142af71f0
