// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenLOSArray.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSGenQuad;
class __declspec(dllexport) BGSLOSGenerator;
class __declspec(dllexport) BGSLOSGenLOSArray;
class __declspec(dllexport) BGSLOSGenOcclusionArray;
class __declspec(dllexport) BGSLOSGenQuadGrid;
#endif

#ifdef BETAVERSION
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/los/bgslosgenerator.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template void BGSLOSGenParallelTaskManager::RunParallelTask<BGSLOSGenLOSArray>(BGSLOSGenLOSArray *, void (BGSLOSGenLOSArray::*)()) const;
template BGSLOSGenParallelTaskDelegate<BGSLOSGenLOSArray>::BGSLOSGenParallelTaskDelegate(BGSLOSGenLOSArray *, void (BGSLOSGenLOSArray::*)());
template BGSLOSGenParallelTaskDispatcher<BGSLOSGenLOSArray>::BGSLOSGenParallelTaskDispatcher(BGSLOSGenParallelTaskManager const *);
template BGSLOSGenParallelTaskDelegate<BGSLOSGenLOSArray>::~BGSLOSGenParallelTaskDelegate();
template BSTPoint3<int, BSTPointDefaultOps<int>> BSTPoint3<int, BSTPointDefaultOps<int>>::operator>>(unsigned int) const;
template bool BSTPoint2<int, BSTPointDefaultOps<int>>::operator!=(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template float BSTPoint3<int, BSTPointDefaultOps<int>>::Length() const;
template struct Emit<const BSTPoint2<int, BSTPointDefaultOps<int> > & (BGSLOSGenQuadGrid::*)() const, &BGSLOSGenQuadGrid::QDimensions>;
template void BGSLOSGenParallelTaskDispatcher<BGSLOSGenLOSArray>::RunParallelTask(void (BGSLOSGenLOSArray::*)());
template void BGSLOSGenParallelTaskDelegate<BGSLOSGenLOSArray>::RunTask();
template int BSTPoint3<int, BSTPointDefaultOps<int>>::SqrLength() const;
template float BSTPointDefaultOps<int>::SquareRoot(int);
#endif
