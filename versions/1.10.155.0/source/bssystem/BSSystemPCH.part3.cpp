#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x142aee370
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142aede20 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142aede20()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142aede20

// @f4 0x142aee380
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142aede30 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142aede30()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142aede30

// @f4 0x142aee390
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142aede40 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142aede40()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142aede40

// @f4 0x142aee3a0
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142aede50 {
namespace std
{
class locale
{
public:
    class id
    {
    public:
        __declspec(dllimport) id(unsigned __int64 index);
    };
};
}

extern std::locale::id std_num_put_id;

// src: PDB 1.10.155 dynamic initializer for std::num_put<char, std::back_insert_iterator<std::string> >::id
void init_id()
{
    std_num_put_id.std::locale::id::id(0);
}
}   // namespace f4m_142aede50

// @f4 0x142aee3c0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142aede70 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142aede70

// @f4 0x142aee3e0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142aede90 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142aede90

// @f4 0x142aee400
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142aedeb0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142aedeb0

// @f4 0x142aee420
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142aeded0 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142aeded0

// @f4 0x142aee440
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aedef0 {
// Engine globals: a cached scale is recomputed from a live value and a fixed factor.
extern float DEG_1_f;   // live scale input
extern float DAT_142c494e8;   // fixed multiplier
extern float DEG_15_f;   // cached output

// RecomputeCachedScale — caches the product of a live engine float and a fixed factor.
// src: reasoned name (multiplies two engine globals and stores the cached result).
void RecomputeCachedScale() {
    DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aedef0

// @f4 0x142aee460
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aedf10 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142aedf10

// @f4 0x142aee480
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aedf30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aedf30

// @f4 0x142aee4a0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142aedf50 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142aedf50

// @f4 0x142aee4c0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142aedf70 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142aedf70

// @f4 0x142aee4e0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aedf90 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142aedf90

// @f4 0x142aee500
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142aedfb0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142aedfb0

// @f4 0x142aee520
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142aedfd0 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142aedfd0

// @f4 0x142aee540
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142aedff0 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142aedff0

// @f4 0x142aee560
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142aee010 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142aee010

// @f4 0x142aee580
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142aee030 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142aee030

// @f4 0x142bfdef0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfdf00 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdf00

// @f4 0x142bfdf00
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfdf10 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdf10

// @f4 0x142bfdf10
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfdf20 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfdf20
