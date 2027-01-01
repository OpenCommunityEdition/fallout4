// The inline functions and templates of headers that the original's compiler wrote out for NiObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstscattertable.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"

template unsigned int BSCRC32::CRC<NiObject *>(NiObject *const &, unsigned int);
template unsigned int BSCRC32::CRC<NiObject *>(NiObject *const &, unsigned int, BSIntToType<8>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::GetAt<NiObject *>(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int, NiObject *const &, NiObject *&) const;
template void NiStreamLoadBinary<unsigned int>(NiStream &, unsigned int &);
template NiPointer<NiObject> & NiPointer<NiObject>::operator=(NiPointer<NiObject> const &);
template bool NiPointer<NiObject>::operator!=(NiPointer<NiObject> const &) const;
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template NiPointer<NiObject> * NiTNewInterface<NiPointer<NiObject>>::Allocate(unsigned int);
template void NiTNewInterface<NiPointer<NiObject>>::Deallocate(NiPointer<NiObject> *);
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::GetNewEntry(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<NiObject *>::Hash(NiObject *const &) const;
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::InitializeTable(BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::Rehash();
template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>>, 256>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiObject *, NiObject *>::SetValue(NiObject *const &);
template void BSTScatterTableDefaultKVStorage<NiObject *, bool>::SetValue(bool const &);
template void BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage>::SetValue(NiObject *const &);
template void BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage>::SetValue(bool const &);
