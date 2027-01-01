// The inline functions and templates of headers that the original's compiler wrote out for TESScript.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Script;

#include "bscore/bscoretypes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void TESDataHandler::ForEachFormOfType<BSContainer::ForEachResult (TESForm *)>(ENUM_FORM_ID, BSContainer::ForEachResult (&)(TESForm *));
template ConcreteFormFactory<Script, 22>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<Script, 22>::~ConcreteFormFactory<Script, 22>();
template ConcreteObjectFormFactory<Script, 22, 66, 9>::~ConcreteObjectFormFactory<Script, 22, 66, 9>();
template TESForm * ConcreteFormFactory<Script, 22>::Create();
template ENUM_FORM_ID ConcreteFormFactory<Script, 22>::GetFormID() const;
template char const * ConcreteFormFactory<Script, 22>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectType() const;
