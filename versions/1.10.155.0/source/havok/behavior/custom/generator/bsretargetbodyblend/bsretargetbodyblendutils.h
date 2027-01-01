#pragma once

class BSRetargetBodyBlend;
class hkbContext;
class hkbGeneratorOutput;

class BSRetargetBodyBlendUtils {
public:
    static void generateInternal(const hkbContext &, const BSRetargetBodyBlend &, const hkbGeneratorOutput **, hkbGeneratorOutput &);
};
