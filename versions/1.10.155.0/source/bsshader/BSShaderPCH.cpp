#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142b4f6a0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b4f6b0 {
void atexit_f(void (*)());
void destroy_Generic_object();

void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b4f6b0

// @f4 0x142b4f6b0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b4f6c0 {
void atexit_f(void* object);
extern char destroy_Iostream_object;

void init_Iostream_object()
{
    atexit_f(&destroy_Iostream_object);
}
}   // namespace f4m_142b4f6c0

// @f4 0x142b4f6c0
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b4f6d0 {
void atexit_f(void (*)());
void destroy_System_object();

void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b4f6d0

// @f4 0x142b4f6d0
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142b4f6e0 {
extern void *std_num_put_id;
extern void (*DAT_142c17798)(void *object, uint64_t index);

void init_id() { DAT_142c17798(&std_num_put_id, 0); }
}   // namespace f4m_142b4f6e0

// @f4 0x142b4f6f0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b4f700 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b4f700

// @f4 0x142b4f710
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b4f720 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b4f720

// @f4 0x142b4f730
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b4f740 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b4f740

// @f4 0x142b4f750
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b4f760 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b4f760

// @f4 0x142b4f770
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b4f780 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b4f780

// @f4 0x142b4f790
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b4f7a0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b4f7a0

// @f4 0x142b4f7b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b4f7c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b4f7c0

// @f4 0x142b4f7d0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b4f7e0 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b4f7e0

// @f4 0x142b4f7f0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b4f800 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b4f800

// @f4 0x142b4f810
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b4f820 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b4f820

// @f4 0x142b4f830
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b4f840 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b4f840

// @f4 0x142b4f850
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b4f860 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b4f860

// @f4 0x142b4f870
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b4f880 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b4f880

// @f4 0x142b4f890
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b4f8a0 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b4f8a0

// @f4 0x142b4f8b0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b4f8c0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b4f8c0

// @f4 0x142c0b6d0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0b6e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0b6e0

// @f4 0x142c0b6e0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0b6f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0b6f0

// @f4 0x142c0b6f0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0b700 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0b700
