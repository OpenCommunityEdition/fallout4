// The inline functions and templates of headers that the original's compiler wrote out for TESFlora.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESProduceForm;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/tesforms/objects/tesflora.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESFlora, 41>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory<TESFlora, 41>();
template ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::~ConcreteObjectFormFactory<TESFlora, 41, 21, 3>();
template TESForm * ConcreteFormFactory<TESFlora, 41>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESFlora, 41>::GetFormID() const;
template char const * ConcreteFormFactory<TESFlora, 41>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectType() const;
