#pragma once

class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbModifier;
struct hkbSyncVariableSetup;

class hkbModifierUtils {
public:
    static void modify(const hkbContext &, hkbModifier &, hkbGeneratorOutput &, float);
    static void handleEvent(const hkbContext &, hkbModifier &, const hkbEvent);
    static void update(const hkbContext &, hkbModifier &, float, hkbSyncVariableSetup &);
private:
    static void enableModifier(const hkbContext &, hkbModifier &);
    static bool disableModifier(const hkbContext &, hkbModifier &);
};
