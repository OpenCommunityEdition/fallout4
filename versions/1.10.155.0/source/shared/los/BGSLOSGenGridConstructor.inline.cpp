// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenGridConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSQuadExterior;
class __declspec(dllexport) BGSLOSQuadInterior;
class __declspec(dllexport) BGSLOSQuadGrid;
class __declspec(dllexport) BGSLOSGenerator;
class __declspec(dllexport) BGSLOSData;
class __declspec(dllexport) BGSLOSGridData;
#endif

#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/los/bgslosdata.h"
#include "shared/los/bgslosgenerator.h"
#include "shared/los/bgslosgengridconstructor.h"
#include "shared/los/bgslosgenparalleltaskmanager.h"
#include "shared/los/bgslosgenquad.h"
#include "shared/los/bgslosgenquadgrid.h"
#include "shared/los/bgslosgriddata.h"
#include "shared/los/bgslosquad.h"
#include "shared/los/bgslosquadgrid.h"
#include "shared/los/bgslosquadgridsparse.h"
#include "shared/tesforms/world/tesobjectcell.h"
#endif

#ifdef BETAVERSION
template NiPoint3::operator BSTPoint3<int, BSTPointDefaultOps<int>>();
template void BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenCellGrid *const &>(unsigned int, unsigned int, BGSLOSGenCellGrid *const &);
template void BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuadGroup const *const &>(unsigned int, unsigned int, BGSLOSGenQuadGroup const *const &);
template BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::BSTArray();
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2(int, int);
template BSTPoint2<int, BSTPointDefaultOps<int>>::BSTPoint2();
template BSTPoint2Base<int>::BSTPoint2Base(BSTPoint2Base<int> const &);
template BSTPoint2Base<int>::BSTPoint2Base(int, int);
template BSTPoint2Base<int>::BSTPoint2Base();
template BSTPoint3<int, BSTPointDefaultOps<int>>::BSTPoint3(BSTPoint3<int, BSTPointDefaultOps<int>> const &);
template BSTPoint3<int, BSTPointDefaultOps<int>>::BSTPoint3(int, int, int);
template BSTPoint3<int, BSTPointDefaultOps<int>>::BSTPoint3();
template BSTPoint3Base<int>::BSTPoint3Base(BSTPoint3Base<int> const &);
template BSTPoint3Base<int>::BSTPoint3Base(int, int, int);
template BSTPoint3Base<int>::BSTPoint3Base();
template NiPointer<BGSLOSData>::NiPointer(NiPointer<BGSLOSData> const &);
template NiPointer<BGSLOSData>::NiPointer(BGSLOSData *);
template NiPointer<BGSLOSData>::NiPointer();
template NiPointer<BGSLOSQuadGrid>::NiPointer(NiPointer<BGSLOSQuadGrid> const &);
template NiPointer<BGSLOSQuadGrid>::NiPointer();
template BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<BGSLOSData>::~NiPointer();
template NiPointer<BGSLOSQuadGrid>::~NiPointer();
template BSTPoint2Base<int> & BSTPoint2Base<int>::operator=(BSTPoint2Base<int> const &);
template BSTPoint3<int, BSTPointDefaultOps<int>> & BSTPoint3<int, BSTPointDefaultOps<int>>::operator=(BSTPoint3<int, BSTPointDefaultOps<int>> const &);
template BSTPoint3Base<int> & BSTPoint3Base<int>::operator=(BSTPoint3Base<int> const &);
template NiPointer<BGSLOSData> & NiPointer<BGSLOSData>::operator=(NiPointer<BGSLOSData> const &);
template NiPointer<BGSLOSData> & NiPointer<BGSLOSData>::operator=(BGSLOSData *);
template NiPointer<BGSLOSQuadGrid> & NiPointer<BGSLOSQuadGrid>::operator=(BGSLOSQuadGrid *);
template BSTPoint2<int, BSTPointDefaultOps<int>> BSTPoint2<int, BSTPointDefaultOps<int>>::operator>>(unsigned int) const;
template bool BSTPoint2<int, BSTPointDefaultOps<int>>::operator==(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template BGSLOSGenCellGrid *& BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLOSGenParallelTaskThread *const & BSTArray<BGSLOSGenParallelTaskThread *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLOSGenQuadGroup const *const & BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLOSGenQuadGroup const & BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLOSSparseQuad & BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLOSData * NiPointer<BGSLOSData>::operator->() const;
template BGSLOSQuadGrid * NiPointer<BGSLOSQuadGrid>::operator->() const;
template BSTPoint2<int, BSTPointDefaultOps<int>> BSTPoint2<int, BSTPointDefaultOps<int>>::operator*(int) const;
template BSTPoint2<int, BSTPointDefaultOps<int>> BSTPoint2<int, BSTPointDefaultOps<int>>::operator-(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template BSTPoint3<int, BSTPointDefaultOps<int>> BSTPoint3<int, BSTPointDefaultOps<int>>::operator-(BSTPoint3<int, BSTPointDefaultOps<int>> const &) const;
template BSTPoint3<int, BSTPointDefaultOps<int>> BSTPoint3<int, BSTPointDefaultOps<int>>::operator+(BSTPoint3<int, BSTPointDefaultOps<int>> const &) const;
template BSTPoint2<int, BSTPointDefaultOps<int>> & BSTPoint2<int, BSTPointDefaultOps<int>>::operator-=(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template BGSLOSData * NiPointer<BGSLOSData>::Acquire(BGSLOSData *);
template BGSLOSQuadGrid * NiPointer<BGSLOSQuadGrid>::Acquire(BGSLOSQuadGrid *);
template unsigned int BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::Add(BGSLOSGenCellGrid *const &);
template unsigned int BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::Add(BGSLOSGenQuadGroup const *const &);
template unsigned int BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::Clear(bool);
template void BSTPointDefaultOps<int>::ComponentAdd(BSTPoint3Base<int> &, BSTPoint3Base<int> const &, BSTPoint3Base<int> const &);
template void BSTPointDefaultOps<int>::ComponentMultiply(BSTPoint2Base<int> &, BSTPoint2Base<int> const &, int);
template void BSTPointDefaultOps<int>::ComponentSub(BSTPoint2Base<int> &, BSTPoint2Base<int> const &, BSTPoint2Base<int> const &);
template void BSTPointDefaultOps<int>::ComponentSub(BSTPoint3Base<int> &, BSTPoint3Base<int> const &, BSTPoint3Base<int> const &);
template void BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSLOSGenCellGrid *const & BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESObjectCELL *const & BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSLOSGenQuad const *const & BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void NiPointer<BGSLOSData>::Release(BGSLOSData *);
template void NiPointer<BGSLOSQuadGrid>::Release(BGSLOSQuadGrid *);
template bool BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
