#pragma once
#include <windows.h>
#include "bsanimation/bslinearinterpolator.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class AnimationClipDataSingleton;
class BSFixedString;
class BSResourceNiBinaryStream;
class BSTArrayHeapAllocator;
class BoundAnimationData;
class ClipGeneratorData;
class NiPoint3;
class NiQuaternion;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
struct LoadedGraphData;
struct SubgraphClipData;
struct SubgraphIdentifier;
template <class T, class U> class BSTArray;
template <class T, class U> class BSTScrapHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationClipDataTypes { struct Event; }
namespace BShkbHkxDB { class QueuedHandles; }

class AnimationClipDataSingleton : public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent> {
public:
    class AnimationClipData {
    public:
        AnimationClipData(const AnimationClipDataSingleton::AnimationClipData & arCopy);
        AnimationClipData(const ClipGeneratorData & arClipData, const BoundAnimationData & arAnimData);
        AnimationClipData();
        AnimationClipDataSingleton::AnimationClipData & operator=(const AnimationClipDataSingleton::AnimationClipData & arCopy);
        const ClipGeneratorData * QClipData() const;
        const BoundAnimationData * QAnimData() const;
        bool GetEventTime(const BSFixedString & arEventC, float & aTime) const;
    private:
        const ClipGeneratorData * pClipData;  // 0x0
        const BoundAnimationData * pAnimData;  // 0x8
    };
private:
    AnimationClipDataSingleton(const AnimationClipDataSingleton &);
public:
    AnimationClipDataSingleton();
    virtual ~AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
    bool GetClipInformation(const SubgraphIdentifier & arIdentifierC, const BSFixedString & arClipNameC, const BSFixedString & arAnimationNameC, AnimationClipDataSingleton::AnimationClipData & arAnimClipData) const;
    bool GetClipInformation(const SubgraphIdentifier & arIdentifierC, const BSFixedString & arClipNameC, AnimationClipDataSingleton::AnimationClipData & arAnimClipData) const;
    bool ContainsSubgraphAndOffsetData(const SubgraphIdentifier & arIdentifierC);
    bool QueueSubgraphAndOffsetData(const SubgraphIdentifier & arIdentifierC, BShkbHkxDB::QueuedHandles & arQueuedHandles);
protected:
    bool ReadSubgraphAndOffsetData(BSResourceNiBinaryStream & arFileToReadFrom, const SubgraphIdentifier & arIdentifierC, const bool abShouldBoundAnimationsLinkC);
    void RemoveSubgraphAndOffsetData(const SubgraphIdentifier & arIdentifierC);
private:
    void AddSubgraphDataHelper(const SubgraphIdentifier & arIdentifierC, const BSFixedString & arRootGraphNameC, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> & arOutputSubgraphFileToFilepath, BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> & arBoundAnimationA, const _FILETIME & arSavedTimeC, const bool abShouldBePermanentC, const bool abShouldBoundAnimationsLinkC);
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream & arFileToReadFrom, const SubgraphIdentifier & arIdentifierC, const _FILETIME & arSavedTimeC, const bool abShouldStoreC, const bool abAlwaysInMemoryC, const bool abShouldBoundAnimationsLinkC);
    bool AddBoundAnimationDataHelper(BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> & aspStoredBinding) const;
    bool AddBoundAnimationDataHelper(const BSFixedString & arAnimationPathC, const float aDuration, const BSScrapArray<BSTTuple<float, NiPoint3> > & arTranslationDataC, const BSScrapArray<BSTTuple<float, NiQuaternion> > & arRotationDataC, const BSScrapArray<BSTTuple<float, BSFixedString> > & arEventAC, const bool aCreatedAtRuntimeC, const bool aReplaceOldBindingsC, const bool abShouldBoundAnimationsLinkC, BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> & aspStoredBinding);
    bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream & arFileToReadFrom, const _FILETIME & arSavedTime, const bool abShouldStoreC);
    void AddAnimationOffsetData(const BSFixedString & arAnimationFilepathC, BoundAnimationData & arBoundData);
    void RemoveAnimationOffsetData(const BSFixedString & arAnimationFilepathC, const BoundAnimationData * apBoundDataC);
    AnimationClipDataSingleton & operator=(const AnimationClipDataSingleton &);
    BSTHashMap<BSFixedString, const LoadedGraphData *, BSTDefaultScatterTable> mClipGeneratorData;  // 0x18
    BSTHashMap<BSFixedString, BoundAnimationData *, BSTDefaultScatterTable> mAnimationOffsetData;  // 0x48
    BSTHashMap<SubgraphIdentifier, SubgraphClipData *, BSTDefaultScatterTable> mSubgraphData;  // 0x78
    BSReadWriteLock ClipDataSingletonLock;  // 0xa8
};

