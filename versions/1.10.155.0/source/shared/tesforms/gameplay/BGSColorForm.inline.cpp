// The inline functions and templates of headers that the original's compiler wrote out for BGSColorForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSColorForm, 137>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory<BGSColorForm, 137>();
template ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::~ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>();
template ENUM_FORM_ID ConcreteFormFactory<BGSColorForm, 137>::GetFormID() const;
template char const * ConcreteFormFactory<BGSColorForm, 137>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSColorForm, 137, 101, 4>::GetObjectType() const;

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSColorForm, 137>::Create();
#endif
