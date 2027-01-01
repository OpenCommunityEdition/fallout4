// The inline functions and templates of headers that the original's compiler wrote out for TESClass.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template ConcreteFormFactory<TESClass, 13>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESClass, 13, 49, 5>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<TESClass, 13>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<TESClass, 13, 49, 5>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<TESClass, 13>::Create();
template ENUM_FORM_ID ConcreteFormFactory<TESClass, 13>::GetFormID() const;
template char const * ConcreteFormFactory<TESClass, 13>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESClass, 13, 49, 5>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESClass, 13, 49, 5>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESClass, 13, 49, 5>::GetObjectType() const;
