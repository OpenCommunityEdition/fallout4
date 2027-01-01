// The inline functions and templates of headers that the original's compiler wrote out for NiStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiStream;
class __declspec(dllexport) NiMemStream;
class __declspec(dllexport) NiObjectGroup;
class __declspec(dllexport) ITextureDB;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectgroup.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitmapbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointermap.h"
#include "gamebryo/corelibs/nimain/nitstringmap.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::BSTSmartPointer(NiFile *);
template void BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<NiObjectGroup *const &>(unsigned int, unsigned int, NiObjectGroup *const &);
template void NiBinaryStreamSave<bool>(NiBinaryStream &, bool const *, unsigned int);
template void NiStreamSaveBinary<bool>(NiStream &, bool const &);
template NiObjectGroup *&& std::move<NiObjectGroup *&>(NiObjectGroup *&);
template BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::BSTArray(unsigned int);
template BSTSmallArray<NiObjectGroup *, 4>::BSTSmallArray(unsigned int);
template NiPointer<NiObject>::NiPointer(NiPointer<NiObject> const &);
template NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::NiTArray(unsigned int, unsigned int);
template NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::NiTLargeArray(unsigned int, unsigned int);
template NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::NiTLargeArray(unsigned int, unsigned int);
template NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::NiTLargeArray(unsigned int, unsigned int);
template NiTLargeObjectArray<NiPointer<NiObject>>::NiTLargeObjectArray(unsigned int, unsigned int);
template NiTLargeObjectArray<BSFixedString>::NiTLargeObjectArray(unsigned int, unsigned int);
template NiTLargePrimitiveArray<unsigned int>::NiTLargePrimitiveArray(unsigned int, unsigned int);
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::NiTMapBase(unsigned int);
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::NiTMapBase(unsigned int);
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::NiTMapBase(unsigned int);
template NiTPointerMap<char const *, unsigned short>::NiTPointerMap(unsigned int);
template NiTPointerMap<char const *, NiObject * (*)()>::NiTPointerMap(unsigned int);
template NiTPointerMap<NiObject const *, unsigned int>::NiTPointerMap(unsigned int);
template NiTPrimitiveArray<void (*)(NiStream &, NiObject *)>::NiTPrimitiveArray(unsigned int, unsigned int);
template NiTStringPointerMap<unsigned short>::NiTStringPointerMap(unsigned int, bool);
template NiTStringPointerMap<NiObject * (*)()>::NiTStringPointerMap(unsigned int, bool);
template NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::NiTStringTemplateMap(unsigned int, bool);
template NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::NiTStringTemplateMap(unsigned int, bool);
template BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::~BSTSmartPointer();
template NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::~NiTArray();
template NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::~NiTLargeArray();
template NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::~NiTLargeArray();
template NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::~NiTLargeArray();
template NiTLargeObjectArray<NiPointer<NiObject>>::~NiTLargeObjectArray();
template NiTLargeObjectArray<BSFixedString>::~NiTLargeObjectArray();
template NiTLargePrimitiveArray<unsigned int>::~NiTLargePrimitiveArray();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::~NiTMapBase();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::~NiTMapBase();
template NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::~NiTMapBase();
template NiTPointerMap<char const *, unsigned short>::~NiTPointerMap();
template NiTPointerMap<char const *, NiObject * (*)()>::~NiTPointerMap();
template NiTPointerMap<NiObject const *, unsigned int>::~NiTPointerMap();
template NiTPrimitiveArray<void (*)(NiStream &, NiObject *)>::~NiTPrimitiveArray();
template NiTStringPointerMap<unsigned short>::~NiTStringPointerMap();
template NiTStringPointerMap<NiObject * (*)()>::~NiTStringPointerMap();
template NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::~NiTStringTemplateMap();
template NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::~NiTStringTemplateMap();
template bool BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::operator!() const;
template bool NiPointer<NiObject>::operator==(NiPointer<NiObject> const &) const;
template NiObjectGroup *& BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int);
template NiObjectGroup *const & BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::operator[](unsigned int) const;
template NiBinaryStream & BSTSmartPointer<NiBinaryStream, ::BSTSmartPointerAutoPtr>::operator*() const;
template NiFile * BSTSmartPointerAutoPtr<NiFile>::Acquire(NiFile *&);
template unsigned int BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::Add(NiObjectGroup *&&);
template unsigned int BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::Add(NiObjectGroup *const &);
template unsigned int NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::Add(NiPointer<NiObject> const &);
template unsigned int NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::AddFirstEmpty(void (*const &)(NiStream &, NiObject *));
template unsigned int NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::AddFirstEmpty(BSFixedString const &);
template unsigned int BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template BSFixedString * NiTNewInterface<BSFixedString>::Allocate(unsigned int);
template void BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::ClearValue(NiTMapItem<char const *, unsigned short> *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::ClearValue(NiTMapItem<char const *, NiObject * (*)()> *);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::ClearValue(NiTMapItem<NiObject const *, unsigned int> *);
template void NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::ClearValue(NiTMapItem<char const *, unsigned short> *);
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::ClearValue(NiTMapItem<char const *, NiObject * (*)()> *);
template void NiTMallocInterface<void (*)(NiStream &, NiObject *)>::Deallocate(void (**)(NiStream &, NiObject *));
template void NiTNewInterface<BSFixedString>::Deallocate(BSFixedString *);
template void NiTPointerMap<char const *, unsigned short>::DeleteItem(NiTMapItem<char const *, unsigned short> *);
template void NiTPointerMap<char const *, NiObject * (*)()>::DeleteItem(NiTMapItem<char const *, NiObject * (*)()> *);
template void NiTPointerMap<NiObject const *, unsigned int>::DeleteItem(NiTMapItem<NiObject const *, unsigned int> *);
template void BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template unsigned int NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::GetAllocatedSize() const;
template unsigned int const & BSTArray<unsigned int, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template unsigned int const & NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::GetAt(unsigned int) const;
template BSFixedString const & NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::GetAt(unsigned int) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::GetAt(char const *, unsigned short &) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::GetAt(char const *, NiObject * (*&)()) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::GetAt(NiObject const *, unsigned int &) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::GetCount() const;
template unsigned int NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::GetEffectiveSize() const;
template void * NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::GetFirstPos() const;
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::GetNext(void *&, char const *&, unsigned short &) const;
template struct Emit<NiBinaryStream * (*)(const BSTSmartPointer<NiBinaryStream, BSTSmartPointerAutoPtr> &), &GetPtr>;
template unsigned int NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::GetSize() const;
template unsigned int NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::GetSize() const;
template unsigned int NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::GetSize() const;
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::HashChar(char, unsigned int) const;
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::HashChar(char, unsigned int) const;
template bool BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::InitialReserve(unsigned int);
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::IsKeysEqual(char const *, char const *) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::IsKeysEqual(char const *, char const *) const;
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::IsKeysEqual(NiObject const *, NiObject const *) const;
template bool NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::IsKeysEqual(char const *, char const *) const;
template bool NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::IsKeysEqual(char const *, char const *) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::KeyToHashIndex(char const *) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::KeyToHashIndex(char const *) const;
template unsigned int NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::KeyToHashIndex(NiObject const *) const;
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::KeyToHashIndex(char const *) const;
template unsigned int NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::KeyToHashIndex(char const *) const;
template NiTMapItem<char const *, unsigned short> * NiTPointerMap<char const *, unsigned short>::NewItem();
template NiTMapItem<char const *, NiObject * (*)()> * NiTPointerMap<char const *, NiObject * (*)()>::NewItem();
template NiTMapItem<NiObject const *, unsigned int> * NiTPointerMap<NiObject const *, unsigned int>::NewItem();
template void BSTSmartPointerAutoPtr<NiBinaryStream>::Release(NiBinaryStream *);
template void NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::RemoveAll();
template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::RemoveAll();
template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::RemoveAll();
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::RemoveAll();
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::RemoveAll();
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::RemoveAll();
template NiPointer<NiObject> NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::RemoveAt(unsigned int);
template bool NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::RemoveAt(char const *);
template bool BSTArray<NiObjectGroup *, BSTSmallArrayHeapAllocator<32>>::SetAllocSize(unsigned int);
template void NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::SetAt(unsigned int, void (*const &)(NiStream &, NiObject *));
template void NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::SetAt(unsigned int, unsigned int const &);
template void NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetAt(unsigned int, NiPointer<NiObject> const &);
template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::SetAt(unsigned int, BSFixedString const &);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::SetAt(NiObject const *, unsigned int);
template void NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::SetAt(char const *, unsigned short);
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::SetAt(char const *, NiObject * (*)());
template unsigned int NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::SetAtGrow(unsigned int, void (*const &)(NiStream &, NiObject *));
template unsigned int NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject>>>::SetAtGrow(unsigned int, NiPointer<NiObject> const &);
template unsigned int NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::SetAtGrow(unsigned int, BSFixedString const &);
template void NiTArray<void (*)(NiStream &, NiObject *), NiTMallocInterface<void (*)(NiStream &, NiObject *)>>::SetSize(unsigned int);
template void NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int>>::SetSize(unsigned int);
template void NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString>>::SetSize(unsigned int);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, unsigned short>::SetValue(NiTMapItem<char const *, unsigned short> *, char const *, unsigned short);
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, char const *, NiObject * (*)()>::SetValue(NiTMapItem<char const *, NiObject * (*)()> *, char const *, NiObject * (*)());
template void NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const *, unsigned int>::SetValue(NiTMapItem<NiObject const *, unsigned int> *, NiObject const *, unsigned int);
template void NiTStringTemplateMap<NiTPointerMap<char const *, unsigned short>, unsigned short>::SetValue(NiTMapItem<char const *, unsigned short> *, char const *, unsigned short);
template void NiTStringTemplateMap<NiTPointerMap<char const *, NiObject * (*)()>, NiObject * (*)()>::SetValue(NiTMapItem<char const *, NiObject * (*)()> *, char const *, NiObject * (*)());
