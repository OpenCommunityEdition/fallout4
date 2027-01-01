// The inline functions and templates of headers that the original's compiler wrote out for BGSOutfit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void AllocateSufficient<TESForm *, BSTArrayHeapAllocator>(BSTArray<TESForm *, BSTArrayHeapAllocator> &, unsigned int);
template TESForm *&& std::move<TESForm *&>(TESForm *&);
template ConcreteFormFactory<BGSOutfit, 128>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSOutfit, 128>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::~ConcreteObjectFormFactory();
template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::Add(TESForm *&&);
template ENUM_FORM_ID ConcreteFormFactory<BGSOutfit, 128>::GetFormID() const;
template char const * ConcreteFormFactory<BGSOutfit, 128>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSOutfit, 128, 83, 1>::GetObjectType() const;
template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<TESForm *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSOutfit, 128>::Create();
#endif
