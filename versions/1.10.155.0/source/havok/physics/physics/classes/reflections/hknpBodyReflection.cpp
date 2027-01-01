#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a580
// hknpBody::staticClass   hknpbodyreflection.cpp:135
namespace f4m_141a6a590 {
extern unsigned char hknpBodyClass_f[];

void* hknpBody_staticClass()
{
    return hknpBodyClass_f;
}
}   // namespace f4m_141a6a590

// @f4 0x141a6a590
// hknpBodyCinfo::staticClass   hknpbodyreflection.cpp:215
namespace f4m_141a6a5a0 {
extern unsigned char hknpBodyCinfoClass_f[];

void* hknpBodyCinfo_staticClass()
{
    return hknpBodyCinfoClass_f;
}
}   // namespace f4m_141a6a5a0

// @f4 0x141a6a5a0
// cleanupLoadedObjecthknpBody   hknpbodyreflection.cpp:142
namespace f4m_141a6a5b0 {
void cleanupLoadedObjecthknpBody_f()
{
}
}   // namespace f4m_141a6a5b0

// @f4 0x141a6a5b0
// finishLoadedObjecthknpBodyCinfo   hknpbodyreflection.cpp:222
namespace f4m_141a6a5c0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthknpBodyCinfo_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 0x20);
}
}   // namespace f4m_141a6a5c0

// @f4 0x141a6a5d0
// cleanupLoadedObjecthknpBodyCinfo   hknpbodyreflection.cpp:228
namespace f4m_141a6a5e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthknpBodyCinfo_f(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        HkRemoveReference(apArg1->m58);
    }
    apArg1->m58 = 0;
    hkStringPtr_dtor(&apArg1->m20);
}
}   // namespace f4m_141a6a5e0

// @f4 0x141a6a630
// hknpBodyCinfo::hknpBodyCinfo   hknpbody.h:280
namespace f4m_141a6a640 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkStringPtr_ctor(void*);

void* hknpBodyCinfo_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m20);
    return apArg1;
}
}   // namespace f4m_141a6a640

// @f4 0x142ae8360
// `dynamic initializer for 'hknpBody::Members''   hknpbodyreflection.cpp:92
namespace f4m_142ae8370 {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t DAT_14383e8e0;

void init_Members()
{
    DAT_14383e8e0 = hknpBodySpuFlagsEnumEnum;
}
}   // namespace f4m_142ae8370

// @f4 0x142ae8370
// `dynamic initializer for 'hknpBodyCinfoClass''   hknpbodyreflection.cpp:212
namespace f4m_142ae8380 {
extern unsigned char hknpBodyCinfo_Default[];
extern unsigned char hknpBodyCinfoClass_Members_f[];
extern unsigned char hknpBodyCinfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hknpBodyCinfoClass()
{
    hkClass_ctor(hknpBodyCinfoClass_f, "hknpBodyCinfo", 0, 96, 0, 0, 0, 0, hknpBodyCinfoClass_Members_f, 14, hknpBodyCinfo_Default, 0, 0, 2);
}
}   // namespace f4m_142ae8380

// @f4 0x142ae83e0
// `dynamic initializer for 'hknpBodyCinfoClass_Members''   hknpbodyreflection.cpp:173
namespace f4m_142ae83f0 {
extern uint64_t hknpBodySpuFlagsEnumEnum;
extern uint64_t DAT_14383eb90;

void init_hknpBodyCinfoClass_Members()
{
    DAT_14383eb90 = hknpBodySpuFlagsEnumEnum;
}
}   // namespace f4m_142ae83f0

// @f4 0x142ae83f0
// `dynamic initializer for 'hknpBodyClass''   hknpbodyreflection.cpp:132
namespace f4m_142ae8400 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpBodyClass_f;             // hknpBodyClass
extern const hkClassEnum hknpBodyEnums[]; // hknpBody enums
extern hkClassMember hknpBody_Members[];     // hknpBody members
extern const char hknpBody_Default[];        // hknpBody defaults

// src: STRING "hknpBody" (static construction of its reflection class)
void InitHknpBodyClass()
{
    hkClass_ctor(&hknpBodyClass_f, "hknpBody", 0, 0x90, 0, 0, hknpBodyEnums, 2, hknpBody_Members, 0x14, hknpBody_Default, 0,
                  0, 1);
}
}   // namespace f4m_142ae8400
