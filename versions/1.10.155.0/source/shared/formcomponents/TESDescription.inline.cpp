// The inline functions and templates of headers that the original's compiler wrote out for TESDescription.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESDescription;

#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesdescription.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<bool (TESDataHandler::*)(), &TESDataHandler::GetLoadingFiles>;
