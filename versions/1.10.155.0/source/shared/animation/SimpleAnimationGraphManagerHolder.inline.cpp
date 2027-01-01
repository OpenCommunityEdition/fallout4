// The inline functions and templates of headers that the original's compiler wrote out for SimpleAnimationGraphManagerHolder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IOTask;
class __declspec(dllexport) IAnimationGraphManagerLoadingTask;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"

template NiPointer<SimpleAnimationGraphManagerLoadingTask>::NiPointer();
template NiPointer<SimpleAnimationGraphManagerLoadingTask>::~NiPointer();
template NiPointer<SimpleAnimationGraphManagerLoadingTask> & NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator=(SimpleAnimationGraphManagerLoadingTask *);
template bool NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator!=(SimpleAnimationGraphManagerLoadingTask *) const;
template SimpleAnimationGraphManagerLoadingTask * NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator->() const;
template SimpleAnimationGraphManagerLoadingTask * NiPointer<SimpleAnimationGraphManagerLoadingTask>::Acquire(SimpleAnimationGraphManagerLoadingTask *);
template void NiPointer<SimpleAnimationGraphManagerLoadingTask>::Release(SimpleAnimationGraphManagerLoadingTask *);

#ifdef BETAVERSION
template bool NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator==(SimpleAnimationGraphManagerLoadingTask *) const;
#endif
