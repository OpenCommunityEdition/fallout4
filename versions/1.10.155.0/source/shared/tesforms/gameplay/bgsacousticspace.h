#pragma once
#include "shared/tesforms/objects/tesobject.h"

class BGSReverbParameters;
class BGSSoundDescriptorForm;
class NiAVObject;
class TESFile;
class TESObjectREFR;
class TESRegion;
template <class T> class NiPointer;

class BGSAcousticSpace : public TESBoundObject {
public:
    BGSAcousticSpace();
    virtual ~BGSAcousticSpace();
    BGSReverbParameters *GetReverbType() const { return pReverbType; }
    void SetReverbType(BGSReverbParameters *apType) { pReverbType = apType; }
    TESRegion *GetRegion() const { return pSoundRegion; }
    void SetRegion(TESRegion *apRegion) { pSoundRegion = apRegion; }
    BGSSoundDescriptorForm *GetLoopingSound() const { return pLoopingSound; }
    void SetLoopingSound(BGSSoundDescriptorForm *apSound) { pLoopingSound = apSound; }
    bool GetIsInterior() const { return bIsInterior; }
    void SetIsInterior(bool abIsInterior) { bIsInterior = abIsInterior; }
    unsigned short QWeatherAttenuation() const { return WeatherAttenMillibels; }
    void SetWeatherAttenuation(unsigned short);
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    virtual void UnClone3D(TESObjectREFR *apRequester);
    static const unsigned int uiTypeID = ASPC_ID;
protected:
    BGSSoundDescriptorForm *pLoopingSound;
    TESRegion *pSoundRegion;
    BGSReverbParameters *pReverbType;
    unsigned short WeatherAttenMillibels;
    bool bIsInterior;
};
