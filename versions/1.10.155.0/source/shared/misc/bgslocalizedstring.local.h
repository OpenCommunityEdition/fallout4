#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedStringCS;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BGSLocalizedStrings { struct ScrapStringBuffer; }
namespace BSResource { class Stream; }

namespace `anonymous-namespace' {

struct StringBlockItem {
    StringBlockItem(unsigned char *);
    unsigned int uiStrSize;  // 0x0
    const char * pStringPtr;  // 0x8
};

class StringFileInfo {
public:
    struct Entry {
        Entry(unsigned int, unsigned int);
        Entry();
        unsigned int uiID;  // 0x0
        unsigned int uiOffset;  // 0x4
    };
private:
    StringFileInfo(const `anonymous-namespace'::StringFileInfo &);
public:
    StringFileInfo(const char *, const char *, bool);
    ~StringFileInfo();
    unsigned int QNumEntries();
    void ResolveID(unsigned int, BSFixedStringCS &);
    BGSLocalizedStrings::ScrapStringBuffer ResolveID(unsigned int);
private:
    `anonymous-namespace'::StringFileInfo & operator=(const `anonymous-namespace'::StringFileInfo &);
    int GetIndexForID(unsigned int);
    `anonymous-namespace'::StringFileInfo::Entry * pEntryArray;  // 0x0
    unsigned int uiNumEntries;  // 0x8
    unsigned char * pStringBlock;  // 0x10
    unsigned int uiStringBlockSize;  // 0x18
    unsigned int uiStringBlockOffset;  // 0x1c
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;  // 0x20
    BSSpinLock StreamLock;  // 0x28
    BSFixedString FilePath;  // 0x30
};

class PersistentStringInfo {
public:
    PersistentStringInfo(const char *, const char *);
    void ResolveID(unsigned int, BSFixedStringCS &);
private:
    BSTHashMap<unsigned int, BSFixedStringCS, BSTDefaultScatterTable> IDStringMap;  // 0x0
    BSFixedString FilePath;  // 0x30
};

}  // namespace `anonymous-namespace'
