#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c6d10
// GameScript::IsInContainer   bgsgamescriptinventoryobj.cpp:212
namespace f4m_1412c6d20 {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned short u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual unsigned __int64 V51();
};



unsigned char GameScript_IsInContainer(Object* apThis)
{
	if (apThis->u8)
	{
	unsigned __int64 r0 = apThis->p0->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (apThis->u8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412c6d20

// @f4 0x1412c75e0
// BSScript::TypeTraits<TESForm const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_1412c75f0 {
void BSScript_Internal_CreateVarFromValue(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue(apThis);
	return apThis;
}
}   // namespace f4m_1412c75f0

// @f4 0x1412c7600
// BSScript::TypeTraits<TESObjectREFR const *>::CreateVarFromValue   bsscripttypetraitsobject.inl:433
namespace f4m_1412c7610 {
void BSScript_Internal_CreateVarFromValue_2(void* apThis);

void* BSScript_TypeTraits_CreateVarFromValue_2(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_2(apThis);
	return apThis;
}
}   // namespace f4m_1412c7610

// @f4 0x1412c7640
// BSScript::TypeTraits<TESForm *>::QTypeInfo   bsscripttypetraitsobject.inl:287
namespace f4m_1412c7650 {
struct RefObj_1412c7650 {
    virtual void* Delete(uint32_t flags);
    long refCount;
};
struct Src_1412c7650 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool Get(uint32_t i, RefObj_1412c7650** out);
};
extern uint64_t* BSScript_TypeInfo_ctor(uint64_t* out, RefObj_1412c7650** in, uint32_t flag);

uint64_t* BSScript_TypeTraits_QTypeInfo(uint64_t* result, Src_1412c7650* src) {
    RefObj_1412c7650* ref = 0;
    uint64_t out;
    uint64_t tmp;
    uint64_t* pk;
    if (src->Get(0, &ref)) {
        pk = BSScript_TypeInfo_ctor(&out, &ref, 0);
    } else {
        tmp = 0;
        *(uint32_t*)&tmp = 1;
        pk = &tmp;
    }
    *result = *pk;
    RefObj_1412c7650* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->Delete(1);
    return result;
}
}   // namespace f4m_1412c7650

// @f4 0x1412c77c0
// BSScript::TypeTraits<GameScript::FormOrInventoryObj>::QTypeInfo   bgsgamescriptinventoryobj.h:126
namespace f4m_1412c77d0 {
void BSScript_TypeTraits_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_QTypeInfo_3(void* apThis)
{
	BSScript_TypeTraits_QTypeInfo(apThis);
	return apThis;
}
}   // namespace f4m_1412c77d0

// @f4 0x1412c77e0
// BSScript::TypeTraits<GameScript::RefrOrInventoryObj>::QTypeInfo   bgsgamescriptinventoryobj.h:194
namespace f4m_1412c77f0 {
struct Object_1412c77f0;
void BSScript_TypeTraits_QTypeInfo_4(Object_1412c77f0* object);

// Runs the object's set-up function and returns the object.
Object_1412c77f0* BSScript_TypeTraits_QTypeInfo_5(Object_1412c77f0* object)
{
    BSScript_TypeTraits_QTypeInfo_4(object);
    return object;
}
}   // namespace f4m_1412c77f0
