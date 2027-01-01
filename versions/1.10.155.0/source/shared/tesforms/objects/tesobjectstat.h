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
    TESObjectSTATData();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    void Load(TESFile *);
    BGSMaterialObject * pMaterialObj;  // 0x0
    float fMaterialThresholdAngle;  // 0x8
    float fLeafAmplitude;  // 0xc
    float fLeafFrequency;  // 0x10
};

class TESObjectSTAT : public TESBoundObject, public BGSModelMaterialSwap, public BGSPropertySheet, public BGSForcedLocRefType, public BGSNavmeshableObject {
public:
    TESObjectSTAT();
    virtual ~TESObjectSTAT();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    void SetIsSkyObject(bool abSetting);
    bool QIsSkyObject() const;
    virtual bool IsHeadingMarker() const;
    virtual bool GetPlayable(const TBO_InstanceData *) const;
    virtual bool IsHeadtrackMarker() const;
    bool GetHasDirectionalMaterial() const;
    float QDirectionalMaterialThresholdAngle() const;
    void SetDirectionalMaterialThresholdAngle(float);
    BGSMaterialObject * QDirectionalMaterialObject() const;
    float QLeafAmplitude() const;
    void SetLeafAmplitude(float);
    float QLeafFrequency() const;
    void SetLeafFrequency(float);
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    static const unsigned int uiTypeID;
protected:
    TESObjectSTATData data;  // 0xd0
};
