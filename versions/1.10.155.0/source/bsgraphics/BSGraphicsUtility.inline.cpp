// The inline functions and templates of headers that the original's compiler wrote out for BSGraphicsUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiBinaryExtraData;
namespace DirectX { struct __declspec(dllexport) XMFLOAT2; }
namespace DirectX { struct __declspec(dllexport) XMFLOAT3; }
class __declspec(dllexport) BSDynPosData;
class __declspec(dllexport) NiPick;
namespace BSSkin { class __declspec(dllexport) Instance; }
class __declspec(dllexport) NiPSysMeshEmitter;
class __declspec(dllexport) NiParticlesData;
namespace BSSkin { class __declspec(dllexport) BoneData; }
#ifdef BETAVERSION
class __declspec(dllexport) NiGeometry;
class __declspec(dllexport) BSGeometrySegmentFlagData;
class __declspec(dllexport) NiTriShape;
class __declspec(dllexport) NiTriShapeData;
class __declspec(dllexport) NiTriBasedGeom;
class __declspec(dllexport) BSLODTriShape;
#endif

#include <directxmath.h>
#include <xmmintrin.h>
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bseyecenterextradata.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/bsdynposdata.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibinaryextradata.h"
#include "gamebryo/corelibs/nimain/nigeometry.h"
#include "gamebryo/corelibs/nimain/niparticlesdata.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshemitter.h"
#ifdef BETAVERSION
#include "bscore/bscoreutils.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bslodtrishape.h"
#include "gamebryo/corelibs/nimain/niavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nidefaultavobjectpalette.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nitribasedgeom.h"
#include "gamebryo/corelibs/nimain/nitrishape.h"
#include "gamebryo/corelibs/nimain/nitrishapedata.h"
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

template unsigned int BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::Add<NiAVObject *>(NiAVObject *);
template void BSTArray<BSTriShape *, BSScrapArrayAllocator>::ConstructItems<BSTriShape *const &>(unsigned int, unsigned int, BSTriShape *const &);
template void BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::ConstructItems<NiAVObject *>(unsigned int, unsigned int, NiAVObject *);
template __m128 DirectX::XMVectorPermute<0, 1, 2, 7>(__m128 const &, __m128 const &);
template __m128 DirectX::XMVectorPermute<0, 1, 6, 3>(__m128 const &, __m128 const &);
template __m128 DirectX::XMVectorPermute<0, 5, 6, 3>(__m128 const &, __m128 const &);
template BSScrapArray<BSTriShape *>::BSScrapArray();
template BSStaticStringT<10>::BSStaticStringT(char const *);
template BSStaticStringT<128>::BSStaticStringT(char const *);
template BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::BSStringT(char const *);
template BSStringT<char, 128, ::FixedLengthMemoryManagementPol>::BSStringT(char const *);
template BSTArray<BSTriShape *, BSScrapArrayAllocator>::BSTArray();
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template FixedLengthMemoryManagementPol<char, 10>::FixedLengthMemoryManagementPol();
template NiPointer<BSEyeCenterExtraData>::NiPointer(BSEyeCenterExtraData *);
template NiPointer<BSSkin::BoneData>::NiPointer(NiPointer<BSSkin::BoneData> const &);
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTriShape **, BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::~BSStringT();
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template FixedLengthMemoryManagementPol<char, 10>::~FixedLengthMemoryManagementPol();
template NiPointer<BSEyeCenterExtraData>::~NiPointer();
template bool BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool NiPointer<BSEyeCenterExtraData>::operator!=(BSEyeCenterExtraData *) const;
template bool BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSSkin::BoundTransform & BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template struct EmitConversion<BSStringT<char, 10, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<BSStringT<char, 128, ::FixedLengthMemoryManagementPol>, char const *>;
template struct EmitConversion<NiPointer<BSEyeCenterExtraData>, BSEyeCenterExtraData *>;
template struct EmitConversion<NiPointer<NiGeometry>, NiGeometry *>;
template BSTriShape *& BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSStaticStringT<128> & BSStaticStringT<128>::operator+=(char const *);
template BSStringT<char, 128, ::FixedLengthMemoryManagementPol> & BSStringT<char, 128, ::FixedLengthMemoryManagementPol>::operator+=(char const *);
template BSEyeCenterExtraData * NiPointer<BSEyeCenterExtraData>::Acquire(BSEyeCenterExtraData *);
template unsigned int BSTArray<BSTriShape *, BSScrapArrayAllocator>::Add(BSTriShape *const &);
template unsigned int BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Add(BSTriShape *const &);
template unsigned int BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned __int64 FixedLengthMemoryManagementPol<char, 10>::Allocate(unsigned __int64, char *&);
template struct Emit<__m128 (*)(const __m128 &, const __m128 &), &BSVectorPermute0127>;
template struct Emit<__m128 (*)(const __m128 &, const __m128 &), &BSVectorPermute0163>;
template struct Emit<__m128 (*)(const __m128 &, const __m128 &), &BSVectorPermute0563>;
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::CopyFrom(unsigned __int64, char const *, unsigned __int64);
template void FixedLengthMemoryManagementPol<char, 10>::Deallocate(char *&);
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::End() const;
template NiAVObject const *const & BSTArray<NiAVObject const *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPointer<NiGeometry> const & NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::GetAt(unsigned int) const;
template unsigned int NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry>>>::GetSize() const;
template void BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::Init();
template char const * BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTriShape *const * BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template __m128 DirectX::Internal::PermuteHelper<228, 0, 1, 1, 0>::Permute(__m128 const &, __m128 const &);
template __m128 DirectX::Internal::PermuteHelper<228, 0, 0, 1, 0>::Permute(__m128 const &, __m128 const &);
template __m128 DirectX::Internal::PermuteHelper<228, 0, 0, 0, 1>::Permute(__m128 const &, __m128 const &);
template bool BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned __int64 BSStringT<char, 128, ::FixedLengthMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::QMaxLength() const;
template struct Emit<const BSScrapArray<unsigned short> & (NiParticlesData::SortData::*)() const, &NiParticlesData::SortData::QRenderOrder>;
template unsigned int BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template char const * BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::QString() const;
template void NiPointer<BSEyeCenterExtraData>::Release(BSEyeCenterExtraData *);
template void BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::Set(char const *, unsigned __int64);
template void BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<char, 10, ::FixedLengthMemoryManagementPol>::SetMaxLength(unsigned __int64);
template struct Emit<void (NiPick::Record::*)(const NiPoint2 &), &NiPick::Record::SetTexture>;
template struct Emit<void (NiPick::Record::*)(unsigned short), &NiPick::Record::SetTriangleIndex>;
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template NiDefaultAVObjectPalette * BSBetaDyncast<NiDefaultAVObjectPalette *, NiAVObjectPalette *>(NiAVObjectPalette *);
template void BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template struct Emit<const NiGeometryData::TPtrAllocation<NiColorA> & (NiGeometry::*)() const, &NiGeometry::GetColors>;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint2> & (NiGeometry::*)() const, &NiGeometry::GetTextures>;
template NiGeometryData * NiPointer<NiGeometryData>::getPtr() const;
#endif
