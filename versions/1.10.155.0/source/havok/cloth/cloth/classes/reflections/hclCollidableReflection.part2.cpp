#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>

// @f4 0x141dfa2c0
// finishLoadedObjecthclCollidable   hclcollidablereflection.cpp:77
namespace f4m_141dfa2d0 {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor(uint64_t);

extern unsigned char DAT_142e45bb8[];

void finishLoadedObjecthclCollidable_f(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142e45bb8);
        hkStringPtr_ctor((arg1 + 16));
    }
}
}   // namespace f4m_141dfa2d0

// @f4 0x141dfa2f0
// cleanupLoadedObjecthclCollidable   hclcollidablereflection.cpp:83
namespace f4m_141dfa300 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCollidable_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dfa300

// @f4 0x141dfa300
// getVtablehclCollidable   hclcollidablereflection.cpp:87
namespace f4m_141dfa310 {
void hkStringPtr_ctor(void* object, int flags);

class hclCollidable
{
public:
    virtual void unknown000() {}
    uint8_t unknown008[8];
    uint8_t unknown010[0x80];

    hclCollidable()
    {
        hkStringPtr_ctor(unknown010, 0);
    }
};

uint64_t getVtablehclCollidable_f()
{
    hclCollidable collidable;
    return *(uint64_t*)&collidable;
}
}   // namespace f4m_141dfa310

// @f4 0x141dfa330
// hclCollidable::hclCollidable   hclcollidable.h:103
namespace f4m_141dfa340 {
extern void* DAT_142e45bb8[];
void hkStringPtr_ctor(void* apThis);

void** hclCollidable_ctor(void** apThis)
{
	*apThis = DAT_142e45bb8;
	hkStringPtr_ctor(apThis + 2);
	return apThis;
}
}   // namespace f4m_141dfa340

// @f4 0x142b0bf50
// `dynamic initializer for 'hclCollidableClass''   hclcollidablereflection.cpp:67
namespace f4m_142b0bf60 {
extern unsigned char hclCollidableClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hclCollidableClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclCollidableClass()
{
    hkClass_ctor(hclCollidableClass_f, "hclCollidable", hkReferencedObjectClass_f, 144, 0, 0, 0, 0, hclCollidableClass_Members, 8, 0, 0, 0, 3);
}
}   // namespace f4m_142b0bf60

// @f4 0x142b0bfc0
// `dynamic initializer for 'hclCollidableTypeInfo''   hclcollidablereflection.cpp:109
namespace f4m_142b0bfd0 {
extern const void* hclCollidableTypeInfo_f;
extern const void* DAT_1465717a8;
extern void (*DAT_1465717b0)();
extern void (*DAT_1465717b8)();
extern void* DAT_1465717c0;
extern unsigned __int64 DAT_1465717c8;
extern char DAT_142ddfdc0[];
extern char DAT_142e874f8[];
void* getVtablehclCollidable_f();
void finishLoadedObjecthclCollidable_f();
void cleanupLoadedObjecthclCollidable_f();

void init_hclCollidableTypeInfo()
{
	void* pResult = getVtablehclCollidable_f();
	hclCollidableTypeInfo_f = DAT_142ddfdc0;
	DAT_1465717a8 = DAT_142e874f8;
	DAT_1465717b0 = finishLoadedObjecthclCollidable_f;
	DAT_1465717b8 = cleanupLoadedObjecthclCollidable_f;
	DAT_1465717c0 = pResult;
	DAT_1465717c8 = 0x90;
}
}   // namespace f4m_142b0bfd0
