// The inline functions and templates of headers that the original's compiler wrote out for HighActorCuller.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSMultiBoundSphere;
class __declspec(dllexport) Actor;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundsphere.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/world/bgsloadedreferencecollection.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<BSMultiBoundSphere>::NiPointer();
template NiPointer<BSMultiBoundSphere>::~NiPointer();
template NiPointer<BSMultiBoundSphere> & NiPointer<BSMultiBoundSphere>::operator=(BSMultiBoundSphere *);
template bool NiPointer<BSMultiBoundSphere>::operator==(BSMultiBoundSphere *) const;
template struct EmitConversion<NiPointer<BSMultiBoundSphere>, BSMultiBoundSphere *>;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::operator->() const;
template BSMultiBoundSphere * NiPointer<BSMultiBoundSphere>::Acquire(BSMultiBoundSphere *);
template void NiPointer<BSMultiBoundSphere>::Release(BSMultiBoundSphere *);
