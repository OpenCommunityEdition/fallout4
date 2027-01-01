#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVMSaveLoadInterface; class IVirtualMachine; class Object; class Variable; }
namespace GameScript { namespace Internal { class AnimationCallbacks; class CallbackList; }}

namespace GameScript {

namespace {

class AnimationEventArguments {
public:
    AnimationEventArguments(const AnimationEventArguments &);
    AnimationEventArguments(const TESObjectREFR *, const BSFixedString &, BSScript::IVirtualMachine &);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    AnimationEventArguments &operator=(const AnimationEventArguments &);
    const TESObjectREFR *pSender;
    BSFixedString sEventName;
    BSScript::IVirtualMachine &rVM;
};

template <class T, class U>
class SaveMapFunctor {
    SaveMapFunctor(const SaveMapFunctor<T, U> &);
public:
    SaveMapFunctor(const BSScript::IVMSaveLoadInterface &, BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const T &, const U &);
private:
    SaveMapFunctor<T, U> &operator=(const SaveMapFunctor<T, U> &);
    bool bSuccess;
    BSStorage &rkStorage;
    const BSScript::IVMSaveLoadInterface &kSaveLoadInterface;
};

template <class T>
class SaveArrayFunctor {
    // TODO SaveArrayFunctor: DEPENDENT SaveArrayFunctor(const SaveArrayFunctor<T> &)
    // TODO SaveArrayFunctor: DEPENDENT SaveArrayFunctor(BSStorage &)
    // TODO QSuccess: DEPENDENT QSuccess()
public:
    BSContainer::ForEachResult operator()(const T &);
private:
    SaveArrayFunctor<T> &operator=(const SaveArrayFunctor<T> &);
    // TODO bSuccess: its type differs between instantiations, such as bool
    BSStorage &rkStorage;
};

class CleanupListFunctor {
    CleanupListFunctor(const CleanupListFunctor &);
public:
    CleanupListFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<Internal::CallbackList, BSTSmartPointerIntrusiveRefCount> &, bool &) const;
private:
    CleanupListFunctor &operator=(const CleanupListFunctor &);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spTargetObj;
};

class CleanupCallbacksFunctor {
    CleanupCallbacksFunctor(const CleanupCallbacksFunctor &);
public:
    CleanupCallbacksFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> &, bool &);
private:
    CleanupCallbacksFunctor &operator=(const CleanupCallbacksFunctor &);
    BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> RemovedCallbacks;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spTargetObj;
};

}  // namespace

}  // namespace GameScript
