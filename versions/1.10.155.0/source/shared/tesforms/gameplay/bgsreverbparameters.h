#pragma once
#include "bsaudio/bsireverbtype.h"
#include "shared/formcomponents/tesform.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
class BSFixedStringCS;
#endif

class TESFile;

class BGSReverbParameters : public TESForm, public BSIReverbType {
public:
    struct ReverbParams {
        bool operator==(const BGSReverbParameters::ReverbParams &arOther);
        bool operator!=(const BGSReverbParameters::ReverbParams &);
        unsigned short usDecayTime;
        unsigned short usHFReference;
        char cRoomFilter;
        char cRoomHFFilter;
        char cReflections;
        char cReverb;
        unsigned char ucDecayHFRatio;
        unsigned char ucReflectionDelay;
        unsigned char ucReverbDelay;
        unsigned char ucDiffusionPct;
        unsigned char ucDensityPct;
    };
    BGSReverbParameters();
    virtual ~BGSReverbParameters();
    unsigned int QReverbClass() const { return uiReverbClass; }
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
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
    static const unsigned int uiTypeID = REVB_ID;
protected:
    BGSReverbParameters::ReverbParams Data;
    unsigned int uiReverbClass;
#ifdef BETAVERSION
public:
    static const BSTArray<BSFixedStringCS> &QReverbClassNames();
#endif
};
