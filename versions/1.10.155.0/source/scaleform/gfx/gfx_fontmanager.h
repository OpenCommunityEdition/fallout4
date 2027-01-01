#pragma once
#include "scaleform/gfx/gfx_fontlib.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/text/text_fontmanager.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace GFx { class FontHandle; class FontLib; class FontManagerStates; class FontMap; class FontProvider; class FontResource; class MovieDataDef; class MovieDef; class MovieDefImpl; class MovieImpl; class ResourceWeakLib; class Translator; }}
namespace Scaleform { namespace Render { class Font; }}
namespace Scaleform { namespace Render { namespace Text { class FontManagerBase; }}}

namespace Scaleform {

namespace GFx {

class FontHandle : public Scaleform::Render::Text::FontHandle {
public:
    FontHandle(const Scaleform::GFx::FontHandle & handle) : Render::Text::FontHandle(handle), pSourceMovieDef(handle.pSourceMovieDef) { }
    FontHandle(Scaleform::Render::Text::FontManagerBase * pmanager, Scaleform::Render::Font * pfont, const char * pfontName, unsigned int overridenFontFlags, Scaleform::GFx::MovieDef * psourceMovieDef) : Render::Text::FontHandle(pmanager, pfont, pfontName, overridenFontFlags), pSourceMovieDef(psourceMovieDef) {
    }

    virtual ~FontHandle();
    bool operator==(const Scaleform::GFx::FontHandle &) const;
    Scaleform::Ptr<Scaleform::GFx::MovieDef> pSourceMovieDef;  // 0x38
};

class FontManagerStates : public Scaleform::RefCountBaseNTS<Scaleform::GFx::FontManagerStates, 327>, public Scaleform::GFx::StateBag {
public:
    FontManagerStates(Scaleform::GFx::StateBag * pdelegate) : pDelegate(pdelegate) { }
    virtual Scaleform::GFx::StateBag * GetStateBagImpl() const { return pDelegate; }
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
        FontKey(const char * pname, unsigned int style) : pFontName(pname), FontStyle(style) { }
        FontKey();
        static unsigned __int64 CalcHashCode(const char * pname, unsigned __int64 size, unsigned int matchStyle) {
            return String::BernsteinHashFunctionCIS(pname, size) ^ (matchStyle & Render::Text::FontHandle::FF_Style_Mask);
        }

        const char * pFontName;  // 0x0
        unsigned int FontStyle;  // 0x8
    };
    struct NodePtr {
        NodePtr(const Scaleform::GFx::FontManager::NodePtr & src) : pNode(src.pNode), SearchedForNonDeviceFont(src.SearchedForNonDeviceFont) {
        }

        NodePtr(Scaleform::GFx::FontHandle * pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
        NodePtr();
        bool operator==(const Scaleform::GFx::FontManager::FontKey &) const;
        bool operator==(const Scaleform::GFx::FontManager::NodePtr &) const;
        Scaleform::GFx::FontHandle * pNode;  // 0x0
        bool SearchedForNonDeviceFont;  // 0x8
    };
    struct NodePtrHashOp {
        unsigned __int64 operator()(const Scaleform::GFx::FontManager::FontKey & key) const {
            return FontKey::CalcHashCode(key.pFontName, strlen(key.pFontName), key.FontStyle);
        }

        unsigned __int64 operator()(const Scaleform::GFx::FontHandle * pnode) const {
            const char *pname = pnode->GetFontName();
            return FontKey::CalcHashCode(pname, strlen(pname), pnode->GetFontFlags());
        }

        unsigned __int64 operator()(const Scaleform::GFx::FontManager::NodePtr & node) const { return operator()(node.pNode); }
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

inline bool FontManager::NodePtr::operator==(const NodePtr &other) const {
    if (pNode == other.pNode)
        return true;
    const unsigned mask = Render::Font::FF_CreateFont_Mask | Render::Font::FF_DeviceFont;
    return ((pNode->GetFontFlags() ^ other.pNode->GetFontFlags()) & mask) == 0 &&
           String::CompareNoCase(pNode->GetFontName(), other.pNode->GetFontName()) == 0;
}

// The code page and the device font count only when the key has them.
inline bool FontManager::NodePtr::operator==(const FontKey &key) const {
    const unsigned mask = Render::Font::FF_Style_Mask |
                          ((key.FontStyle & Render::Font::FF_CodePage_Mask) ? Render::Font::FF_CodePage_Mask : 0) |
                          (key.FontStyle & Render::Font::FF_DeviceFont);
    return (pNode->GetFontFlags() & mask) == (key.FontStyle & (Render::Font::FF_CreateFont_Mask | Render::Font::FF_DeviceFont)) &&
           String::CompareNoCase(pNode->GetFontName(), key.pFontName) == 0;
}

inline FontHandle::~FontHandle() {
    if (pFontManager)
        static_cast<FontManager *>(pFontManager)->RemoveFontHandle(this);
    pFont = NULL;
}

}  // namespace GFx

}  // namespace Scaleform
