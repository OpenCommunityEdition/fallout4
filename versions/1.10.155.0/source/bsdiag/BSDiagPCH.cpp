#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b511c0
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b511d0 {
void destroy_Generic_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b511d0

// @f4 0x142b511d0
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b511e0 {
void destroy_Iostream_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Iostream_object()
{
    atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b511e0

// @f4 0x142b511e0
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b511f0 {
void destroy_System_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b511f0

// @f4 0x142b51210
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b51220 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b51220

// @f4 0x142b51230
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b51240 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b51240

// @f4 0x142b51250
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b51260 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b51260

// @f4 0x142b51270
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b51280 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b51280

// @f4 0x142b51290
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b512a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b512a0

// @f4 0x142b512b0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b512c0 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b512c0

// @f4 0x142b512d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b512e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b512e0

// @f4 0x142b512f0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b51300 {
extern float DEG_1_f;
extern float DAT_142c97380;
extern float DEG_270_f;

void init_DEG_270()
{
	DEG_270_f = DAT_142c97380 * DEG_1_f;
}
}   // namespace f4m_142b51300

// @f4 0x142b51310
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b51320 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b51320

// @f4 0x142b51330
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b51340 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b51340

// @f4 0x142b51350
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b51360 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b51360

// @f4 0x142b51370
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b51380 {
extern float DEG_1_f;
extern float DAT_142c4b1b8;
extern float DEG_5_f;

void init_DEG_5()
{
	DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b51380

// @f4 0x142b51390
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b513a0 {
extern float DEG_1_f;
extern float DAT_142c4b1c0;
extern float DEG_60_f;

void init_DEG_60()
{
	DEG_60_f = DAT_142c4b1c0 * DEG_1_f;
}
}   // namespace f4m_142b513a0

// @f4 0x142b513b0
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b513c0 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b513c0

// @f4 0x142b513d0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b513e0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b513e0

// @f4 0x142c0bf50
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0bf60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bf60

// @f4 0x142c0bf60
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0bf70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bf70

// @f4 0x142c0bf70
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0bf80 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bf80
