// The inline functions and templates of headers that the original's compiler wrote out for BGSScriptObjectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) TypeInfo; }
namespace BSScript { class __declspec(dllexport) Object; }
namespace BSScript { class __declspec(dllexport) Variable; }
namespace BSScript { class __declspec(dllexport) Array; }

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstscrapstlallocator.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptutils.h"

template void BSScript::ArrayWrapper<BSScript::Variable>::GetArrayCopy<BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator> &, BSScript::IVirtualMachine &) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[55]>(char const (&)[55], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[56]>(char const (&)[56], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[58]>(char const (&)[58], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[62]>(char const (&)[62], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[63]>(char const (&)[63], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[65]>(char const (&)[65], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[69]>(char const (&)[69], unsigned int, BSScript::ErrorLogger::Severity) const;
template void BSScript::IVirtualMachine::PostErrorToLogger<char const[75]>(char const (&)[75], unsigned int, BSScript::ErrorLogger::Severity) const;
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::IVirtualMachine &);
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::ArrayWrapper<BSScript::Variable> const &);
template BSScript::ArrayWrapper<BSScript::Variable>::ArrayWrapper(BSScript::Variable const &, BSScript::IVirtualMachine &);
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Array &);
template BSAutoLockDefaultPolicy<BSScript::Array>::BSAutoLockDefaultPolicy();
template BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Object, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSAutoLock<BSScript::Array, ::BSAutoLockDefaultPolicy>::~BSAutoLock();
template BSAutoLockDefaultPolicy<BSScript::Array>::~BSAutoLockDefaultPolicy();
template BSScript::Array & BSTSmartPointer<BSScript::Array, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Array * BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Acquire(BSScript::Array *);
template bool BSScript::SelfTraits<BSScript::Object>::IsValid(BSScript::Object *&);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Lock(BSScript::Array &);
template BSScript::Object * BSScript::SelfTraits<BSScript::Object>::TypeToPointer(BSScript::Object *&);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Unlock(BSScript::Array &);
