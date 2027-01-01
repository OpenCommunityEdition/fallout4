#pragma once
#include "shared/tesforms/objects/tesobject.h"

class BGSSoundDescriptorForm;
class NiAVObject;
class NiPoint3A;
class TESFile;
class TESObjectREFR;
template <class T> class NiPointer;
namespace BSStreamer { class ScrapStreamer; }
namespace TESSoundDefs { struct RepeaterData; }

namespace TESSoundDefs {

struct RepeaterData {
    RepeaterData() : MinDelay(0.0f), MaxDelay(0.0f), Stackable(false) {}
    bool QRepeater() const { return 0.0f != MinDelay || 0.0f != MaxDelay; }
    void Reset() {
        MinDelay = 0.0f;
        MaxDelay = 0.0f;
        Stackable = false;
    }
    bool operator==(const TESSoundDefs::RepeaterData &) const;
    bool operator!=(const TESSoundDefs::RepeaterData &) const;
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    float MinDelay;
    float MaxDelay;
    bool Stackable;
};

}  // namespace TESSoundDefs

class TESSound : public TESBoundAnimObject {
public:
    static bool CalcBeamData(const TESObjectREFR &arRef, NiPoint3A &arBeamLoc, NiPoint3A &arOffset);
    TESSound();
    virtual ~TESSound();
    BGSSoundDescriptorForm *QDescriptor() const { return pDescriptor; }
    bool QIsRepeaterMarker() const { return 0.0f != RepeatData.MinDelay || 0.0f != RepeatData.MaxDelay; }
    float QMinDelay() const { return RepeatData.MinDelay; }
    float QMaxDelay() const { return RepeatData.MaxDelay; }
    bool QStackable() const { return RepeatData.Stackable; }
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID);
#endif
    virtual void Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d);
    virtual void UnClone3D(TESObjectREFR *apRequester);
private:
    BGSSoundDescriptorForm *pDescriptor;
    TESSoundDefs::RepeaterData RepeatData;
};
