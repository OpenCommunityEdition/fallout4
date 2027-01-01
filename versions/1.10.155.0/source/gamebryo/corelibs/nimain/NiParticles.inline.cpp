// The inline functions and templates of headers that the original's compiler wrote out for NiParticles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiParticles;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSGeometry;

#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiParticlesData>::NiPointer();
template NiPointer<NiParticlesData>::~NiPointer();
template NiPointer<NiParticlesData> & NiPointer<NiParticlesData>::operator=(NiParticlesData *);
template struct EmitConversion<NiPointer<NiParticlesData>, NiParticlesData *>;
template NiParticlesData * NiPointer<NiParticlesData>::operator->() const;
template NiParticlesData * NiPointer<NiParticlesData>::Acquire(NiParticlesData *);
template void NiPointer<NiParticlesData>::Release(NiParticlesData *);
