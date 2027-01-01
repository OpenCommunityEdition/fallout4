#pragma once

namespace BGSMod { namespace Attachment { class Mod; }}
namespace BSConnectPoint { class ChildOrigin; }

namespace `anonymous-namespace' {

enum SubsegmentConstants {
    REMOVE_NEVER = 1,
    REMOVE_AT_ZERO_AV,
};

struct ModDamageData {
    ModDamageData(BGSMod::Attachment::Mod *, const BSConnectPoint::ChildOrigin *);
    bool ShouldRemove() const;
    bool ShouldAdd() const;
    BGSMod::Attachment::Mod * pMod;  // 0x0
    const BSConnectPoint::ChildOrigin * pOrigin;  // 0x8
    bool bIsVisible;  // 0x10
    bool bWasVisible;  // 0x11
    bool bExplode;  // 0x12
    bool bSomethingVisible;  // 0x13
};

}  // namespace `anonymous-namespace'
