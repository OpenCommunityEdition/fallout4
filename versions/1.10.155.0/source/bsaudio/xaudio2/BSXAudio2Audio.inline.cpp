// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2Audio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CXAPOBase;
class __declspec(dllexport) BSIReverbType;
class __declspec(dllexport) BSXAudio2AudioListener;
namespace BSAudioMonitor { class __declspec(dllexport) Request; }
class __declspec(dllexport) BSAudio;
class __declspec(dllexport) BSXAudio2GameSound;

#include <windows.h>
#include "bsaudio/bsaudio.h"
#include "bsaudio/bsireverbtype.h"
#include "bsaudio/xaudio2/bsxaudio2audio.h"
#include "bsaudio/xaudio2/bsxaudio2audio.local.h"
#include "bsaudio/xaudio2/bsxaudio2audiolistener.h"
#include "bsaudio/xaudio2/bsxaudio2gamesound.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "sdk/directx/include/xapobase.h"
#include "sdk/directx/include/xaudio2.h"
#include "sdk/directx/include/xaudio2fx.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::ConstructItems<XAUDIO2_SEND_DESCRIPTOR const &>(unsigned int, unsigned int, XAUDIO2_SEND_DESCRIPTOR const &);
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::ConstructItems<XAudio2Monitor const &>(unsigned int, unsigned int, XAudio2Monitor const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, IBSTCreator<BSAudio> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, IBSTCreator<BSAudio> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::AutoRegisterFactory(BSFixedString const &);
template BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>::BSScrapArray();
template BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::BSTArray();
template BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::BSTArray();
template BSTArrayConstIterator<XAudio2Monitor>::BSTArrayConstIterator(XAudio2Monitor const *);
template BSTArrayIterator<XAudio2Monitor>::BSTArrayIterator(XAudio2Monitor *);
template BSTDerivedCreator<BSXAudio2Audio, BSAudio>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSAudio> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template BSTSmallArray<XAudio2Monitor, 8>::BSTSmallArray();
template BSTSmartPointer<BSXAudio2Graph, ::BSTSmartPointerAutoPtr>::BSTSmartPointer();
template IBSTCreator<BSAudio>::IBSTCreator();
template AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterFactory();
template BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::~BSTArray();
template BSTArrayConstIterator<XAudio2Monitor>::~BSTArrayConstIterator();
template BSTArrayIterator<XAudio2Monitor>::~BSTArrayIterator();
template BSTDerivedCreator<BSXAudio2Audio, BSAudio>::~BSTDerivedCreator();
template IBSTCreator<BSAudio>::~IBSTCreator();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<BSAudio> const *const &);
template bool BSTSmartPointer<BSXAudio2Graph, ::BSTSmartPointerAutoPtr>::operator!() const;
template bool BSTArrayConstIterator<XAudio2Monitor>::operator!=(BSTArrayConstIterator<XAudio2Monitor> const &) const;
template XAUDIO2_SEND_DESCRIPTOR & BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::operator[](unsigned int);
template XAudio2Monitor & BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::operator[](unsigned int);
template BSXAudio2Graph * BSTSmartPointer<BSXAudio2Graph, ::BSTSmartPointerAutoPtr>::operator->() const;
template XAudio2Monitor & BSTArrayIterator<XAudio2Monitor>::operator*() const;
template BSTArrayIterator<XAudio2Monitor> & BSTArrayIterator<XAudio2Monitor>::operator++();
template unsigned int BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::Add(XAUDIO2_SEND_DESCRIPTOR const &);
template unsigned int BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::Add(XAudio2Monitor const &);
template unsigned int BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>, 8>::Allocate(unsigned int) const;
template struct Emit<HINSTANCE__ * (*)(const char *), &BSLoadLibrary>;
template void BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template void BSTDerivedCreator<BSXAudio2Audio, BSAudio>::Destroy(BSAudio const *) const;
template void BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::MoveItems(unsigned int, unsigned int, unsigned int);
template bool BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>::RegisterFactory(BSFixedString const &, IBSTCreator<BSAudio> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::RemoveFast(unsigned int, unsigned int);
template struct Emit<void (*)(const XAUDIO2FX_REVERB_I3DL2_PARAMETERS *, XAUDIO2FX_REVERB_PARAMETERS *), &ReverbConvertI3DL2ToNative>;
template bool BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::SetAt(unsigned int, XAudio2Monitor const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSAudio> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSAudio> const *>>>::SetAt(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, IBSTCreator<BSAudio> const *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSAudio> const *, 4, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSAudio> const *>::SetValue(IBSTCreator<BSAudio> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<BSAudio> const *const &);
template struct Emit<long (*)(IXAudio2 **, unsigned int, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER), &XAudio2Create>;
template struct Emit<long (*)(IUnknown **, unsigned int), &XAudio2CreateReverb>;
template BSTArrayIterator<XAudio2Monitor> BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::begin();
template BSTArrayIterator<XAudio2Monitor> BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128>>::end();
