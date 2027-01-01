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
        Data();
        void Clear();
        void Endian();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        BGSArtObject * pArtObject;  // 0x0
        TESEffectShader * pEffectShader;  // 0x8
        unsigned int uiFlags;  // 0x10
    };
    BGSReferenceEffect();
    virtual ~BGSReferenceEffect();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();
    bool IsFlagSet(BGSReferenceEffect::Flag aeFlag) const;
    void SetFlag(BGSReferenceEffect::Flag, bool);
    BGSArtObject * QArtObject() const;
    void SetArtObject(BGSArtObject *);
    TESEffectShader * QEffectShader() const;
    void SetEffectShader(TESEffectShader *);
    static const unsigned int uiTypeID;
protected:
    BGSReferenceEffect::Data tData;  // 0x20
};
