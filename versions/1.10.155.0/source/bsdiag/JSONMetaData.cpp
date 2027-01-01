#include "sdk/jsoncpp/include/json/json.h"

namespace BGSJSONUtil { extern const char *TUPLE_FIRST_JSON_NAME; }
namespace BGSJSONUtil { extern const char *TUPLE_SECOND_JSON_NAME; }
namespace { extern const char *DEPENDENCY_INVERSE_JSON_NAME; }
namespace BGSJSONUtil { extern const char *ENUMERATION_JSON_NAME; }
namespace { extern const char *GROUPING_JSON_NAME; }
namespace { extern const char *DEPENDENCY_JSON_NAME; }
namespace { extern const char *FRIENDLY_NAME_JSON_NAME; }
namespace { extern const char *DESCRIPTION_JSON_NAME; }

namespace BGSJSONUtil {

const Json::Value &GetTupleArrayFirstType(const Json::Value &arHelpData) {
    return arHelpData[TUPLE_FIRST_JSON_NAME];
}

const Json::Value &GetTupleArraySecondType(const Json::Value &arHelpData) {
    return arHelpData[TUPLE_SECOND_JSON_NAME];
}

unsigned int GetEnumerationCount(const Json::Value &arHelpData) {
    return arHelpData[ENUMERATION_JSON_NAME].size();
}

const char *GetEnumeratedValue(const Json::Value &arHelpData, unsigned int auiIndex) {
    return arHelpData[ENUMERATION_JSON_NAME][auiIndex].asCString();
}

const char *GetGroupName(Json::Value &arGroup) {
    if (arGroup.isMember(GROUPING_JSON_NAME))
        return arGroup[GROUPING_JSON_NAME].asCString();
    return 0;
}

const char *GetDependencyName(Json::Value &arGroup) {
    if (arGroup.isMember(DEPENDENCY_JSON_NAME))
        return arGroup[DEPENDENCY_JSON_NAME].asCString();
    return 0;
}

bool GetDependencyInverse(Json::Value &arGroup) {
    return arGroup.isMember(DEPENDENCY_INVERSE_JSON_NAME);
}

const char *GetNameFromHelpData(Json::Value &arHelpData) {
    if (arHelpData.isMember(FRIENDLY_NAME_JSON_NAME))
        return arHelpData[FRIENDLY_NAME_JSON_NAME].asCString();
    return 0;
}

const char *GetDescriptionFromHelpData(Json::Value &arHelpData) {
    if (arHelpData.isMember(DESCRIPTION_JSON_NAME))
        return arHelpData[DESCRIPTION_JSON_NAME].asCString();
    return 0;
}

}  // namespace BGSJSONUtil
