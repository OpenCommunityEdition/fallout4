// The inline functions and templates of headers that the original's compiler wrote out for BGSNativeTerminalForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSNativeTerminalForm;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/bgsnativeterminalform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsterminal.h"

template void TESForm::CopyMember<BGSTerminal>(BGSTerminal *, BGSTerminal *&, TESForm *);
template bool TESForm::InitItemT<BGSTerminal>(BGSTerminal *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<BGSTerminal, TESForm::DefaultFormIDResolver<BGSTerminal>>(BGSTerminal *&, unsigned int &, TESForm *);
template BGSTerminal * TESForm::DefaultFormIDResolver<BGSTerminal>::operator()(unsigned int &);
