#include "f4_common.h"


// @f4 0x141422e80
// BSScript::NativeFunction0<TESObjectREFR,BSScript::ArrayWrapper<BGSLocationRefType *> >::NativeFunction0<TESObjectREFR,BSScript::ArrayWrapper<BGSLocationRefType *> >   bsscriptnativefunctionimpl.inl:56
namespace f4m_141422e90 {
extern __declspec(thread) unsigned int etMemContextS;

void NF_util_NativeFunctionBase_ctor(void* function, void* name, void* className, int a, int b) throw();
void BSScript_ArrayWrapper_QTypeInfo(void*** out, void* source) throw();

class __declspec(novtable) NativeFunctionBase {
public:
    NativeFunctionBase(void* name, void* className) throw()
    {
        NF_util_NativeFunctionBase_ctor(this, name, className, 0, 0);
    }

    virtual void Slot0();

    char field08[0x20];
    void* returnType;
    char field30[0x20];
    void* callback;
};

class TESObjectREFR;
class BGSLocationRefType;

namespace BSScript {

template <class T>
class ArrayWrapper {
};

// src: RTTI (BSScript::NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType *>> vtable)
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
public:
    NativeFunction0(void* name, void* className, void* callback, void** type) throw();

    virtual void Slot0();
};

template <class Base, class Result>
NativeFunction0<Base, Result>::NativeFunction0(void* name, void* className, void* function, void** type) throw()
    : NativeFunctionBase(name, className)
{
    callback = function;
    unsigned int saved = etMemContextS;
    etMemContextS = 0x12;
    BSScript_ArrayWrapper_QTypeInfo(&type, *type);
    returnType = type;
    etMemContextS = saved;
}

template NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType*> >::NativeFunction0(void*, void*, void*, void**) throw();

}
}   // namespace f4m_141422e90
