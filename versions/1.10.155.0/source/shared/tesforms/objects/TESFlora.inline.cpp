// The inline functions and templates of headers that the original's compiler wrote out for TESFlora.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESProduceForm;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/tesforms/objects/tesflora.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESFlora, 41>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESFlora, 41>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESFlora, 41>::GetFormID() const;
template char const * ConcreteFormFactory<TESFlora, 41>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESFlora, 41, 21, 3>::GetObjectType() const;
