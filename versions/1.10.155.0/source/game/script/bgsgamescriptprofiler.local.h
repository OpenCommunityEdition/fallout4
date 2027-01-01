#pragma once
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptprofiler.h"

template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { namespace Internal { class IFuncCallQuery; }}

namespace GameScript {

namespace {

class RawProfileCallQuery : public Internal::IProfileCallQuery {
    RawProfileCallQuery(const RawProfileCallQuery &);
public:
    RawProfileCallQuery(const BSScript::Variable &, const BSFixedString &, const BSFixedString &, const BSFixedString &);
    virtual void GetSelfVariable(BSScript::Variable &) const;
    virtual const BSFixedString &GetScriptName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual const BSFixedString &GetFunctionName() const;
private:
    RawProfileCallQuery &operator=(const RawProfileCallQuery &);
    BSScript::Variable kSelfVar;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

class ProfileCallQueryTranslator : public Internal::IProfileCallQuery {
    ProfileCallQueryTranslator(const ProfileCallQueryTranslator &);
public:
    ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> &);
    virtual void GetSelfVariable(BSScript::Variable &) const;
    virtual const BSFixedString &GetScriptName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual const BSFixedString &GetFunctionName() const;
private:
    ProfileCallQueryTranslator &operator=(const ProfileCallQueryTranslator &);
    void CallQuery() const;
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> kQuery;
    bool bQueryCalled;
    BSScript::Variable kSelfVar;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

}  // namespace

}  // namespace GameScript