namespace AnimationClipDataTypes {

struct Event {
    Event(const BSFixedString & aNameC, const float aTimeC, const bool abRelativeToEnd);
    Event();
    BSFixedString Name;  // 0x0
    float Time;  // 0x8
    bool bRelativeToEnd;  // 0xc
};

}  // namespace AnimationClipDataTypes

class ClipGeneratorData {
public:
    static ClipGeneratorData * Create(const BSFixedString & arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > & arEvents, float aSpeed, float aCropStart, bool aMirrored, bool aDynamic);
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
    const BSFixedString & QBoundAnimation() const;
    float QSpeed() const;
    float QCropStartTime() const;
    float QCropEndTime() const;
    bool QMirrored() const;
    bool QDynamicallyLoadedClip() const;
    unsigned int QNumEvents() const;
    bool GetClipGeneratorEvent(const BSFixedString & arEventNameC, const float aDurationC, float & arOutTime) const;
private:
    ClipGeneratorData(const ClipGeneratorData &);
    ClipGeneratorData();
    const AnimationClipDataTypes::Event * QEvents() const;
    AnimationClipDataTypes::Event * QEvents();
    ClipGeneratorData & operator=(const ClipGeneratorData &);
    BSFixedString BoundAnimationName;  // 0x0
    float Speed;  // 0x8
    float CropStartTime;  // 0xc
    unsigned char EventCount;  // 0x10
    bool Mirrored;  // 0x11
    bool Dynamic;  // 0x12
};

class BoundAnimationData : public BSIntrusiveRefCounted {
public:
    static BoundAnimationData * Create(const BSFixedString & arAnimationFilepathC, const float aDurationC, const BSScrapArray<BSTTuple<float, NiPoint3> > & arTranslationDataAC, const BSScrapArray<BSTTuple<float, NiQuaternion> > & arRotationDataAC, const BSScrapArray<BSTTuple<float, BSFixedString> > & arEventAC, const bool abShouldBoundAnimationsAddToSingletonC);
    ~BoundAnimationData();
    static void operator delete(void *, void *);
    static void operator delete(void * apMem);
    float QDuration() const;
    unsigned int QNumEvents() const;
    const BSFixedString & QAnimationFilepath() const;
    void GetTranslationAtTime(float afDelta, NiPoint3 & arOut) const;
    void GetRotationAtTime(float afDelta, NiQuaternion & arOut) const;
    const BSTInterpolatorData<NiPoint3> & QTranslation() const;
    const BSTInterpolatorData<NiQuaternion> & QRotation() const;
    bool GetBoundAnimationEvent(const BSFixedString & arEventNameC, float & arOutTime) const;
    void AttachToSingleton();
    bool QAttachedToSingleton() const;
private:
    const AnimationClipDataTypes::Event * QEvents() const;
    AnimationClipDataTypes::Event * QEvents();
    BoundAnimationData(const BoundAnimationData &);
    BoundAnimationData(const BSFixedString & arAnimationFilepathC, const float aDurationC, const BSScrapArray<BSTTuple<float, NiPoint3> > & arTranslationDataAC, const BSScrapArray<BSTTuple<float, NiQuaternion> > & arRotationDataAC, const unsigned char aEventCount, const bool abShouldBoundAnimationsAddToSingletonC);
    BoundAnimationData & operator=(const BoundAnimationData &);
    BSTInterpolatorData<NiPoint3> Translation;  // 0x8
    BSTInterpolatorData<NiQuaternion> Rotation;  // 0x18
    BSFixedString AnimationFilepath;  // 0x28
    float Duration;  // 0x30
    unsigned char EventCount;  // 0x34
    bool bBindingsAddedToSingleton;  // 0x35
};
