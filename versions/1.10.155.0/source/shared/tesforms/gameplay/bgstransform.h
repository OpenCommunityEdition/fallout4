#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"

class NiAVObject;
class TESFile;

class BGSTransform : public TESForm {
public:
    struct TransformData {
        TransformData();
        NiPoint3 Position;  // 0x0
        NiPoint3 Rotation;  // 0xc
        float fScale;  // 0x18
        float MinZoom;  // 0x1c
        float MaxZoom;  // 0x20
    };
    BGSTransform();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    void ApplyTo3D(NiAVObject * ap3D);
    bool QRotateAroundOrigin() const;
    void SetRotateAroundOrigin(bool);
    const BGSTransform::TransformData * QData() const;
    static const unsigned int uiTypeID;
protected:
    BGSTransform::TransformData Data;  // 0x20
};
