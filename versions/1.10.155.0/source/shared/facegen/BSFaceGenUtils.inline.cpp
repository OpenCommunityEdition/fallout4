// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { struct __declspec(dllexport) ID; }
class __declspec(dllexport) BSGeometry;
class __declspec(dllexport) NiColor;
class __declspec(dllexport) NiExtraDataContainer;
class __declspec(dllexport) BGSHeadPart;
class __declspec(dllexport) NiObjectNET;
class __declspec(dllexport) NiPick;
class __declspec(dllexport) TESActorBaseData;
namespace BSTextureArray { class __declspec(dllexport) StaticTexture; }
namespace BSTextureArray { class __declspec(dllexport) StaticTextureIndexed; }
class __declspec(dllexport) BSFaceGenMorphData;
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) BSFaceGenManager;
class __declspec(dllexport) TESRace;
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) TextureSet; } }
class __declspec(dllexport) BSLightingShaderMaterialBase;
class __declspec(dllexport) BGSColorForm;
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Mask; } }
namespace BGSCharacterTint { namespace Template { class __declspec(dllexport) Palette; } }
class __declspec(dllexport) BSFaceCustomizationShader;
class __declspec(dllexport) BSFaceGenNiNode;
class __declspec(dllexport) BSFaceGenModel;

#include <vector>
#include <xmemory0>
#include <xutility>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturearray.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceid.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfacecustomizationshader.h"
#include "bsshader/shaders/bslightingshadermaterial.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bstsmartpointer.h"
#include "facegen/algs.hpp"
#include "facegen/matrixvt.hpp"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niintegersextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/facegen/bsfacegenutils.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#ifdef BETAVERSION
#include "shared/tesforms/character/bgscharactertintdef.h"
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

