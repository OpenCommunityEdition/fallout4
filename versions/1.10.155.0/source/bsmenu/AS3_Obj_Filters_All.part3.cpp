#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include <new>
#include <atomic>
#include <string.h>

// @f4 0x1423df720
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::clone   as3_obj_filters_displacementmapfilter.cpp:241
namespace f4m_1423df730 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Traits;
}
namespace Instances
{
namespace fl_filters
{
class DisplacementMapFilter;
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter*
fl_filters_DisplacementMapFilter_ctor_3(void* memory, Scaleform::GFx::AS3::InstanceTraits::Traits& traits);

namespace Scaleform
{
namespace Render
{
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// src: PC_PDB_2019, filter properties
union Color
{
    struct Channels
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    } channels;
    uint32_t Raw;

    float GetAlpha() const
    {
        if (!channels.Alpha)
            return 0.0f;
        return static_cast<float>(channels.Alpha) / 255.0f;
    }

    void SetAlpha(float alpha)
    {
        channels.Alpha = static_cast<uint8_t>(static_cast<unsigned>(alpha * 255.0f));
    }

    void SetRGB(Color color)
    {
        channels.Red = static_cast<uint8_t>(color.Raw >> 16);
        channels.Green = static_cast<uint8_t>(color.Raw >> 8);
        channels.Blue = color.channels.Blue;
    }
};

template <class T>
struct Point
{
    T x;
    T y;
};

struct DisplacementMapFilter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    DrawableImage* Map;
    Point<float> MapPoint;
    uint32_t ComponentX;
    uint32_t ComponentY;
    enum ModeType
    {
        Wrap,
        Clamp,
        Ignore,
        UseColor
    } Mode;
    float ScaleX;
    float ScaleY;
    Color FillColor;
};
}

namespace GFx
{
// src: PC_PDB_2019
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    int RefCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    void operator=(const char* text);
};

// src: reasoned layout of the interned empty string
struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace InstanceTraits
{
class Traits;
}

struct StringManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    ASStringManager* pASStringManager;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

// src: PC_PDB_2019
class Traits
{
public:
    void* Alloc() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
};
}

// src: PC_PDB_2019
template <unsigned Stat>
class RefCountBaseGC
{
    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;
};

class Object : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

// src: PC_PDB_2019
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    void Release()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }
        return *this;
    }

    SPtr& SetPtr(T* object);

    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_display::BitmapData>&
SPtr<Instances::fl_display::BitmapData>::SetPtr(Instances::fl_display::BitmapData* object);

