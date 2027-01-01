#pragma once

class hkStringBuf;
struct hkResult;
struct hkSubString;

class hkFloatParseUtil {
public:
    enum Type {
        TYPE_NEG_INF,
        TYPE_INF,
        TYPE_NEG_NAN,
        TYPE_NAN,
        TYPE_IND,
        TYPE_FINITE,
        TYPE_COUNT_OF,
    };
    static Type getFloatType(double);
    static Type getFloatType(float);
    static bool equals(double, double);
    static bool equals(float, float);
    static void calcFloatText(double, hkStringBuf &);
    static void calcFloatText(float, hkStringBuf &);
    static void calcFloatTextWithPoint(double, hkStringBuf &);
    static void calcFloatTextWithPoint(float, hkStringBuf &);
    static hkResult parseFloat(const hkSubString &, float &);
    static float getFloatFromType(Type type) { return reinterpret_cast<const float &>(s_valuesLut[type]); }
protected:
    static const unsigned int s_valuesLut[0];
};
