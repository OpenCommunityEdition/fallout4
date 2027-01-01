// The inline functions and templates of headers that the original's compiler wrote out for ScrollItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) SpellItem;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/scrollitem.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template ConcreteFormFactory<ScrollItem, 26>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::~ConcreteObjectFormFactory();
template TESForm * ConcreteFormFactory<ScrollItem, 26>::Create();
template ENUM_FORM_ID ConcreteFormFactory<ScrollItem, 26>::GetFormID() const;
template char const * ConcreteFormFactory<ScrollItem, 26>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::GetObjectType() const;
template struct Emit<float (SpellItem::Data::*)() const, &SpellItem::Data::QCastDuration>;
template struct Emit<MagicSystem::Delivery (SpellItem::Data::*)() const, &SpellItem::Data::QDelivery>;
