#include <string.h>
#include "bscore/memorymanager.h"
#include "bsmain/setting.h"
#include "bsmain/setting.local.h"

Setting::~Setting() {
    const char *name = pKey;
    if (name && *name == 'S')
        delete[] const_cast<char *>(name);
}

bool Setting::IsPrefSetting() {
    return false;
}

namespace SettingHandlerMap { namespace {

RemoveAtFunctor::RemoveAtFunctor(void (*apFn)(const Setting &)) : pFn(apFn) {}

bool RemoveAtFunctor::operator()(const Setting *apSetting, void (*apValue)(const Setting &)) {
    return pFn == apValue;
}

}}  // namespace SettingHandlerMap

unsigned int Setting::DataSize() {
    unsigned int uisize = 0;
    if (pKey) {
        switch (*pKey) {
        case 'b':
        case 'c':
        case 'h':
            uisize = 1;
            break;
        case 'a':
        case 'f':
        case 'i':
        case 'r':
        case 'u':
            uisize = 4;
            break;
        case 'S':
        case 's':
            if (uValue.str)
                uisize = static_cast<unsigned int>(strlen(uValue.str)) + 1;
            break;
        }
    }
    return uisize;
}

Setting::SETTING_TYPE Setting::DataType(const char *apKey) {
    SETTING_TYPE etype = ST_NONE;
    if (apKey) {
        switch (*apKey) {
        case 'b':
            etype = ST_BINARY;
            break;
        case 'c':
            etype = ST_CHAR;
            break;
        case 'f':
            etype = ST_FLOAT;
            break;
        case 'h':
            etype = ST_UCHAR;
            break;
        case 'i':
            etype = ST_INT;
            break;
        case 'u':
            etype = ST_UINT;
            break;
        case 'S':
        case 's':
            etype = ST_STRING;
            break;
        case 'r':
            etype = ST_RGB;
            break;
        case 'a':
            etype = ST_RGBA;
            break;
        }
    }
    return etype;
}
