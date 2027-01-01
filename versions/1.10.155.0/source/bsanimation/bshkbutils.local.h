#pragma once
#include "bsanimation/bshkbgraphinspection.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstobjectarena.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresourceentrydb.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"

class BSAnimationDBData;
class BSFixedString;
class BSTArrayHeapAllocator;
class hkClass;
class hkStreamReader;
class hkbClipGenerator;
class hkbContext;
class hkbModifier;
class hkbStateMachine;
class hkbVariableValueSet;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
namespace AnimationGraphData { struct WeightedClipData; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BShkbHkxDB { struct DBTraits; }
namespace BShkbUtils { struct CreateStateArrayFunctor; struct RecursionParameters; struct StateRecursionData; }

namespace `anonymous-namespace' {

class BSResourceAssetLoader : public hkbAssetLoader {
public:
    struct Entry {
        `anonymous-namespace'::BSResourceAssetLoader::Entry * pNext;  // 0x0
        BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > Handle;  // 0x8
    };
    typedef BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32>::Iterator LoadedIterator;
private:
    void InitBuckets();
protected:
    BSResourceAssetLoader(const `anonymous-namespace'::BSResourceAssetLoader &);
public:
    BSResourceAssetLoader(BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTArrayHeapAllocator> &);
    BSResourceAssetLoader(bool);
    virtual ~BSResourceAssetLoader();
    virtual void * loadAsset(const char *, const char *, const hkClass &);
    virtual void unloadAsset(const char *, const char *);
    virtual void * loadAssetFromStream(const char *, const char *, hkStreamReader *, const hkClass &);
    const bool QFoundLastFile() const;
    bool QProjectLoaded() const;
    bool ReplicateLastLoadedHandle(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &) const;
protected:
    `anonymous-namespace'::BSResourceAssetLoader & operator=(const `anonymous-namespace'::BSResourceAssetLoader &);
    bool AddHandle(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > &);
    BSTObjectArena<BSResourceAssetLoader::Entry, BSTObjectArenaScrapAlloc, 32> Arena;  // 0x10
    MemoryManager::AutoScrapBuffer BucketBuffer;  // 0x50
    `anonymous-namespace'::BSResourceAssetLoader::Entry * pLastLoaded;  // 0x58
    BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> > ProjectHandle;  // 0x60
    BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTArrayHeapAllocator> * pHandleA;  // 0x68
    bool bAttemptPopulateHandles;  // 0x70
    bool bLoadedToken;  // 0x71
    bool bFoundLastFile;  // 0x72
};

class NullAssetLoader : public hkbAssetLoader {
protected:
    NullAssetLoader(const `anonymous-namespace'::NullAssetLoader &);
public:
    NullAssetLoader();
    virtual ~NullAssetLoader();
    virtual void * loadAsset(const char *, const char *, const hkClass &);
    virtual void unloadAsset(const char *, const char *);
    virtual void * loadAssetFromStream(const char *, const char *, hkStreamReader *, const hkClass &);
protected:
    `anonymous-namespace'::NullAssetLoader & operator=(const `anonymous-namespace'::NullAssetLoader &);
};

class ClipAddingFunctor : public BShkbUtils::GraphInspectionFunctor {
protected:
    ClipAddingFunctor(const `anonymous-namespace'::ClipAddingFunctor &);
public:
    ClipAddingFunctor(BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
protected:
    `anonymous-namespace'::ClipAddingFunctor & operator=(const `anonymous-namespace'::ClipAddingFunctor &);
    BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> & rClipA;  // 0x8
};

}  // namespace `anonymous-namespace'

namespace BShkbUtils {

struct CreateStateArrayFunctor {
private:
    CreateStateArrayFunctor(const BShkbUtils::CreateStateArrayFunctor & apValueSet);
public:
    CreateStateArrayFunctor(const hkbVariableValueSet * apValueSet);
    ~CreateStateArrayFunctor();
    BSContainer::ForEachResult operator()(const BSFixedString & arVariableName, int aiVariableID);
    int QMaxID() const;
    unsigned int QSize() const;
    BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator Begin() const;
    BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32>::Iterator End() const;
private:
    const BShkbUtils::CreateStateArrayFunctor & operator=(BShkbUtils::CreateStateArrayFunctor &);
    BSTObjectArena<BSTTuple<BSFixedString, int>, BSTObjectArenaScrapAlloc, 32> Arena;  // 0x0
    const hkbVariableValueSet * pValueSet;  // 0x40
    int iMaxID;  // 0x48
};

}  // namespace BShkbUtils

namespace `anonymous-namespace' {

class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    CompileExpressionFunctor();
    virtual bool operator()(const hkbContext &, hkbModifier &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
};

}  // namespace `anonymous-namespace'
