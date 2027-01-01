#pragma once

class BSISoundCategory;

namespace BSISoundCategoryUtils {

enum FadeType {
    ExclusiveAtten,
    ExclusivePauseUnpause,
    ExclusiveMuteUnmute,
    BranchAtten,
    BranchPauseUnpause,
    BranchMuteUnmute,
    EnumCount,
};

}  // namespace BSISoundCategoryUtils

class BSISoundCategory {
public:
    virtual ~BSISoundCategory() {}
    virtual bool Matches(const BSISoundCategory *, bool) const = 0;
    virtual float GetCategoryVolume() const = 0;
    virtual void SetCategoryVolume(float) = 0;
    virtual float GetCategoryFrequency() const = 0;
    virtual void SetCategoryFrequency(float) = 0;
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType) const = 0;
    virtual void SetCategoryAttenuation(BSISoundCategoryUtils::FadeType, unsigned short) = 0;
    virtual bool CategoryPaused() const = 0;
    virtual void SetCategoryPaused(bool, bool) = 0;
    virtual bool CategoryMute() const = 0;
    virtual void SetCategoryMute(bool, bool) = 0;
    virtual float GetMinFrequencyMult() const = 0;
    virtual bool GetBlockSpeedChange() const = 0;
    virtual bool GetSkipOPMOverrides() const = 0;
    virtual const char * GetDebugID() const = 0;
};
