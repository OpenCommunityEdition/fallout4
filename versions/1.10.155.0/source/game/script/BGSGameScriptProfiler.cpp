#include "bssystem/bsfixedstring.h"
#include "game/script/bgsgamescriptprofiler.local.h"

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
