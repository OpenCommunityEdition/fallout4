#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af2860
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142af2870 {
void destroy_Generic_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142af2870()
{
    return atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142af2870

// @f4 0x142af2870
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142af2880 {
void destroy_Iostream_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142af2880()
{
    return atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142af2880

// @f4 0x142af2880
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142af2890 {
void destroy_System_object();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142af2890()
{
    return atexit_f(destroy_System_object);
}
}   // namespace f4m_142af2890

// @f4 0x142af2890
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xlocmon:232
namespace f4m_142af28a0 {
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned long long) throw();
            unsigned long long _Id;
        };
    };
}

extern std::locale::id std_num_put_id;
extern std::locale::id std_num_put_id_2;

// src: unknown
void init_id()
{
    new (&std_num_put_id) std::locale::id(0);
}

void init_id_2()
{
    new (&std_num_put_id_2) std::locale::id(0);
}
}   // namespace f4m_142af28a0

// @f4 0x142af28b0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142af28c0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142af28c0

// @f4 0x142af28d0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142af28e0 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142af28e0

// @f4 0x142af28f0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142af2900 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142af2900

// @f4 0x142af2910
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142af2920 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142af2920

// @f4 0x142af2930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142af2940 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142af2940

// @f4 0x142af2950
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142af2960 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142af2960

// @f4 0x142af2970
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142af2980 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142af2980

// @f4 0x142af2990
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142af29a0 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142af29a0

// @f4 0x142af29b0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142af29c0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142af29c0

// @f4 0x142af29d0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142af29e0 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142af29e0

// @f4 0x142af29f0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142af2a00 {
extern float DEG_1_f;  // src: PDB 1.10.155 (DEG_1)
extern float DEG_45_f;  // src: PDB 1.10.155 (DEG_45)

// dynamic initializer for 'DEG_45'  // src: PDB 1.10.155
void init_DEG_45() {
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142af2a00

// @f4 0x142af2a10
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142af2a20 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142af2a20

// @f4 0x142af2a30
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142af2a40 {
extern float DEG_60_f;
extern float DEG_1_f;

void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 6e+01f;
}
}   // namespace f4m_142af2a40

// @f4 0x142af2a50
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142af2a60 {
extern float DEG_75_f;
extern float DEG_1_f;

void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142af2a60

// @f4 0x142af2a70
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142af2a80 {
extern float DEG_90_f;
extern float DEG_1_f;

void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 9e+01f;
}
}   // namespace f4m_142af2a80

// @f4 0x142af2a90
// `dynamic initializer for 'NiParticleSDMObject''   niparticle.h:25
namespace f4m_142af2aa0 {
extern unsigned char NiParticleSDMObject_f[];
void NiParticleSDM_ctor(void*);

void init_NiParticleSDMObject()
{
    NiParticleSDM_ctor(NiParticleSDMObject_f);
}
}   // namespace f4m_142af2aa0

// @f4 0x142bfe280
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142bfe290 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object_2()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe290

// @f4 0x142bfe290
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142bfe2a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object_2()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe2a0

// @f4 0x142bfe2a0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142bfe2b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object_2()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142bfe2b0
