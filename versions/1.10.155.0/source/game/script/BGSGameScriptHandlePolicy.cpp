#include "bsscript/bsscriptobject.h"
#include "game/script/bgsgamescripthandlepolicy.h"

namespace GameScript { namespace {

bool IsAliasType(unsigned int auiTypeID) {
    return (auiTypeID - 160 <= 2 || auiTypeID == 165) ? true : false;
}

bool IsActiveEffectType(unsigned int auiTypeID) {
    return (auiTypeID == 163) ? true : false;
}

bool IsInputEnableLayerType(unsigned int auiTypeID) {
    return (auiTypeID == 164) ? true : false;
}

bool IsFormType(unsigned int auiTypeID) {
    return auiTypeID - 160 > 5;
}

}}  // namespace GameScript

namespace GameScript {

BaseHandleReaderWriter::BaseHandleReaderWriter(const BSScript::IObjectHandlePolicy &aHandlePolicy) : TheHandlePolicy(aHandlePolicy) {}

}  // namespace GameScript
