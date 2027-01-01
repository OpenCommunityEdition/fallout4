#pragma once
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptprofiler.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { namespace Internal { class IFuncCallQuery; }}

namespace GameScript {

namespace `anonymous-namespace' {

class RawProfileCallQuery : public GameScript::Internal::IProfileCallQuery {
    RawProfileCallQuery(const GameScript::`anonymous-namespace'::RawProfileCallQuery &);
public:
    RawProfileCallQuery(const BSScript::Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &);
    virtual void GetSelfVariable(BSScript::Variable &) const;
    virtual const BSFixedString & GetScriptName() const;
    virtual const BSFixedString & GetStateName() const;
    virtual const BSFixedString & GetFunctionName() const;
private:
    GameScript::`anonymous-namespace'::RawProfileCallQuery & operator=(const GameScript::`anonymous-namespace'::RawProfileCallQuery &);
    BSScript::Variable kSelfVar;  // 0x8
    BSFixedString sScriptName;  // 0x18
    BSFixedString sStateName;  // 0x20
    BSFixedString sFunctionName;  // 0x28
};

class ProfileCallQueryTranslator : public GameScript::Internal::IProfileCallQuery {
    ProfileCallQueryTranslator(const GameScript::`anonymous-namespace'::ProfileCallQueryTranslator &);
public:
    ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetSelfVariable(BSScript::Variable &) const;
    virtual const BSFixedString & GetScriptName() const;
    virtual const BSFixedString & GetStateName() const;
    virtual const BSFixedString & GetFunctionName() const;
private:
    GameScript::`anonymous-namespace'::ProfileCallQueryTranslator & operator=(const GameScript::`anonymous-namespace'::ProfileCallQueryTranslator &);
    void CallQuery() const;
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> kQuery;  // 0x8
    bool bQueryCalled;  // 0x10
    BSScript::Variable kSelfVar;  // 0x18
    BSFixedString sScriptName;  // 0x28
    BSFixedString sStateName;  // 0x30
    BSFixedString sFunctionName;  // 0x38
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
