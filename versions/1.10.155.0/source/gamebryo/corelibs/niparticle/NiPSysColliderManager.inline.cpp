// The inline functions and templates of headers that the original's compiler wrote out for NiPSysColliderManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPSysCollider;
class __declspec(dllexport) NiPSysColliderManager;

#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"
#include "gamebryo/corelibs/niparticle/nipsyscollidermanager.h"

template NiPointer<NiPSysCollider>::NiPointer(NiPSysCollider *);
template NiPointer<NiPSysCollider>::~NiPointer<NiPSysCollider>();
template NiPointer<NiPSysCollider> & NiPointer<NiPSysCollider>::operator=(NiPSysCollider *);
template NiPointer<NiPSysCollider>::operator NiPSysCollider *() const;
template NiPSysCollider * NiPointer<NiPSysCollider>::operator->() const;
template NiPSysCollider * NiPointer<NiPSysCollider>::Acquire(NiPSysCollider *);
template void NiPointer<NiPSysCollider>::Release(NiPSysCollider *);
