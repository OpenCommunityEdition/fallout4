#pragma once

class hkQuaternionf;
class hkVector4f;
class hkbCombineTransformsModifier;

class hkbCombineTransformsModifierUtils {
public:
    static void modifyInternal(hkbCombineTransformsModifier &);
private:
    static void multiply(const hkVector4f &, const hkQuaternionf &, const hkVector4f &, const hkQuaternionf &, hkVector4f &, hkQuaternionf &);
};
