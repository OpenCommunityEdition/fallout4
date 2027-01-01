#pragma once
#include <math.h>
#include "scaleform/render/render_twips.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_drawableimage.h"
#include "scaleform/render/render_filterparams.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class BevelFilter; class BlurFilter; class CacheAsBitmapFilter; class ColorMatrixFilter; class Filter; class FilterSet; class GlowFilter; class Image; class ShadowFilter; struct BlurFilterParams; template <class T> class Point; }}

namespace Scaleform {

namespace Render {

class Filter : public Scaleform::RefCountBase<Scaleform::Render::Filter, 2> {
public:
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const = 0;
    virtual bool IsContributing() const = 0;
    virtual bool CanCacheAcrossTransform(bool, bool, bool) const = 0;
    Filter(Scaleform::Render::FilterType aeFilterType) : Type(aeFilterType), Frozen(false) {}
    Scaleform::Render::FilterType GetFilterType() const { return Type; }
    bool IsFrozen() const;
    void Freeze() { Frozen = true; }
protected:
    Scaleform::Render::FilterType Type;  // 0x10
    bool Frozen;  // 0x14
};

class BlurFilterImpl : public Scaleform::Render::Filter {
public:
    BlurFilterImpl(Scaleform::Render::FilterType type) : Filter(type) {
        Params.Mode &= ~BlurFilterParams::Mode_FilterMask;
        Params.Mode |= type;
        Distance = Angle = 0.0f;
    }

    BlurFilterImpl(Scaleform::Render::FilterType type, const Scaleform::Render::BlurFilterParams &params) : Filter(type), Params(params), Distance(0.0f), Angle(0.0f) { }
    Scaleform::Render::BlurFilterParams & GetParams() { return Params; }
    const Scaleform::Render::BlurFilterParams & GetParams() const { return Params; }
    void SetParams(const Scaleform::Render::BlurFilterParams &);
    void SetFlags(unsigned int);
    unsigned int GetFlags() const;
    float GetDistance() const { return Distance; }
    float GetAngle() const { return Angle; }
    Scaleform::Render::Point<float> GetOffset() const;
    void SetAngleDistance(float angle, float distance) {
        Angle = angle;
        Distance = distance;
        Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
    }

    virtual bool CanCacheAcrossTransform(bool, bool, bool) const;
protected:
    Scaleform::Render::BlurFilterParams Params;  // 0x18
    float Distance;  // 0x3c
    float Angle;  // 0x40
};

class BlurFilter : public Scaleform::Render::BlurFilterImpl {
public:
    BlurFilter(float blurX = 4.0f, float blurY = 4.0f, unsigned int passes = 1) : BlurFilterImpl(Filter_Blur) {
        Params.BlurX = PixelsToTwips(blurX);
        Params.BlurY = PixelsToTwips(blurY);
        Params.Passes = passes;
    }

    BlurFilter(const Scaleform::Render::BlurFilterParams &params) : BlurFilterImpl(Filter_Blur, params) { }
    Scaleform::Render::BlurFilter & operator=(const Scaleform::Render::BlurFilter &);
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    virtual bool IsContributing() const;
};

class ShadowFilter : public Scaleform::Render::BlurFilterImpl {
public:
    ShadowFilter(float angle = 3.14159265f / 4, float distance = 4.0f, float blurX = 4.0f, float blurY = 4.0f, unsigned int passes = 1) :
        BlurFilterImpl(Filter_Shadow) {
        Params.BlurX = PixelsToTwips(blurX);
        Params.BlurY = PixelsToTwips(blurY);
        Params.Passes = passes;
        SetAngleDistance(angle, PixelsToTwips(distance));
        Params.Colors[0].SetColor(0, 0, 0, 255);
    }

    ShadowFilter(const Scaleform::Render::BlurFilterParams &params, float angle, float distance) : BlurFilterImpl(Filter_Shadow, params) {
        SetAngleDistance(angle, PixelsToTwips(distance));
    }

    Scaleform::Render::ShadowFilter & operator=(const Scaleform::Render::ShadowFilter &);
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    virtual bool IsContributing() const;
    virtual bool CanCacheAcrossTransform(bool, bool, bool) const;
};

class GlowFilter : public Scaleform::Render::BlurFilterImpl {
public:
    GlowFilter(float blurX = 6.0f, float blurY = 6.0f, unsigned int passes = 1) : BlurFilterImpl(Filter_Glow) {
        Params.BlurX = PixelsToTwips(blurX);
        Params.BlurY = PixelsToTwips(blurY);
        Params.Passes = passes;
        Params.Offset = Point<float>(0.0f, 0.0f);
        Params.Colors[0].SetColor(255, 0, 0, 255);
        Params.Strength = 2.0f;
    }

    GlowFilter(const Scaleform::Render::BlurFilterParams &params) : BlurFilterImpl(Filter_Glow, params) { }
    Scaleform::Render::GlowFilter & operator=(const Scaleform::Render::GlowFilter &);
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    virtual bool IsContributing() const;
};

class BevelFilter : public Scaleform::Render::BlurFilterImpl {
public:
    BevelFilter(float blurX = 4.0f, float blurY = 4.0f, unsigned int passes = 1) : BlurFilterImpl(Filter_Bevel) {
        Params.BlurX = PixelsToTwips(blurX);
        Params.BlurY = PixelsToTwips(blurY);
        Params.Passes = passes;
        SetAngleDistance(3.14159265f / 4, PixelsToTwips(4.0f));
        Params.Mode |= BlurFilterParams::Mode_Inner | BlurFilterParams::Mode_Highlight;
        Params.Colors[0].SetColor(0, 0, 0, 255);
        Params.Colors[1].SetColor(255, 255, 255, 255);
    }

