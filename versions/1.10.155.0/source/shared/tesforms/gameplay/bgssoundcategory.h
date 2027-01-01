#pragma once
#include "bsaudio/bsisoundcategory.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"

class BGSSoundCategory;
class TESFile;

class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    BGSSoundCategory();
    virtual ~BGSSoundCategory();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual bool Matches(const BSISoundCategory *apToCheck, bool abExclusive) const;
    virtual float GetCategoryVolume() const;
    virtual void SetCategoryVolume(float afNewVolume);
    virtual float GetCategoryFrequency() const;
    virtual void SetCategoryFrequency(float afNewFreq);
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;
    virtual void SetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType, unsigned short ausAttenuation);
    virtual bool CategoryPaused() const;
    virtual bool CategoryMute() const;
    virtual void SetCategoryPaused(bool abPaused, bool abExclusive);
    virtual void SetCategoryMute(bool abMute, bool abExclusive);
    virtual float GetMinFrequencyMult() const;
    virtual bool GetBlockSpeedChange() const;
    virtual bool GetSkipOPMOverrides() const;
    virtual const char *GetDebugID() const;
    BGSSoundCategory *QParentCategory() const { return pParentCategory; }
    void SetParentCategory(BGSSoundCategory *);
    bool QMuteWhenSubmerged() const { return uiAppFlags & 1; }
    void SetMuteWhenSubmerged(bool abMuteSubmerged) {
        if (abMuteSubmerged)
            uiAppFlags |= 1;
        else
            uiAppFlags &= ~1;
    }
    bool QMenuCategory() const { return (uiAppFlags >> 1) & 1; }
    void SetMenuCategory(bool);
    bool QBlockSpeedChange() const { return (uiAppFlags >> 2) & 1; }
    void SetBlockSpeedChange(bool);
    bool QPauseDuringMenuImmed() const { return (uiAppFlags >> 3) & 1; }
    void SetPauseDuringMenuImmed(bool);
    bool QPauseDuringMenuFade() const { return (uiAppFlags >> 4) & 1; }
    void SetPauseDuringMenuFade(bool);
    bool QSkipOPMOverrides() const { return (uiAppFlags >> 5) & 1; }
    void SetSkipOPMOverrides(bool);
    bool QPauseDuringStartMenu() const { return (uiAppFlags >> 6) & 1; }
    void SetPauseDuringStartMenu(bool);
    void LoadVolumeFromSettings(float aSettingValue);
    void SetMinFrequencyMult(float afMultiplier);
    float QRawCategoryVolume() const { return fVolumeMult; }
    void SetStaticMultiplier(float afNewMult) { usStaticMult = static_cast<__int64>(afNewMult * 65535.0f); }
    void SetDefaultMenuValue(float);
    float QStaticMultiplier() const { return usStaticMult / 65535.0f; }
    float QDefaultMenuValue() const { return usDefaultMenuValue / 65535.0f; }
    float QSnapshotMultiplier() const { return fSnapshotMult; }
    void SetSnapshotMultiplier(float afNewMult) { fSnapshotMult = afNewMult; }
    float QCurrCompressionMult() const;
    void SetCurrCompressionMult(float afNewMult) { fCurrCompressionMult = afNewMult; }
    float QFullyCompressedMult() const { return fFullyCompressedMult; }
    void SetFullyCompressedMult(float);
    bool QBranchMuted() const { return usStateFlags & 1; }
    bool QExclusiveMuted() const { return (usStateFlags >> 1) & 1; }
    bool QBranchPaused() const { return (usStateFlags >> 2) & 1; }
    bool QExclusivePaused() const { return (usStateFlags >> 3) & 1; }
protected:
    float CalcCategoryVolume() const { return fSnapshotMult * QStaticMultiplier(); }
public:
    static const unsigned int uiTypeID = SNCT_ID;
protected:
    static const unsigned int uiAttenuationChannelsC = 6;
    static const unsigned int SCFLAG_MUTE_WHEN_SUBMERGED = 1;
    static const unsigned int SCFLAG_MENU_CATEGORY = 2;
    static const unsigned int SCFLAG_BLOCK_SPEED_CHANGE = 4;
    static const unsigned int SCFLAG_PAUSE_DURING_MENUS = 8;
    static const unsigned int SCFLAG_PAUSE_DURING_MENUS_FADE = 16;
    static const unsigned int SCFLAG_SKIP_OPM_OVERRIDES = 32;
    static const unsigned int SCFLAG_PAUSE_DURING_START_MENU = 64;
    static const unsigned short SCSTATEFLAG_BRANCHMUTED = 1;
    static const unsigned short SCSTATEFLAG_EXCLMUTED = 2;
    static const unsigned short SCSTATEFLAG_BRANCHPAUSED = 4;
    static const unsigned short SCSTATEFLAG_EXCLPAUSED = 8;
    BGSSoundCategory *pParentCategory;
    BGSSoundCategory *pSliderCategory;
    float fVolumeMult;
    float fSnapshotMult;
    float fCurrCompressionMult;
    float fFullyCompressedMult;
    float fFrequencyMult;
    float fMinFrequencyMult;
    unsigned int uiAppFlags;
    unsigned short usAttenuation[6];
    unsigned short usStateFlags;
    unsigned short usStaticMult;
    unsigned short usDefaultMenuValue;
};

namespace BGSSoundCategoryUtils {

struct MenuCategoryVolumeChangedEvent {
    MenuCategoryVolumeChangedEvent(BGSSoundCategory *apCategory, float aVolume) : pCategory(apCategory), Volume(aVolume) {}
    BGSSoundCategory *pCategory;
    float Volume;
};

}  // namespace BGSSoundCategoryUtils
