// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenOcclusionArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSGenHavok;
#endif

#ifdef BETAVERSION
#include <windows.h>
#include "bscore/bscoremath.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bshavok/bhkconvert.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template int BSLimit<int>(int, int, int);
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskManager::RunParallelTask<BGSLOSGenOcclusionArray>(BGSLOSGenOcclusionArray *, void (BGSLOSGenOcclusionArray::*)()) const;
#endif
#ifndef BETAVERSION
template BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::BGSLOSGenPagedStack(unsigned int);
#endif
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDelegate<BGSLOSGenOcclusionArray>::BGSLOSGenParallelTaskDelegate(BGSLOSGenOcclusionArray *, void (BGSLOSGenOcclusionArray::*)());
#endif
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDispatcher<BGSLOSGenOcclusionArray>::BGSLOSGenParallelTaskDispatcher(BGSLOSGenParallelTaskManager const *);
#endif
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3(short, short, short);
template BSTPoint3<short, BSTPointDefaultOps<short>>::BSTPoint3();
template BSTPoint3Base<short>::BSTPoint3Base(BSTPoint3Base<short> const &);
template BSTPoint3Base<short>::BSTPoint3Base(short, short, short);
template BSTPoint3Base<short>::BSTPoint3Base();
#ifndef BETAVERSION
template BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::~BGSLOSGenPagedStack();
#endif
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDelegate<BGSLOSGenOcclusionArray>::~BGSLOSGenParallelTaskDelegate();
#endif
template BSTPoint3<short, BSTPointDefaultOps<short>> & BSTPoint3<short, BSTPointDefaultOps<short>>::operator=(BSTPoint3<short, BSTPointDefaultOps<short>> const &);
template BSTPoint3Base<short> & BSTPoint3Base<short>::operator=(BSTPoint3Base<short> const &);
template short & BSTPoint3<short, BSTPointDefaultOps<short>>::operator[](unsigned int);
template int & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int);
template int const & BSTPoint3<int, BSTPointDefaultOps<int>>::operator[](unsigned int) const;
template struct Emit<void * (*)(const char *, unsigned int, unsigned int, _SECURITY_ATTRIBUTES *, unsigned int, unsigned int, void *), &BSCreateFile>;
template struct Emit<int (*)(const char *), &BSDeleteFile>;
#ifndef BETAVERSION
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::GetFileName(char *);
#endif
#ifndef BETAVERSION
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::LoadBuffer();
#endif
#ifndef BETAVERSION
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::PageBuffer();
#endif
#ifndef BETAVERSION
template bool BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::Pop(BSTPoint3<short, BSTPointDefaultOps<short>> &);
#endif
#ifndef BETAVERSION
template void BGSLOSGenPagedStack<BSTPoint3<short, BSTPointDefaultOps<short>>>::Push(BSTPoint3<short, BSTPointDefaultOps<short>> const &);
#endif
#ifndef BETAVERSION
template struct Emit<const BSTPoint3<int, BSTPointDefaultOps<int> > & (BGSLOSGenQuadGrid::*)() const, &BGSLOSGenQuadGrid::QExtents>;
#endif
#ifndef BETAVERSION
template struct Emit<const BSTPoint3<int, BSTPointDefaultOps<int> > & (BGSLOSGenQuadGrid::*)() const, &BGSLOSGenQuadGrid::QMaxCorner>;
#endif
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskDispatcher<BGSLOSGenOcclusionArray>::RunParallelTask(void (BGSLOSGenOcclusionArray::*)());
#endif
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskDelegate<BGSLOSGenOcclusionArray>::RunTask();
#endif
#endif
