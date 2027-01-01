// The inline functions and templates of headers that the original's compiler wrote out for FormComponentCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "shared/formcomponents/bgsfeatureditemmessage.h"
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/bgspreviewtransform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"

template BGSFeaturedItemMessage * TESForm::GetFormComponentT<BGSFeaturedItemMessage>();
template BGSForcedLocRefType * TESForm::GetFormComponentT<BGSForcedLocRefType>();
template BGSNativeTerminalForm * TESForm::GetFormComponentT<BGSNativeTerminalForm>();
template BGSPreviewTransform * TESForm::GetFormComponentT<BGSPreviewTransform>();
template BGSPropertySheet * TESForm::GetFormComponentT<BGSPropertySheet>();
template BGSSoundTagComponent * TESForm::GetFormComponentT<BGSSoundTagComponent>();
template BGSMod::Filter::Source * TESForm::GetFormComponentT<BGSMod::Filter::Source>();
template TESContainer * TESForm::GetFormComponentT<TESContainer>();
