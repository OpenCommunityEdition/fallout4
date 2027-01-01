#include "sdk/jsoncpp/include/json/json.h"

namespace BGSJSONUtil { extern const char *TUPLE_FIRST_JSON_NAME; }
namespace BGSJSONUtil { extern const char *TUPLE_SECOND_JSON_NAME; }
namespace { extern const char *DEPENDENCY_INVERSE_JSON_NAME; }

namespace BGSJSONUtil {

const Json::Value &GetTupleArrayFirstType(const Json::Value &arHelpData) {
    return arHelpData[TUPLE_FIRST_JSON_NAME];
}

const Json::Value &GetTupleArraySecondType(const Json::Value &arHelpData) {
    return arHelpData[TUPLE_SECOND_JSON_NAME];
}

bool GetDependencyInverse(Json::Value &arGroup) {
    return arGroup.isMember(DEPENDENCY_INVERSE_JSON_NAME);
}

}  // namespace BGSJSONUtil
