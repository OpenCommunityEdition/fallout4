// The inline functions and templates of headers that the original's compiler wrote out for HighActorCuller.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSMultiBoundSphere;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundsphere.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

template NiPointer<BSMultiBoundSphere>::NiPointer();
template NiPointer<BSMultiBoundSphere>::~NiPointer();
template NiPointer<BSMultiBoundSphere> & NiPointer<BSMultiBoundSphere>::operator=(BSMultiBoundSphere *);
template bool NiPointer<BSMultiBoundSphere>::operator==(BSMultiBoundSphere *) const;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::operator->() const;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::Acquire(BSMultiBoundSphere *);
template void NiPointer<BSMultiBoundSphere>::Release(BSMultiBoundSphere *);
