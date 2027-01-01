// The inline functions and templates of headers that the original's compiler wrote out for TESScript.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCriticalSection;
class __declspec(dllexport) Script;

#include "bscore/bscoretypes.h"
#include "bscore/bscriticalsection.h"
#include "bscore/bssimplelist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesscriptshared.h"
#include "shared/tesforms/gameplay/tesscriptvariable.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void TESDataHandler::ForEachFormOfType<BSContainer::ForEachResult (TESForm *)>(ENUM_FORM_ID, BSContainer::ForEachResult (&)(TESForm *));
template BSSimpleList<ACTION_OBJECT *>::BSSimpleList(ACTION_OBJECT *const &);
template BSSimpleList<ACTION_OBJECT *>::BSSimpleList<ACTION_OBJECT *>();
template BSSimpleList<SCRIPT_LOCAL *>::BSSimpleList(SCRIPT_LOCAL *const &);
template BSSimpleList<SCRIPT_LOCAL *>::BSSimpleList<SCRIPT_LOCAL *>();
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::BSSimpleList(SCRIPT_REFERENCED_OBJECT *const &);
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::BSSimpleList<SCRIPT_REFERENCED_OBJECT *>();
template BSSimpleList<ScriptVariable *>::BSSimpleList(ScriptVariable *const &);
template BSSimpleList<ScriptVariable *>::BSSimpleList<ScriptVariable *>();
template ConcreteFormFactory<Script, 22>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(char const *);
template BSSimpleList<ACTION_OBJECT *>::~BSSimpleList<ACTION_OBJECT *>();
template BSSimpleList<SCRIPT_LOCAL *>::~BSSimpleList<SCRIPT_LOCAL *>();
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::~BSSimpleList<SCRIPT_REFERENCED_OBJECT *>();
template BSSimpleList<ScriptVariable *>::~BSSimpleList<ScriptVariable *>();
template ConcreteFormFactory<Script, 22>::~ConcreteFormFactory<Script, 22>();
template ConcreteObjectFormFactory<Script, 22, 66, 9>::~ConcreteObjectFormFactory<Script, 22, 66, 9>();
template void BSSimpleList<ACTION_OBJECT *>::AddHead(ACTION_OBJECT *const &, BSSimpleList<ACTION_OBJECT *> * (*)(ACTION_OBJECT *, void *), void *);
template void BSSimpleList<ACTION_OBJECT *>::AddTail(ACTION_OBJECT *const &, BSSimpleList<ACTION_OBJECT *> * (*)(ACTION_OBJECT *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::AddTail(SCRIPT_LOCAL *const &, BSSimpleList<SCRIPT_LOCAL *> * (*)(SCRIPT_LOCAL *, void *), void *);
template void BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::AddTail(SCRIPT_REFERENCED_OBJECT *const &, BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * (*)(SCRIPT_REFERENCED_OBJECT *, void *), void *);
template void BSSimpleList<ScriptVariable *>::AddTail(ScriptVariable *const &, BSSimpleList<ScriptVariable *> * (*)(ScriptVariable *, void *), void *);
template TESForm * ConcreteFormFactory<Script, 22>::Create();
template ENUM_FORM_ID ConcreteFormFactory<Script, 22>::GetFormID() const;
template char const * ConcreteFormFactory<Script, 22>::GetFormName() const;
template ACTION_OBJECT *const & BSSimpleList<ACTION_OBJECT *>::GetItem() const;
template SCRIPT_LOCAL *const & BSSimpleList<SCRIPT_LOCAL *>::GetItem() const;
template SCRIPT_REFERENCED_OBJECT *const & BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::GetItem() const;
template ScriptVariable *const & BSSimpleList<ScriptVariable *>::GetItem() const;
template BSSimpleList<ACTION_OBJECT *> * BSSimpleList<ACTION_OBJECT *>::GetNext() const;
template BSSimpleList<SCRIPT_LOCAL *> * BSSimpleList<SCRIPT_LOCAL *>::GetNext() const;
template BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::GetNext() const;
template BSSimpleList<ScriptVariable *> * BSSimpleList<ScriptVariable *>::GetNext() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectType() const;
template bool BSSimpleList<ACTION_OBJECT *>::IsEmpty() const;
template bool BSSimpleList<SCRIPT_LOCAL *>::IsEmpty() const;
template bool BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::IsEmpty() const;
template bool BSSimpleList<ScriptVariable *>::IsEmpty() const;
template unsigned int BSSimpleList<SCRIPT_REFERENCED_OBJECT *>::ItemsInList() const;
template unsigned int BSSimpleList<ScriptVariable *>::ItemsInList() const;
template void BSSimpleList<ACTION_OBJECT *>::RemoveAll(void (*)(BSSimpleList<ACTION_OBJECT *> *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::RemoveAll(void (*)(BSSimpleList<SCRIPT_LOCAL *> *, void *), void *);
template void BSSimpleList<ACTION_OBJECT *>::RemoveHead(void (*)(BSSimpleList<ACTION_OBJECT *> *, void *), void *);
template void BSSimpleList<SCRIPT_LOCAL *>::RemoveHead(void (*)(BSSimpleList<SCRIPT_LOCAL *> *, void *), void *);
