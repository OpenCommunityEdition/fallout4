// The inline functions and templates of headers that the original's compiler wrote out for BGSScriptObjectBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) TypeInfo; }
namespace BSScript { class __declspec(dllexport) Variable; }
namespace BSScript { class __declspec(dllexport) Array; }

#include "bscore/bsautolock.h"
#include "bsscript/bsscriptarray.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bstsmartpointer.h"

template BSAutoLock<BSScript::Array, BSAutoLockDefaultPolicy>::BSAutoLock(BSScript::Array &);
template BSAutoLockDefaultPolicy<BSScript::Array>::BSAutoLockDefaultPolicy<BSScript::Array>();
template BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount> const &);
template BSAutoLock<BSScript::Array, BSAutoLockDefaultPolicy>::~BSAutoLock<BSScript::Array, BSAutoLockDefaultPolicy>();
template BSAutoLockDefaultPolicy<BSScript::Array>::~BSAutoLockDefaultPolicy<BSScript::Array>();
template BSScript::Array & BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSScript::Array * BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Acquire(BSScript::Array *);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Lock(BSScript::Array &);
template void BSAutoLockDefaultPolicy<BSScript::Array>::Unlock(BSScript::Array &);
