// The inline functions and templates of headers that the original's compiler wrote out for BGSMusicSingleTrack.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMusicSingleTrack;

#include <new>
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bsmusic/bsimusictrack.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsmusicsingletrack.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"

template unsigned int ArrayPartitionRecursive<float, ArrayQuickSortFunctor<float>, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<float> const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<float, ArrayQuickSortFunctor<float>, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<float> const &, unsigned int, unsigned int);
template BGSSoundCategory * BSBetaDyncast<BGSSoundCategory *, TESForm *>(TESForm *);
template void QuickSort<float, ArrayQuickSortFunctor<float>, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> &, ArrayQuickSortFunctor<float> const &);
template void QuickSort<float, BSTArrayHeapAllocator>(BSTArray<float, BSTArrayHeapAllocator> &);
template AutoRegisterCreator<BGSMusicSingleTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::AutoRegisterFactory(unsigned int const &);
template BSTArray<float, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::BSTDerivedCreator();
template AutoRegisterCreator<BGSMusicSingleTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::~BSTDerivedCreator();
template int ArrayQuickSortFunctor<float>::operator()(float const &, float const &) const;
template BSIMusicTrack * BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::Create() const;
template void BSTDerivedCreator<BGSMusicSingleTrack, BSIMusicTrack>::Destroy(BSIMusicTrack const *) const;
template bool BSTArray<float, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<float, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<float, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<float, 4>::Swap(float *, float *);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSMusicSingleTrack::LoopData(); }
#pragma inline_depth()
