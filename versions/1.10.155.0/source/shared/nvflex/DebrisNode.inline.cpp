// The inline functions and templates of headers that the original's compiler wrote out for DebrisNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace NVFlex { class __declspec(dllexport) DebrisNode; }

#include "bscore/bstsingleton.h"
#include "bsmain/bsnodevisitation.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/nvflex/debrisinstancemanager.h"
#include "shared/nvflex/debrisnode.h"

template NiPointer<NVFlex::DebrisInstanceManager>::NiPointer(NVFlex::DebrisInstanceManager *);
template NiPointer<NVFlex::DebrisInstanceManager>::~NiPointer();
template NVFlex::DebrisInstanceManager * NiPointer<NVFlex::DebrisInstanceManager>::operator->() const;
template NVFlex::DebrisInstanceManager * NiPointer<NVFlex::DebrisInstanceManager>::Acquire(NVFlex::DebrisInstanceManager *);
template NVFlex::DebrisInstanceManager & BSTSingletonSDM<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared>::QInstance();
template NVFlex::DebrisInstanceManager & BSTSingletonSDMBase<BSTSDMTraits<NVFlex::DebrisInstanceManager, NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager>>>::QInstance();
template void NiPointer<NVFlex::DebrisInstanceManager>::Release(NVFlex::DebrisInstanceManager *);
