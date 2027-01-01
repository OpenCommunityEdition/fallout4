// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenGridConstructor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSLOSSparseQuad;
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSQuadExterior;
class __declspec(dllexport) BGSLOSQuadGrid;
class __declspec(dllexport) BGSLOSQuadInterior;
class __declspec(dllexport) BGSLOSGenParallelTask;
class __declspec(dllexport) BGSLOSGenQuad;
class __declspec(dllexport) BGSLOSGenCellGrid;
class __declspec(dllexport) BGSLOSGenerator;
class __declspec(dllexport) BGSLOSData;
class __declspec(dllexport) BGSLOSGenGridConstructor;
class __declspec(dllexport) BGSLOSGenQuadGroup;
class __declspec(dllexport) BGSLOSGenQuadGrid;
class __declspec(dllexport) BGSLOSGridData;
#endif

#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/los/bgslosquadgridsparse.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/los/bgslosdata.h"
#include "shared/los/bgslosgenerator.h"
#include "shared/los/bgslosgriddata.h"
#include "shared/los/bgslosquad.h"
#include "shared/los/bgslosquadgrid.h"
#include "shared/tesforms/world/tesobjectcell.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template NiPoint3::NiPoint3(BSTPoint3<int, BSTPointDefaultOps<int>> const &);
template NiPoint3::operator BSTPoint3<int, BSTPointDefaultOps<int>>();
template void BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenCellGrid *const &>(unsigned int, unsigned int, BGSLOSGenCellGrid *const &);
template void BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuadGroup const *const &>(unsigned int, unsigned int, BGSLOSGenQuadGroup const *const &);
template void BGSLOSGenParallelTaskManager::RunParallelTask<BGSLOSGenCellGrid>(BGSLOSGenCellGrid *, void (BGSLOSGenCellGrid::*)()) const;
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskManager::RunParallelTask<HammingWeightComputer>(HammingWeightComputer *, void (HammingWeightComputer::*)()) const;
#endif
template BGSLOSGenParallelTaskDelegate<BGSLOSGenCellGrid>::BGSLOSGenParallelTaskDelegate(BGSLOSGenCellGrid *, void (BGSLOSGenCellGrid::*)());
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDelegate<HammingWeightComputer>::BGSLOSGenParallelTaskDelegate(HammingWeightComputer *, void (HammingWeightComputer::*)());
#endif
template BGSLOSGenParallelTaskDispatcher<BGSLOSGenCellGrid>::BGSLOSGenParallelTaskDispatcher(BGSLOSGenParallelTaskManager const *);
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDispatcher<HammingWeightComputer>::BGSLOSGenParallelTaskDispatcher(BGSLOSGenParallelTaskManager const *);
#endif
template BGSLOSQuadGridDefault<BGSLOSQuadExterior>::BGSLOSQuadGridDefault();
template BGSLOSQuadGridDefault<BGSLOSQuadInterior>::BGSLOSQuadGridDefault();
template BGSLOSQuadGridSparse<BGSLOSQuadExterior>::BGSLOSQuadGridSparse();
template BGSLOSQuadGridSparse<BGSLOSQuadInterior>::BGSLOSQuadGridSparse();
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
template BGSLOSGenParallelTaskDelegate<BGSLOSGenCellGrid>::~BGSLOSGenParallelTaskDelegate();
#ifndef BETAVERSION
template BGSLOSGenParallelTaskDelegate<HammingWeightComputer>::~BGSLOSGenParallelTaskDelegate();
#endif
template BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<BGSLOSData>::~NiPointer();
template NiPointer<BGSLOSQuadGrid>::~NiPointer();
template BSTPoint2<int, BSTPointDefaultOps<int>> & BSTPoint2<int, BSTPointDefaultOps<int>>::operator=(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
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
template struct EmitConversion<NiPointer<BGSLOSData>, BGSLOSData *>;
template struct EmitConversion<NiPointer<BGSLOSQuadGrid>, BGSLOSQuadGrid *>;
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
template unsigned int BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::Add();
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
template void BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuadGroup const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSSparseQuad, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSLOSGenCellGrid *const & BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template TESObjectCELL *const & BSTArray<TESObjectCELL *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSLOSGenQuad const *const & BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned short BGSLOSQuadGridDefault<BGSLOSQuadExterior>::GetGridIndex(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template unsigned short BGSLOSQuadGridDefault<BGSLOSQuadInterior>::GetGridIndex(BSTPoint2<int, BSTPointDefaultOps<int>> const &) const;
template unsigned short BGSLOSQuadGridDefault<BGSLOSQuadExterior>::GetQuadIndex(BSTPoint3<int, BSTPointDefaultOps<int>> const &) const;
template unsigned short BGSLOSQuadGridDefault<BGSLOSQuadInterior>::GetQuadIndex(BSTPoint3<int, BSTPointDefaultOps<int>> const &) const;
template unsigned int BGSLOSQuadGridDefault<BGSLOSQuadExterior>::GetQuadOffset(unsigned short) const;
template unsigned int BGSLOSQuadGridDefault<BGSLOSQuadInterior>::GetQuadOffset(unsigned short) const;
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::GetTrueDimensions(BSTPoint2<int, BSTPointDefaultOps<int>> &) const;
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::GetTrueDimensions(BSTPoint2<int, BSTPointDefaultOps<int>> &) const;
template struct Emit<const BSTArray<TESObjectCELL *, BSTArrayHeapAllocator> * (BGSLOSGenQuadGrid::*)() const, &BGSLOSGenQuadGrid::QCellArray>;
template struct Emit<const BSTPoint2<int, BSTPointDefaultOps<int> > & (BGSLOSGenCellGrid::*)() const, &BGSLOSGenCellGrid::QDimensions>;
template struct Emit<const BSTPoint2<int, BSTPointDefaultOps<int> > & (BGSLOSGenQuad::*)() const, &BGSLOSGenQuad::QGridPoint>;
template struct Emit<const NiPointer<BGSLOSData> & (BGSLOSGridData::*)() const, &BGSLOSGridData::QLOSData>;
template struct Emit<const BSTPoint3<int, BSTPointDefaultOps<int> > & (BGSLOSGenCellGrid::*)() const, &BGSLOSGenCellGrid::QMaxCorner>;
template struct Emit<const BSTPoint3<int, BSTPointDefaultOps<int> > & (BGSLOSGenCellGrid::*)() const, &BGSLOSGenCellGrid::QMinCorner>;
template struct Emit<const BSTPoint3<int, BSTPointDefaultOps<int> > & (BGSLOSGenQuadGrid::*)() const, &BGSLOSGenQuadGrid::QMinCorner>;
template struct Emit<const BSTPoint2<int, BSTPointDefaultOps<int> > & (BGSLOSGenCellGrid::*)() const, &BGSLOSGenCellGrid::QMinGridCorner>;
template BGSLOSQuadExterior const * BGSLOSQuadGridDefault<BGSLOSQuadExterior>::QQuad(unsigned int) const;
template BGSLOSQuadInterior const * BGSLOSQuadGridDefault<BGSLOSQuadInterior>::QQuad(unsigned int) const;
template void NiPointer<BGSLOSData>::Release(BGSLOSData *);
template void NiPointer<BGSLOSQuadGrid>::Release(BGSLOSQuadGrid *);
template void BGSLOSGenParallelTaskDispatcher<BGSLOSGenCellGrid>::RunParallelTask(void (BGSLOSGenCellGrid::*)());
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskDispatcher<HammingWeightComputer>::RunParallelTask(void (HammingWeightComputer::*)());
#endif
template void BGSLOSGenParallelTaskDelegate<BGSLOSGenCellGrid>::RunTask();
#ifndef BETAVERSION
template void BGSLOSGenParallelTaskDelegate<HammingWeightComputer>::RunTask();
#endif
template bool BSTArray<BGSLOSGenCellGrid *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetDimensions(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetDimensions(BSTPoint2<int, BSTPointDefaultOps<int>> const &);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetGridArray(unsigned short **);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetGridArray(unsigned short **);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetOverlappingQuadArray(unsigned short *);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetOverlappingQuadArray(unsigned short *);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetOverlappingQuadCount(unsigned int);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetOverlappingQuadCount(unsigned int);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetQuadArray(BGSLOSQuadExterior *);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetQuadArray(BGSLOSQuadInterior *);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetQuadCount(unsigned int);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetQuadCount(unsigned int);
template void BGSLOSQuadGridDefault<BGSLOSQuadExterior>::SetQuadSize(int);
template void BGSLOSQuadGridDefault<BGSLOSQuadInterior>::SetQuadSize(int);
template void BGSLOSQuadGridSparse<BGSLOSQuadExterior>::SetSparseQuadArray(BGSLOSSparseQuad *);
template void BGSLOSQuadGridSparse<BGSLOSQuadInterior>::SetSparseQuadArray(BGSLOSSparseQuad *);
#endif