    BevelFilter(const Scaleform::Render::BlurFilterParams &params, float angle, float distance) : BlurFilterImpl(Filter_Bevel, params) {
        SetAngleDistance(angle, PixelsToTwips(distance));
    }

    Scaleform::Render::BevelFilter & operator=(const Scaleform::Render::BevelFilter &);
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    virtual bool IsContributing() const;
    virtual bool CanCacheAcrossTransform(bool, bool, bool) const;
};

class ColorMatrixFilter : public Scaleform::Render::Filter {
public:
    ColorMatrixFilter();
    virtual ~ColorMatrixFilter();
    float &operator[](unsigned int auiValue) { return MatrixData[auiValue]; }
    float operator[](unsigned int auiValue) const {
        if (auiValue < 20)
            return MatrixData[auiValue];
        return 0.0f;
    }
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    Scaleform::Render::ColorMatrixFilter & operator=(const Scaleform::Render::ColorMatrixFilter &);
    virtual bool IsContributing() const;
    virtual bool CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const { return !abValue3; }
    static const unsigned int ColorMatrixEntries;
protected:
    float MatrixData[20];  // 0x18
};

class CacheAsBitmapFilter : public Scaleform::Render::Filter {
public:
    CacheAsBitmapFilter();
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    Scaleform::Render::CacheAsBitmapFilter & operator=(const Scaleform::Render::CacheAsBitmapFilter &);
    virtual bool IsContributing() const { return true; }
    virtual bool CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const { return !abValue3; }
};

class DisplacementMapFilter : public Scaleform::Render::Filter {
public:
    enum DisplacementMode {
        DisplacementMode_Wrap,
        DisplacementMode_Clamp,
        DisplacementMode_Ignore,
        DisplacementMode_Color,
        DisplacementMode_Count,
    };
    DisplacementMapFilter(Scaleform::Render::Image *pimage = NULL, Scaleform::Render::Point<float> mapPoint = Scaleform::Render::Point<float>(0.0f),
                          Scaleform::Render::DrawableImage::ChannelBits componentX = Scaleform::Render::DrawableImage::Channel_Red,
                          Scaleform::Render::DrawableImage::ChannelBits componentY = Scaleform::Render::DrawableImage::Channel_Red,
                          Scaleform::Render::DisplacementMapFilter::DisplacementMode mode = DisplacementMode_Wrap, float scaleX = 0.0f,
                          float scaleY = 0.0f, Scaleform::Render::Color color = Scaleform::Render::Color(0));
    virtual bool IsContributing() const { return true; }
    virtual bool CanCacheAcrossTransform(bool abValue, bool abValue2, bool abValue3) const { return !abValue3; }
    virtual Scaleform::Render::Filter * Clone(Scaleform::MemoryHeap *) const;
    Scaleform::Ptr<Scaleform::Render::Image> DisplacementMap;  // 0x18
    Scaleform::Render::Point<float> MapPoint;  // 0x20
    Scaleform::Render::DrawableImage::ChannelBits ComponentX;  // 0x28
    Scaleform::Render::DrawableImage::ChannelBits ComponentY;  // 0x2c
    Scaleform::Render::DisplacementMapFilter::DisplacementMode Mode;  // 0x30
    float ScaleX;  // 0x34
    float ScaleY;  // 0x38
    Scaleform::Render::Color ColorValue;  // 0x3c
};

class FilterSet : public Scaleform::RefCountBase<Scaleform::Render::FilterSet, 2> {
public:
    FilterSet(Scaleform::Render::Filter *);
    virtual ~FilterSet();
    bool IsFrozen() const;
    void Freeze();
    unsigned int GetFilterCount() const;
    const Scaleform::Render::Filter * GetFilter(unsigned __int64) const;
    void SetFilter(unsigned __int64, Scaleform::Render::Filter *);
    void AddFilter(Scaleform::Render::Filter *);
    void InsertFilterAt(unsigned __int64, Scaleform::Render::Filter *);
    void RemoveFilterAt(unsigned __int64);
    void RemoveFilter(Scaleform::Render::Filter *);
    const Scaleform::Array<Scaleform::Ptr<Scaleform::Render::Filter>, 2, Scaleform::ArrayDefaultPolicy> & GetFilters() const;
    bool GetCacheAsBitmap() const;
    void SetCacheAsBitmap(bool);
    Scaleform::Render::FilterSet * Clone(bool, Scaleform::MemoryHeap *) const;
    bool IsContributing() const;
    bool CanCacheAcrossTransform(bool, bool, bool) const;
protected:
    Scaleform::Array<Scaleform::Ptr<Scaleform::Render::Filter>, 2, Scaleform::ArrayDefaultPolicy> Filters;  // 0x10
    bool Frozen;  // 0x28
    bool CacheAsBitmap;  // 0x29
    Scaleform::Ptr<Scaleform::Render::CacheAsBitmapFilter> pCacheAsBitmapFilter;  // 0x30
};

}  // namespace Render

}  // namespace Scaleform
