#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { namespace Text { struct StyleKey; template <class T> class StyleHashFunc; }}}
namespace Scaleform { namespace Render { namespace Text { struct Style; }}}

namespace Scaleform {

namespace GFx {

namespace Text {

struct StyleKey {
    StyleKey(Scaleform::Render::Text::StyleManagerBase::KeyType, const Scaleform::String &);
    StyleKey() : Type(Render::Text::StyleManagerBase::CSS_None) { }
    void Set(Scaleform::Render::Text::StyleManagerBase::KeyType type, const Scaleform::String & value) {
        Type = type;
        Value = value;
        HashValue = String::BernsteinHashFunction(Value.ToCStr(), Value.GetSize());
    }

    Scaleform::Render::Text::StyleManagerBase::KeyType Type;  // 0x0
    Scaleform::StringLH Value;  // 0x8
    unsigned __int64 HashValue;  // 0x10
};

template <class T>
class StyleHashFunc {
public:
    typedef T ValueType;
    UPInt operator()(const T &key) const { return key.HashValue; }
    static UPInt GetCachedHash(const T &key) { return key.HashValue; }
    static void SetCachedHash(T &key, UPInt hash) { key.HashValue = hash; }
    static const T &GetValue(const T &key) { return key; }
    static T &GetValue(T &key) { return key; }
};

class StyleManager : public Scaleform::Render::Text::StyleManagerBase {
public:
    enum States {
        Ready,
        Loading,
        LoadingFinished,
        Error,
    };
    StyleManager() : State(Ready) { }
    virtual ~StyleManager();
    bool ParseCSS(const wchar_t *, unsigned __int64);
    bool ParseCSS(const char *, unsigned __int64);
    const Scaleform::HashUncachedLH<Scaleform::GFx::Text::StyleKey, Scaleform::Render::Text::Style *, Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>, 325> & GetStyles() const;
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const wchar_t *, unsigned __int64) const;
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const char *, unsigned __int64) const;
    virtual const Scaleform::Render::Text::Style * GetStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const Scaleform::String &) const;
    void AddStyle(const Scaleform::GFx::Text::StyleKey &, Scaleform::Render::Text::Style *);
    void ClearStyles();
    void ClearStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const char *, unsigned __int64);
    void ClearStyle(Scaleform::Render::Text::StyleManagerBase::KeyType, const Scaleform::String &);
    const Scaleform::GFx::Text::StyleKey & GetTempStyleKey(Scaleform::Render::Text::StyleManagerBase::KeyType type, const Scaleform::String & value) const {
        TempKey.Set(type, value);
        return TempKey;
    }

    bool IsReady() const;
    bool IsLoading() const { return State == Loading; }
    bool IsLoadingFinished() const { return State == LoadingFinished; }
    bool IsError() const { return State == Error; }
    void SetState(Scaleform::GFx::Text::StyleManager::States state) { State = state; }
    void SetReady() const { State = Ready; }
private:
    Scaleform::HashUncachedLH<Scaleform::GFx::Text::StyleKey, Scaleform::Render::Text::Style *, Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey>, 325> Styles;  // 0x8
    mutable Scaleform::GFx::Text::StyleKey TempKey;  // 0x10
    mutable Scaleform::GFx::Text::StyleManager::States State;  // 0x28
};

}  // namespace Text

}  // namespace GFx

}  // namespace Scaleform
