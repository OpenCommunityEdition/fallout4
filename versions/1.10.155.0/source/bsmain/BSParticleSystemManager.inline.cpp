// The inline functions and templates of headers that the original's compiler wrote out for BSParticleSystemManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMasterParticleSystem;
class __declspec(dllexport) BSPSysMultiTargetEmitterCtlr;
class __declspec(dllexport) NiParticleSystem;

#include "bscore/bstarray.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "bsmain/bsvaluenode.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

template NiPointer<BSValueNode>::NiPointer(BSValueNode *);
template NiPointer<BSValueNode>::~NiPointer();
template BSValueNode * NiPointer<BSValueNode>::Acquire(BSValueNode *);
template NiParticles *const & BSTArray<NiParticles *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void NiPointer<BSValueNode>::Release(BSValueNode *);
