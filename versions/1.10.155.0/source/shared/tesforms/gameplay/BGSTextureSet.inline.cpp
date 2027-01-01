// The inline functions and templates of headers that the original's compiler wrote out for BGSTextureSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSShaderTextureSet;
class __declspec(dllexport) BSTextureSet;
class __declspec(dllexport) BGSTextureSet;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsshadertextureset.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<BGSTextureSet, 9>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<BGSTextureSet, 9>::Create();
template ENUM_FORM_ID ConcreteFormFactory<BGSTextureSet, 9>::GetFormID() const;
template char const * ConcreteFormFactory<BGSTextureSet, 9>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSTextureSet, 9, 35, 4>::GetObjectType() const;
