#pragma once
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class Object; }
namespace GameScript { namespace Internal { class ScriptTimer; }}

namespace GameScript {

namespace Internal {

class ScriptTimer : public BSIntrusiveRefCounted {
    ScriptTimer(const ScriptTimer &);
public:
    ScriptTimer(unsigned int auiTargetTime, unsigned int uiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
private:
    ScriptTimer &operator=(const ScriptTimer &);
public:
    unsigned int uiTargetTime;
    unsigned int uiTimerID;
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;
};

}  // namespace Internal

namespace {

class FindTimerItemWithObjectAndIDFunctor {
    FindTimerItemWithObjectAndIDFunctor(const FindTimerItemWithObjectAndIDFunctor &);
public:
    FindTimerItemWithObjectAndIDFunctor(unsigned int, const BSScript::Object &);
    bool operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &) const;
    bool QFound() const;
private:
    FindTimerItemWithObjectAndIDFunctor &operator=(const FindTimerItemWithObjectAndIDFunctor &);
    const BSScript::Object &TargetObj;
    const unsigned int uiTimerID;
    bool bFound;
};

class RemoveTimerItemWithObjectFunctor {
    RemoveTimerItemWithObjectFunctor(const RemoveTimerItemWithObjectFunctor &);
public:
    RemoveTimerItemWithObjectFunctor(const BSScript::Object &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &, bool &) const;
private:
    RemoveTimerItemWithObjectFunctor &operator=(const RemoveTimerItemWithObjectFunctor &);
    const BSScript::Object &TargetObj;
};

class ScriptTimerRelayFunctor {
    ScriptTimerRelayFunctor(const ScriptTimerRelayFunctor &);
public:
    ScriptTimerRelayFunctor(const BSScript::Object &, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &, bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &);
private:
    ScriptTimerRelayFunctor &operator=(const ScriptTimerRelayFunctor &);
    const BSScript::Object &TargetObject;
    const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &RelayFunctor;
    bool IsGameTime;
};

}  // namespace

}  // namespace GameScript
