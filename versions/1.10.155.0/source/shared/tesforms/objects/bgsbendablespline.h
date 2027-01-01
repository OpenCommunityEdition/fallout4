#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/tesforms/objects/tesobject.h"

class BGSTextureSet;
class TESFile;

class BGSBendableSpline : public TESBoundObject {
public:
    struct SplineData_Untilv130 {
        SplineData_Untilv130();
        float fNumTiles;
        unsigned short usNumSlices;
        unsigned short usFlags;
        NiColor Color;
    };
    struct SplineData : public BGSBendableSpline::SplineData_Untilv130 {
        SplineData();
        static const unsigned char FormVersionSC = 131;
        float WindSensibility;
        float Flexibility;
    };
    BGSBendableSpline();
    virtual ~BGSBendableSpline();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    float GetNumTiles(float afSplineLength) const { return (Data.usFlags & 0x1) ? afSplineLength * Data.fNumTiles : Data.fNumTiles; }
    bool QNumTilesRelativeToLength() const { return static_cast<unsigned short>(Data.usFlags & 1) > 0; }
    unsigned short QNumSlices() const { return Data.usNumSlices; }
    const NiColor &QColor() const { return Data.Color; }
    BGSTextureSet *QTextureSet() const { return pTextureSet; }
    float QWindSensibility() const { return Data.WindSensibility; }
    float QFlexibility() const { return Data.Flexibility; }
    void SetNumTiles(float, bool);
    void SetNumSlices(unsigned short);
    void SetColor(NiColor &);
    void SetTextureSet(BGSTextureSet *);
    void SetWindSensibility(float);
    void SetFlexibility(float);
protected:
    BGSBendableSpline::SplineData Data;
    BGSTextureSet *pTextureSet;
};
