#pragma once
#include "shared/formcomponents/bgsforcedlocreftype.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/tesforms/objects/bgsnavmeshableobject.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSMaterialObject;
class NiAVObject;
class TBO_InstanceData;
class TESFile;
class TESObjectREFR;
template <class T> class NiPointer;
namespace BSStreamer { class ScrapStreamer; }

struct TESObjectSTATData {
    TESObjectSTATData() : pMaterialObj(0), fMaterialThresholdAngle(90.0f), fLeafAmplitude(1.0f), fLeafFrequency(1.0f) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    void Load(TESFile *);
    BGSMaterialObject *pMaterialObj;
    float fMaterialThresholdAngle;
    float fLeafAmplitude;
    float fLeafFrequency;
};

class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap, public BGSPropertySheet, public BGSForcedLocRefType,
        public BGSNavmeshableObject {
public:
    TESObjectSTAT();
    virtual ~TESObjectSTAT();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    void SetIsSkyObject(bool abSetting);
    bool QIsSkyObject() const;
    virtual bool IsHeadingMarker() const { return ((GetFormFlags() & 0x4) ? true : false) || GetFormID() == 0x34; }
    virtual bool GetPlayable(const TBO_InstanceData *) const { return true; }
    virtual bool IsHeadtrackMarker() const { return (GetFormFlags() & 0x400) ? true : false; }
    bool GetHasDirectionalMaterial() const { return data.pMaterialObj != 0; }
    float QDirectionalMaterialThresholdAngle() const { return data.fMaterialThresholdAngle; }
    void SetDirectionalMaterialThresholdAngle(float);
    BGSMaterialObject *QDirectionalMaterialObject() const { return data.pMaterialObj; }
    float QLeafAmplitude() const { return data.fLeafAmplitude; }
    void SetLeafAmplitude(float);
    float QLeafFrequency() const { return data.fLeafFrequency; }
    void SetLeafFrequency(float);
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    static const unsigned int uiTypeID = STAT_ID;
protected:
    TESObjectSTATData data;
};
