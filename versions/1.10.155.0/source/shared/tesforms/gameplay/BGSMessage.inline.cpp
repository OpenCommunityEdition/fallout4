// The inline functions and templates of headers that the original's compiler wrote out for BGSMessage.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSMessage;

#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsmenuicon.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template bool TESForm::InitItemT<BGSMenuIcon>(BGSMenuIcon *&, unsigned int &);
template bool TESForm::InitItemT<BGSMenuIcon>(BGSMenuIcon *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSMenuIcon, TESForm::DefaultFormIDResolver<BGSMenuIcon>>(BGSMenuIcon *&, unsigned int &, TESForm *);
template BSSimpleList<MESSAGEBOX_BUTTON *>::BSSimpleList(MESSAGEBOX_BUTTON *const &);
template BSSimpleList<MESSAGEBOX_BUTTON *>::BSSimpleList<MESSAGEBOX_BUTTON *>();
template ConcreteFormFactory<BGSMessage, 108>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<MESSAGEBOX_BUTTON *>::~BSSimpleList<MESSAGEBOX_BUTTON *>();
template ConcreteFormFactory<BGSMessage, 108>::~ConcreteFormFactory<BGSMessage, 108>();
template ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::~ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>();
template BGSMenuIcon * TESForm::DefaultFormIDResolver<BGSMenuIcon>::operator()(unsigned int &);
template void BSSimpleList<MESSAGEBOX_BUTTON *>::AddHead(MESSAGEBOX_BUTTON *const &, BSSimpleList<MESSAGEBOX_BUTTON *> * (*)(MESSAGEBOX_BUTTON *, void *), void *);
template void BSSimpleList<MESSAGEBOX_BUTTON *>::AddTail(MESSAGEBOX_BUTTON *const &, BSSimpleList<MESSAGEBOX_BUTTON *> * (*)(MESSAGEBOX_BUTTON *, void *), void *);
template TESForm * ConcreteFormFactory<BGSMessage, 108>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSMessage, 108>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMessage, 108>::GetFormName() const;
template MESSAGEBOX_BUTTON *const & BSSimpleList<MESSAGEBOX_BUTTON *>::GetItem() const;
template BSSimpleList<MESSAGEBOX_BUTTON *> * BSSimpleList<MESSAGEBOX_BUTTON *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMessage, 108, 62, 4>::GetObjectType() const;
template bool BSSimpleList<MESSAGEBOX_BUTTON *>::IsEmpty() const;
template unsigned __int64 BSStringT<char, -1, DynamicMemoryManagementPol>::QByteLengthWithNull() const;
template void BSSimpleList<MESSAGEBOX_BUTTON *>::SetItem(MESSAGEBOX_BUTTON *const &);
