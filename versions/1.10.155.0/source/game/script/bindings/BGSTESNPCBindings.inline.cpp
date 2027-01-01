// The inline functions and templates of headers that the original's compiler wrote out for BGSTESNPCBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESNPC;
class __declspec(dllexport) TESActorBaseData;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsscript/bsscripttypetraits.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"

template bool BSScript::SelfTraits<TESNPC>::IsValid(TESNPC *&);
template TESNPC * BSScript::SelfTraits<TESNPC>::TypeToPointer(TESNPC *&);
