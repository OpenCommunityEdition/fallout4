// The inline functions and templates of headers that the original's compiler wrote out for BGSHotLoadingSocketServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSSocketError;
class __declspec(dllexport) Main;
class __declspec(dllexport) BSThread;
class __declspec(dllexport) BGSHotLoadingSocketMessage;
class __declspec(dllexport) BGSHotLoadPluginSocketMessage;
#endif

#ifdef BETAVERSION
#include "bscore/bsthread.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bssocketerror.h"
#include "game/misc/main.h"
#endif

#ifdef BETAVERSION
// template BSTSingletonSDM<BGSHotLoadingSocketServer, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BGSHotLoadingSocketServer, BSTSingletonSDMOpStaticBuffer<BGSHotLoadingSocketServer>>>::BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BGSHotLoadingSocketServer>::BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BSTSingletonSDM<BGSHotLoadingSocketServer, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMBase<BSTSDMTraits<BGSHotLoadingSocketServer, BSTSingletonSDMOpStaticBuffer<BGSHotLoadingSocketServer>>>::~BSTSingletonSDMBase();
#endif
#ifndef BETAVERSION
template BSTSingletonSDMOpStaticBuffer<BGSHotLoadingSocketServer>::~BSTSingletonSDMOpStaticBuffer();
#endif
#ifndef BETAVERSION
template BGSHotLoadingSocketServer *& BSTSingletonSDMBase<BSTSDMTraits<BGSHotLoadingSocketServer, BSTSingletonSDMOpStaticBuffer<BGSHotLoadingSocketServer>>>::QInstancePtr();
#endif
#endif
