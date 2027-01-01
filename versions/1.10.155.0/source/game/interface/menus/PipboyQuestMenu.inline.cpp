// The inline functions and templates of headers that the original's compiler wrote out for PipboyQuestMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyquestdata.h"
#include "game/interface/pipboyvalue.h"
#include "shared/tesforms/character/bgsbasealias.h"

template PipboyPrimitiveValue<BSFixedString> * BSBetaDyncast<PipboyPrimitiveValue<BSFixedString> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<int> * PipboyObject::GetPrimitiveMember<int>(BSFixedString const &);
template PipboyPrimitiveValue<BSFixedString> * PipboyObject::GetPrimitiveMember<BSFixedString>(BSFixedString const &);
