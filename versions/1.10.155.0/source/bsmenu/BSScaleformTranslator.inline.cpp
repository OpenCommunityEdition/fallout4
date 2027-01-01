// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformTranslator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsstring.h"
#include "bscore/win32/bsstring_win32.h"
#include "bssystem/bsstreamparser.h"
#include "scaleform/gfx/gfx_loader.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmenu/bsscaleformtranslator.local.h"
#include "bssystem/bsfixedstring.h"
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

template BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::BSStringT();
template DynamicMemoryManagementPol<wchar_t, -1>::DynamicMemoryManagementPol();
template BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::~BSStringT();
template DynamicMemoryManagementPol<wchar_t, -1>::~DynamicMemoryManagementPol();
template struct EmitConversion<BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>, wchar_t const *>;
template struct Emit<int (*)(wchar_t *, unsigned __int64, const wchar_t *), &BSstrcat>;
template struct Emit<int (*)(wchar_t *, unsigned __int64, const wchar_t *), &BSstrcpy>;
template bool BSStreamParser<wchar_t>::BeginParse();
template void BSStreamParser<wchar_t>::EndParse();
template struct Emit<const wchar_t * (Scaleform::GFx::Translator::TranslateInfo::*)() const, &Scaleform::GFx::Translator::TranslateInfo::GetKey>;
template void BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::Init();

#ifdef BETAVERSION
template void BSTHashMapBase<BSTHashMapTraits<BSFixedStringWCS, BSFixedStringWCS, BSTDefaultScatterTable<BSFixedStringWCS, BSFixedStringWCS>>>::ForEach<WriteMapEntry>(WriteMapEntry &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ForEachImpl<WriteMapEntry>(WriteMapEntry &) const;
template BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::BSStringT(wchar_t const *);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template struct Emit<const char * (Scaleform::GFx::Translator::TranslateInfo::*)() const, &Scaleform::GFx::Translator::TranslateInfo::GetInstanceName>;
template BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedStringWCS>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS, ::BSTScatterTableDefaultKVStorage> const *);
#endif
