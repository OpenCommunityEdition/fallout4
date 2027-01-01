#pragma once
#include "bsmenu/components/bsgfxobject.h"
#include "bssystem/bsfixedstring.h"
#include "scaleform/gfx/gfx_player.h"
#ifdef BETAVERSION
namespace Scaleform { namespace GFx { class Value; }}
#endif

class BSGFxDisplayObject;
class BSGFxDisplayObjectScopedUpdate;
template <class T> class NiRect;
namespace Scaleform { namespace GFx { class DisplayObject; class Movie; }}

class BSGFxDisplayObject : public BSGFxObject {
public:
    struct DisplayObjectInit {
        explicit DisplayObjectInit(const char * apSymbolName);
        DisplayObjectInit();
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;  // 0x0
        BSFixedStringCS symbolName;  // 0xe0
        BSFixedStringCS instanceName;  // 0xe8
        int depth;  // 0xf0
        Scaleform::GFx::MemberValueSet initArgs;  // 0xf8
    };
    struct InitialDisplayState {
        InitialDisplayState(float aOriginalWidth, float aOriginalHeight) : OriginalWidth(aOriginalWidth), OriginalHeight(aOriginalHeight) {}
        InitialDisplayState() : OriginalWidth(0.0f), OriginalHeight(0.0f) {}
        float OriginalWidth;  // 0x0
        float OriginalHeight;  // 0x4
    };
    virtual ~BSGFxDisplayObject();
private:
    BSGFxDisplayObject(const BSGFxDisplayObject & arFlashObject);
public:
    BSGFxDisplayObject(BSGFxDisplayObject & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
    BSGFxDisplayObject(const Scaleform::GFx::Movie & arParentObject, const char * arObjectInit);
    BSGFxDisplayObject(const Scaleform::GFx::Value & arParentObject, const char * arObjectInit);
    BSGFxDisplayObject(const Scaleform::GFx::Value & arFlashObject);
    BSGFxDisplayObject();

    // Makes a child of this object, and adds it to an array of std::unique_ptr.
    template <class ArrayType, class InitType>
    typename ArrayType::value_type::element_type & AddChild(ArrayType & arArray, const InitType & arInit) {
        arArray.Add(new typename ArrayType::value_type::element_type(*this, arInit));
        return *arArray.GetLast();
    }

    void RemoveChild(const BSGFxDisplayObject & arChildDisplayObject);
private:
    static Scaleform::GFx::Value CreateChildDisplayObject(Scaleform::GFx::Value & arParentObject, const BSGFxDisplayObject::DisplayObjectInit & arObjectInit);
public:
    bool GotoAndPlay(const char * frame);
    bool GotoAndStop(const char * frame);
    bool GotoAndPlayI(unsigned int frame);
    bool GotoAndStopI(unsigned int frame);
    bool SetText(const char * ptext);
    bool SetTextHTML(const char * ptext);
protected:
    NiRect<float> GetBounds(const char * apTargetCoordinateSpace) const;
    const Scaleform::GFx::DisplayObject * const GetDisplayObject() const;
    float GetAlphaNormalized() const;
    float GetBlendedAlpha() const;
private:
    BSGFxDisplayObject & operator=(const BSGFxDisplayObject &);
    BSGFxDisplayObject * const pParentDisplayObject;  // 0x40
    BSGFxDisplayObject::InitialDisplayState InitialState;  // 0x48
};

class BSGFxDisplayObjectScopedUpdate {
public:
    enum VERTICAL_ALIGNMENT {
        VA_BOTTOM,
        VA_CENTER,
        VA_TOP,
    };
    enum HORIZONTAL_ALIGNMENT {
        HA_LEFT,
        HA_CENTER,
        HA_RIGHT,
    };
    typedef Scaleform::GFx::Value GFxValue;
    typedef Scaleform::GFx::Value::DisplayInfo GFxDisplayInfo;
private:
    BSGFxDisplayObjectScopedUpdate(const BSGFxDisplayObjectScopedUpdate & arDisplayObject);
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject & arDisplayObject);
    ~BSGFxDisplayObjectScopedUpdate();
    void SetX(float x);
    void SetY(float y);
    void SetRotation(float degrees);
    void SetXScale(float xscale);
    void SetYScale(float yscale);
    void SetAlpha(float alpha);
    void SetVisible(bool visible);
    void SetZ(float);
    void SetXRotation(float degrees);
    void SetYRotation(float degrees);
    void SetZScale(float zscale);
    void SetFOV(float fov);
    void ScaleToWidth(float aWidth);
    void ScaleToHeight(float aHeight);
    void AlignVertical(BSGFxDisplayObjectScopedUpdate::VERTICAL_ALIGNMENT eAlignment, float aY);
    void AlignHorizontal(BSGFxDisplayObjectScopedUpdate::HORIZONTAL_ALIGNMENT eAlignment, float aX);
    float ModifyAlpha(float fDelta);
    float ModifyX(float fDelta);
    float ModifyY(float fDelta);
private:
    BSGFxDisplayObjectScopedUpdate & operator=(const BSGFxDisplayObjectScopedUpdate &);
    BSGFxDisplayObject & RefDisplayObject;  // 0x0
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;  // 0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;  // 0xf0
#ifdef BETAVERSION
public:
    bool IsOkayToSetDisplayInfoValue(Scaleform::GFx::Value::DisplayInfo::Flags aeFlag);
#endif
};
