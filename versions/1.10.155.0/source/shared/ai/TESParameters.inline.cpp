// The inline functions and templates of headers that the original's compiler wrote out for TESParameters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
namespace BSScript { struct __declspec(dllexport) IFindBoundObjectFunctor; }
namespace BSScript { class __declspec(dllexport) BoundScript; }
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#ifdef BETAVERSION
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bssystem/bstsmartpointer.h"
#endif

#ifdef BETAVERSION
template bool BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSScript::BoundScript * BSTSmartPointer<BSScript::BoundScript, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
#endif
