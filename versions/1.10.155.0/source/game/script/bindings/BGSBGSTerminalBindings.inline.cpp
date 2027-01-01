// The inline functions and templates of headers that the original's compiler wrote out for BGSBGSTerminalBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/objects/bgsterminal.h"

template bool BSScript::SelfTraits<BGSTerminal>::IsValid(BGSTerminal *&);
template BGSTerminal * BSScript::SelfTraits<BGSTerminal>::TypeToPointer(BGSTerminal *&);