template void AllocateSufficient<BGSHeadPart *, BSScrapArrayAllocator>(BSTArray<BGSHeadPart *, BSScrapArrayAllocator> &, unsigned int);
template void BGSHeadPart::ForEachExtraHeadPart<BSFaceGenUtils::RemoveHeadPartOnActorFunctor>(BSFaceGenUtils::RemoveHeadPartOnActorFunctor const &);
template TESRace * BGSDefaultObject::QFormT<TESRace>() const;
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<CacheBoneNamesFunctor>(NiAVObject *, CacheBoneNamesFunctor const &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::DoUpdateBodyTint>(NiAVObject *, BSFaceGenUtils::DoUpdateBodyTint &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor>(NiAVObject *, BSFaceGenUtils::UpdateFaceCustomizationTexturesFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::UpdateHairColorFunctor>(NiAVObject *, BSFaceGenUtils::UpdateHairColorFunctor &);
template float * std::_Allocate<float>(unsigned __int64, float *);
template float * std::_Fill_n<float *, unsigned __int64, float>(float *, unsigned __int64, float const &);
template float * std::_Move<float *, float *>(float *, float *, float *);
template float * std::_Move<float *, float *>(float *, float *, float *, std::_Scalar_ptr_iterator_tag);
template float * std::vector<float, std::allocator<float>>::_Umove<float *>(float *, float *, float *);
template void std::_Uninit_def_fill_n<float, unsigned __int64, float>(float *, unsigned __int64, std::_Wrap_alloc<std::allocator<float>> &, float *, std::_Scalar_ptr_iterator_tag);
template float * std::_Uninit_move<float, float, float>(float *, float *, float *, std::_Wrap_alloc<std::allocator<float>> &, float *, std::_Scalar_ptr_iterator_tag);
template void std::_Uninitialized_default_fill_n<float *, unsigned __int64, std::_Wrap_alloc<std::allocator<float>>>(float *, unsigned __int64, std::_Wrap_alloc<std::allocator<float>> &);
template float * std::_Uninitialized_move<float *, float *, std::_Wrap_alloc<std::allocator<float>>>(float *, float *, float *, std::_Wrap_alloc<std::allocator<float>> &);
template float * std::_Val_type<float *>(float *);
template float * std::addressof<float>(float &);
template void std::_Wrap_alloc<std::allocator<float>>::construct<float, float>(float *, float &&);
template void std::allocator<float>::construct<float, float>(float *, float &&);
template void std::allocator_traits<std::allocator<float>>::construct<float, float>(std::allocator<float> &, float *, float &&);
template float sqr<float>(float);
template BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::BSTArray();
template BSTSmartPointer<BSFaceGenUtils::FaceGenData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSFaceGenUtils::FaceGenData *);
template FR2MatrixVTC<float>::FR2MatrixVTC(FR2MatrixVTC<float> const &);
template FR2MatrixVTC<float>::FR2MatrixVTC(int, int);
template NiPointer<BSFaceGenModel>::NiPointer(NiPointer<BSFaceGenModel> const &);
template NiPointer<BSFaceGenMorphData>::NiPointer(BSFaceGenMorphData *);
template NiPointer<BSFaceGenNiNode>::NiPointer(NiPointer<BSFaceGenNiNode> const &);
template NiPointer<NiIntegersExtraData>::NiPointer(NiIntegersExtraData *);
template NiPointer<BSTextureArray::StaticTextureIndexed>::NiPointer();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::_Vector_const_iterator(float *, std::_Container_base0 const *);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::_Vector_iterator(float *, std::_Container_base0 const *);
template FR2MatrixVTC<float>::RowConstT::RowConstT(float const *, unsigned __int64);
template BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::~BSTArray();
template NiPointer<NiIntegersExtraData>::~NiPointer();
template NiPointer<BSTextureArray::StaticTextureIndexed> & NiPointer<BSTextureArray::StaticTextureIndexed>::operator=(BSTextureArray::StaticTextureIndexed *);
template bool BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSFaceGenModelMeshData const *) const;
template bool FR2MatrixVTC<float>::operator==(FR2MatrixVTC<float> const &) const;
template bool NiPointer<BSFaceGenModel>::operator==(BSFaceGenModel *) const;
template bool NiPointer<BSTextureArray::StaticTextureIndexed>::operator==(BSTextureArray::StaticTextureIndexed *) const;
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator==(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> const &) const;
template bool BSTSmartPointer<BSFaceGenModelMeshData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSFaceGenModelMeshData const *) const;
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator!=(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> const &) const;
template unsigned char const & BSTArray<unsigned char, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSFaceGenUtils::BoneData & BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::operator[](unsigned int);
template FR2MatrixVTC<float>::RowConstT FR2MatrixVTC<float>::operator[](unsigned __int64) const;
template float & std::vector<float, std::allocator<float>>::operator[](unsigned __int64);
template float const & std::vector<float, std::allocator<float>>::operator[](unsigned __int64) const;
template float const & FR2MatrixVTC<float>::RowConstT::operator[](unsigned __int64) const;
template struct EmitConversion<NiPointer<NiIntegersExtraData>, NiIntegersExtraData *>;
template struct EmitConversion<NiPointer<BSTextureArray::StaticTextureIndexed>, BSTextureArray::StaticTextureIndexed *>;
template BSTextureArray::StaticTextureIndexed * NiPointer<BSTextureArray::StaticTextureIndexed>::operator->() const;
template BGSCharacterMorph::Preset const & BSTArrayConstIterator<BGSCharacterMorph::Preset>::operator*() const;
template FR2MatrixVTC<float> FR2MatrixVTC<float>::operator*(float) const;
template float const & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator*() const;
template float & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator*() const;
template BSTArrayConstIterator<BGSCharacterMorph::Preset> & BSTArrayConstIterator<BGSCharacterMorph::Preset>::operator++();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator++(int);
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator++();
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator++(int);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator++();
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator+(__int64) const;
template FR2MatrixVTC<float> & FR2MatrixVTC<float>::operator*=(float);
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator+=(__int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>>::operator+=(__int64);
template NiIntegersExtraData * NiPointer<NiIntegersExtraData>::Acquire(NiIntegersExtraData *);
template BSTextureArray::StaticTextureIndexed * NiPointer<BSTextureArray::StaticTextureIndexed>::Acquire(BSTextureArray::StaticTextureIndexed *);
template void BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template struct Emit<NiAVObject * (NiPick::Record::*)(), &NiPick::Record::GetAVObject>;
template BGSCharacterTint::Entry *const & BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template NiPick::Record *const & NiTArray<NiPick::Record *, NiTScrapHeapInterface<NiPick::Record *>>::GetAt(unsigned int) const;
template struct Emit<NiPick::Record * (NiPick::Results::*)(unsigned int) const, &NiPick::Results::GetAt>;
template struct Emit<const NiPointer<BSFaceGenModel> & (BSFaceGenModelExtraData::*)(), &BSFaceGenModelExtraData::GetModel>;
template struct Emit<unsigned int (NiPick::Results::*)() const, &NiPick::Results::GetSize>;
template struct Emit<const NiPoint2 & (NiPick::Record::*)() const, &NiPick::Record::GetTexture>;
template struct Emit<unsigned short (NiPick::Record::*)() const, &NiPick::Record::GetTriangleIndex>;
template unsigned int BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::QAllocSize() const;
template void NiPointer<NiIntegersExtraData>::Release(NiIntegersExtraData *);
template bool BSTArray<BGSHeadPart *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTArray<BSFaceGenUtils::BoneData, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSFaceGenUtils::BoneData, 16>::Swap(BSFaceGenUtils::BoneData *, BSFaceGenUtils::BoneData *);
template void std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>::_Compat(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> const &) const;
template unsigned __int64 std::vector<float, std::allocator<float>>::_Grow_to(unsigned __int64) const;
template bool std::vector<float, std::allocator<float>>::_Inside(float const *) const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> std::vector<float, std::allocator<float>>::_Make_iter(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>>) const;
template void std::vector<float, std::allocator<float>>::_Orphan_range(float *, float *) const;
template void std::vector<float, std::allocator<float>>::_Reserve(unsigned __int64);
template unsigned __int64 std::vector<float, std::allocator<float>>::_Unused_capacity() const;
template void std::vector<float, std::allocator<float>>::_Xlen() const;
template float * std::_Wrap_alloc<std::allocator<float>>::allocate(unsigned __int64);
template float * std::allocator<float>::allocate(unsigned __int64);
template BSTArrayConstIterator<BGSCharacterMorph::Preset> BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::begin() const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> std::vector<float, std::allocator<float>>::begin();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> std::vector<float, std::allocator<float>>::begin() const;
template unsigned __int64 std::vector<float, std::allocator<float>>::capacity() const;
template BSTArrayConstIterator<BGSCharacterMorph::Preset> BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::end() const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<float>>> std::vector<float, std::allocator<float>>::end();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<float>>> std::vector<float, std::allocator<float>>::end() const;
template float FR2MatrixVTC<float>::lengthSqr() const;
template unsigned __int64 std::_Wrap_alloc<std::allocator<float>>::max_size() const;
template unsigned __int64 std::allocator<float>::max_size() const;
template unsigned __int64 std::allocator_traits<std::allocator<float>>::max_size(std::allocator<float> const &);
template unsigned __int64 std::vector<float, std::allocator<float>>::max_size() const;
template unsigned int FR2MatrixVTC<float>::numCols() const;
template unsigned int FR2MatrixVTC<float>::numRows() const;
template void std::vector<float, std::allocator<float>>::push_back(float &&);
template void FR2MatrixVTC<float>::resize(int, int);
template void FR2MatrixVTC<float>::setZero();
template unsigned __int64 std::vector<float, std::allocator<float>>::size() const;

#ifdef BETAVERSION
template void BGSHeadPart::ForEachExtraHeadPart<BSFaceGenUtils::AddHeadPartOnActorFunctor>(BSFaceGenUtils::AddHeadPartOnActorFunctor const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BGSCharacterTint::BlendOp>(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &, BGSCharacterTint::BlendOp &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned short const &, BGSCharacterTint::BlendOp const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned short const &, BGSCharacterTint::BlendOp const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<BSFaceGenUtils::CopyToBackBufferFunctor>(NiAVObject *, BSFaceGenUtils::CopyToBackBufferFunctor &);
template BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::BSTScatterTableDefaultKVStorage(unsigned short const &, BGSCharacterTint::BlendOp const &);
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, BGSCharacterTint::BlendOp const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BGSCharacterTint::BlendOp const &);
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, unsigned short const &, BGSCharacterTint::BlendOp const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>::GetAt(unsigned short const &, BGSCharacterTint::BlendOp &) const;
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned short const &, BGSCharacterTint::BlendOp &) const;
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned short, BGSCharacterTint::BlendOp, BSTDefaultScatterTable<unsigned short, BGSCharacterTint::BlendOp>>>::SetAt(unsigned short const &, BGSCharacterTint::BlendOp const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned short const &, BGSCharacterTint::BlendOp const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned short, BGSCharacterTint::BlendOp>::SetValue(BGSCharacterTint::BlendOp const &);
template void BSTScatterTableEntry<unsigned short, BGSCharacterTint::BlendOp, ::BSTScatterTableDefaultKVStorage>::SetValue(BGSCharacterTint::BlendOp const &);
#endif
