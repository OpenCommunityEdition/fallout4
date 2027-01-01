#pragma once
#include "havok/common/base/types/hkbasetypes.h"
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

    static void GetTargetInfo(const hkbContext &a0, BSAlignBoneModifier::CONTEXT a1, const char *a2, hkBool a3, const hkQsTransformf &a4, hkQsTransformf &a5, const hkQsTransformf &a6, hkBool &a7, hkQsTransformf &a8) {
        if (pInstanceS)
            pInstanceS->GetTargetInfoImpl(a0, a1, a2, a3, a4, a5, a6, a7, a8);
    }

    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSIAlignBoneModifierSingleton(const BSIAlignBoneModifierSingleton &);
protected:
    BSIAlignBoneModifierSingleton();
    static void SetInstance(BSIAlignBoneModifierSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSIAlignBoneModifierSingleton & operator=(const BSIAlignBoneModifierSingleton &);
    static BSIAlignBoneModifierSingleton * pInstanceS;
};
