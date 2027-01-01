#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee6a0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aee6b0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aee6b0

// @f4 0x142aee6c0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aee6d0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aee6d0

// @f4 0x142aee6e0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aee6f0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aee6f0

// @f4 0x142aee700
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aee710 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aee710

// @f4 0x142aee720
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aee730 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aee730

// @f4 0x142aee740
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aee750 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aee750

// @f4 0x142aee760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aee770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aee770

// @f4 0x142aee780
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aee790 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aee790

// @f4 0x142aee7a0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aee7b0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aee7b0

// @f4 0x142aee7c0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aee7d0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aee7d0

// @f4 0x142aee7e0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aee7f0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aee7f0

// @f4 0x142aee800
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aee810 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aee810

// @f4 0x142aee820
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aee830 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aee830

// @f4 0x142aee840
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aee850 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aee850

// @f4 0x142aee860
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aee870 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aee870
