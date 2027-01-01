#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSTextureSet;
class TESFile;

class BGSBendableSpline : public TESBoundObject {
public:
    struct SplineData_Untilv130 {
        SplineData_Untilv130();
        float fNumTiles;  // 0x0
        unsigned short usNumSlices;  // 0x4
        unsigned short usFlags;  // 0x6
        NiColor Color;  // 0x8
    };
    struct SplineData : public BGSBendableSpline::SplineData_Untilv130 {
        SplineData();
        static const unsigned char FormVersionSC;
        float WindSensibility;  // 0x14
        float Flexibility;  // 0x18
    };
    BGSBendableSpline();
    virtual ~BGSBendableSpline();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    float GetNumTiles(float afSplineLength) const;
    bool QNumTilesRelativeToLength() const;
    unsigned short QNumSlices() const;
    const NiColor & QColor() const;
    BGSTextureSet * QTextureSet() const;
    float QWindSensibility() const;
    float QFlexibility() const;
    void SetNumTiles(float, bool);
    void SetNumSlices(unsigned short);
    void SetColor(NiColor &);
    void SetTextureSet(BGSTextureSet *);
    void SetWindSensibility(float);
    void SetFlexibility(float);
protected:
    BGSBendableSpline::SplineData Data;  // 0x68
    BGSTextureSet * pTextureSet;  // 0x88
};
