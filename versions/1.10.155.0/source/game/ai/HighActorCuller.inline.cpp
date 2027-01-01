// The inline functions and templates of headers that the original's compiler wrote out for HighActorCuller.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSMultiBoundSphere;

#include "bsmain/bsmultiboundsphere.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template NiPointer<BSMultiBoundSphere>::NiPointer<BSMultiBoundSphere>();
template NiPointer<BSMultiBoundSphere>::~NiPointer<BSMultiBoundSphere>();
template NiPointer<BSMultiBoundSphere> & NiPointer<BSMultiBoundSphere>::operator=(BSMultiBoundSphere *);
template bool NiPointer<BSMultiBoundSphere>::operator==(BSMultiBoundSphere *) const;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::operator->() const;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::Acquire(BSMultiBoundSphere *);
template void NiPointer<BSMultiBoundSphere>::Release(BSMultiBoundSphere *);
