#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af0450
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142af0460 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af0460()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142af0460

// @f4 0x142af0460
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142af0470 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af0470()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142af0470

// @f4 0x142af0470
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142af0480 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af0480()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142af0480

// @f4 0x142af04a0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142af04b0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142af04b0

// @f4 0x142af04c0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142af04d0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142af04d0

// @f4 0x142af04e0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142af04f0 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142af04f0

// @f4 0x142af0500
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142af0510 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142af0510

// @f4 0x142af0520
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142af0530 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142af0530

// @f4 0x142af0540
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142af0550 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142af0550

// @f4 0x142af0560
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142af0570 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142af0570

// @f4 0x142af0580
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142af0590 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142af0590

// @f4 0x142af05a0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142af05b0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142af05b0

// @f4 0x142af05c0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142af05d0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142af05d0

// @f4 0x142af05e0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142af05f0 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142af05f0

// @f4 0x142af0600
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142af0610 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142af0610

// @f4 0x142af0620
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142af0630 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142af0630

// @f4 0x142af0640
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142af0650 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142af0650

// @f4 0x142af0660
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142af0670 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142af0670

// @f4 0x142af06d0
// `dynamic initializer for 'NiCollisionSDMObject''   nicollision.h:51
namespace f4m_142af06e0 {
extern unsigned char NiCollisionSDMObject_f[];
void NiCollisionSDM_ctor(void*);

void init_NiCollisionSDMObject()
{
    NiCollisionSDM_ctor(NiCollisionSDMObject_f);
}
}   // namespace f4m_142af06e0

// @f4 0x142bfe160
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfe170 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe170

// @f4 0x142bfe170
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfe180 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe180

// @f4 0x142bfe180
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfe190 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe190
