#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13b30
// finishLoadedObjecthkaReferencePoseAnimation   hkareferenceposeanimationreflection.cpp:69
namespace f4m_141e13b40 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de42f8;

void finishLoadedObjecthkaReferencePoseAnimation_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de42f8;
    }
}
}   // namespace f4m_141e13b40

// @f4 0x141e13b50
// cleanupLoadedObjecthkaReferencePoseAnimation   hkareferenceposeanimationreflection.cpp:75
namespace f4m_141e13b60 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaReferencePoseAnimation_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e13b60

// @f4 0x141e13b60
// getVtablehkaReferencePoseAnimation   hkareferenceposeanimationreflection.cpp:79
namespace f4m_141e13b70 {
extern unsigned char DAT_142de42f8[];

void* getVtablehkaReferencePoseAnimation_f()
{
    return DAT_142de42f8;
}
}   // namespace f4m_141e13b70

// @f4 0x141e13b70
// hkaReferencePoseAnimation::hkaReferencePoseAnimation   hkareferenceposeanimation.h:89
namespace f4m_141e13b80 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de42f8[];

Object* hkaReferencePoseAnimation_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de42f8;
    return apArg1;
}
}   // namespace f4m_141e13b80

// @f4 0x141e13b80
// hkaReferencePoseAnimation::operator new   hkareferenceposeanimation.h:20
namespace f4m_141e13b90 {
// src: PC_PDB_2019 0x141e13b90
class hkaReferencePoseAnimation {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaReferencePoseAnimation::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e13b90

// @f4 0x142b145f0
// `dynamic initializer for 'hkaReferencePoseAnimationClass''   hkareferenceposeanimationreflection.cpp:59
namespace f4m_142b14600 {
extern unsigned char hkaReferencePoseAnimation_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaReferencePoseAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaReferencePoseAnimationClass()
{
    hkClass_ctor(hkaReferencePoseAnimationClass_f, "hkaReferencePoseAnimation", hkaAnimationClass, 64, 0, 0, 0, 0, hkaReferencePoseAnimation_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b14600

// @f4 0x142b14660
// `dynamic initializer for 'hkaReferencePoseAnimationTypeInfo''   hkareferenceposeanimationreflection.cpp:101
namespace f4m_142b14670 {
extern const char* hkaReferencePoseAnimationTypeInfo_f;
extern const char* DAT_1465771f8;
extern void* DAT_146577200;
extern void* DAT_146577208;
extern void* DAT_146577210;
extern unsigned __int64 DAT_146577218;
void* getVtablehkaReferencePoseAnimation_f();
void finishLoadedObjecthkaReferencePoseAnimation_f(void* apObject);
void cleanupLoadedObjecthkaReferencePoseAnimation_f(void* apObject);

void init_hkaReferencePoseAnimationTypeInfo()
{
	void* pType = getVtablehkaReferencePoseAnimation_f();
	hkaReferencePoseAnimationTypeInfo_f = "hkaReferencePoseAnimation";
	DAT_1465771f8 = "!hkaReferencePoseAnimation";
	DAT_146577200 = finishLoadedObjecthkaReferencePoseAnimation_f;
	DAT_146577208 = cleanupLoadedObjecthkaReferencePoseAnimation_f;
	DAT_146577210 = pType;
	DAT_146577218 = 0x40;
}
}   // namespace f4m_142b14670
