#pragma once

class BGSDirectionalAmbientLightingColors;
class TESFile;

class BGSDirectionalAmbientLightingColors {
public:
    enum ColorIndex {
        X_POS,
        X_NEG,
        Y_POS,
        Y_NEG,
        Z_POS,
        Z_NEG,
        AXIS_COUNT,
        SPECULAR_TINT = 6,
        COLOR_COUNT,
    };
    BGSDirectionalAmbientLightingColors();
    void Load(TESFile * apFile);
    void Save();
    void Copy(const BGSDirectionalAmbientLightingColors & aCopy);
    bool Compare(const BGSDirectionalAmbientLightingColors & aComp);
    unsigned int QColor(BGSDirectionalAmbientLightingColors::ColorIndex aeColor) const { return uiColorValuesA[aeColor]; }
    void SetColor(BGSDirectionalAmbientLightingColors::ColorIndex aeColor, unsigned int auiColor) { uiColorValuesA[aeColor] = auiColor; }
    void SetFresnel(float afFresnel) {}
    float QFresnel() const { return fFresnelPower; }
protected:
    unsigned int uiColorValuesA[7];  // 0x0
    float fFresnelPower;  // 0x1c
};
