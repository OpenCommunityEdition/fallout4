// The inline functions and templates of headers that the original's compiler wrote out for BSDismemberUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSDismember { struct __declspec(dllexport) MeatCapData; }
namespace BSSkin { class __declspec(dllexport) BoneData; }
namespace DirectX { struct __declspec(dllexport) XMVECTORU32; }
class __declspec(dllexport) NiColorA;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) NiTransform;
class __declspec(dllexport) NiPoint2;
class __declspec(dllexport) BSGeometrySegmentData;
class __declspec(dllexport) BSGeometrySegmentSharedData;
class __declspec(dllexport) NiPoint3A;
class __declspec(dllexport) BSFlattenedBoneTree;
class __declspec(dllexport) NiPlane;
class __declspec(dllexport) BSFlattenedBoneRef;
namespace BSSkin { class __declspec(dllexport) Instance; }
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) BSTAlignedHeapArrayAllocatorBase;
namespace BSDismember { class __declspec(dllexport) DismembermentData; }
class __declspec(dllexport) TESModel;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSSubIndexTriShape;

#include <directxmath.h>
#include <functional>
#include <new>
#include <xmemory0>
#include <xmmintrin.h>
#include <xtr1common>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bssubindextrishape.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismemberutils.local.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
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

template unsigned int BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Add<BSSubIndexTriShape *>(BSSubIndexTriShape *);
template BSDismember::DismembermentData * BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Allocate<BSDismember::DismembermentData::InitParams>(BSDismember::DismembermentData::InitParams const &);
template void BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::ConstructItems<BSDismember::ConnectedTRI const &>(unsigned int, unsigned int, BSDismember::ConnectedTRI const &);
template void BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::ConstructItems<BSDismember::SortedBoneData const &>(unsigned int, unsigned int, BSDismember::SortedBoneData const &);
template BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild<std::function<BSContainer::ForEachResult (BSFlattenedBoneTree const &, int)>>(int, std::function<BSContainer::ForEachResult (BSFlattenedBoneTree const &, int)> const &) const;
template __m128 DirectX::XMVectorPermute<0, 1, 4, 5>(__m128 const &, __m128 const &);
template __m128 DirectX::XMVectorPermute<0, 4, 2, 3>(__m128 const &, __m128 const &);
template BSFlattenedBoneTree const & std::forward<BSFlattenedBoneTree const &>(BSFlattenedBoneTree const &);
template int && std::forward<int>(int &);
template BSScrapArray<unsigned int>::BSScrapArray(BSScrapArray<unsigned int> const &);
template BSScrapArray<BSDismember::ConnectedTRI>::BSScrapArray();
template BSScrapArray<BSDismember::SortedBoneData>::BSScrapArray();
template BSStaticStringT<4096>::BSStaticStringT();
template BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::BSStringT();
template BSTArray<unsigned int, BSScrapArrayAllocator>::BSTArray(BSTArray<unsigned int, BSScrapArrayAllocator> const &);
template BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<NiTransform const *>::BSTArrayConstIterator(NiTransform const *const *);
template BSTArrayConstIterator<BSDismember::ConnectedTRI>::BSTArrayConstIterator(BSDismember::ConnectedTRI const *);
template BSTArrayIterator<BSDismember::ConnectedTRI>::BSTArrayIterator(BSDismember::ConnectedTRI *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::BSTObjectArena();
template BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::BSTObjectArena();
template BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::BSTObjectArena();
template BSTObjectArenaScrapAlignAlloc<16>::BSTObjectArenaScrapAlignAlloc();
template FixedLengthMemoryManagementPol<char, 4096>::FixedLengthMemoryManagementPol();
template NiPointer<BSSubIndexTriShape>::NiPointer(BSSubIndexTriShape *);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator(std::allocator<std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>> const &);
template std::allocator<std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>>::allocator();
template BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page::Page(BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page **&);
template BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Page::Page(BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Page **&);
template BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<NiTransform const *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSDismember::ConnectedTRI>::~BSTArrayConstIterator();
template BSTArrayIterator<BSDismember::ConnectedTRI>::~BSTArrayIterator();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena();
template BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena();
template BSTObjectArenaScrapAlignAlloc<16>::~BSTObjectArenaScrapAlignAlloc();
template FixedLengthMemoryManagementPol<char, 4096>::~FixedLengthMemoryManagementPol();
template NiPointer<BSSubIndexTriShape>::~NiPointer();
template std::_Func_base<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_base();
template std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::~_Func_class();
template std::function<BSContainer::ForEachResult (BSFlattenedBoneTree const &, int)>::~function();
template bool BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<NiTransform const *>::operator!=(BSTArrayConstIterator<NiTransform const *> const &) const;
template bool BSTArrayConstIterator<BSDismember::ConnectedTRI>::operator!=(BSTArrayConstIterator<BSDismember::ConnectedTRI> const &) const;
template BSSkin::BoundTransform const & BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int) const;
template BSDismember::ConnectedTRI & BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::operator[](unsigned int);
template BSDismember::SortedBoneData & BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::operator[](unsigned int);
template BSDismember::SortedBoneData const & BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::operator[](unsigned int) const;
template struct EmitConversion<BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<NiPointer<BSSubIndexTriShape>, BSSubIndexTriShape *>;
template BSGeometrySegmentSharedData * BSTSmartPointer<BSGeometrySegmentSharedData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSSubIndexTriShape * NiPointer<BSSubIndexTriShape>::operator->() const;
template NiTransform const *const & BSTArrayConstIterator<NiTransform const *>::operator*() const;
template BSDismember::ConnectedTRI & BSTArrayIterator<BSDismember::ConnectedTRI>::operator*() const;
template BSSkin::BoneData & NiPointer<BSSkin::BoneData>::operator*() const;
template BSTArrayConstIterator<NiTransform const *> & BSTArrayConstIterator<NiTransform const *>::operator++();
template BSTArrayIterator<BSDismember::ConnectedTRI> & BSTArrayIterator<BSDismember::ConnectedTRI>::operator++();
template BSContainer::ForEachResult std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::operator()(BSFlattenedBoneTree const &, int) const;
template BSSubIndexTriShape * NiPointer<BSSubIndexTriShape>::Acquire(BSSubIndexTriShape *);
template unsigned int BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::Add(BSDismember::ConnectedTRI const &);
template unsigned int BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::Add(BSDismember::SortedBoneData const &);
template unsigned int BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::AddUninitialized();
template void * BSTObjectArenaScrapAlignAlloc<16>::Allocate(unsigned int) const;
template unsigned __int64 FixedLengthMemoryManagementPol<char, 4096>::Allocate(unsigned __int64, char *&);
template struct Emit<unsigned short (*)(unsigned short, unsigned short), &BSMAX>;
template void BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool);
template void BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool);
template void BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::ClearFront(bool);
template void BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void BSTObjectArenaScrapAlignAlloc<16>::Deallocate(void *) const;
template void FixedLengthMemoryManagementPol<char, 4096>::Deallocate(char *&);
template void BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::Init();
template struct Emit<__m128 (*)(const NiMatrix3 &, const __m128 &), &NiMatrix3ApplyToV4>;
template char const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template char const * BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEnd(BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template char const * BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::PageEnd(BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Page const *);
template unsigned int const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEndT(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template NiPointer<BSSubIndexTriShape> const * BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEndT(BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template __m128 DirectX::Internal::PermuteHelper<68, 0, 0, 1, 1>::Permute(__m128 const &, __m128 const &);
template __m128 DirectX::Internal::PermuteHelper<224, 0, 1, 0, 0>::Permute(__m128 const &, __m128 const &);
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::QEmpty() const;
template bool BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::QEmpty() const;
template bool BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::QEmpty() const;
template unsigned __int64 BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template unsigned int BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::QSize() const;
template char const * BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::QString() const;
template void NiPointer<BSSubIndexTriShape>::Release(BSSubIndexTriShape *);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::RemoveHeadPage(bool);
template void * BSTObjectArena<NiPointer<BSSubIndexTriShape>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Reserve();
template void * BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Reserve();
template int BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::SPrintF(char const *, ...);
template bool BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template void BSTArray<BSDismember::SortedBoneData, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSDismember::SortedBoneData, 8>::Swap(BSDismember::SortedBoneData *, BSDismember::SortedBoneData *);
template int BSStringT<char, 4096, ::FixedLengthMemoryManagementPol>::VSPrintF(char const *, char *);
template bool std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Local() const;
template void std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Set(std::_Func_base<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> *);
template void std::_Func_class<BSContainer::ForEachResult, BSFlattenedBoneTree const &, int, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Tidy();
template BSTArrayConstIterator<NiTransform const *> BSTArray<NiTransform const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSDismember::ConnectedTRI> BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<NiTransform const *> BSTArray<NiTransform const *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSDismember::ConnectedTRI> BSTArray<BSDismember::ConnectedTRI, BSScrapArrayAllocator>::end();

#ifdef BETAVERSION
template BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::~BSTObjectArena();
template struct EmitConversion<NiPointer<BSSkin::BoneData>, BSSkin::BoneData *>;
template void BSTObjectArena<BSDismember::DismembermentData, BSTObjectArenaScrapAlignAlloc<16>, 1>::Clear(bool);
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSDismember::MeatCapData::EdgeIntersect(); }
void EmitCall2(BSDismember::MeatCapData::EdgeIntersect *p) { p->BSDismember::MeatCapData::EdgeIntersect::~EdgeIntersect(); }
#pragma inline_depth()
