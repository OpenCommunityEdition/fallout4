#pragma once
#include "bsgraphics/bsgraphicstypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSFixedString;
class NiTexture;

class BSEffectShaderData : public BSIntrusiveRefCounted {
public:
    BSEffectShaderData();
    NiTexture * QBaseTexture() const;
    void SetBaseTexture(NiTexture * apTex);
    NiTexture * QPaletteTexture() const;
    void SetPaletteTexture(NiTexture * apTex);
    NiTexture * QBlockOutTexture() const;
    void SetBlockOutTexture(NiTexture * apTex);
    BSGraphics::TextureAddressMode QClampMode() const;
    void SetClampMode(BSGraphics::TextureAddressMode);
    const NiColorA & QFillColor() const;
    void SetFillColor(const NiColorA & aColor) { FillColor = aColor; }
    float QBaseFillScale() const { return fBaseFillScale; }
    void SetBaseFillScale(float afBaseFillScale);
    float QFillAlpha() const { return FillColor.a; }
    void SetFillAlpha(float afAlpha);
    float QBaseFillAlpha() const;
    void SetBaseFillAlpha(float afAlpha);
    const NiColorA & QRimColor() const { return RimColor; }
    void SetRimColor(const NiColorA & aColor);
    float QRimAlpha() const { return RimColor.a; }
    void SetRimAlpha(float afAlpha);
    float QBaseRimAlpha() const;
    void SetBaseRimAlpha(float afAlpha);
    float QUOffset() const;
    void SetUOffset(float afOffset);
    float QVOffset() const;
    void SetVOffset(float afOffset);
    float QUScale() const { return fUScale; }
    void SetUScale(float afScale);
    float QVScale() const { return fVScale; }
    void SetVScale(float afScale);
    float QEdgeExponent() const { return fEdgeExponent; }
    void SetEdgeExponent(float afEdgeExponent);
    float QBoundDiameter() const;
    void SetBoundDiameter(float afBoundDiameter);
    NiAlphaProperty::AlphaFunction QAlphaSrcBlend() const { return eSrcBlend; }
    void SetAlphaSrcBlend(unsigned int auiBlend);
    NiAlphaProperty::AlphaFunction QAlphaDestBlend() const;
    void SetAlphaDestBlend(unsigned int auiBlend);
    BSGraphics::DepthStencilDepthMode QZTestFunc() const;
    void SetZTestFunc(BSGraphics::DepthStencilDepthMode aeTest);
    unsigned int QAlphaTestRef() const { return ucAlphaTestRef; }
    void SetAlphaTestRef(unsigned int auiRef);
    void SetGrayscaleToColor(bool abGrayscaleToColor);
    bool QGrayscaleToColor() const;
    void SetGrayscaleToAlpha(bool abGrayscaleToAlpha);
    bool QGrayscaleToAlpha() const;
    void SetIgnoreTextureAlpha(bool abIgnore);
    bool QIgnoreTextureAlpha() const;
    void SetBaseTextureProjectedUVs(bool abProjected);
    bool QBaseTextureProjectedUVs() const;
    void SetIgnoreBaseGeometryTextureAlpha(bool abIgnore);
    bool QIgnoreBaseGeometryTextureAlpha() const;
    void SetLighting(bool abLit);
    bool QLighting() const;
    void SetAlpha(bool abAlpha);
    bool QAlpha() const;
    void SetNodeFilterFunction(bool (*apNodeFilterFunction)(const BSFixedString &));
    bool (*QNodeFilterFunction() const)(const BSFixedString &);
protected:
    bool (*pNodeFilterFunction)(const BSFixedString &);  // 0x8
    NiPointer<NiTexture> spBaseTexture;  // 0x10
    NiPointer<NiTexture> spPaletteTexture;  // 0x18
    NiPointer<NiTexture> spBlockOutTexture;  // 0x20
    BSGraphics::TextureAddressMode eTextureClampMode;  // 0x28
    NiColorA FillColor;  // 0x2c
    NiColorA RimColor;  // 0x3c
    float fBaseFillScale;  // 0x4c
    float fBaseFillAlpha;  // 0x50
    float fBaseRimAlpha;  // 0x54
    float fUOffset;  // 0x58
    float fVOffset;  // 0x5c
    float fUScale;  // 0x60
    float fVScale;  // 0x64
    float fEdgeExponent;  // 0x68
    float fBoundDiameter;  // 0x6c
    NiAlphaProperty::AlphaFunction eSrcBlend;  // 0x70
    NiAlphaProperty::AlphaFunction eDestBlend;  // 0x74
    BSGraphics::DepthStencilDepthMode eZTestFunc;  // 0x78
    unsigned char ucAlphaTestRef;  // 0x7c
    bool bGrayscaleToColor;  // 0x7d
    bool bGrayscaleToAlpha;  // 0x7e
    bool bIgnoreTextureAlpha;  // 0x7f
    bool bBaseTextureProjectedUVs;  // 0x80
    bool bIgnoreBaseGeomTexAlpha;  // 0x81
    bool bLighting;  // 0x82
    bool bAlpha;  // 0x83
};
