#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af8f60
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142af8f70 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af8f70()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142af8f70

// @f4 0x142af8f70
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142af8f80 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af8f80()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142af8f80

// @f4 0x142af8f80
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142af8f90 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af8f90()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142af8f90

// @f4 0x142af8fb0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142af8fc0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142af8fc0

// @f4 0x142af8fd0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142af8fe0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142af8fe0

// @f4 0x142af8ff0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142af9000 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142af9000

// @f4 0x142af9010
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142af9020 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142af9020

// @f4 0x142af9030
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142af9040 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142af9040

// @f4 0x142af9050
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142af9060 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142af9060

// @f4 0x142af9070
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142af9080 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142af9080

// @f4 0x142af9090
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142af90a0 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142af90a0

// @f4 0x142af90b0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142af90c0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142af90c0

// @f4 0x142af90d0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142af90e0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142af90e0

// @f4 0x142af90f0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142af9100 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142af9100

// @f4 0x142af9110
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142af9120 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142af9120

// @f4 0x142af9130
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142af9140 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142af9140

// @f4 0x142af9150
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142af9160 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142af9160

// @f4 0x142af9170
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142af9180 {
extern float DEG_1_f;
extern const float DAT_142c4cd98;
extern float DEG_90_f;

// src: reasoned name; dynamic initializer computing a scaled global from another global.
void InitScaledGlobal()
{
    DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142af9180

// @f4 0x142af91e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af91f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af91f0

// @f4 0x142af9200
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af9210 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146565554;
extern float DAT_146565558;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146565554 = fBS2HkScaleSC_f;
	DAT_146565558 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af9210

// @f4 0x142af9230
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142af9240 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_146565544;
extern float DAT_146565548;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_146565544 = fHk2BSScaleSC;
	DAT_146565548 = fHk2BSScaleSC;
}
}   // namespace f4m_142af9240

// @f4 0x142c008b0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c008c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c008c0

// @f4 0x142c008c0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c008d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c008d0

// @f4 0x142c008d0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c008e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c008e0
