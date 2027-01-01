// The inline functions and templates of headers that the original's compiler wrote out for NiParticles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiParticles;
class __declspec(dllexport) NiAVObject;

#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<NiParticlesData>::NiPointer<NiParticlesData>();
template NiPointer<NiParticlesData>::~NiPointer<NiParticlesData>();
template NiPointer<NiParticlesData> & NiPointer<NiParticlesData>::operator=(NiParticlesData *);
template NiPointer<NiParticlesData>::operator NiParticlesData *() const;
template NiParticlesData * NiPointer<NiParticlesData>::operator->() const;
template NiParticlesData * NiPointer<NiParticlesData>::Acquire(NiParticlesData *);
template void NiPointer<NiParticlesData>::Release(NiParticlesData *);
