// The inline functions and templates of headers that the original's compiler wrote out for BGSGameScriptCommandLineHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamevm.h"
#endif

#ifdef BETAVERSION
template bool BSTSmartPointer<BSScript::IVirtualMachine, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<GameVM, BSTSingletonSDMOpStaticBuffer<GameVM>>>::QInitialized();
#endif
