#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bsresource/bsresource.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/uimessagedata.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class ActiveEffect;
class BGSRefAlias;
class BSFixedString;
class BSStorage;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { struct ID; }
namespace BSScript { class ErrorLogger; class IStackCallbackFunctor; class IVirtualMachine; class Variable; }
namespace GameScript { class DelayFunctor; }
namespace REFREventCallbacks { class IEventCallback; }

namespace `anonymous-namespace' {

class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB, public BSTSingletonImplicit<ScriptFoundCallback> {
public:
    ScriptFoundCallback();
    virtual ~ScriptFoundCallback();
    virtual void operator()(const char *, const char *, const BSResource::ID &);
    void SwapScriptSet(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &);
private:
    BSSpinLock kSetLock;  // 0x8
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> kFoundScripts;  // 0x10
};

class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor {
    virtual `anonymous-namespace'::StackCallbackType GetCallbackType() const = 0;
    virtual bool HasCallback() const = 0;
    virtual bool SaveImpl(BSStorage &) const = 0;
    virtual bool LoadImpl(const BSStorage &) = 0;
    virtual void CallImpl(const BSScript::Variable &) = 0;
    BaseCallbackAdapter(const `anonymous-namespace'::BaseCallbackAdapter &);
public:
    BaseCallbackAdapter();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();
    virtual void EndMultiDispatch();
    virtual void operator()(BSScript::Variable);
    virtual bool CanSave() const;
    bool Save(BSStorage &) const;
    static bool LoadAndCreate(const BSStorage &, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::BaseCallbackAdapter & operator=(const `anonymous-namespace'::BaseCallbackAdapter &);
    void IncrementWaiting();
    void DecrementWaitingAndCall();
    BSSpinLock DataLock;  // 0x10
    unsigned int WaitingCalls;  // 0x18
    BSScript::Variable ValueToReturn;  // 0x20
};

class EventCallbackAdapter : public `anonymous-namespace'::BaseCallbackAdapter {
    EventCallbackAdapter(const `anonymous-namespace'::EventCallbackAdapter &);
public:
    EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> &);
    EventCallbackAdapter();
private:
    `anonymous-namespace'::EventCallbackAdapter & operator=(const `anonymous-namespace'::EventCallbackAdapter &);
    virtual `anonymous-namespace'::StackCallbackType GetCallbackType() const;
    virtual bool HasCallback() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &);
    virtual void CallImpl(const BSScript::Variable &);
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spCallback;  // 0x30
};

class LatentCallback : public `anonymous-namespace'::BaseCallbackAdapter {
public:
    struct NoReturnValueTag {
    };
private:
    LatentCallback(const `anonymous-namespace'::LatentCallback &);
public:
    LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, unsigned int, `anonymous-namespace'::LatentCallback::NoReturnValueTag);
    LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, unsigned int);
    LatentCallback();
private:
    `anonymous-namespace'::LatentCallback & operator=(const `anonymous-namespace'::LatentCallback &);
    virtual `anonymous-namespace'::StackCallbackType GetCallbackType() const;
    virtual bool HasCallback() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &);
    virtual void CallImpl(const BSScript::Variable &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x30
    unsigned int StackID;  // 0x38
    bool ReturnAValue;  // 0x3c
};

class UserLogDeleteFunctor {
    UserLogDeleteFunctor(const `anonymous-namespace'::UserLogDeleteFunctor &);
public:
    UserLogDeleteFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString &, BSScript::ErrorLogger *);
private:
    `anonymous-namespace'::UserLogDeleteFunctor & operator=(const `anonymous-namespace'::UserLogDeleteFunctor &);
};

class SaveUserLogFunctor {
    SaveUserLogFunctor(const `anonymous-namespace'::SaveUserLogFunctor &);
public:
    SaveUserLogFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::ErrorLogger *);
private:
    `anonymous-namespace'::SaveUserLogFunctor & operator=(const `anonymous-namespace'::SaveUserLogFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
};

template <class T>
class ForEachCounter {
    // TODO ForEachCounter: DEPENDENT ForEachCounter(const `anonymous-namespace'::ForEachCounter<T> &)
    // TODO ForEachCounter: DEPENDENT ForEachCounter()
    // TODO Reset: DEPENDENT Reset()
    // TODO QCount: DEPENDENT QCount()
public:
    BSContainer::ForEachResult operator()(const T &);
private:
    `anonymous-namespace'::ForEachCounter<T> operator=(const `anonymous-namespace'::ForEachCounter<T> &);
    // TODO uiCount: its type differs between instantiations, such as unsigned int
};

class SaveDelayedFunctorsFunctor {
    SaveDelayedFunctorsFunctor(const `anonymous-namespace'::SaveDelayedFunctorsFunctor &);
public:
    SaveDelayedFunctorsFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::SaveDelayedFunctorsFunctor & operator=(const `anonymous-namespace'::SaveDelayedFunctorsFunctor &);
    bool bSuccess;  // 0x0
    BSStorage & rkStorage;  // 0x8
};

class EventRelayFunctor : public TESObjectREFRDef::IAliasFunctor {
    EventRelayFunctor(const `anonymous-namespace'::EventRelayFunctor &);
public:
    EventRelayFunctor(const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const TESObjectREFR *, BSScript::IVirtualMachine &, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    `anonymous-namespace'::EventRelayFunctor & operator=(const `anonymous-namespace'::EventRelayFunctor &);
    BSFixedString sEventName;  // 0x8
    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & ArgsGenerator;  // 0x10
    const TESObjectREFR * pSender;  // 0x18
    BSScript::IVirtualMachine & rVM;  // 0x20
    const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & EventFilter;  // 0x28
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x30
};

class EffectEventRelayFunctor {
    EffectEventRelayFunctor(const `anonymous-namespace'::EffectEventRelayFunctor &);
public:
    EffectEventRelayFunctor(const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, BSScript::IVirtualMachine &, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    `anonymous-namespace'::EffectEventRelayFunctor & operator=(const `anonymous-namespace'::EffectEventRelayFunctor &);
    BSFixedString sEventName;  // 0x0
    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & ArgsGenerator;  // 0x8
    BSScript::IVirtualMachine & rVM;  // 0x10
    const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & EventFilter;  // 0x18
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCallback;  // 0x20
};

class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

}  // namespace `anonymous-namespace'
