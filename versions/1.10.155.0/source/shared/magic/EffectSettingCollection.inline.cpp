// The inline functions and templates of headers that the original's compiler wrote out for EffectSettingCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) EffectSetting;

#include "bscore/bssimplelist.h"
#include "bscore/bsstring.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/magic/effectsetting.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<int (*)(const char *, const char *), &BSstrcmp>;
template void BSSimpleList<EffectSetting *>::Insert(EffectSetting *, int (*)(EffectSetting *, EffectSetting *), BSSimpleList<EffectSetting *> * (*)(EffectSetting *, void *), void *);
template bool BSSimpleList<EffectSetting *>::IsEmpty() const;
template bool BSSimpleList<EffectSetting *>::IsInList(EffectSetting *const &) const;
