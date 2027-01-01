// The inline functions and templates of headers that the original's compiler wrote out for TESLandTexture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/teslandtexture.h"

template ConcreteFormFactory<TESLandTexture, 23>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESLandTexture, 23>::~ConcreteFormFactory<TESLandTexture, 23>();
template ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::~ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>();
template ENUM_FORM_ID ConcreteFormFactory<TESLandTexture, 23>::GetFormID() const;
template char const * ConcreteFormFactory<TESLandTexture, 23>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESLandTexture, 23, 24, 4>::GetObjectType() const;
