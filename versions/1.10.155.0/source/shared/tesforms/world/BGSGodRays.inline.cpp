// The inline functions and templates of headers that the original's compiler wrote out for BGSGodRays.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsgodrays.h"

template ConcreteFormFactory<BGSGodRays, 157>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSGodRays, 157>::~ConcreteFormFactory<BGSGodRays, 157>();
template ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::~ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>();
template TESForm * ConcreteFormFactory<BGSGodRays, 157>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSGodRays, 157>::GetFormID() const;
template char const * ConcreteFormFactory<BGSGodRays, 157>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSGodRays, 157, 125, 6>::GetObjectType() const;
