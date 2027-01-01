#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec840
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aec850 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aec850

// @f4 0x142aec860
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aec870 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aec870

// @f4 0x142aec880
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aec890 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aec890

// @f4 0x142aec8a0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aec8b0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aec8b0

// @f4 0x142aec8c0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aec8d0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aec8d0

// @f4 0x142aec8e0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aec8f0 {
// init_DEG_180: static initialiser: DEG_180_f = DEG_1_f * 180.

extern float DEG_180_f;
extern float DEG_1_f;

void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aec8f0

// @f4 0x142aec900
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aec910 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aec910

// @f4 0x142aec920
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aec930 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aec930

// @f4 0x142aec940
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aec950 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aec950

// @f4 0x142aec960
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aec970 {
extern float DEG_1_f;
extern float DEG_360_f;

// Static initializer: converts the turns setting into degrees.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aec970

// @f4 0x142aec980
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aec990 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aec990

// @f4 0x142aec9a0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aec9b0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aec9b0

// @f4 0x142aec9c0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aec9d0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aec9d0

// @f4 0x142aec9e0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aec9f0 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aec9f0

// @f4 0x142aeca00
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aeca10 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aeca10
