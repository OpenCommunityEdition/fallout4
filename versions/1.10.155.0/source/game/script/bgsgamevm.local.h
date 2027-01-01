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
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { struct ID; }
namespace BSScript { class ErrorLogger; class IStackCallbackFunctor; class IVirtualMachine; class Variable; }
namespace GameScript { class DelayFunctor; }
namespace REFREventCallbacks { class IEventCallback; }

namespace {

class ScriptFoundCallback : public BSResource::ArchiveFoundStreamCB, public BSTSingletonImplicit<ScriptFoundCallback> {
public:
    ScriptFoundCallback();
    virtual ~ScriptFoundCallback();
    virtual void operator()(const char *, const char *, const BSResource::ID &);
    void SwapScriptSet(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &);
private:
    BSSpinLock kSetLock;
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> kFoundScripts;
};

enum StackCallbackType {
    NO_CALLBACK,
    EVENT_CALLBACK,
    LATENT_CALLBACK,
    MAX_CALLBACK,
};

class BaseCallbackAdapter : public BSScript::IStackCallbackFunctor {
    virtual StackCallbackType GetCallbackType() const = 0;
    virtual bool HasCallback() const = 0;
    virtual bool SaveImpl(BSStorage &) const = 0;
    virtual bool LoadImpl(const BSStorage &) = 0;
    virtual void CallImpl(const BSScript::Variable &) = 0;
    BaseCallbackAdapter(const BaseCallbackAdapter &);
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
    BaseCallbackAdapter &operator=(const BaseCallbackAdapter &);
    void IncrementWaiting();
    void DecrementWaitingAndCall();
    BSSpinLock DataLock;
    unsigned int WaitingCalls;
    BSScript::Variable ValueToReturn;
};

class EventCallbackAdapter : public BaseCallbackAdapter {
    EventCallbackAdapter(const EventCallbackAdapter &);
public:
    EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> &);
    EventCallbackAdapter();
private:
    EventCallbackAdapter &operator=(const EventCallbackAdapter &);
    virtual StackCallbackType GetCallbackType() const;
    virtual bool HasCallback() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &);
    virtual void CallImpl(const BSScript::Variable &);
    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spCallback;
};

class LatentCallback : public BaseCallbackAdapter {
public:
    struct NoReturnValueTag {
    };
private:
    LatentCallback(const LatentCallback &);
public:
    LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, unsigned int, NoReturnValueTag);
    LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &, unsigned int);
    LatentCallback();
private:
    LatentCallback &operator=(const LatentCallback &);
    virtual StackCallbackType GetCallbackType() const;
    virtual bool HasCallback() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &);
    virtual void CallImpl(const BSScript::Variable &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    unsigned int StackID;
    bool ReturnAValue;
};

class UserLogDeleteFunctor {
    UserLogDeleteFunctor(const UserLogDeleteFunctor &);
public:
    UserLogDeleteFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString &, BSScript::ErrorLogger *);
private:
    UserLogDeleteFunctor &operator=(const UserLogDeleteFunctor &);
};

class SaveUserLogFunctor {
    SaveUserLogFunctor(const SaveUserLogFunctor &);
public:
    SaveUserLogFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSFixedString &, const BSScript::ErrorLogger *);
private:
    SaveUserLogFunctor &operator=(const SaveUserLogFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

template <class T>
class ForEachCounter {
    // TODO ForEachCounter: DEPENDENT ForEachCounter(const ForEachCounter<T> &)
    // TODO ForEachCounter: DEPENDENT ForEachCounter()
    // TODO Reset: DEPENDENT Reset()
    // TODO QCount: DEPENDENT QCount()
public:
    BSContainer::ForEachResult operator()(const T &);
private:
    ForEachCounter<T> operator=(const ForEachCounter<T> &);
    // TODO uiCount: its type differs between instantiations, such as unsigned int
};

class SaveDelayedFunctorsFunctor {
    SaveDelayedFunctorsFunctor(const SaveDelayedFunctorsFunctor &);
public:
    SaveDelayedFunctorsFunctor(BSStorage &);
    bool QSuccess() const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> &);
private:
    SaveDelayedFunctorsFunctor &operator=(const SaveDelayedFunctorsFunctor &);
    bool bSuccess;
    BSStorage &rkStorage;
};

class EventRelayFunctor : public TESObjectREFRDef::IAliasFunctor {
    EventRelayFunctor(const EventRelayFunctor &);
public:
    EventRelayFunctor(const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, const TESObjectREFR *, BSScript::IVirtualMachine &, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    EventRelayFunctor &operator=(const EventRelayFunctor &);
    BSFixedString sEventName;
    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &ArgsGenerator;
    const TESObjectREFR *pSender;
    BSScript::IVirtualMachine &rVM;
    const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &EventFilter;
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCallback;
};

class EffectEventRelayFunctor {
    EffectEventRelayFunctor(const EffectEventRelayFunctor &);
public:
    EffectEventRelayFunctor(const BSFixedString &, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &, BSScript::IVirtualMachine &, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
private:
    EffectEventRelayFunctor &operator=(const EffectEventRelayFunctor &);
    BSFixedString sEventName;
    const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &ArgsGenerator;
    BSScript::IVirtualMachine &rVM;
    const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> &EventFilter;
    BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCallback;
};

class ExitToMainMenuCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

}  // namespace
