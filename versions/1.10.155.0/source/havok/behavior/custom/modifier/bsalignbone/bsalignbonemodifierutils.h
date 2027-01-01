#pragma once

class BSAlignBoneModifier;
class hkaPose;
class hkbContext;
class hkbGeneratorOutput;

class BSAlignBoneModifierUtils {
public:
    static void modifyInternal(BSAlignBoneModifier &, const hkbContext &, hkbGeneratorOutput &, hkaPose &);
};
