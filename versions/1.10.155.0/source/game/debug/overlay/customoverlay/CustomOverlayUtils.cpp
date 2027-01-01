#include <functional>
#include "bscore/bssha1.h"
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/debug/overlay/customoverlay/customoverlay.h"
#include "game/debug/overlay/customoverlay/customoverlayproviders.h"
#include "game/debug/overlay/customoverlay/customoverlayutils.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/tesform.h"

namespace CustomOverlay { namespace {

const BSFixedStringCS sUnknownDataSourceErrorC("Unknown data source");

const BSFixedStringCS sJsonNullTypeC("null");

const BSFixedStringCS sJsonIntTypeC("integer");

const BSFixedStringCS sJsonUIntTypeC("uinteger");

const BSFixedStringCS sJsonRealTypeC("real");

const BSFixedStringCS sJsonStringTypeC("string");

const BSFixedStringCS sJsonBooleanTypeC("boolean");

const BSFixedStringCS sJsonArrayTypeC("array");

const BSFixedStringCS sJsonObjectTypeC("object");

const BSFixedStringCS sJsonUnknownTypeC("unknown");

BSFixedStringCS ConvertJsonTypeToString(Json::ValueType aeType) {
    BSFixedStringCS sretVal;
    switch (aeType) {
    case Json::nullValue:
        sretVal = sJsonNullTypeC;
        break;
    case Json::intValue:
        sretVal = sJsonIntTypeC;
        break;
    case Json::uintValue:
        sretVal = sJsonUIntTypeC;
        break;
    case Json::realValue:
        sretVal = sJsonRealTypeC;
        break;
    case Json::stringValue:
        sretVal = sJsonStringTypeC;
        break;
    case Json::booleanValue:
        sretVal = sJsonBooleanTypeC;
        break;
    case Json::arrayValue:
        sretVal = sJsonArrayTypeC;
        break;
    case Json::objectValue:
        sretVal = sJsonObjectTypeC;
        break;
    default:
        sretVal = sJsonUnknownTypeC;
        break;
    }
    return sretVal;
}

}}  // namespace CustomOverlay

namespace CustomOverlay {

// Text in braces, as in "{Provider: data}", is not shown itself.
bool ConvertDisplayText(const char *asSourceText, TESForm *apDataContext, const ICustomOverlay *apOverlay, BSFixedStringCS &arsDisplayText) {
    bool bretVal = true;
    BSFixedString sproviderName;
    BSFixedString sdata;
    if (ParseBindingText(asSourceText, sproviderName, sdata)) {
        IDisplayProvider *pprovider = GetDisplayProvider(sproviderName);
        if (pprovider) {
            bretVal = pprovider->GetDisplayString(apDataContext, apOverlay, sdata, arsDisplayText);
        } else {
            arsDisplayText = sUnknownDataSourceErrorC;
            bretVal = false;
        }
    } else {
        arsDisplayText << asSourceText;
    }
    return bretVal;
}

const BSFixedStringCS semptyTagErrorC("Empty tag found");

const BSFixedStringCS smissingClosingBraceErrorC("Missing closing brace on tag");

}  // namespace CustomOverlay
