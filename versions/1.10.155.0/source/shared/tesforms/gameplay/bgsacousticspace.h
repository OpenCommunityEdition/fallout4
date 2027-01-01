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
    BGSReverbParameters * GetReverbType() const;
    void SetReverbType(BGSReverbParameters * apType);
    TESRegion * GetRegion() const;
    void SetRegion(TESRegion * apRegion);
    BGSSoundDescriptorForm * GetLoopingSound() const;
    void SetLoopingSound(BGSSoundDescriptorForm * apSound);
    bool GetIsInterior() const;
    void SetIsInterior(bool abIsInterior);
    unsigned short QWeatherAttenuation() const;
    void SetWeatherAttenuation(unsigned short);
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    virtual void UnClone3D(TESObjectREFR * apRequester);
    static const unsigned int uiTypeID;
protected:
    BGSSoundDescriptorForm * pLoopingSound;  // 0x68
    TESRegion * pSoundRegion;  // 0x70
    BGSReverbParameters * pReverbType;  // 0x78
    unsigned short WeatherAttenMillibels;  // 0x80
    bool bIsInterior;  // 0x82
};
