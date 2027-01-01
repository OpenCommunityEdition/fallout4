#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include <functional>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <bitset>

// @f4 0x1425e6730
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64)> >::operator=   bsasyncrequest.h:182
namespace f4m_1425e6740 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned int pad0[0x2];
    unsigned char m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    uint8_t m8;
    uint8_t pad9[0x1f];
    void* m28;
    unsigned char m30;
    uint8_t pad31[0x7];
    int m38;
    uint8_t pad3c[0x4];
    unsigned char m40;
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(bool);
};

void BSFixedString_op_assign(void*, void*);
void std_Func_class_Resetm(Object3*, void*);
void bnet_AsyncOperationProxy_op_assign(void*, void*);

Object2* BSPlatform_BSAsyncRequest_op_assign(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg1 != (void*)apArg2)
    {
        bnet_AsyncOperationProxy_op_assign(&apArg1->m8, &apArg2->m8);
        apArg1->m28 = apArg2->m28;
        BSFixedString_op_assign(&apArg1->m30, &apArg2->m30);
        apArg1->m38 = apArg2->m38;
        Object3* rhsCallback = (Object3*)&apArg2->m40;
        Object3* lhsCallback = (Object3*)&apArg1->m40;
        if ((void*)lhsCallback != (void*)rhsCallback)
        {
            if (lhsCallback->m18 != 0)
            {
                Object4* owner = lhsCallback->m18;
                owner->vf4(owner != (Object4*)lhsCallback);
                lhsCallback->m18 = 0;
            }
            std_Func_class_Resetm(lhsCallback, rhsCallback);
        }
    }
    return apArg1;
}
}   // namespace f4m_1425e6740

// @f4 0x1425e67d0
// BSPlatform::BSAsyncRequest<std::function<void __cdecl(enum BSPlatform::BNetResult,unsigned __int64,char const *)> >::operator=   bsasyncrequest.h:182
namespace f4m_1425e67e0 {
struct Callable_1425e67e0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Release(bool isInline);        // 0x20
};

struct Function_1425e67e0
{
    char storage[0x18];
    Callable_1425e67e0* impl;       // 0x18
};

void bnet_AsyncOperationProxy_op_assign(void* dst, const void* src);
void BSFixedString_op_assign(void* dst, const void* src);
void std_Func_class_Resetm_2(void* dst, const void* src);

struct Object_1425e67e0
{
    char pad00[8];
    char first[0x20];               // 0x08
    uint64_t field28;               // 0x28
    char name[8];                   // 0x30
    uint32_t field38;               // 0x38
    char pad3c[4];
    Function_1425e67e0 callable;    // 0x40

    Object_1425e67e0* BSPlatform_BSAsyncRequest_op_assign_2(const Object_1425e67e0& other);
};

Object_1425e67e0* Object_1425e67e0::BSPlatform_BSAsyncRequest_op_assign_2(const Object_1425e67e0& other)
{
    if (this != &other) {
        bnet_AsyncOperationProxy_op_assign(first, other.first);
        field28 = other.field28;
        BSFixedString_op_assign(name, other.name);
        field38 = other.field38;
        const Function_1425e67e0* src = &other.callable;
        Function_1425e67e0* dst = &callable;
        if (dst != src) {
            if (dst->impl) {
                dst->impl->Release((void*)dst->impl != (void*)dst);
                dst->impl = 0;
            }
            std_Func_class_Resetm_2(dst, src);
        }
    }
    return this;
}
}   // namespace f4m_1425e67e0
