#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_fontmanager.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace GFx { class FontHandle; class FontLib; class FontManagerStates; class FontMap; class FontProvider; class FontResource; class MovieDataDef; class MovieDef; class MovieDefImpl; class MovieImpl; class ResourceWeakLib; class Translator; }}
namespace Scaleform { namespace Render { class Font; }}
namespace Scaleform { namespace Render { namespace Text { class FontManagerBase; }}}

namespace Scaleform {

namespace GFx {

class FontHandle : public Scaleform::Render::Text::FontHandle {
public:
    FontHandle(const Scaleform::GFx::FontHandle &);
    FontHandle(Scaleform::Render::Text::FontManagerBase *, Scaleform::Render::Font *, const char *, unsigned int, Scaleform::GFx::MovieDef *);
    virtual ~FontHandle();
    bool operator==(const Scaleform::GFx::FontHandle &) const;
    Scaleform::Ptr<Scaleform::GFx::MovieDef> pSourceMovieDef;  // 0x38
};

class FontManagerStates : public Scaleform::RefCountBaseNTS<Scaleform::GFx::FontManagerStates, 327>, public Scaleform::GFx::StateBag {
public:
    FontManagerStates(Scaleform::GFx::StateBag *);
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const;
    virtual Scaleform::GFx::State * GetStateAddRef(Scaleform::GFx::State::StateType) const;
    unsigned char CheckStateChange(Scaleform::GFx::FontLib *, Scaleform::GFx::FontMap *, Scaleform::GFx::FontProvider *, Scaleform::GFx::Translator *);
    Scaleform::Ptr<Scaleform::GFx::FontLib> pFontLib;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::FontMap> pFontMap;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::FontProvider> pFontProvider;  // 0x28
    Scaleform::Ptr<Scaleform::GFx::Translator> pTranslator;  // 0x30
private:
    Scaleform::GFx::StateBag * pDelegate;  // 0x38
};

class FontManager : public Scaleform::Render::Text::FontManagerBase {
public:
    struct FontKey {
        FontKey(const char *, unsigned int);
        FontKey();
        static unsigned __int64 CalcHashCode(const char *, unsigned __int64, unsigned int);
        const char * pFontName;  // 0x0
        unsigned int FontStyle;  // 0x8
    };
    struct NodePtr {
        NodePtr(const Scaleform::GFx::FontManager::NodePtr &);
        NodePtr(Scaleform::GFx::FontHandle *);
        NodePtr();
        bool operator==(const Scaleform::GFx::FontManager::FontKey &) const;
        bool operator==(const Scaleform::GFx::FontManager::NodePtr &) const;
        Scaleform::GFx::FontHandle * pNode;  // 0x0
        bool SearchedForNonDeviceFont;  // 0x8
    };
    struct NodePtrHashOp {
        unsigned __int64 operator()(const Scaleform::GFx::FontManager::FontKey &) const;
        unsigned __int64 operator()(const Scaleform::GFx::FontHandle *) const;
        unsigned __int64 operator()(const Scaleform::GFx::FontManager::NodePtr &) const;
    };
    typedef Scaleform::HashSetLH<Scaleform::GFx::FontManager::NodePtr, Scaleform::GFx::FontManager::NodePtrHashOp, Scaleform::GFx::FontManager::NodePtrHashOp, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontManager::NodePtr, Scaleform::GFx::FontManager::NodePtrHashOp> > FontSet;
protected:
    Scaleform::GFx::FontHandle * FindOrCreateHandle(const char *, unsigned int, Scaleform::GFx::FontResource **, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *);
    Scaleform::GFx::FontHandle * CreateFontHandleFromName(const char *, unsigned int, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *);
private:
    void commonInit();
public:
    FontManager(Scaleform::GFx::ResourceWeakLib *, Scaleform::GFx::FontManagerStates *);
    FontManager(Scaleform::GFx::MovieImpl *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::FontManagerStates *);
    virtual ~FontManager();
    virtual Scaleform::GFx::FontHandle * CreateFontHandle(const char *, unsigned int, bool, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *);
    void RemoveFontHandle(Scaleform::GFx::FontHandle *);
    virtual Scaleform::GFx::FontHandle * GetEmptyFont();
    virtual void CleanCache();
    void CleanCacheFor(Scaleform::GFx::MovieDefImpl *);
    void SetIMECandidateFont(Scaleform::GFx::FontHandle *);
    Scaleform::GFx::MovieDefImpl * GetDefImpl() const { return pDefImpl; }
protected:
    Scaleform::HashSetLH<Scaleform::GFx::FontManager::NodePtr, Scaleform::GFx::FontManager::NodePtrHashOp, Scaleform::GFx::FontManager::NodePtrHashOp, 2, Scaleform::HashsetCachedEntry<Scaleform::GFx::FontManager::NodePtr, Scaleform::GFx::FontManager::NodePtrHashOp> > CreatedFonts;  // 0x10
    Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2, Scaleform::ArrayDefaultPolicy> FontMovies;  // 0x18
    Scaleform::GFx::MovieDefImpl * pDefImpl;  // 0x30
    Scaleform::GFx::ResourceWeakLib * pWeakLib;  // 0x38
    Scaleform::GFx::FontManagerStates * pState;  // 0x40
    Scaleform::Ptr<Scaleform::GFx::FontHandle> pEmptyFont;  // 0x48
    Scaleform::GFx::FontMap::MapEntry FontMapEntry;  // 0x50
    Scaleform::GFx::MovieImpl * pMovie;  // 0x60
    Scaleform::Ptr<Scaleform::GFx::FontHandle> pIMECandidateFont;  // 0x68
};

}  // namespace GFx

}  // namespace Scaleform
