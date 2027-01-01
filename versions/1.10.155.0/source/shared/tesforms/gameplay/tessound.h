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
    RepeaterData();
    bool QRepeater() const;
    void Reset();
    bool operator==(const TESSoundDefs::RepeaterData &) const;
    bool operator!=(const TESSoundDefs::RepeaterData &) const;
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    float MinDelay;  // 0x0
    float MaxDelay;  // 0x4
    bool Stackable;  // 0x8
};

}  // namespace TESSoundDefs

class TESSound : public TESBoundAnimObject {
public:
    static bool CalcBeamData(const TESObjectREFR & arRef, NiPoint3A & arBeamLoc, NiPoint3A & arOffset);
    TESSound();
    virtual ~TESSound();
    BGSSoundDescriptorForm * QDescriptor() const;
    bool QIsRepeaterMarker() const;
    float QMinDelay() const;
    float QMaxDelay() const;
    bool QStackable() const;
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual bool SetFormEditorID(const char *);
    virtual void Clone3D(TESObjectREFR * apRequester, NiPointer<NiAVObject> & arsp3d);
    virtual void UnClone3D(TESObjectREFR * apRequester);
private:
    BGSSoundDescriptorForm * pDescriptor;  // 0x68
    TESSoundDefs::RepeaterData RepeatData;  // 0x70
};
