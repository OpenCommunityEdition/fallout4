#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142b505e0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b505f0 {
void atexit_f(void (*)());
void destroy_Generic_object();

void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b505f0

// @f4 0x142b505f0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b50600 {
void atexit_f(void* object);
extern char destroy_Iostream_object;

void init_Iostream_object()
{
    atexit_f(&destroy_Iostream_object);
}
}   // namespace f4m_142b50600

// @f4 0x142b50600
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b50610 {
void atexit_f(void* object);
extern char destroy_System_object;

void init_System_object()
{
    atexit_f(&destroy_System_object);
}
}   // namespace f4m_142b50610

// @f4 0x142b50610
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142b50620 {
// std::locale::id with dllimport constructor to force DLL import calls.
// src: PDB 1.10.155
namespace std {
    class locale {
    public:
        class id {
        public:
            __declspec(dllimport) __declspec(nothrow) id(unsigned __int64);
        };
    };
}

// Two adjacent facet id stamps built by the standard library's id constructor.
// Declared as unsigned char[] per DECLS.txt; the real type is std::locale::id.
extern unsigned char std_num_put_id[];
extern unsigned char std_num_put_id_2[];

// Dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id'
// src: PDB 1.10.155
void init_id()
{
    new (static_cast<void*>(std_num_put_id)) std::locale::id(0);
}
}   // namespace f4m_142b50620

// @f4 0x142b50630
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b50640 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b50640

// @f4 0x142b50650
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b50660 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b50660

// @f4 0x142b50670
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b50680 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b50680

// @f4 0x142b50690
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b506a0 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b506a0

// @f4 0x142b506b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b506c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b506c0

// @f4 0x142b506d0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b506e0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b506e0

// @f4 0x142b506f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b50700 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b50700

// @f4 0x142b50710
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b50720 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b50720

// @f4 0x142b50730
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b50740 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b50740

// @f4 0x142b50750
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b50760 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b50760

// @f4 0x142b50770
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b50780 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b50780

// @f4 0x142b50790
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b507a0 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b507a0

// @f4 0x142b507b0
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b507c0 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b507c0

// @f4 0x142b507d0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b507e0 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b507e0

// @f4 0x142b507f0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b50800 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b50800

// @f4 0x142c0bca0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0bcb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bcb0

// @f4 0x142c0bcb0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0bcc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bcc0

// @f4 0x142c0bcc0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0bcd0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bcd0
