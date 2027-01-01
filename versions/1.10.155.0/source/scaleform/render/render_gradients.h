#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { namespace Render { class GradientData; class GradientImage; class GradientRecord; class ImageData; class Palette; class PrimitiveFillManager; class Texture; class TextureManager; struct GradientKey; }}

namespace Scaleform {

namespace Render {

class GradientRecord {
public:
    GradientRecord(unsigned char aucValue, Scaleform::Render::Color aColor) : Ratio(aucValue) { ColorV.Raw = aColor.Raw; }
    GradientRecord() : Ratio(0) {}
    Scaleform::Render::GradientRecord LerpTo(const Scaleform::Render::GradientRecord &, float) const;
    unsigned int GetHashValue() const { return ColorV.Raw >> 16 ^ Ratio ^ ColorV.Raw; }
    bool operator==(const Scaleform::Render::GradientRecord &arGradientRecord) const {
        return Ratio == arGradientRecord.Ratio && ColorV.Raw == arGradientRecord.ColorV.Raw;
    }
    bool operator!=(const Scaleform::Render::GradientRecord &) const;
    unsigned char Ratio;  // 0x0
    Scaleform::Render::Color ColorV;  // 0x4
};

enum GradientType {
    GradientLinear,
    GradientRadial,
    GradientFocalPoint,
};

class GradientData : public Scaleform::RefCountBase<Scaleform::Render::GradientData, 257> {
public:
    GradientData(Scaleform::Render::GradientType, unsigned short, bool);
    virtual ~GradientData();
    void SetMorphTo(const Scaleform::Render::GradientData *apGradientData) { pMorphTo = apGradientData; }
    const Scaleform::Render::GradientData * GetMorphTo() const { return pMorphTo; }
    bool SetRecordCount(unsigned short, bool);
    unsigned short GetRecordCount() const { return RecordCount; }
    const Scaleform::Render::GradientRecord * GetRecords() const { return pRecords; }
    void SetFocalRatio(float afValue) { FocalRatio = afValue; }
    float GetFocalRatio() const { return FocalRatio; }
    bool IsLinearRGB() const { return LinearRGB; }
    void SetLinearRGB(bool);
    Scaleform::Render::GradientType GetGradientType() const { return static_cast<Scaleform::Render::GradientType>(Type); }
    void SetLerp(const Scaleform::Render::GradientData *, const Scaleform::Render::GradientData *, float);
    unsigned int CalcImageSize() const;
    const Scaleform::Render::GradientRecord &At(unsigned int auiValue) const { return pRecords[auiValue]; }
    Scaleform::Render::GradientRecord &At(unsigned int auiValue) { return pRecords[auiValue]; }
    unsigned __int64 GetHashValue(float) const;
    bool operator==(const Scaleform::Render::GradientData &) const;

    friend bool operator==(const GradientImage *a, const GradientKey &b);

private:
    static const unsigned int ImageSizeTable[0];
    bool LinearRGB;  // 0x10
    unsigned char Type;  // 0x11
    unsigned short RecordCount;  // 0x12
    Scaleform::Render::GradientRecord * pRecords;  // 0x18
    float FocalRatio;  // 0x20
    const Scaleform::Render::GradientData * pMorphTo;  // 0x28
};

struct GradientKey {
    GradientKey(const Scaleform::Render::GradientData *apGradientData, float afValue) : pData(apGradientData), MorphRatio(afValue) {}
    unsigned __int64 operator()() const;
    bool operator==(const Scaleform::Render::GradientKey &);
    const Scaleform::Render::GradientData * pData;  // 0x0
    float MorphRatio;  // 0x8
};

class GradientImage : public Scaleform::Render::Image {
public:
    struct PtrHashFunctor {
        unsigned __int64 operator()(const GradientKey &key) const { return key.pData->GetHashValue(key.MorphRatio); }
        unsigned __int64 operator()(const GradientImage *image) const { return image->pData->GetHashValue(image->MorphRatio); }
    };
    GradientImage(Scaleform::Render::PrimitiveFillManager *, Scaleform::Render::GradientData *, float);
    virtual ~GradientImage();
    virtual Scaleform::Render::ImageBase::ImageType GetImageType() const { return Scaleform::Render::ImageBase::Type_GradientImage; }
    virtual Scaleform::Render::ImageFormat GetFormat() const { return Scaleform::Render::Image_R8G8B8A8; }
    virtual Scaleform::Render::Size<unsigned long> GetSize() const { return Size; }
    virtual unsigned int GetUse() const { return 0; }
    virtual unsigned int GetMipmapCount() const { return 1; }
    virtual bool Decode(Scaleform::Render::ImageData *, void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *), void *) const;
    virtual Scaleform::Render::Texture * GetTexture(Scaleform::Render::TextureManager *);
    const Scaleform::Render::GradientData * GetGradientData() const { return pData; }
    float GetMorphRatio() const { return MorphRatio; }
    bool operator==(const Scaleform::Render::GradientImage &) const;
    virtual Scaleform::Render::Image * GetAsImage() { return this; }
    friend bool operator==(const GradientImage *a, const GradientKey &b);

private:
    Scaleform::Render::PrimitiveFillManager * pManager;  // 0x28
    Scaleform::Ptr<Scaleform::Render::GradientData> pData;  // 0x30
    Scaleform::Render::Size<unsigned long> Size;  // 0x38
    float MorphRatio;  // 0x40
};

// Gradients without morphing are equal at any ratio.
inline bool operator==(const GradientImage *a, const GradientKey &b) {
    return *a->pData == *b.pData && (!b.pData->pMorphTo || a->MorphRatio == b.MorphRatio);
}

}  // namespace Render

}  // namespace Scaleform
