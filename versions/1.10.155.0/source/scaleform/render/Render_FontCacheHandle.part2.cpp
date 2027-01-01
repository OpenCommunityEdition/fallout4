#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x142423880
// Scaleform::Render::FontCacheHandleManager::DestroyAllFonts   render_fontcachehandle.cpp:53
namespace f4m_142423890 {
namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
class RefCountImpl;
extern "C" void Scaleform_RefCountImpl_Release(RefCountImpl* object);

class MemoryHeap {
    struct HeapVTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const HeapVTable* methods;

public:
    void Free(void* storage) { methods->Free(this, storage); }
};

namespace Render {
class FontCacheHandleManager;

struct ListLink {
    ListLink* prev;
    ListLink* next;

    void Clear()
    {
        prev = this;
        next = this;
    }
};

class FontCacheHandle;

struct Font {
    unsigned char fontState[0x28];
    void* volatile handleManager;
    FontCacheHandle* handle;
};

class FontCacheHandle : public ListLink {
public:
    FontCacheHandleManager* manager;
    Font* font;

    void DetachFont()
    {
        font->handle = 0;
        void* manager = InterlockedExchangePointer(&font->handleManager, 0);
        if (manager)
            Scaleform_RefCountImpl_Release(static_cast<RefCountImpl*>(manager));
        font = 0;
    }
};

class GlyphCache {
public:
    void CleanUpFont(FontCacheHandle* fontHandle);
    void MergeCacheSlots();
};

class Lock {
    CRITICAL_SECTION section;

public:
    class Locker {
        Lock* lock;

    public:
        explicit Locker(Lock* lock) : lock(lock) { EnterCriticalSection(&lock->section); }
        ~Locker() { LeaveCriticalSection(&lock->section); }
    };
};

class FontCacheHandleManager {
    unsigned char refCountState[0x10];
    Lock lock;
    ListLink fonts;
    ListLink killList;
    MemoryHeap* heap;
    GlyphCache* glyphCache;

    enum FontListType { RegisteredFonts, KilledFonts };
    void destroyFontList_NTS(FontListType type);

public:
    void DestroyAllFonts();
};

inline void FontCacheHandleManager::destroyFontList_NTS(FontListType type)
{
    ListLink& list = type == KilledFonts ? killList : fonts;
    ListLink* link = list.next;
    if (link != &list) {
        bool cleaned = false;
        do {
            FontCacheHandle* handle = static_cast<FontCacheHandle*>(link);
            ListLink* next = handle->next;
            if (type == RegisteredFonts) {
                handle->DetachFont();
            } else if (glyphCache) {
                glyphCache->CleanUpFont(handle);
                cleaned = true;
            }
            Scaleform_Memory_pGlobalHeap->Free(handle);
            link = next;
        } while (link != &list);
        list.Clear();
        if (cleaned)
            glyphCache->MergeCacheSlots();
    }
}

// src: reasoned; drains the kill list, then disconnects and frees registered handles under the lock.
void FontCacheHandleManager::DestroyAllFonts()
{
    Lock::Locker guard(&lock);
    destroyFontList_NTS(KilledFonts);
    destroyFontList_NTS(RegisteredFonts);
}
}
}
}   // namespace f4m_142423890

