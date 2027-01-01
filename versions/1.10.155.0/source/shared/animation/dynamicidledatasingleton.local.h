#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"

class BSTArrayHeapAllocator;
class DynamicIdleDataSingletonHelper;
class TESObjectREFR;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T> class BSStaticStringT;

class DynamicIdleDataSingletonHelper : public BSTSingletonSDM<DynamicIdleDataSingletonHelper, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent> {
public:
    struct FileInfo {
        FileInfo(const BSFixedString & arFilePath, const char * apFilename);
        FileInfo();
        BSFixedString FilePath;  // 0x0
        BSFixedString Filename;  // 0x8
    };
    DynamicIdleDataSingletonHelper();
    virtual ~DynamicIdleDataSingletonHelper();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
    bool GetFilePath(const char * apDirectory, TESObjectREFR & arActor, BSStaticStringT<260> & arOutPath) const;
    bool GetWildcardFilePath(const BSFixedString & arDirectory, BSScrapArray<BSFixedString> & arAnimPathListA, const BSStaticStringT<260> & arWildCard, const unsigned __int64 aWildcardCharacter) const;
    void AddFilesToLookup(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & arFileA);
private:
    void AddFileToLookup(const BSFixedString & arFileToAdd);
    BSTHashMap<unsigned int, BSTArray<DynamicIdleDataSingletonHelper::FileInfo, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> DirectoryToFileLookup;  // 0x18
    BSReadWriteLock DataLock;  // 0x48
};

// One file per directory: the name is not compared.
inline bool operator==(const DynamicIdleDataSingletonHelper::FileInfo &arLhs, const DynamicIdleDataSingletonHelper::FileInfo &arRhs) {
    return arLhs.FilePath == arRhs.FilePath;
}
