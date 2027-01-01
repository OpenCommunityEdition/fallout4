// The inline functions and templates of headers that the original's compiler wrote out for BSPSysDebugTextManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#endif

#ifdef BETAVERSION
template NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>::NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>(unsigned int, unsigned int);
template NiTPrimitiveArray<NiParticleSystem *>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>::~NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>();
template NiTPrimitiveArray<NiParticleSystem *>::~NiTPrimitiveArray();
template NiParticleSystem ** NiTMallocInterface<NiParticleSystem *>::Allocate(unsigned int);
template void NiTMallocInterface<NiParticleSystem *>::Deallocate(NiParticleSystem **);
template NiParticleSystem *const & NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiParticleSystem *, NiTMallocInterface<NiParticleSystem *>>::GetSize() const;
#endif
