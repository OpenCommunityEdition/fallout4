// The inline functions and templates of headers that the original's compiler wrote out for SimpleAnimationGraphManagerHolder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IOTask;
class __declspec(dllexport) IAnimationGraphManagerLoadingTask;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<SimpleAnimationGraphManagerLoadingTask>::NiPointer();
template NiPointer<SimpleAnimationGraphManagerLoadingTask>::~NiPointer();
template NiPointer<SimpleAnimationGraphManagerLoadingTask> & NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator=(SimpleAnimationGraphManagerLoadingTask *);
template bool NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator!=(SimpleAnimationGraphManagerLoadingTask *) const;
template struct EmitConversion<NiPointer<SimpleAnimationGraphManagerLoadingTask>, SimpleAnimationGraphManagerLoadingTask *>;
template SimpleAnimationGraphManagerLoadingTask * NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator->() const;
template SimpleAnimationGraphManagerLoadingTask * NiPointer<SimpleAnimationGraphManagerLoadingTask>::Acquire(SimpleAnimationGraphManagerLoadingTask *);
template void NiPointer<SimpleAnimationGraphManagerLoadingTask>::Release(SimpleAnimationGraphManagerLoadingTask *);

#ifdef BETAVERSION
template bool NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator==(SimpleAnimationGraphManagerLoadingTask *) const;
#endif
