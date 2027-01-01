#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"

class NiAVObject;
class TESFile;

class BGSTransform : public TESForm {
public:
    struct TransformData {
        TransformData();
        NiPoint3 Position;
        NiPoint3 Rotation;
        float fScale;
        float MinZoom;
        float MaxZoom;
    };
    BGSTransform();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    void ApplyTo3D(NiAVObject *ap3D);
    bool QRotateAroundOrigin() const;
    void SetRotateAroundOrigin(bool);
    const BGSTransform::TransformData *QData() const { return &Data; }
    static const unsigned int uiTypeID = TRNS_ID;
protected:
    BGSTransform::TransformData Data;
};
