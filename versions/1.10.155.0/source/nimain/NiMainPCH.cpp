#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142aef6e0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142aef6f0 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aef6f0()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142aef6f0

// @f4 0x142aef6f0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142aef700 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aef700()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142aef700

// @f4 0x142aef700
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142aef710 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aef710()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142aef710

// @f4 0x142aef730
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aef740 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aef740

// @f4 0x142aef750
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aef760 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aef760

// @f4 0x142aef770
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aef780 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aef780

// @f4 0x142aef790
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aef7a0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aef7a0

// @f4 0x142aef7b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aef7c0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aef7c0

// @f4 0x142aef7d0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aef7e0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aef7e0

// @f4 0x142aef7f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aef800 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aef800

// @f4 0x142aef810
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aef820 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aef820

// @f4 0x142aef830
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aef840 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aef840

// @f4 0x142aef850
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aef860 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aef860

// @f4 0x142aef870
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aef880 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aef880

// @f4 0x142aef890
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aef8a0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aef8a0

// @f4 0x142aef8b0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aef8c0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aef8c0

// @f4 0x142aef8d0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aef8e0 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aef8e0

// @f4 0x142aef8f0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aef900 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aef900

// @f4 0x142bfe090
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfe0a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe0a0

// @f4 0x142bfe0a0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfe0b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe0b0

// @f4 0x142bfe0b0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfe0c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe0c0
