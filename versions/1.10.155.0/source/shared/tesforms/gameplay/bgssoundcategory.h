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
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual bool Matches(const BSISoundCategory * apToCheck, bool abExclusive) const;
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
    virtual const char * GetDebugID() const;
    BGSSoundCategory * QParentCategory() const;
    void SetParentCategory(BGSSoundCategory *);
    bool QMuteWhenSubmerged() const;
    void SetMuteWhenSubmerged(bool abMuteSubmerged);
    bool QMenuCategory() const;
    void SetMenuCategory(bool);
    bool QBlockSpeedChange() const;
    void SetBlockSpeedChange(bool);
    bool QPauseDuringMenuImmed() const;
    void SetPauseDuringMenuImmed(bool);
    bool QPauseDuringMenuFade() const;
    void SetPauseDuringMenuFade(bool);
    bool QSkipOPMOverrides() const;
    void SetSkipOPMOverrides(bool);
    bool QPauseDuringStartMenu() const;
    void SetPauseDuringStartMenu(bool);
    void LoadVolumeFromSettings(float aSettingValue);
    void SetMinFrequencyMult(float afMultiplier);
    float QRawCategoryVolume() const;
    void SetStaticMultiplier(float afNewMult);
    void SetDefaultMenuValue(float);
    float QStaticMultiplier() const;
    float QDefaultMenuValue() const;
    float QSnapshotMultiplier() const;
    void SetSnapshotMultiplier(float afNewMult);
    float QCurrCompressionMult() const;
    void SetCurrCompressionMult(float afNewMult);
    float QFullyCompressedMult() const;
    void SetFullyCompressedMult(float);
    bool QBranchMuted() const;
    bool QExclusiveMuted() const;
    bool QBranchPaused() const;
    bool QExclusivePaused() const;
protected:
    float CalcCategoryVolume() const;
public:
    static const unsigned int uiTypeID;
protected:
    static const unsigned int uiAttenuationChannelsC;
    static const unsigned int SCFLAG_MUTE_WHEN_SUBMERGED;
    static const unsigned int SCFLAG_MENU_CATEGORY;
    static const unsigned int SCFLAG_BLOCK_SPEED_CHANGE;
    static const unsigned int SCFLAG_PAUSE_DURING_MENUS;
    static const unsigned int SCFLAG_PAUSE_DURING_MENUS_FADE;
    static const unsigned int SCFLAG_SKIP_OPM_OVERRIDES;
    static const unsigned int SCFLAG_PAUSE_DURING_START_MENU;
    static const unsigned short SCSTATEFLAG_BRANCHMUTED;
    static const unsigned short SCSTATEFLAG_EXCLMUTED;
    static const unsigned short SCSTATEFLAG_BRANCHPAUSED;
    static const unsigned short SCSTATEFLAG_EXCLPAUSED;
    BGSSoundCategory * pParentCategory;  // 0x38
    BGSSoundCategory * pSliderCategory;  // 0x40
    float fVolumeMult;  // 0x48
    float fSnapshotMult;  // 0x4c
    float fCurrCompressionMult;  // 0x50
    float fFullyCompressedMult;  // 0x54
    float fFrequencyMult;  // 0x58
    float fMinFrequencyMult;  // 0x5c
    unsigned int uiAppFlags;  // 0x60
    unsigned short usAttenuation[6];  // 0x64
    unsigned short usStateFlags;  // 0x70
    unsigned short usStaticMult;  // 0x72
    unsigned short usDefaultMenuValue;  // 0x74
};

namespace BGSSoundCategoryUtils {

struct MenuCategoryVolumeChangedEvent {
    MenuCategoryVolumeChangedEvent(BGSSoundCategory * apCategory, float aVolume);
    BGSSoundCategory * pCategory;  // 0x0
    float Volume;  // 0x8
};

}  // namespace BGSSoundCategoryUtils
