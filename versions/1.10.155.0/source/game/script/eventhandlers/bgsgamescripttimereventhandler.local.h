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
    ScriptTimer(const GameScript::Internal::ScriptTimer &);
public:
    ScriptTimer(unsigned int auiTargetTime, unsigned int uiTimerID, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
private:
    GameScript::Internal::ScriptTimer & operator=(const GameScript::Internal::ScriptTimer &);
public:
    unsigned int uiTargetTime;  // 0x4
    unsigned int uiTimerID;  // 0x8
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pObject;  // 0x10
};

}  // namespace Internal

namespace `anonymous-namespace' {

class FindTimerItemWithObjectAndIDFunctor {
    FindTimerItemWithObjectAndIDFunctor(const GameScript::`anonymous-namespace'::FindTimerItemWithObjectAndIDFunctor &);
public:
    FindTimerItemWithObjectAndIDFunctor(unsigned int, const BSScript::Object &);
    bool operator()(const BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &) const;
    bool QFound() const;
private:
    GameScript::`anonymous-namespace'::FindTimerItemWithObjectAndIDFunctor & operator=(const GameScript::`anonymous-namespace'::FindTimerItemWithObjectAndIDFunctor &);
    const BSScript::Object & TargetObj;  // 0x0
    const unsigned int uiTimerID;  // 0x8
    bool bFound;  // 0xc
};

class RemoveTimerItemWithObjectFunctor {
    RemoveTimerItemWithObjectFunctor(const GameScript::`anonymous-namespace'::RemoveTimerItemWithObjectFunctor &);
public:
    RemoveTimerItemWithObjectFunctor(const BSScript::Object &);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &, bool &) const;
private:
    GameScript::`anonymous-namespace'::RemoveTimerItemWithObjectFunctor & operator=(const GameScript::`anonymous-namespace'::RemoveTimerItemWithObjectFunctor &);
    const BSScript::Object & TargetObj;  // 0x0
};

class ScriptTimerRelayFunctor {
    ScriptTimerRelayFunctor(const GameScript::`anonymous-namespace'::ScriptTimerRelayFunctor &);
public:
    ScriptTimerRelayFunctor(const BSScript::Object &, const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> &, bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount> &);
private:
    GameScript::`anonymous-namespace'::ScriptTimerRelayFunctor & operator=(const GameScript::`anonymous-namespace'::ScriptTimerRelayFunctor &);
    const BSScript::Object & TargetObject;  // 0x0
    const BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(unsigned int,float)> & RelayFunctor;  // 0x8
    bool IsGameTime;  // 0x10
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
