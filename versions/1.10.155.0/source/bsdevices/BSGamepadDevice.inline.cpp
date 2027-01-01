// The inline functions and templates of headers that the original's compiler wrote out for BSGamepadDevice.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInputDevice;
class __declspec(dllexport) BSGamepadDevice;
struct __declspec(dllexport) ThumbstickDirectionHandler;

#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdevice.h"
#include "bssystem/bsfixedstring.h"

template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, BSInputDevice::InputButton *const &)>(void (&)(unsigned int const &, BSInputDevice::InputButton *const &), bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringCS const &, unsigned int const &)>(void (&)(BSFixedStringCS const &, unsigned int const &), bool);
template BSTDefaultScatterTable<unsigned int, BSInputDevice::InputButton *>::BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSInputDevice::InputButton *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMap<BSFixedStringCS, unsigned int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSInputDevice::InputButton *, BSTDefaultScatterTable<unsigned int, BSInputDevice::InputButton *>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, unsigned int, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTable<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTDefaultScatterTable<unsigned int, BSInputDevice::InputButton *>::~BSTDefaultScatterTable();
template BSTDefaultScatterTable<BSFixedStringCS, unsigned int>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSInputDevice::InputButton *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMap<BSFixedStringCS, unsigned int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSInputDevice::InputButton *, BSTDefaultScatterTable<unsigned int, BSInputDevice::InputButton *>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, unsigned int, BSTDefaultScatterTable<BSFixedStringCS, unsigned int>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template bool BSTPoint2<float, BSTPointDefaultOps<float>>::operator==(BSTPoint2<float, BSTPointDefaultOps<float>> const &) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSInputDevice::InputButton *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedStringCS const &, unsigned int const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSInputDevice::InputButton *>::QKey() const;
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSFixedStringCS const & BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSInputDevice::InputButton *const & BSTScatterTableDefaultKVStorage<unsigned int, BSInputDevice::InputButton *>::QValue() const;
template unsigned int const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, unsigned int>::QValue() const;
template BSInputDevice::InputButton *const & BSTScatterTableEntry<unsigned int, BSInputDevice::InputButton *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template unsigned int const & BSTScatterTableEntry<BSFixedStringCS, unsigned int, ::BSTScatterTableDefaultKVStorage>::QValue() const;
