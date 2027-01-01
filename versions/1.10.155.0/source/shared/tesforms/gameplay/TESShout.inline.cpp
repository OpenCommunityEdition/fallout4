// The inline functions and templates of headers that the original's compiler wrote out for TESShout.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESWordOfPower;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/gameplay/teswordofpower.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESShout, 123, 79, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESShout, 123>::~ConcreteFormFactory<TESShout, 123>();
template ConcreteObjectFormFactory<TESShout, 123, 79, 9>::~ConcreteObjectFormFactory<TESShout, 123, 79, 9>();
template TESForm * ConcreteFormFactory<TESShout, 123>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESShout, 123>::GetFormID() const;
template char const * ConcreteFormFactory<TESShout, 123>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESShout, 123, 79, 9>::GetObjectType() const;