// src: PC_PDB_2019
class Value
{
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    Value() : Flags(0), ValueData(0) {}
    void Release()
    {
        const uint32_t flags = Flags;
        const int kind = static_cast<int>(flags & 0x1f);
        if (kind > 9)
        {
            if (static_cast<uint8_t>(flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned Flags;
    unsigned Bonus;
    uint64_t ValueData;
    uint64_t ClosureData;
};

namespace Instances
{
namespace fl_display
{
class BitmapData : public Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};
}

namespace fl_geom
{
// src: reasoned layout of the map point coordinates
class Point : public Object
{
public:
    double x;
    double y;
};
}

namespace fl_filters
{
// src: PC_PDB_2019
class BitmapFilter : public Object
{
public:
    Render::DisplacementMapFilter* pFilter;
};

class DisplacementMapFilter : public BitmapFilter
{
protected:
    explicit DisplacementMapFilter(InstanceTraits::Traits& traits);

public:
    void clone(SPtr<BitmapFilter>& result);

    void alphaGet(double& result) const
    {
        result = pFilter->FillColor.GetAlpha();
    }

    void colorGet(uint32_t& result) const
    {
        Render::Color color = pFilter->FillColor;
        color.channels.Alpha = 0;
        result = color.Raw;
    }

    void componentXGet(uint32_t& result) const { result = pFilter->ComponentX; }
    void componentYGet(uint32_t& result) const { result = pFilter->ComponentY; }
    void scaleXGet(double& result) const { result = pFilter->ScaleX; }
    void scaleYGet(double& result) const { result = pFilter->ScaleY; }

    void alphaSet(const Value&, double alpha)
    {
        pFilter->FillColor.SetAlpha(static_cast<float>(alpha));
    }

    void colorSet(const Value&, uint32_t rgb)
    {
        Render::Color color;
        color.Raw = rgb;
        pFilter->FillColor.SetRGB(color);
    }

    void componentXSet(const Value&, uint32_t value) { pFilter->ComponentX = value; }
    void componentYSet(const Value&, uint32_t value) { pFilter->ComponentY = value; }

    void scaleXSet(const Value&, double value) { pFilter->ScaleX = static_cast<float>(value); }
    void scaleYSet(const Value&, double value) { pFilter->ScaleY = static_cast<float>(value); }

    void mapBitmapSet(const Value&, fl_display::BitmapData* bitmapData)
    {
        MapBitmap.SetPtr(bitmapData);
        Render::DrawableImage* image = 0;
        if (MapBitmap.pObject)
            image = bitmapData->getDrawableImageFromBitmapData(bitmapData);
        Render::DisplacementMapFilter* filter = pFilter;
        if (image)
            image->AddRef();
        if (filter->Map)
            filter->Map->Release();
        filter->Map = image;
    }

    void mapPointGet(SPtr<fl_geom::Point>& result)
    {
        result.pObject->x = pFilter->MapPoint.x;
        result.pObject->y = pFilter->MapPoint.y;
    }

    const char* getModeName() const
    {
        switch (pFilter->Mode)
        {
        case Render::DisplacementMapFilter::Wrap:
            return "wrap";
        case Render::DisplacementMapFilter::Clamp:
            return "clamp";
        case Render::DisplacementMapFilter::Ignore:
            return "ignore";
        case Render::DisplacementMapFilter::UseColor:
            return "color";
        default:
            return "wrap";
        }
    }

    static void mapPointSet(Render::DisplacementMapFilter& filter, const Value&, fl_geom::Point* point)
    {
        double x = 0.0;
        double y = 0.0;
        if (point)
        {
            x = point->x;
            y = point->y;
        }
        filter.MapPoint.x = static_cast<float>(x);
        filter.MapPoint.y = static_cast<float>(y);
    }

    static void modeSet(Render::DisplacementMapFilter& filter, const Value&, const ASString& mode)
    {
        const char* text = mode.pNode->pData;
        if (strcmp(text, "wrap") == 0 || strcmp(text, "clamp") == 0 || strcmp(text, "ignore") == 0)
            filter.Mode = Render::DisplacementMapFilter::Wrap;
        else
            filter.Mode = Render::DisplacementMapFilter::Wrap;
    }

    SPtr<fl_display::BitmapData> MapBitmap;
};

// src: PC_PDB_2019 0x1423df730
void DisplacementMapFilter::clone(SPtr<BitmapFilter>& result)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.Alloc();
    DisplacementMapFilter* filter = memory ? fl_filters_DisplacementMapFilter_ctor_3(memory, traits) : 0;
    SPtr<fl_display::BitmapData> mapBitmap;
    ASString mode(&pTraits->pVM->pStringManager->pASStringManager->EmptyStringNode);

    double alpha;
    uint32_t color;
    uint32_t componentX;
    uint32_t componentY;
    alphaGet(alpha);
    colorGet(color);
    componentXGet(componentX);
    componentYGet(componentY);
    mapBitmap = MapBitmap;

    SPtr<fl_geom::Point> mapPoint;
    mapPointGet(mapPoint);
    mode = getModeName();

    double scaleX;
    double scaleY;
    scaleXGet(scaleX);
    scaleYGet(scaleY);

    Value tempResult;
    filter->alphaSet(tempResult, alpha);
    filter->colorSet(tempResult, color);
    filter->componentXSet(tempResult, componentX);
    filter->componentYSet(tempResult, componentY);

    filter->mapBitmapSet(tempResult, mapBitmap.pObject);

    Render::DisplacementMapFilter* renderFilter = filter->pFilter;
    mapPointSet(*renderFilter, tempResult, mapPoint.pObject);
    modeSet(*renderFilter, tempResult, mode);

    filter->scaleXSet(tempResult, scaleX);
    filter->scaleYSet(tempResult, scaleY);
    result.Pick(filter);
    tempResult.Release();
    mode.Release();
    mapBitmap.Release();
}
}
}
}
}
}
}   // namespace f4m_1423df730

// @f4 0x1423e07b0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::modeGet   as3_obj_filters_displacementmapfilter.cpp:181
namespace f4m_1423e07c0 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Mode_Wrap, Mode_Clamp, Mode_Ignore, Mode_Color };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

// The ActionScript name of a displacement mode.
inline const char* GetModeName(uint32_t mode)
{
    switch (mode)
    {
    case FilterParameters::Mode_Wrap:
        return "wrap";
    case FilterParameters::Mode_Clamp:
        return "clamp";
    case FilterParameters::Mode_Ignore:
        return "ignore";
    case FilterParameters::Mode_Color:
        return "color";
    }
    return "wrap";
}

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeGet(ASString& result)
{
    result = GetModeName(pFilter->mode);
}

}
}
}
}
}
}   // namespace f4m_1423e07c0

// @f4 0x1423e0810
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::modeSet   as3_obj_filters_displacementmapfilter.cpp:196
namespace f4m_1423e0820 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }

    ASStringNode* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeSet(const Value&, const ASString& value)
{
    // Every name stores the first mode.
    if (value == "wrap")
        pFilter->mode = 0;
    else if (value == "clamp")
        pFilter->mode = 0;
    else if (value == "ignore")
        pFilter->mode = 0;
    else if (value == "color")
        pFilter->mode = 0;
    else
        pFilter->mode = 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0820
