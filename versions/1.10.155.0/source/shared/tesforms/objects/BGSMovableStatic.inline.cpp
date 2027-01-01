// The inline functions and templates of headers that the original's compiler wrote out for BGSMovableStatic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectSTAT;
class __declspec(dllexport) BGSMovableStatic;

#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/bgsmovablestatic.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectstat.h"

template ConcreteFormFactory<BGSMovableStatic, 38>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSMovableStatic, 38>::~ConcreteFormFactory<BGSMovableStatic, 38>();
template ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::~ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>();
template TESForm * ConcreteFormFactory<BGSMovableStatic, 38>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSMovableStatic, 38>::GetFormID() const;
template char const * ConcreteFormFactory<BGSMovableStatic, 38>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSMovableStatic, 38, 42, 3>::GetObjectType() const;
