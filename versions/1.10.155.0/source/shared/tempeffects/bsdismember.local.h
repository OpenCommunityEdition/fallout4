#pragma once
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class BSCloningProcess;
class BSFixedString;
class BSSubIndexTriShape;
class NiAVObject;
class NiNode;
struct BSTObjectArenaHeapAlloc;
struct BSTObjectArenaScrapAlloc;
struct DISMEMBERMENT_CREATION_DATA;
struct HavokBodySaveLoad;
template <class T, class U, class V, class W, int X, int Y> class BSTBTree;
template <class T, class U> struct BSTTuple;
template <class T> class NiPointer;
namespace BSDismember { class CloneBoneFunctor; class FindRootFunctor; struct BoneMapEntry; }

struct FinalizeDismembermentData {
    FinalizeDismembermentData();
    ~FinalizeDismembermentData();
    BSTObjectArena<BSTTuple<NiPointer<NiAVObject>, bool>, BSTObjectArenaHeapAlloc, 16> DetachObjects;  // 0x0
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16> UncullObjects;  // 0x38
    BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> CachedHavokPhysicsSaveLoadData;  // 0x70
};

namespace BSDismember {

struct BoneMapEntry {
    BoneMapEntry(const BSDismember::BoneMapEntry & arRhs);
    BoneMapEntry(const BSFixedString &, unsigned int);
    BoneMapEntry();
    ~BoneMapEntry();
    const BSDismember::BoneMapEntry & operator=(const BSDismember::BoneMapEntry & arRhs);
    const BSFixedString & QKey() const;
    unsigned int QValue() const;
    void Set(const BSFixedString &, unsigned int);
    void SetKey(const BSFixedString &);
    void SetValue(unsigned int);
    BSFixedString pKey;  // 0x0
};

struct SeveredLimbData {
    NiPointer<BSSubIndexTriShape> spLimb;  // 0x0
    NiTransform kSharedBoneXForm;  // 0x10
    NiTransform kOriginOffset;  // 0x50
    NiPoint3A f3CutPos;  // 0x90
    NiPoint3A f3CutDir;  // 0xa0
    bool bMeatCollar;  // 0xb0
};

class FindRootFunctor {
public:
    FindRootFunctor(BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> & arMap);
    unsigned int QRootCount() const;
    NiNode * QRoot() const;
    NiNode * Find(NiNode * apNode);
private:
    BSDismember::FindRootFunctor & operator=(const BSDismember::FindRootFunctor &);
    bool DoFind(NiNode * apNode);
    BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> & rMap;  // 0x0
    NiNode * pRoot;  // 0x8
    unsigned int RootCount;  // 0x10
};

class CloneBoneFunctor {
public:
    CloneBoneFunctor(BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> & arMap, const DISMEMBERMENT_CREATION_DATA & arInput, BSCloningProcess & arProc, NiNode * apRoot);
    NiNode * Clone();
    NiNode * QHitBone() const;
private:
    BSDismember::CloneBoneFunctor & operator=(const BSDismember::CloneBoneFunctor &);
    NiNode * DoClone(NiNode * apNode, bool abParentNeedsClone, bool abNeedCollision);
    BSTBTree<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> & rMap;  // 0x0
    const DISMEMBERMENT_CREATION_DATA & rInput;  // 0x8
    BSCloningProcess & rProc;  // 0x10
    NiNode * pRoot;  // 0x18
    NiNode * pHitBone;  // 0x20
    bool bStopCloning;  // 0x28
    bool bFoundHavok;  // 0x29
};

}  // namespace BSDismember
