#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142aece20
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142aece30 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aece30()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142aece30

// @f4 0x142aece30
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142aece40 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aece40()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142aece40

// @f4 0x142aece40
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142aece50 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aece50()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142aece50

// @f4 0x142aece70
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aece80 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aece80

// @f4 0x142aece90
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aecea0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aecea0

// @f4 0x142aeceb0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aecec0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aecec0

// @f4 0x142aeced0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aecee0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aecee0

// @f4 0x142aecef0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aecf00 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142aecf00

// @f4 0x142aecf10
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aecf20 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aecf20

// @f4 0x142aecf30
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aecf40 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aecf40

// @f4 0x142aecf50
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aecf60 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aecf60

// @f4 0x142aecf70
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aecf80 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aecf80

// @f4 0x142aecf90
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aecfa0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aecfa0

// @f4 0x142aecfb0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aecfc0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aecfc0

// @f4 0x142aecfd0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aecfe0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aecfe0

// @f4 0x142aecff0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aed000 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aed000

// @f4 0x142aed010
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aed020 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aed020

// @f4 0x142aed030
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aed040 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aed040

// @f4 0x142bfd3d0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfd3e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfd3e0

// @f4 0x142bfd3e0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfd3f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfd3f0

// @f4 0x142bfd3f0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfd400 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfd400
