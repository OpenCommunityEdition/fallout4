// The inline functions and templates of headers that the original's compiler wrote out for NiKeyframeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiKeyframeManager;
class __declspec(dllexport) NiSequence;

#include "gamebryo/corelibs/nianimation/nikeyframemanager.h"
#include "gamebryo/corelibs/nianimation/nisequence.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template NiPointer<NiSequence>::NiPointer(NiPointer<NiSequence> const &);
template NiPointer<NiSequence>::NiPointer(NiSequence *);
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::NiTMapBase(unsigned int);
template NiTPointerMap<char const *, NiPointer<NiSequence>>::NiTPointerMap(unsigned int);
template NiTStringPointerMap<NiPointer<NiSequence>>::NiTStringPointerMap(unsigned int, bool);
template NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::NiTStringTemplateMap(unsigned int, bool);
template NiPointer<NiSequence>::~NiPointer();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::~NiTMapBase();
template NiTPointerMap<char const *, NiPointer<NiSequence>>::~NiTPointerMap();
template NiTStringPointerMap<NiPointer<NiSequence>>::~NiTStringPointerMap();
template NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::~NiTStringTemplateMap();
template NiPointer<NiSequence> & NiPointer<NiSequence>::operator=(NiPointer<NiSequence> const &);
template NiPointer<NiSequence> & NiPointer<NiSequence>::operator=(NiSequence *);
template struct EmitConversion<NiPointer<NiSequence>, NiSequence *>;
template NiSequence * NiPointer<NiSequence>::operator->() const;
template NiSequence * NiPointer<NiSequence>::Acquire(NiSequence *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::ClearValue(NiTMapItem<char const *, NiPointer<NiSequence>> *);
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::ClearValue(NiTMapItem<char const *, NiPointer<NiSequence>> *);
template void NiTPointerMap<char const *, NiPointer<NiSequence>>::DeleteItem(NiTMapItem<char const *, NiPointer<NiSequence>> *);
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::HashChar(char, unsigned int) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::IsKeysEqual(char const *, char const *) const;
template bool NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::IsKeysEqual(char const *, char const *) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::KeyToHashIndex(char const *) const;
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::KeyToHashIndex(char const *) const;
template NiTMapItem<char const *, NiPointer<NiSequence>> * NiTPointerMap<char const *, NiPointer<NiSequence>>::NewItem();
template void NiPointer<NiSequence>::Release(NiSequence *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::RemoveAll();
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::SetAt(char const *, NiPointer<NiSequence>);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiPointer<NiSequence>>::SetValue(NiTMapItem<char const *, NiPointer<NiSequence>> *, char const *, NiPointer<NiSequence>);
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiSequence>>, NiPointer<NiSequence>>::SetValue(NiTMapItem<char const *, NiPointer<NiSequence>> *, char const *, NiPointer<NiSequence>);
