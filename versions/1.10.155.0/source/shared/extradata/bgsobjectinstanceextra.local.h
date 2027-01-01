#pragma once

namespace BGSMod { namespace Attachment { class Mod; }}
namespace BSConnectPoint { class ChildOrigin; }

namespace {

enum SubsegmentConstants {
    REMOVE_NEVER = 1,
    REMOVE_AT_ZERO_AV,
};

struct ModDamageData {
    ModDamageData(BGSMod::Attachment::Mod *, const BSConnectPoint::ChildOrigin *);
    bool ShouldRemove() const;
    bool ShouldAdd() const;
    BGSMod::Attachment::Mod *pMod;
    const BSConnectPoint::ChildOrigin *pOrigin;
    bool bIsVisible;
    bool bWasVisible;
    bool bExplode;
    bool bSomethingVisible;
};

}
