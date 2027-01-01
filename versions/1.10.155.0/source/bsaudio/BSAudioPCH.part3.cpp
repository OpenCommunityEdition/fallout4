#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aebb50
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aebb60 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aebb60

// @f4 0x142aebb70
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aebb80 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aebb80

// @f4 0x142aebb90
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aebba0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aebba0

// @f4 0x142aebbb0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aebbc0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aebbc0

// @f4 0x142aebbd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aebbe0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aebbe0

// @f4 0x142aebbf0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aebc00 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aebc00

// @f4 0x142aebc10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aebc20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aebc20

// @f4 0x142aebc30
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aebc40 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aebc40

// @f4 0x142aebc50
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aebc60 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aebc60

// @f4 0x142aebc70
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aebc80 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aebc80

// @f4 0x142aebc90
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aebca0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aebca0

// @f4 0x142aebcb0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aebcc0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aebcc0

// @f4 0x142aebcd0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aebce0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aebce0

// @f4 0x142aebcf0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aebd00 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aebd00

// @f4 0x142aebd10
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aebd20 {
extern float DEG_1_f;
extern float DEG_90_f;

void init_DEG_90() {
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aebd20
