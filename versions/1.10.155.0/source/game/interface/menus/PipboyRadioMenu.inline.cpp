// The inline functions and templates of headers that the original's compiler wrote out for PipboyRadioMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyradiodata.h"

template PipboyPrimitiveValue<float> * PipboyObject::GetPrimitiveMember<float>(BSFixedString const &);
