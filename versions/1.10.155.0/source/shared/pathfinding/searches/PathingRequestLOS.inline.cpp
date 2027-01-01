// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestLOS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestLOS;

#include "bscore/bstarray.h"
#include "bspathfinding/bspathinglosgridmap.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"

template bool BSPathingStreamRead::Read<BSTArray<NiPoint3, BSTArrayHeapAllocator>>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<NiPoint3, BSTArrayHeapAllocator>>(BSTArray<NiPoint3, BSTArrayHeapAllocator> const &);
template AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTArrayConstIterator<NiPoint3>::BSTArrayConstIterator(NiPoint3 const *);
template BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>();
template BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>();
template AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestLOS, BSPathingRequest, 64>();
template BSTArrayConstIterator<NiPoint3>::~BSTArrayConstIterator<NiPoint3>();
template BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::~BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>();
template bool BSTArrayConstIterator<NiPoint3>::operator!=(BSTArrayConstIterator<NiPoint3> const &) const;
template NiPoint3 const & BSTArrayConstIterator<NiPoint3>::operator*() const;
template BSTArrayConstIterator<NiPoint3> & BSTArrayConstIterator<NiPoint3>::operator++();
template BSPathingRequest * BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template unsigned int BSTArray<NiPoint3, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSPathingStream::Trait<BSTArray<NiPoint3, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<NiPoint3, BSTArrayHeapAllocator> &);
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSPathingStream::Trait<BSTArray<NiPoint3, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<NiPoint3, BSTArrayHeapAllocator> const &);
template BSTArrayConstIterator<NiPoint3> BSTArray<NiPoint3, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPoint3> BSTArray<NiPoint3, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTArray<NiPoint3, BSTArrayHeapAllocator>::CopyTo<NiPoint3, BSTArrayHeapAllocator>(BSTArray<NiPoint3, BSTArrayHeapAllocator> &) const;
#endif
