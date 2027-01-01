#pragma once

class TESCombatStyle;

namespace `anonymous-namespace' {

struct CombatStyleMember {
    const char * pName;  // 0x0
    float (TESCombatStyle::*GetValue)() const;  // 0x8
};

}  // namespace `anonymous-namespace'
