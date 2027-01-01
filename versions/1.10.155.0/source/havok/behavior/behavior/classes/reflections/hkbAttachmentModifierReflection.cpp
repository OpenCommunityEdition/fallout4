#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfb10
// hkbAttachmentModifier::staticClass   hkbattachmentmodifierreflection.cpp:195
namespace f4m_141ddfb20 {
extern unsigned char hkbAttachmentModifierClass_f[];

void* hkbAttachmentModifier_staticClass()
{
    return hkbAttachmentModifierClass_f;
}
}   // namespace f4m_141ddfb20

// @f4 0x141ddfb20
// finishLoadedObjecthkbAttachmentModifier   hkbattachmentmodifierreflection.cpp:202
namespace f4m_141ddfb30 {
void hkbAttachmentModifier_ctor(void* object);

void finishLoadedObjecthkbAttachmentModifier_f(void* object)
{
    if (object != 0)
        hkbAttachmentModifier_ctor(object);
}
}   // namespace f4m_141ddfb30

// @f4 0x141ddfb40
// cleanupLoadedObjecthkbAttachmentModifier   hkbattachmentmodifierreflection.cpp:208
namespace f4m_141ddfb50 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttachmentModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ddfb50

// @f4 0x141ddfb50
// getVtablehkbAttachmentModifier   hkbattachmentmodifierreflection.cpp:212
namespace f4m_141ddfb60 {
// src: PC_PDB_2019 0x141ddfb60

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAttachmentModifier
{
public:
    hkbAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehkbAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141ddfb60

// @f4 0x142af98e0
// `dynamic initializer for 'hkbAttachmentModifierClass''   hkbattachmentmodifierreflection.cpp:192
namespace f4m_142af98f0 {
// dynamic initializer for 'hkbAttachmentModifierClass'  // src: PDB 1.10.155

extern const char DAT_142ddbb08[];        // "hkbAttachmentModifier"
extern const unsigned char hkbAttachmentModifier_Members[];
extern const unsigned char hkbAttachmentModifier_Default[];
extern unsigned char hkbModifierClass_f[];
extern unsigned char hkbAttachmentModifierClass_f[];

// hkClass constructor, 14-argument form.
extern void* hkClass_ctor(void* object, const char* className,
                           const void* parentClass, int objectSize,
                           const void* implementedInterfaces,
                           int numImplementedInterfaces, const void* declaredEnums,
                           int numDeclaredEnums, const void* members,
                           int numMembers, const void* defaults,
                           const void* attributes, unsigned int flags,
                           unsigned int version);

void* init_hkbAttachmentModifierClass()
{
    return hkClass_ctor(
        hkbAttachmentModifierClass_f,   // object being constructed
        DAT_142ddbb08,   // class name
        hkbModifierClass_f,   // parent class (hkbModifierClass)
        208,             // object size in bytes
        nullptr,         // implemented interfaces
        0,               // number of implemented interfaces
        nullptr,         // declared enums
        0,               // number of declared enums
        hkbAttachmentModifier_Members,   // member descriptors
        12,              // member count
        hkbAttachmentModifier_Default,   // default object data
        nullptr,         // custom attributes
        0,               // flags
        1);              // version
}
}   // namespace f4m_142af98f0

// @f4 0x142af9950
// `dynamic initializer for 'hkbAttachmentModifierTypeInfo''   hkbattachmentmodifierreflection.cpp:234
namespace f4m_142af9960 {
extern const char* hkbAttachmentModifierTypeInfo_f;
extern const char* DAT_1465659e8;
extern void* DAT_1465659f0;
extern void* DAT_1465659f8;
extern void* DAT_146565a00;
extern unsigned __int64 DAT_146565a08;
void* getVtablehkbAttachmentModifier_f();
void finishLoadedObjecthkbAttachmentModifier_f(void* apObject);
void cleanupLoadedObjecthkbAttachmentModifier_f(void* apObject);

void init_hkbAttachmentModifierTypeInfo()
{
	void* pType = getVtablehkbAttachmentModifier_f();
	hkbAttachmentModifierTypeInfo_f = "hkbAttachmentModifier";
	DAT_1465659e8 = "!hkbAttachmentModifier";
	DAT_1465659f0 = finishLoadedObjecthkbAttachmentModifier_f;
	DAT_1465659f8 = cleanupLoadedObjecthkbAttachmentModifier_f;
	DAT_146565a00 = pType;
	DAT_146565a08 = 0xd0;
}
}   // namespace f4m_142af9960
