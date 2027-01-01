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

namespace `anonymous-namespace' {

class AnimationEventArguments {
public:
    AnimationEventArguments(const GameScript::`anonymous-namespace'::AnimationEventArguments &);
    AnimationEventArguments(const TESObjectREFR *, const BSFixedString &, BSScript::IVirtualMachine &);
    bool operator()(BSScrapArray<BSScript::Variable> &) const;
private:
    GameScript::`anonymous-namespace'::AnimationEventArguments & operator=(const GameScript::`anonymous-namespace'::AnimationEventArguments &);
    const TESObjectREFR * pSender;  // 0x0
    BSFixedString sEventName;  // 0x8
    BSScript::IVirtualMachine & rVM;  // 0x10
};

template <class T, class U>
class SaveMapFunctor {
    SaveMapFunctor(const GameScript::`anonymous-namespace'::SaveMapFunctor<T, U> &);
public:
    SaveMapFunctor(const BSScript::IVMSaveLoadInterface &, BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const T &, const U &);
private:
    GameScript::`anonymous-namespace'::SaveMapFunctor<T, U> & operator=(const GameScript::`anonymous-namespace'::SaveMapFunctor<T, U> &);
    bool bSuccess;
    BSStorage & rkStorage;
    const BSScript::IVMSaveLoadInterface & kSaveLoadInterface;
};

template <class T>
class SaveArrayFunctor {
    // TODO SaveArrayFunctor: DEPENDENT SaveArrayFunctor(const GameScript::`anonymous-namespace'::SaveArrayFunctor<T> &)
    // TODO SaveArrayFunctor: DEPENDENT SaveArrayFunctor(BSStorage &)
    // TODO QSuccess: DEPENDENT QSuccess()
public:
    BSContainer::ForEachResult operator()(const T &);
private:
    GameScript::`anonymous-namespace'::SaveArrayFunctor<T> & operator=(const GameScript::`anonymous-namespace'::SaveArrayFunctor<T> &);
    // TODO bSuccess: its type differs between instantiations, such as bool
    BSStorage & rkStorage;
};

class CleanupListFunctor {
    CleanupListFunctor(const GameScript::`anonymous-namespace'::CleanupListFunctor &);
public:
    CleanupListFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<GameScript::Internal::CallbackList, BSTSmartPointerIntrusiveRefCount> &, bool &) const;
private:
    GameScript::`anonymous-namespace'::CleanupListFunctor & operator=(const GameScript::`anonymous-namespace'::CleanupListFunctor &);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spTargetObj;  // 0x0
};

class CleanupCallbacksFunctor {
    CleanupCallbacksFunctor(const GameScript::`anonymous-namespace'::CleanupCallbacksFunctor &);
public:
    CleanupCallbacksFunctor(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> &, bool &);
private:
    GameScript::`anonymous-namespace'::CleanupCallbacksFunctor & operator=(const GameScript::`anonymous-namespace'::CleanupCallbacksFunctor &);
    BSTObjectArena<BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> RemovedCallbacks;  // 0x0
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spTargetObj;  // 0x40
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
