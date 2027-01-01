// The inline functions and templates of headers that the original's compiler wrote out for UIUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace DirectX { struct __declspec(dllexport) XMFLOAT4; }
class __declspec(dllexport) NiPick;

#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/tesobjectdoor.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<char>(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedStringCS const &, char &) const;
template TESObjectDOOR * GetFormAsTypeChecked<TESObjectDOOR>(TESForm *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedStringCS const &, char const &)>(void (&)(BSFixedStringCS const &, char const &), bool);
template BSTDefaultScatterTable<BSFixedStringCS, char>::BSTDefaultScatterTable();
template BSTHashMap<BSFixedStringCS, char, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>();
template BSTScatterTable<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTDefaultScatterTable<BSFixedStringCS, char>::~BSTDefaultScatterTable();
template BSTHashMap<BSFixedStringCS, char, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>();
template BSTScatterTable<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> *);
template struct Emit<const NiPoint3 & (NiPick::Record::*)() const, &NiPick::Record::GetIntersection>;
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> *);
template struct Emit<const NiPoint3 & (NiPick::Record::*)() const, &NiPick::Record::GetNormal>;
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> *);
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::QKey() const;
template BSFixedStringCS const & BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<BSFixedStringCS, char, BSTDefaultScatterTable<BSFixedStringCS, char>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template char const & BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::QValue() const;
template char const & BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedStringCS, char>::SetValue(char const &);
template void BSTScatterTableEntry<BSFixedStringCS, char, BSTScatterTableDefaultKVStorage>::SetValue(char const &);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::find_first_of(char, unsigned __int64) const;
template std::allocator<char> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::get_allocator() const;
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::substr(unsigned __int64, unsigned __int64) const;
