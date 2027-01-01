// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationRefRadius.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSAIWorldLocationRefRadius;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationrefradius.h"
#include "shared/ai/bgstypeditem.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::BGSTypedItem();
template BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::~BGSTypedItem();
template struct Emit<float (*)(float, float), &BSMAX>;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::QType() const;
