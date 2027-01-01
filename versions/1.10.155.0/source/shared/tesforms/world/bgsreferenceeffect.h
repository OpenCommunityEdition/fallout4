#pragma once
#include "shared/formcomponents/tesform.h"

class BGSArtObject;
class TESEffectShader;
class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class BGSReferenceEffect : public TESForm {
public:
    enum Flag {
        RFCT_FACE_TARGET = 1,
        RFCT_ATTACH_TO_CAMERA,
        RFCT_INHERIT_ROTATION = 4,
    };
    struct Data {
        Data() : pArtObject(0), pEffectShader(0), uiFlags(0) {}
        void Clear();
        void Endian();
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        BGSArtObject *pArtObject;
        TESEffectShader *pEffectShader;
        unsigned int uiFlags;
    };
    BGSReferenceEffect();
    virtual ~BGSReferenceEffect();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData() {
        tData.pArtObject = 0;
        tData.pEffectShader = 0;
        tData.uiFlags = 0;
    }
    bool IsFlagSet(BGSReferenceEffect::Flag aeFlag) const { return (tData.uiFlags & aeFlag) != 0; }
    void SetFlag(BGSReferenceEffect::Flag, bool);
    BGSArtObject *QArtObject() const { return tData.pArtObject; }
    void SetArtObject(BGSArtObject *);
    TESEffectShader *QEffectShader() const { return tData.pEffectShader; }
    void SetEffectShader(TESEffectShader *);
    static const unsigned int uiTypeID = RFCT_ID;
protected:
    BGSReferenceEffect::Data tData;
};
