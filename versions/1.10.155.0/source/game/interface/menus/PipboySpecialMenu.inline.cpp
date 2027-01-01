// The inline functions and templates of headers that the original's compiler wrote out for PipboySpecialMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PipboyDataManager;

#include "bscore/bsstring.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyspecialdata.h"

template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> * PipboyObject::GetPrimitiveMember<BSStringT<char, -1, ::DynamicMemoryManagementPol>>(BSFixedString const &);
