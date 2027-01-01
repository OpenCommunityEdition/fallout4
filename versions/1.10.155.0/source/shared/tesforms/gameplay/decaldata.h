#pragma once

class DecalData;
class TESFile;
struct DECAL_DATA_DATA;

struct DECAL_DATA_DATA {
    float fDecalMinWidth;  // 0x0
    float fDecalMaxWidth;  // 0x4
    float fDecalMinHeight;  // 0x8
    float fDecalMaxHeight;  // 0xc
    float fDepth;  // 0x10
    float fShininess;  // 0x14
    float fParallaxScale;  // 0x18
    unsigned char cParallaxPasses;  // 0x1c
    unsigned char cFlags;  // 0x1d
    unsigned int iColor;  // 0x20
};

class DecalData {
public:
    DecalData();
    ~DecalData();
    void Copy(DecalData * apCopy);
    void Load(TESFile * apFile);
    static DecalData * GetDefaultDecalData();
    DECAL_DATA_DATA * GetData();
    float GetDecalMinWidth() const;
    void SetDecalMinWidth(float);
    float GetDecalMaxWidth() const;
    void SetDecalMaxWidth(float);
    float GetDecalMinHeight() const;
    void SetDecalMinHeight(float);
    float GetDecalMaxHeight() const;
    void SetDecalMaxHeight(float);
    float GetDecalDepth() const;
    void SetDecalDepth(float);
    float GetDecalShininess() const;
    void SetDecalShininess(float);
    bool HasParallaxShadows() const;
    void SetParallaxShadows(bool);
    bool GetAlphaBlending() const;
    void SetAlphaBlending(bool);
    bool GetAlphaTesting() const;
    void SetAlphaTesting(bool);
    bool GetDoNotSubdivide() const;
    void SetDoNotSubdivide(bool);
    bool QMultiplicativeBlending() const;
    void SetMultiplicativeBlending(bool);
    float GetDecalParallaxScale() const;
    void SetDecalParallaxScale(float);
    unsigned char GetDecalParallaxPasses() const;
    void SetDecalParallaxPasses(unsigned char);
    unsigned int GetDecalColor() const;
    void SetDecalColor(unsigned int);
    bool QUseGbufferNormal() const;
    void SetUseGbufferNormal(bool);
protected:
    static DecalData DefaultDecalData;
    DECAL_DATA_DATA Data;  // 0x0
};
