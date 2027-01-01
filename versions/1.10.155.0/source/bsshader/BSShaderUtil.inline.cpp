// The inline functions and templates of headers that the original's compiler wrote out for BSShaderUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSOcclusionPlane;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSSceneGraph;
class __declspec(dllexport) NiAccumulator;
class __declspec(dllexport) BSLightingShaderProperty;
class __declspec(dllexport) NiAVObject;
#ifdef BETAVERSION
class __declspec(dllexport) BSLight;
class __declspec(dllexport) BSFadeNode;
#endif

#include "bscore/bsscraparray.h"
#include "bscore/bsstaticarray.h"
#include "bscore/bstarray.h"
#include "bsgraphics/win32/bsgraphicsrenderer_win32.h"
#include "bsmain/bsocclusionplane.h"
#include "bsmain/bsscenegraph.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsmultiindextrishape.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshadowlight.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSScrapArray<BSGraphics::TriShape *>::BSScrapArray(unsigned int, unsigned int);
template BSStaticArray<unsigned int>::BSStaticArray();
template BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSStaticArray<unsigned int>::~BSStaticArray();
template BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::~BSTArray();
template BSTriShape *& BSTArray<BSTriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSGraphics::TriShape *& BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSGraphics::TriShape *, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<NiAVObject>>(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, NiPointer<NiAVObject> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<NiNode>>(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, NiPointer<NiNode> &) const;
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray(BSTArray<BSFixedString, BSTArrayHeapAllocator> const &);
template BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>::BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>(NiAVObject *const &, NiPointer<NiAVObject> const &);
template BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>::BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>(NiAVObject *const &, NiPointer<NiNode> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(NiPointer<NiAVObject> *);
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(NiPointer<NiNode> *);
template BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>::~BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>();
template BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>::~BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>();
template BSTHashMap<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable>::~BSTHashMap<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable>();
template BSTHashMap<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable>::~BSTHashMap<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>>>::~BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>>>();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>::~BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>();
template BSTScatterTable<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTable<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>::~BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>();
template BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>::~BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>();
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template bool NiPointer<NiAccumulator>::operator!=(NiAccumulator *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(NiAVObject *const &, NiPointer<NiAVObject> const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(NiAVObject *const &, NiPointer<NiNode> const &) const;
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>::Begin();
template void BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>>>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>::End();
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiAVObject *const &, NiPointer<NiAVObject> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiAVObject *const &, NiPointer<NiNode> const &);
template struct Emit<const NiPointer<BSShaderProperty> & (BSMultiIndexTriShape::*)() const, &BSMultiIndexTriShape::QAdditionalShaderProperty>;
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>::QKey() const;
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> & (BSShadowLight::*)(), &BSShadowLight::QSceneAccumArray>;
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiPointer<NiAVObject> const & BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>::QValue() const;
template NiPointer<NiNode> const & BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>::QValue() const;
template NiPointer<NiAVObject> const & BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>::QValue() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiAVObject>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiAVObject>>>>::SetAt(NiAVObject *const &, NiPointer<NiAVObject> const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, NiPointer<NiNode>, BSTDefaultScatterTable<NiAVObject *, NiPointer<NiNode>>>>::SetAt(NiAVObject *const &, NiPointer<NiNode> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiAVObject>>::SetValue(NiPointer<NiAVObject> const &);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);
template void BSTScatterTableEntry<NiAVObject *, NiPointer<NiAVObject>, BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<NiAVObject> const &);
template void BSTScatterTableEntry<NiAVObject *, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<NiNode> const &);
#endif
