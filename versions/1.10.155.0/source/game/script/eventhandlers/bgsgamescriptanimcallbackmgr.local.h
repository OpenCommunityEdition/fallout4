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

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class Variable;
}

namespace GameScript {
namespace Internal {
class AnimationCallbacks;
class CallbackList;
}}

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
    SaveMapFunctor(const BSScript::IVMSaveLoadInterface &akSaveLoadInterface, BSStorage &arkStorage)
        : bSuccess(true), rkStorage(arkStorage), kSaveLoadInterface(akSaveLoadInterface) {}

    bool QSuccess() const { return bSuccess; }

    BSContainer::ForEachResult operator()(const T &, const U &akValue) {
        bSuccess = bSuccess && akValue && akValue->Save(kSaveLoadInterface, rkStorage);
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
private:
    SaveMapFunctor<T, U> &operator=(const SaveMapFunctor<T, U> &);
    bool bSuccess;
    BSStorage &rkStorage;
    const BSScript::IVMSaveLoadInterface &kSaveLoadInterface;
};

template <class T>
class SaveArrayFunctor {
    SaveArrayFunctor(const SaveArrayFunctor<T> &);
public:
    SaveArrayFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

    bool QSuccess() const { return bSuccess; }

    BSContainer::ForEachResult operator()(const T &akValue) {
        bSuccess = bSuccess && akValue && akValue->Save(rkStorage);
        return bSuccess ? BSContainer::Continue : BSContainer::Stop;
    }
private:
    SaveArrayFunctor<T> &operator=(const SaveArrayFunctor<T> &);
    bool bSuccess;
    BSStorage &rkStorage;
};

class CleanupListFunctor {
    CleanupListFunctor(const CleanupListFunctor &);
public:
    CleanupListFunctor(const BSTSmartPointer<BSScript::Object> &);
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSTSmartPointer<Internal::CallbackList> &, bool &) const;
private:
    CleanupListFunctor &operator=(const CleanupListFunctor &);
    BSTSmartPointer<BSScript::Object> spTargetObj;
};

class CleanupCallbacksFunctor {
    CleanupCallbacksFunctor(const CleanupCallbacksFunctor &);
public:
    CleanupCallbacksFunctor(const BSTSmartPointer<BSScript::Object> &);
    BSContainer::ForEachResult operator()(unsigned int, const BSTSmartPointer<Internal::AnimationCallbacks> &, bool &);
private:
    CleanupCallbacksFunctor &operator=(const CleanupCallbacksFunctor &);
    BSTObjectArena<BSTSmartPointer<Internal::AnimationCallbacks>, BSTObjectArenaScrapAlloc, 32> RemovedCallbacks;
    BSTSmartPointer<BSScript::Object> spTargetObj;
};

}  // namespace

}  // namespace GameScript
