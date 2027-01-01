#pragma once

class DecalData;
class TESFile;
struct DECAL_DATA_DATA;

struct DECAL_DATA_DATA {
    float fDecalMinWidth;
    float fDecalMaxWidth;
    float fDecalMinHeight;
    float fDecalMaxHeight;
    float fDepth;
    float fShininess;
    float fParallaxScale;
    unsigned char cParallaxPasses;
    unsigned char cFlags;
    unsigned int iColor;
};

class DecalData {
public:
    DecalData();
    ~DecalData();
    void Copy(DecalData *apCopy);
    void Load(TESFile *apFile);
    static DecalData *GetDefaultDecalData() { return &DefaultDecalData; }
    DECAL_DATA_DATA *GetData() { return &Data; }
    float GetDecalMinWidth() const { return Data.fDecalMinWidth; }
    void SetDecalMinWidth(float);
    float GetDecalMaxWidth() const { return Data.fDecalMaxWidth; }
    void SetDecalMaxWidth(float);
    float GetDecalMinHeight() const { return Data.fDecalMinHeight; }
    void SetDecalMinHeight(float);
    float GetDecalMaxHeight() const { return Data.fDecalMaxHeight; }
    void SetDecalMaxHeight(float);
    float GetDecalDepth() const { return Data.fDepth; }
    void SetDecalDepth(float);
    float GetDecalShininess() const { return Data.fShininess; }
    void SetDecalShininess(float);
    bool HasParallaxShadows() const { return (Data.cFlags & 1) ? true : false; }
    void SetParallaxShadows(bool);
    bool GetAlphaBlending() const { return (Data.cFlags & 0x2) ? true : false; }
    void SetAlphaBlending(bool);
    bool GetAlphaTesting() const { return (Data.cFlags & 0x4) ? true : false; }
    void SetAlphaTesting(bool);
    bool GetDoNotSubdivide() const { return (Data.cFlags & 0x8) ? true : false; }
    void SetDoNotSubdivide(bool);
    bool QMultiplicativeBlending() const { return (Data.cFlags & 0x10) ? true : false; }
    void SetMultiplicativeBlending(bool);
    float GetDecalParallaxScale() const { return Data.fParallaxScale; }
    void SetDecalParallaxScale(float);
    unsigned char GetDecalParallaxPasses() const { return Data.cParallaxPasses; }
    void SetDecalParallaxPasses(unsigned char);
    unsigned int GetDecalColor() const { return Data.iColor; }
    void SetDecalColor(unsigned int);
    bool QUseGbufferNormal() const { return (Data.cFlags & 0x20) ? false : true; }
    void SetUseGbufferNormal(bool);
protected:
    static DecalData DefaultDecalData;
    DECAL_DATA_DATA Data;
};
