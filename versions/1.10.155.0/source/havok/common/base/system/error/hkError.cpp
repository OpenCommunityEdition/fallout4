#include "havok/common/base/system/error/hkerror.h"
#include "havok/source/common/base/object/hksingleton.h"

int hkError::messageReport(int aiValue, const char *apString, const char *apString2, int aiValue2) {
    return hkSingleton<hkError>::s_instance->message(MESSAGE_ALL, aiValue, apString, apString2, aiValue2);
}

int hkError::messageWarning(int aiValue, const char *apString, const char *apString2, int aiValue2) {
    return hkSingleton<hkError>::s_instance->message(MESSAGE_WARNING, aiValue, apString, apString2, aiValue2);
}

int hkError::messageAssert(int aiValue, const char *apString, const char *apString2, int aiValue2) {
    return hkSingleton<hkError>::s_instance->message(MESSAGE_ASSERT, aiValue, apString, apString2, aiValue2);
}

int hkError::messageError(int aiValue, const char *apString, const char *apString2, int aiValue2) {
    return hkSingleton<hkError>::s_instance->message(MESSAGE_ERROR, aiValue, apString, apString2, aiValue2);
}
