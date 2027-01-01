// The inline functions and templates of headers that the original's compiler wrote out for BGSLightingTemplate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) INTERIOR_DATA;
class __declspec(dllexport) BGSDirectionalAmbientLightingColors;

#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/tesobjectcell.h"

template bool TESForm::InitItemT<BGSGodRays>(BGSGodRays *&, unsigned int &);
template ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<BGSLightingTemplate, 112>::GetFormID() const;
template char const * ConcreteFormFactory<BGSLightingTemplate, 112>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSLightingTemplate, 112, 87, 7>::GetObjectType() const;
