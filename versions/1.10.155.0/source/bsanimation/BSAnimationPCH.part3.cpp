#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1530
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142ae1540 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142ae1540

// @f4 0x142ae1550
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142ae1560 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142ae1560

// @f4 0x142ae1570
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142ae1580 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142ae1580

// @f4 0x142ae1590
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142ae15a0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142ae15a0

// @f4 0x142ae15b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ae15c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ae15c0

// @f4 0x142ae15d0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142ae15e0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142ae15e0

// @f4 0x142ae15f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ae1600 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ae1600

// @f4 0x142ae1610
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142ae1620 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142ae1620

// @f4 0x142ae1630
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142ae1640 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142ae1640

// @f4 0x142ae1650
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ae1660 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142ae1660

// @f4 0x142ae1670
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142ae1680 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142ae1680

// @f4 0x142ae1690
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142ae16a0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142ae16a0

// @f4 0x142ae16b0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142ae16c0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142ae16c0

// @f4 0x142ae16d0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142ae16e0 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142ae16e0

// @f4 0x142ae16f0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ae1700 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142ae1700

// @f4 0x142ae1760
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ae1770 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ae1770

// @f4 0x142ae1780
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ae1790 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145b069b4;
extern float DAT_145b069b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145b069b4 = fBS2HkScaleSC_f;
	DAT_145b069b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ae1790

// @f4 0x142ae17b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ae17c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145b069a4;
extern float DAT_145b069a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145b069a4 = fHk2BSScaleSC;
	DAT_145b069a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ae17c0
