#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { class Font; class FontCacheHandle; class FontCacheHandleManager; class FontCacheHandleRef; class GlyphCache; }}

namespace Scaleform {

namespace Render {

class FontCacheHandleManager : public Scaleform::RefCountBase<Scaleform::Render::FontCacheHandleManager, 75> {
public:
    enum FontListType {
        Font_LiveList,
        Font_KillList,
        Font_List_Count,
    };
    FontCacheHandleManager(Scaleform::MemoryHeap *, Scaleform::Render::GlyphCache *);
    virtual ~FontCacheHandleManager() { DestroyAllFonts(); }
    void ProcessKillList();
    void DestroyAllFonts();
    Scaleform::Render::FontCacheHandle * RegisterFont(Scaleform::Render::Font *);
private:
    Scaleform::Lock * getLock() { return &FontLock; }
    void fontLost(Scaleform::Render::FontCacheHandleRef *);
    void destroyFontList_NTS(Scaleform::Render::FontCacheHandleManager::FontListType);
    Scaleform::Lock FontLock;  // 0x10
    Scaleform::List<Scaleform::Render::FontCacheHandle, Scaleform::Render::FontCacheHandle> Fonts[2];  // 0x38
    Scaleform::MemoryHeap * pRenderHeap;  // 0x58
    Scaleform::Render::GlyphCache * pCache;  // 0x60
};

class FontCacheHandle : public Scaleform::ListNode<Scaleform::Render::FontCacheHandle>, public Scaleform::NewOverrideBase<75> {
public:
    FontCacheHandle(Scaleform::Render::FontCacheHandleManager *apFontCacheHandleManager, Scaleform::Render::Font *apFont) :
        pManager(apFontCacheHandleManager),
        pFont(apFont) {
    }
    Scaleform::Render::FontCacheHandleManager * pManager;  // 0x10
    Scaleform::Render::Font * pFont;  // 0x18
};

}  // namespace Render

}  // namespace Scaleform
