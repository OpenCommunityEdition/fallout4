#pragma once
#include <functional>

class BSFixedString;
class BSFixedStringCS;
class TESForm;
namespace Json { class Value; }

namespace CustomOverlay {

enum ComparisonType {
    Equal,
    NotEqual,
    GreaterThan,
    LessThan,
    GreaterOrEqual,
    LessOrEqual,
};

enum FindBehavior {
    FindFirst,
    FindLast,
};

class ICustomOverlay;

BSFixedString GetJsonString(const Json::Value &aValue, const char *asName, const BSFixedString &asDefault, const std::function<void(const char *)> &aOutputError);
BSFixedStringCS GetJsonStringCS(const Json::Value &aValue, const char *asName, const BSFixedStringCS &asDefault, const std::function<void(const char *)> &aOutputError);
unsigned int GetJsonUInt(const Json::Value &aValue, const char *asName, unsigned int auiDefault, const std::function<void(const char *)> &aOutputError);
int GetJsonInt(const Json::Value &aValue, const char *asName, int aiDefault, const std::function<void(const char *)> &aOutputError);
float GetJsonFloat(const Json::Value &aValue, const char *asName, float afDefault, const std::function<void(const char *)> &aOutputError);

bool EnsureWSTerminated(const char *asString, unsigned __int64 auiPosition, unsigned __int64 auiLength);
bool IncrementToFirstNonWS(const char *asString, const char acCharToMatch, unsigned __int64 &aruiCurrentPosition, const unsigned __int64 auiBufferLength);
bool GetStringUntilAndTrim(char *asString, const char *asSeparators, FindBehavior aeBehavior, unsigned __int64 &arPosition, unsigned __int64 auiLength,
                           BSFixedString &arsResult);
bool ParseBindingText(const char *asText, BSFixedString &arsProvider, BSFixedString &arsData);
bool ReplaceTags(const char *asText, BSFixedStringCS &arsResult, const std::function<bool(const BSFixedString &, BSFixedStringCS &)> &aReplace);
bool ConvertDisplayText(const char *asText, TESForm *apContext, const ICustomOverlay *apOverlay, BSFixedStringCS &arsResult);
bool ParseComparisonString(const char *asString, BSFixedString &arsLeft, BSFixedString &arsRight, ComparisonType &aeType);
bool SplitOnWSAndTrim(const char *asString, BSFixedString &arsFirst, BSFixedString &arsRest);

}  // namespace CustomOverlay
