// The inline functions and templates of headers that the original's compiler wrote out for TESParameters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSScript { class __declspec(dllexport) BoundScript; }
#endif

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptboundscript.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
template bool BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSScript::BoundScript * BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
#endif
