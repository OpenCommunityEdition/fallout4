#include "f4_common.h"
#include <cstdint>

// @f4 0x141a9c9d0
// hkResource::getContents<hkReferencedObject>   hkresource.inl:16
namespace f4m_141a9c9e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};

extern Object* hkSingleton_s_instance;
void* hkClass_getName(void*);
void* hkReferencedObject_staticClass();

void hkResource_getContents(Object2* apArg1)
{
    void* result = hkSingleton_s_instance->vf4();
    Object3* value2 = apArg1->m0;
    void* result2 = hkReferencedObject_staticClass();
    void* result3 = hkClass_getName(result2);
    ((void (*)(void*, void*, void*))value2->m38)(apArg1, result3, result);
}
}   // namespace f4m_141a9c9e0
