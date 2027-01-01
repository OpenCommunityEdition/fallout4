// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2Audio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CXAPOBase;
class __declspec(dllexport) BSXAudio2AudioListener;
namespace BSAudioMonitor { class __declspec(dllexport) Request; }
class __declspec(dllexport) BSAudio;

#include "bsaudio/bsaudio.h"
#include "bsaudio/xaudio2/bsxaudio2audio.h"
#include "bsaudio/xaudio2/bsxaudio2audiolistener.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "sdk/directx/include/xapobase.h"
#include "sdk/directx/include/xaudio2.h"

template AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::AutoRegisterFactory(BSFixedString const &);
template BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>();
template BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>();
template BSTDerivedCreator<BSXAudio2Audio, BSAudio>::BSTDerivedCreator<BSXAudio2Audio, BSAudio>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSAudio> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template IBSTCreator<BSAudio>::IBSTCreator<BSAudio>();
template AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>();
template AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>();
template BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::~BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>();
template BSTDerivedCreator<BSXAudio2Audio, BSAudio>::~BSTDerivedCreator<BSXAudio2Audio, BSAudio>();
template IBSTCreator<BSAudio>::~IBSTCreator<BSAudio>();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>, 8>::Allocate(unsigned int) const;
template void BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template void BSTDerivedCreator<BSXAudio2Audio, BSAudio>::Destroy(BSAudio const *) const;
template void BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<BSAudio> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSAudio> const *>>>::SetAt(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSAudio> const *>::SetValue(IBSTCreator<BSAudio> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<BSAudio> const *const &);
