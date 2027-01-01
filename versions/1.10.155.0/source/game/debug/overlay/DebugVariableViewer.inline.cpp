// The inline functions and templates of headers that the original's compiler wrote out for DebugVariableViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) DebugVariableViewer;
class __declspec(dllexport) DebugVariableViewerFactory;
class __declspec(dllexport) IDebugVariableCollection;
#endif

#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::Add<float, unsigned int>(float, unsigned int);
#ifndef BETAVERSION
template unsigned int BSCRC32::CRC<IBSButtonBar *>(IBSButtonBar *const &, unsigned int);
#endif
#ifndef BETAVERSION
template unsigned int BSCRC32::CRC<IBSButtonBar *>(IBSButtonBar *const &, unsigned int, BSIntToType<8>);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
#endif
template void BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<float, unsigned int>(unsigned int, unsigned int, float, unsigned int);
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<DebugVariableViewerExpandable<float> *>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, IBSButtonBar *const &, DebugVariableViewerExpandable<float> *&) const;
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<DebugVariableViewerExpandable<NiPoint3> *>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *&) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &)>(void (&)(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &), bool);
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &)>(void (&)(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &), bool);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, DebugVariableViewerFactory const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor &);
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &, BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor>(BSFixedString const &, DebugVariableViewerFactory const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor &);
#ifndef BETAVERSION
template bool IDebugVariableCollection::UpdateVariable<float>(BSFixedString const &, float const &);
#endif
template BSTTuple<float, unsigned int> && std::move<BSTTuple<float, unsigned int> &>(BSTTuple<float, unsigned int> &);
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleSpeedGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatDistanceGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatDistanceViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatSpeedGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::AutoRegisterFactory(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatAngleGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatAngleSpeedGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatAngleSpeedViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatAngleViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatDistanceGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatDistanceViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatSpeedGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<float, FloatSpeedViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<char const *, DebugVariableViewerText>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<NiPoint3, NiPoint3EulerSpeedViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<NiPoint3, NiPoint3EulerViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
#ifndef BETAVERSION
template AutoRegisterViewer<NiPoint3, NiPoint3SpeedViewer>::AutoRegisterViewer(BSFixedString const &);
#endif
template BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
#ifndef BETAVERSION
template BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::BSTDefaultScatterTable();
#endif
#ifndef BETAVERSION
template BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::BSTDefaultScatterTable();
#endif
#ifndef BETAVERSION
template BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTDefaultScatterTable>::BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTDefaultScatterTable>::BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>>>::BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>>>::BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultHashPolicy<IBSButtonBar *>::BSTScatterTableDefaultHashPolicy();
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::BSTScatterTableDefaultKVStorage(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::BSTScatterTableDefaultKVStorage(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
#endif
template BSTScatterTableDefaultKVStorage<BSFixedString, DebugVariableViewerFactory const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, DebugVariableViewerFactory const *const &);
#ifndef BETAVERSION
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
#endif
template BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, DebugVariableViewerFactory const *const &);
#ifndef BETAVERSION
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
#endif
#ifndef BETAVERSION
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
#endif
#ifndef BETAVERSION
template BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
#endif
template BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTTuple<float, unsigned int>::BSTTuple(BSTTuple<float, unsigned int> &&);
template BSTTuple<float, unsigned int>::BSTTuple(float const &, unsigned int const &);
template DebugVariableViewerExpandAsGraph<float>::DebugVariableViewerExpandAsGraph(IDebugOverlay &, BSFixedString const &, BSFixedString const &);
template DebugVariableViewerExpandAsGraph<NiPoint3>::DebugVariableViewerExpandAsGraph(IDebugOverlay &, BSFixedString const &, BSFixedString const &);
template DebugVariableViewerExpandable<float>::DebugVariableViewerExpandable(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerExpandable<NiPoint3>::DebugVariableViewerExpandable(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerFormattedString<float>::DebugVariableViewerFormattedString(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerFormattedString<NiPoint3>::DebugVariableViewerFormattedString(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerTyped<float>::DebugVariableViewerTyped(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerTyped<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>>::DebugVariableViewerTyped(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerTyped<NiPoint3>::DebugVariableViewerTyped(IDebugOverlay &, BSFixedString const &);
template DebugVariableViewerTypedFactory<float, FloatAngleGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleSpeedGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatDistanceGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatDistanceViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatSpeedGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatSpeedViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>::DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>::DebugVariableViewerTypedFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleSpeedGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatAngleViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatDistanceGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatDistanceViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatSpeedGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<float, FloatSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterFactory<DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>, BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>>::~AutoRegisterFactory();
template AutoRegisterViewer<float, FloatAngleGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatAngleSpeedGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatAngleSpeedViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatAngleViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatDistanceGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatDistanceViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatSpeedGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<float, FloatSpeedViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<char const *, DebugVariableViewerText>::~AutoRegisterViewer();
template AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<NiPoint3, NiPoint3EulerSpeedViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<NiPoint3, NiPoint3EulerViewer>::~AutoRegisterViewer();
template AutoRegisterViewer<NiPoint3, NiPoint3SpeedViewer>::~AutoRegisterViewer();
template BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::~BSTDefaultScatterTable();
template BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>>>::~BSTHashMapBase();
template BSTScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<IBSButtonBar *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template DebugVariableViewerExpandAsGraph<float>::~DebugVariableViewerExpandAsGraph();
template DebugVariableViewerExpandAsGraph<NiPoint3>::~DebugVariableViewerExpandAsGraph();
template DebugVariableViewerExpandable<float>::~DebugVariableViewerExpandable();
template DebugVariableViewerExpandable<NiPoint3>::~DebugVariableViewerExpandable();
template DebugVariableViewerFormattedString<float>::~DebugVariableViewerFormattedString();
template DebugVariableViewerFormattedString<NiPoint3>::~DebugVariableViewerFormattedString();
template DebugVariableViewerTyped<float>::~DebugVariableViewerTyped();
template DebugVariableViewerTyped<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>>::~DebugVariableViewerTyped();
template DebugVariableViewerTyped<NiPoint3>::~DebugVariableViewerTyped();
template DebugVariableViewerTypedFactory<float, FloatAngleGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleSpeedGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatAngleViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatDistanceGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatDistanceViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatSpeedGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<float, FloatSpeedViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>::~DebugVariableViewerTypedFactory();
template DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>::~DebugVariableViewerTypedFactory();
template BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount>::operator=(IDebugVariableCollection *);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(DebugVariableViewerExpandable<float> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(DebugVariableViewerExpandable<NiPoint3> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor::operator=(DebugVariableViewerFactory const *const &);
template bool BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSTTuple<float, unsigned int> & BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<float, unsigned int> const & BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template IDebugVariableCollection * BSTSmartPointer<IDebugVariableCollection, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor::operator()(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &) const;
template IDebugVariableCollection * BSTSmartPointerIntrusiveRefCount<IDebugVariableCollection>::Acquire(IDebugVariableCollection *);
template unsigned int BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<float, unsigned int> &&);
template unsigned int BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>, 64>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, DebugVariableViewerFactory const *const &);
template DebugVariableViewer * DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<float, FloatAngleViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<float, FloatDistanceViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<float, FloatSpeedViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template DebugVariableViewer * DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>::Create(IDebugOverlay &, BSFixedString const &) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void DebugVariableViewerFormattedString<float>::DoSetEnabled(bool);
template void DebugVariableViewerFormattedString<NiPoint3>::DoSetEnabled(bool);
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>>>::GetAt(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *&) const;
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>>>::GetAt(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *&) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, IBSButtonBar *const &) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, IBSButtonBar *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *&) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *);
template void DebugVariableViewerExpandable<float>::GraphExpandCallback(IBSButtonBar::PressResult const &);
template void DebugVariableViewerExpandable<NiPoint3>::GraphExpandCallback(IBSButtonBar::PressResult const &);
template unsigned int BSTScatterTableDefaultHashPolicy<IBSButtonBar *>::Hash(IBSButtonBar *const &) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::InitializeTable(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
template void DebugVariableViewerExpandable<float>::Notify(unsigned int);
template void DebugVariableViewerExpandable<NiPoint3>::Notify(unsigned int);
template void DebugVariableViewerExpandable<float>::OnButtonBarClick(unsigned int);
template void DebugVariableViewerExpandable<NiPoint3>::OnButtonBarClick(unsigned int);
template BSFixedString const & DebugVariableViewerExpandAsGraph<float>::QGraphType() const;
template BSFixedString const & DebugVariableViewerExpandAsGraph<NiPoint3>::QGraphType() const;
template IDebugVariableCollectionManager & BSTSingletonExplicit<IDebugVariableCollectionManager>::QInstance();
template IBSButtonBar *const & BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::QKey() const;
template IBSButtonBar *const & BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::QKey() const;
template IBSButtonBar *const & BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template IBSButtonBar *const & BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template DebugVariableViewerExpandable<float> *const & BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::QValue() const;
template DebugVariableViewerExpandable<NiPoint3> *const & BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::QValue() const;
template DebugVariableViewerExpandable<float> *const & BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template DebugVariableViewerExpandable<NiPoint3> *const & BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template bool BSTFactoryManager<BSFixedString, DebugVariableViewerFactory, 64, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, DebugVariableViewerFactory const *);
template void BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::Rehash();
template void BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>>>::Remove(IBSButtonBar *const &);
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>>>::Remove(IBSButtonBar *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Remove(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, IBSButtonBar *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(IBSButtonBar *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(IBSButtonBar *const &);
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<float> *>>>::SetAt(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, BSTDefaultScatterTable<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>>>::SetAt(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, DebugVariableViewerFactory const *, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, DebugVariableViewerFactory const *>>>::SetAt(BSFixedString const &, DebugVariableViewerFactory const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAt(BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(IBSButtonBar *const &, DebugVariableViewerExpandable<float> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(IBSButtonBar *const &, DebugVariableViewerExpandable<NiPoint3> *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAtImpl(BSFixedString const &, DebugVariableViewerFactory const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<IBSButtonBar *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, DebugVariableViewerFactory const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<float> *>::SetValue(DebugVariableViewerExpandable<float> *const &);
template void BSTScatterTableDefaultKVStorage<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *>::SetValue(DebugVariableViewerExpandable<NiPoint3> *const &);
template void BSTScatterTableDefaultKVStorage<BSFixedString, DebugVariableViewerFactory const *>::SetValue(DebugVariableViewerFactory const *const &);
template void BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<float> *, ::BSTScatterTableDefaultKVStorage>::SetValue(DebugVariableViewerExpandable<float> *const &);
template void BSTScatterTableEntry<IBSButtonBar *, DebugVariableViewerExpandable<NiPoint3> *, ::BSTScatterTableDefaultKVStorage>::SetValue(DebugVariableViewerExpandable<NiPoint3> *const &);
template void BSTScatterTableEntry<BSFixedString, DebugVariableViewerFactory const *, ::BSTScatterTableDefaultKVStorage>::SetValue(DebugVariableViewerFactory const *const &);
template bool DebugVariableViewerFormattedString<float>::Update(float const &);
template bool DebugVariableViewerFormattedString<NiPoint3>::Update(NiPoint3 const &);
template bool DebugVariableViewerTypedFactory<float, FloatAngleGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatAngleSpeedGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatAngleSpeedViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatAngleViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatDistanceGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatDistanceViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatSpeedGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<float, FloatSpeedViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<char const *, DebugVariableViewerText>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatAngleStaticGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<BSTArray<BSTTuple<float, unsigned int>, BSTArrayHeapAllocator>, FloatSpeedStaticGraphViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerSpeedViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<NiPoint3, NiPoint3EulerViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
template bool DebugVariableViewerTypedFactory<NiPoint3, NiPoint3SpeedViewer>::UpdateVariable(DebugVariableViewer &, void const *, unsigned int) const;
#endif
