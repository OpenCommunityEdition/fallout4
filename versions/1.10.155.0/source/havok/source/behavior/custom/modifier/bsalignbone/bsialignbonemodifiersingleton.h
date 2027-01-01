#pragma once
#include "havok/source/behavior/custom/modifier/bsalignbone/bsalignbonemodifier.h"

class BSIAlignBoneModifierSingleton;
class hkBool;
class hkQsTransformf;
class hkbContext;

class BSIAlignBoneModifierSingleton {
protected:
    virtual ~BSIAlignBoneModifierSingleton();
private:
    virtual void GetTargetInfoImpl(const hkbContext &, BSAlignBoneModifier::CONTEXT, const char *, hkBool, const hkQsTransformf &, hkQsTransformf &, const hkQsTransformf &, hkBool &, hkQsTransformf &) = 0;
public:
    static void GetTargetInfo(const hkbContext &, BSAlignBoneModifier::CONTEXT, const char *, hkBool, const hkQsTransformf &, hkQsTransformf &, const hkQsTransformf &, hkBool &, hkQsTransformf &);
    static hkBool QInitialized();
private:
    BSIAlignBoneModifierSingleton(const BSIAlignBoneModifierSingleton &);
protected:
    BSIAlignBoneModifierSingleton();
    static void SetInstance(BSIAlignBoneModifierSingleton * apInstance);
private:
    BSIAlignBoneModifierSingleton & operator=(const BSIAlignBoneModifierSingleton &);
    static BSIAlignBoneModifierSingleton * pInstanceS;
};
