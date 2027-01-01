#include "bsscript/bsscriptinternalifunccallquery.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptprofiler.local.h"

extern BSFixedString sUninitializedC;

namespace GameScript { namespace {

const BSFixedString &RawProfileCallQuery::GetScriptName() const {
    return sScriptName;
}

const BSFixedString &RawProfileCallQuery::GetStateName() const {
    return sStateName;
}

const BSFixedString &RawProfileCallQuery::GetFunctionName() const {
    return sFunctionName;
}

ProfileCallQueryTranslator::ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery,
                                                       BSTSmartPointerIntrusiveRefCount> &akQuery) : kQuery(akQuery), bQueryCalled(false),
                                                       sScriptName(sUninitializedC), sStateName(sUninitializedC),
                                                       sFunctionName(sUninitializedC) {}

const BSFixedString &ProfileCallQueryTranslator::GetScriptName() const {
    CallQuery();
    return sScriptName;
}

const BSFixedString &ProfileCallQueryTranslator::GetStateName() const {
    CallQuery();
    return sStateName;
}

const BSFixedString &ProfileCallQueryTranslator::GetFunctionName() const {
    CallQuery();
    return sFunctionName;
}

}}  // namespace GameScript
