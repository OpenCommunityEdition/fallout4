#pragma once
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceid.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"

class BGSSoundDescriptorForm;
class BSSoundHandle;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;
template <class T> class BSScrapArray;

class BGSAutoWeaponSoundDef : public BGSSoundDescriptor {
public:
    struct AutoWeaponResolutionData {
        AutoWeaponResolutionData(unsigned int auiFireRate);
        unsigned int uiFireRate;  // 0x0
    };
    struct RateOfFireData {
        RateOfFireData();
        bool operator==(const BGSAutoWeaponSoundDef::RateOfFireData &) const;
        bool operator!=(const BGSAutoWeaponSoundDef::RateOfFireData &) const;
        unsigned int uiFireRate;  // 0x0
        BSResource::ID FileID;  // 0x4
    };
    BGSAutoWeaponSoundDef();
    virtual ~BGSAutoWeaponSoundDef();
    static unsigned int GetTypeS();
    static void GetAutoWeaponSoundHandle(BSSoundHandle & arhOutput, const BGSSoundDescriptorForm & arDescriptor, float afDist, unsigned int auiFlags, const BGSObjectInstanceT<TESObjectWEAP> & arWeapon);
    virtual void InitItem(TESForm * apOwner);
    virtual void Load(TESFile * apFile);
protected:
    virtual unsigned int DoGetType() const;
    virtual float DoGetMaxAudibleDistance() const;
    virtual bool DoGetIsLoop() const;
    virtual bool DoHasChildForm(const TESForm * apFormToLookFor, unsigned int auiRecursionLimit) const;
    virtual bool DoResolve(BSISoundDescriptor::Resolution & arResolution, float afDistance, BSISoundDescriptor::ExtraResolutionData * apData) const;
    virtual bool DoMultiResolve(BSScrapArray<BSISoundDescriptor::Resolution> & arResolutionA, BSISoundDescriptor::ExtraResolutionData * apData) const;
    virtual bool DoAudibilityTest(float afDistance) const;
    virtual bool DoGetMultiResolves() const;
private:
    BGSSoundDescriptorForm * pBaseDescriptor;  // 0x18
    BSTArray<BGSAutoWeaponSoundDef::RateOfFireData, BSTArrayHeapAllocator> RateDataA;  // 0x20
};
