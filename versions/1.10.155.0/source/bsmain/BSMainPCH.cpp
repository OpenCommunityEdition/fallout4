#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142af5540
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142af5550 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af5550()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142af5550

// @f4 0x142af5550
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142af5560 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af5560()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142af5560

// @f4 0x142af5560
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142af5570 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af5570()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142af5570

// @f4 0x142af5590
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142af55a0 {
extern float DEG_10_f;
extern float DEG_1_f;

void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 1e+01f;
}
}   // namespace f4m_142af55a0

// @f4 0x142af55b0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142af55c0 {
extern float DEG_120_f;
extern float DEG_1_f;

void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 1.2e+02f;
}
}   // namespace f4m_142af55c0

// @f4 0x142af55d0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142af55e0 {
extern float DEG_135_f;
extern float DEG_1_f;

void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142af55e0

// @f4 0x142af55f0
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142af5600 {
extern float DEG_150_f;
extern float DEG_1_f;

void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 1.5e+02f;
}
}   // namespace f4m_142af5600

// @f4 0x142af5610
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142af5620 {
extern float DEG_15_f;
extern float DEG_1_f;

void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142af5620

// @f4 0x142af5630
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142af5640 {
extern float DEG_180_f;
extern float DEG_1_f;

void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 1.8e+02f;
}
}   // namespace f4m_142af5640

// @f4 0x142af5650
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142af5660 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142af5660

// @f4 0x142af5670
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142af5680 {
extern float DEG_270_f;
extern float DEG_1_f;

void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 2.7e+02f;
}
}   // namespace f4m_142af5680

// @f4 0x142af5690
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142af56a0 {
extern float DEG_30_f;
extern float DEG_1_f;

void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 3e+01f;
}
}   // namespace f4m_142af56a0

// @f4 0x142af56b0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142af56c0 {
extern float DEG_360_f;
extern float DEG_1_f;

void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 3.6e+02f;
}
}   // namespace f4m_142af56c0

// @f4 0x142af56d0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142af56e0 {
extern float DEG_45_f;
extern float DEG_1_f;

void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142af56e0

// @f4 0x142af56f0
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142af5700 {
extern float DEG_5_f;
extern float DEG_1_f;

void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142af5700

// @f4 0x142af5710
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142af5720 {
extern float DEG_60_f;
extern float DEG_1_f;

void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 6e+01f;
}
}   // namespace f4m_142af5720

// @f4 0x142af5730
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142af5740 {
extern float DEG_75_f;
extern float DEG_1_f;

void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142af5740

// @f4 0x142af5750
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142af5760 {
extern float DEG_90_f;
extern float DEG_1_f;

void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 9e+01f;
}
}   // namespace f4m_142af5760

// @f4 0x142bfebe0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfebf0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfebf0

// @f4 0x142bfebf0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfec00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfec00

// @f4 0x142bfec00
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfec10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfec10
