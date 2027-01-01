// The inline functions and templates of headers that the original's compiler wrote out for BGSActionData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActionInput;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<const NiPointer<TESObjectREFR> & (ActionInput::*)() const, &ActionInput::QRef>;
template struct Emit<const NiPointer<TESObjectREFR> & (ActionInput::*)() const, &ActionInput::QTargetRef>;
