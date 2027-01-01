// The inline functions and templates of headers that the original's compiler wrote out for BGSListForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSListForm, 94>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSListForm, 94>::~ConcreteFormFactory<BGSListForm, 94>();
template ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>::~ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>();
template TESForm *const & BSTArray<TESForm *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template ENUM_FORM_ID ConcreteFormFactory<BGSListForm, 94>::GetFormID() const;
template char const * ConcreteFormFactory<BGSListForm, 94>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSListForm, 94, 38, 4>::GetObjectType() const;

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSListForm, 94>::Create();
#endif
