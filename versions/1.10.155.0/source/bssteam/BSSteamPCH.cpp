#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142adf440
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142adf450 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142adf450()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142adf450

// @f4 0x142adf450
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142adf460 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142adf460()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142adf460

// @f4 0x142adf460
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142adf470 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142adf470()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142adf470

// @f4 0x142adf470
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142adf480 {
// src: init_id (32 B, family cd1b24141a21b921, 15 members, zero variation).
// Two adjacent 16-byte thunks: each passes the address of a global object with a zero argument to the
// callback pointer at DAT_142c17798 and tail-jumps into it.

extern "C" char std_num_put_id;
extern "C" char std_num_put_id_2;
extern "C" void (*DAT_142c17798)(void*, int);

extern "C" void init_id()
{
    DAT_142c17798(&std_num_put_id, 0);
}

extern "C" void init_id_2()
{
    DAT_142c17798(&std_num_put_id_2, 0);
}
}   // namespace f4m_142adf480

// @f4 0x142adf490
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142adf4a0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Static initializer: derives one global from another, scaled by ten.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142adf4a0

// @f4 0x142adf4b0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142adf4c0 {
extern float DEG_1_f;
extern float DEG_120_f;

void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142adf4c0

// @f4 0x142adf4d0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142adf4e0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142adf4e0

// @f4 0x142adf4f0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142adf500 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142adf500

// @f4 0x142adf510
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adf520 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adf520

// @f4 0x142adf530
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142adf540 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142adf540

// @f4 0x142adf550
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adf560 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adf560

// @f4 0x142adf570
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142adf580 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142adf580

// @f4 0x142adf590
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142adf5a0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142adf5a0

// @f4 0x142adf5b0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142adf5c0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142adf5c0

// @f4 0x142adf5d0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142adf5e0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142adf5e0

// @f4 0x142adf5f0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142adf600 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142adf600

// @f4 0x142adf610
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142adf620 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142adf620

// @f4 0x142adf630
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142adf640 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142adf640

// @f4 0x142adf650
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142adf660 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142adf660

// @f4 0x142bfbe70
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfbe80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfbe80

// @f4 0x142bfbe80
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfbe90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfbe90

// @f4 0x142bfbe90
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfbea0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfbea0
