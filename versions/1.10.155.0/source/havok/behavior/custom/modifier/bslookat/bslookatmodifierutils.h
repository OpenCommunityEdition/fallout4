#pragma once

class BSLookAtModifier;
class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkaPose;
class hkaSkeleton;
class hkbContext;
class hkbGeneratorOutput;
struct BSLookAtModifierBoneData;

class BSLookAtModifierUtils {
public:
    struct LimitAngles {
        LimitAngles() : Total(0.0f), FwdNeg(0.0f), FwdPos(0.0f), VertNeg(0.0f), VertPos(0.0f) {}
        void Reset() {
            Total = 0.0f;
            FwdNeg = 0.0f;
            FwdPos = 0.0f;
            VertNeg = 0.0f;
            VertPos = 0.0f;
        }
        float Total;  // 0x0
        float FwdNeg;  // 0x4
        float FwdPos;  // 0x8
        float VertNeg;  // 0xc
        float VertPos;  // 0x10
    };
    struct TargetAngles {
        TargetAngles() : ForwardPlane(0.0f), VerticalPlane(0.0f) {}
        void Reset() {
            ForwardPlane = 0.0f;
            VerticalPlane = 0.0f;
        }
        float ForwardPlane;  // 0x0
        float VerticalPlane;  // 0x4
    };
    static void modifyInternal(BSLookAtModifier &, hkaPose &, hkbGeneratorOutput &, const hkbContext *);
    static void ComputeRefPoseBoneModelSpaceTransform(const hkaSkeleton &, const BSLookAtModifierBoneData &, hkQsTransformf &);
    static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &, const hkQsTransformf &, const BSLookAtModifierBoneData &, const hkQsTransformf &, float &);
    static void GetBoneAngleOffsetVert(const BSLookAtModifierBoneData &, const hkQsTransformf &, const BSLookAtModifierBoneData &, const hkQsTransformf &, float &);
protected:
    static void ApplyLookToBone(BSLookAtModifier &, const hkQsTransformf &, BSLookAtModifierBoneData &, hkQsTransformf &, hkaPose &, hkBool, const hkVector4f &, BSLookAtModifierUtils::TargetAngles &, hkBool &);
    static void DrawDebugTargetLocation(const hkVector4f &);
    static void DrawDebugBoneAxis(const hkQsTransformf &, const hkQsTransformf &, const hkVector4f &, int);
    static void DrawDebugBoneLimitCone(const hkQsTransformf &, const hkQsTransformf &, const hkVector4f &, const hkVector4f &, float);
};
