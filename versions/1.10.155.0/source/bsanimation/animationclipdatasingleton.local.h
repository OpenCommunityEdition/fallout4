#pragma once
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class BoundAnimationData;
class ClipGeneratorData;
class NiPoint3;
class NiQuaternion;
struct LoadedGraphData;
struct SubgraphClipData;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; }

namespace {

struct AnimBoundDataTemp {
    AnimBoundDataTemp(const char *, float, BSScrapArray<BSTTuple<float, NiPoint3> > &, BSScrapArray<BSTTuple<float, NiQuaternion> > &, BSScrapArray<BSTTuple<float, BSFixedString> > &);
    BSFixedString AnimationName;  // 0x0
    float fDuration;  // 0x8
    BSScrapArray<BSTTuple<float, NiPoint3> > TranslationA;  // 0x10
    BSScrapArray<BSTTuple<float, NiQuaternion> > QuaternionA;  // 0x30
    BSScrapArray<BSTTuple<float, BSFixedString> > EventA;  // 0x50
};

struct SlerpCalculationPolicy {
private:
    SlerpCalculationPolicy(const SlerpCalculationPolicy &);
public:
    SlerpCalculationPolicy() {}
    ~SlerpCalculationPolicy();
    void operator()(const NiQuaternion &, const NiQuaternion &, float, NiQuaternion &) const;
private:
    SlerpCalculationPolicy & operator=(const SlerpCalculationPolicy &);
};

}  // namespace

struct LoadedGraphData {
private:
    LoadedGraphData(const LoadedGraphData &);
public:
    LoadedGraphData() {}
    ~LoadedGraphData();
private:
    LoadedGraphData & operator=(const LoadedGraphData &);
public:
    BSTHashMap<BSFixedString, const ClipGeneratorData *, BSTDefaultScatterTable> mClipGenerators;  // 0x0
#ifdef BETAVERSION
    _FILETIME ModifyTime;
#endif
};

struct SubgraphClipData {
private:
    SubgraphClipData(const SubgraphClipData &);
public:
    SubgraphClipData(const BSFixedString & arRootBehaviorC, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> & rmAnimationToAnimationFilepath, BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & aspBoundAnimHolder, const bool abShouldBePermanent, const bool abBindingsAddedToSingletonC);
private:
    SubgraphClipData & operator=(const SubgraphClipData &);
public:
    BSFixedString RootBehaviorName;  // 0x0
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;  // 0x8
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundAnimHolderA;  // 0x38
    bool bPermanent;  // 0x50
    bool bBindingsAddedToSingleton;  // 0x51
#ifdef BETAVERSION
    _FILETIME ModifyTime;
#endif
};

class SubgraphAndOffsetDBData : public BSAnimationDBData {
public:
    SubgraphAndOffsetDBData() {}
    virtual ~SubgraphAndOffsetDBData();
private:
    virtual const BSFixedString & GetDBDataTypeImpl() const;
    virtual bool LoadImpl(const char * apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arpStream);
    SubgraphIdentifier IdentifierForData;  // 0x8
};
