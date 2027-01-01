#include "f4_common.h"
#include <xlocale>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b382d0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b382e0 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b382e0()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b382e0

// @f4 0x142b382e0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b382f0 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b382f0()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b382f0

// @f4 0x142b382f0
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b38300 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b38300()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142b38300

// @f4 0x142b38300
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142b38310 {
extern std::locale::id std_num_put_id;
extern std::locale::id std_num_put_id_2;

// src: Imported std::locale::id constructor.
extern std::locale::id* (*const PTR_142c17798)(std::locale::id* facetId, size_t value);

void init_id()
{
    PTR_142c17798(&std_num_put_id, 0);
}

void init_id_2()
{
    PTR_142c17798(&std_num_put_id_2, 0);
}
}   // namespace f4m_142b38310

// @f4 0x142b38320
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b38330 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b38330

// @f4 0x142b38340
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b38350 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b38350

// @f4 0x142b38360
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b38370 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b38370

// @f4 0x142b38380
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b38390 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b38390

// @f4 0x142b383a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b383b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b383b0

// @f4 0x142b383c0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b383d0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b383d0

// @f4 0x142b383e0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b383f0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b383f0

// @f4 0x142b38400
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b38410 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b38410

// @f4 0x142b38420
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b38430 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b38430

// @f4 0x142b38440
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b38450 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b38450

// @f4 0x142b38460
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b38470 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b38470

// @f4 0x142b38480
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b38490 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b38490

// @f4 0x142b384a0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b384b0 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b384b0

// @f4 0x142b384c0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b384d0 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b384d0

// @f4 0x142b384e0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b384f0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b384f0

// @f4 0x142c01d30
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c01d40 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c01d40

// @f4 0x142c01d40
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c01d50 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c01d50

// @f4 0x142c01d50
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c01d60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c01d60
