#pragma once

class TESCombatStyle;

namespace {

struct CombatStyleMember {
    const char *pName;
    float (TESCombatStyle::*GetValue)() const;
};

}
