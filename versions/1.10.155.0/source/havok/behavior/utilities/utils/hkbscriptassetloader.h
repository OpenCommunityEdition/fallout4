#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/container/stringmap/hkstoragestringmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

struct hkContainerHeapAllocator;

class hkbScriptAssetLoader : public hkReferencedObject {
public:
    struct ScriptEntry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ScriptEntry(const hkStringPtr &, int);
        bool m_precompiled;  // 0x0
        hkArray<char, hkContainerHeapAllocator> m_content;  // 0x8
        hkStringPtr m_filePath;  // 0x18
    };
    virtual void loadScript(const char *, bool);
    virtual void clearEntries();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbScriptAssetLoader();
    virtual ~hkbScriptAssetLoader();
    hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator> & accessScriptEntries();
    bool m_precompileScripts;  // 0x10
private:
    hkStorageStringMap<hkbScriptAssetLoader::ScriptEntry *, hkContainerHeapAllocator> m_scriptEntries;  // 0x18
};
