#include <string.h>
#include "bscore/bsstring.h"
#include "sdk/jsoncpp/include/json/json.h"

namespace BGSJSONUtil { extern const char *TYPE_ARRAYTYPE_JSON_VALUE; }
namespace BGSJSONUtil { extern const char *TYPE_ARRAY_JSON_VALUE; }
namespace BGSJSONUtil { extern const char *TYPE_JSON_NAME; }
namespace { extern const char *TYPE_TUPLE_JSON_VALUE; }
namespace { extern const char *MAX_JSON_NAME; }
namespace { extern const char *MIN_JSON_NAME; }
namespace { extern const char *PRECISION_JSON_NAME; }
namespace { extern const char *SLIDER_JSON_NAME; }
namespace { extern const char *TYPE_FLOAT_JSON_VALUE; }
namespace BGSJSONUtil { extern const char *TUPLE_FIRST_JSON_NAME; }
namespace BGSJSONUtil { extern const char *TUPLE_SECOND_JSON_NAME; }
namespace { extern const char *DEPENDENCY_INVERSE_JSON_NAME; }
namespace BGSJSONUtil { extern const char *ENUMERATION_JSON_NAME; }
namespace { extern const char *GROUPING_JSON_NAME; }
namespace { extern const char *DEPENDENCY_JSON_NAME; }
namespace { extern const char *FRIENDLY_NAME_JSON_NAME; }
namespace { extern const char *DESCRIPTION_JSON_NAME; }

namespace BGSJSONUtil {

Json::Value &CreateFloatType(Json::Value &arValue) {
    arValue[TYPE_JSON_NAME] = Json::Value(TYPE_FLOAT_JSON_VALUE);
    return arValue;
}

bool GetIsTupleArrayType(Json::Value &arHelpData) {
    bool bret = false;
    if (arHelpData.isMember(TYPE_JSON_NAME)) {
        const char *ptype = arHelpData[TYPE_JSON_NAME].asCString();
        if (ptype) {
            bret = !BSstricmp(ptype, TYPE_ARRAY_JSON_VALUE);
            if (bret) {
                if (arHelpData.isMember(TYPE_ARRAYTYPE_JSON_VALUE))
                    ptype = arHelpData[TYPE_ARRAYTYPE_JSON_VALUE].asCString();
                if (ptype)
                    bret = !BSstricmp(ptype, TYPE_TUPLE_JSON_VALUE);
            }
        }
    }
    return bret;
}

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

Json::Value &AddSliderData(Json::Value &arValue, float afMin, float afMax, unsigned int auiPrec) {
    Json::Value wip;
    wip[MIN_JSON_NAME] = Json::Value(afMin);
    wip[MAX_JSON_NAME] = Json::Value(afMax);
    wip[PRECISION_JSON_NAME] = Json::Value(auiPrec);
    arValue[SLIDER_JSON_NAME] = wip;
    return arValue;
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
