// The inline functions and templates of headers that the original's compiler wrote out for RagDollData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RagdollSystemUtils { struct __declspec(dllexport) HasRagdollFunctor; }
namespace RagdollSystemUtils { struct __declspec(dllexport) InitRagdollFunctor; }
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiPoint4;

#include "bsanimation/bsanimationgraphmanager.h"
#include "bshavok/bhknpcollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "shared/animation/ragdollsystemutils.h"

template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor>(RagdollSystemUtils::HasRagdollFunctor &);
template void BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::InitRagdollFunctor>(RagdollSystemUtils::InitRagdollFunctor &);
template bool NiTFlags<unsigned short, bhkNPCollisionObjectBase>::GetBit(unsigned short) const;
template void NiTFlags<unsigned short, bhkNPCollisionObjectBase>::SetBit(bool, unsigned short);
