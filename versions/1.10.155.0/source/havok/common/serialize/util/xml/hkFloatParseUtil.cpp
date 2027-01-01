#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/serialize/util/xml/hkfloatparseutil.h"

extern const char *const s_textLut[6];

bool hkFloatParseUtil::equals(float a, float b) {
    Type typeA = getFloatType(a);
    Type typeB = getFloatType(b);
    if (typeA != typeB)
        return false;
    return typeA != TYPE_FINITE || a == b;
}

bool hkFloatParseUtil::equals(double a, double b) {
    Type typeA = getFloatType(a);
    Type typeB = getFloatType(b);
    if (typeA != typeB)
        return false;
    return typeA != TYPE_FINITE || a == b;
}

void hkFloatParseUtil::calcFloatText(float afValue, hkStringBuf &arStringBuf) {
    hkFloatParseUtil::Type eFloatType = getFloatType(afValue);
    if (eFloatType == TYPE_FINITE)
        arStringBuf.printf("%g", afValue);
    else
        arStringBuf = s_textLut[eFloatType];
}

void hkFloatParseUtil::calcFloatText(double adValue, hkStringBuf &arStringBuf) {
    hkFloatParseUtil::Type eFloatType = getFloatType(adValue);
    if (eFloatType == TYPE_FINITE)
        arStringBuf.printf("%g", adValue);
    else
        arStringBuf = s_textLut[eFloatType];
}

void hkFloatParseUtil::calcFloatTextWithPoint(float afValue, hkStringBuf &arStringBuf) {
    hkFloatParseUtil::Type eFloatType = getFloatType(afValue);
    if (eFloatType == TYPE_FINITE) {
        arStringBuf.printf("%g", afValue);
        if (arStringBuf.indexOf(46, 0, 0x7FFFFFFF) == -1)
            arStringBuf += ".0";
    } else {
        arStringBuf = s_textLut[eFloatType];
    }
}

void hkFloatParseUtil::calcFloatTextWithPoint(double adValue, hkStringBuf &arStringBuf) {
    hkFloatParseUtil::Type eFloatType = getFloatType(adValue);
    if (eFloatType == TYPE_FINITE) {
        arStringBuf.printf("%g", adValue);
        if (arStringBuf.indexOf(46, 0, 0x7FFFFFFF) == -1)
            arStringBuf += ".0";
    } else {
        arStringBuf = s_textLut[eFloatType];
    }
}
