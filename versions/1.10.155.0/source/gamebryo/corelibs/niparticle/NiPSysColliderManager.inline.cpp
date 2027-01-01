// The inline functions and templates of headers that the original's compiler wrote out for NiPSysColliderManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysCollider;
class __declspec(dllexport) NiPSysColliderManager;

#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyscollidermanager.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiPSysCollider>::NiPointer(NiPSysCollider *);
template NiPointer<NiPSysCollider>::~NiPointer();
template NiPointer<NiPSysCollider> & NiPointer<NiPSysCollider>::operator=(NiPSysCollider *);
template struct EmitConversion<NiPointer<NiPSysCollider>, NiPSysCollider *>;
template NiPSysCollider * NiPointer<NiPSysCollider>::operator->() const;
template NiPSysCollider * NiPointer<NiPSysCollider>::Acquire(NiPSysCollider *);
template void NiPointer<NiPSysCollider>::Release(NiPSysCollider *);
