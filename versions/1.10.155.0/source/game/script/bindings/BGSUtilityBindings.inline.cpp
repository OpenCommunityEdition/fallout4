// The inline functions and templates of headers that the original's compiler wrote out for BGSUtilityBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#ifdef BETAVERSION
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

template void BSScript::IVirtualMachine::PostErrorToLogger<char const[78]>(char const (&)[78], unsigned int, BSScript::ErrorLogger::Severity) const;
