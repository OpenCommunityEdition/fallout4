#pragma once
#include "bsaudio/bsireverbtype.h"
#include "shared/formcomponents/tesform.h"

class TESFile;

class BGSReverbParameters : public TESForm, public BSIReverbType {
public:
    struct ReverbParams {
        bool operator==(const BGSReverbParameters::ReverbParams & arOther);
        bool operator!=(const BGSReverbParameters::ReverbParams &);
        unsigned short usDecayTime;  // 0x0
        unsigned short usHFReference;  // 0x2
        char cRoomFilter;  // 0x4
        char cRoomHFFilter;  // 0x5
        char cReflections;  // 0x6
        char cReverb;  // 0x7
        unsigned char ucDecayHFRatio;  // 0x8
        unsigned char ucReflectionDelay;  // 0x9
        unsigned char ucReverbDelay;  // 0xa
        unsigned char ucDiffusionPct;  // 0xb
        unsigned char ucDensityPct;  // 0xc
    };
    BGSReverbParameters();
    virtual ~BGSReverbParameters();
    unsigned int QReverbClass() const;
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    static unsigned int QReverbClassCount();
protected:
    virtual int DoGetRoomLevel() const;
    virtual int DoGetRoomHFLevel() const;
    virtual float DoGetDecayTime() const;
    virtual float DoGetDecayHFRatio() const;
    virtual int DoGetReflectionLevel() const;
    virtual float DoGetReflectionDelay() const;
    virtual int DoGetReverbLevel() const;
    virtual float DoGetReverbDelay() const;
    virtual float DoGetDiffusion() const;
    virtual float DoGetDensity() const;
    virtual float DoGetHFReference() const;
public:
    static const unsigned int uiTypeID;
protected:
    BGSReverbParameters::ReverbParams Data;  // 0x28
    unsigned int uiReverbClass;  // 0x38
};
