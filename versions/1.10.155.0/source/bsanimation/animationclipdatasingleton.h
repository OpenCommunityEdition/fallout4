#pragma once
#include <windows.h>
#include "bsanimation/bslinearinterpolator.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#ifdef BETAVERSION
#include "bscore/bstscraphashmap.h"
#include "bscore/bsttuple.h"
#endif
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#endif
#ifdef BETAVERSION
#include "bscore/bstobjectarena.h"
struct BSTObjectArenaScrapAlloc;
#endif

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
#ifdef BETAVERSION
    class ISubgraphClipDataForEachFunctor {
    public:
        virtual ~ISubgraphClipDataForEachFunctor();
    private:
        virtual BSContainer::ForEachResult SubgraphClipDataOperator(const BSFixedString &, const BSFixedString &) const = 0;
        ISubgraphClipDataForEachFunctor(const AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor &);
    public:
        ISubgraphClipDataForEachFunctor() {}
        BSContainer::ForEachResult operator()(const BSFixedString &arAnimationFileNameC, const BSFixedString &arAnimationFilePathC) const {
            return SubgraphClipDataOperator(arAnimationFileNameC, arAnimationFilePathC);
        }
    private:
        AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor &operator=(const AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor &);
    };
#endif
#ifdef BETAVERSION
    class IClipGeneratorForEachFunctor {
    public:
        virtual ~IClipGeneratorForEachFunctor();
    private:
        virtual BSContainer::ForEachResult ClipGeneratorDataOperator(const BSFixedString &, const ClipGeneratorData &) const = 0;
        IClipGeneratorForEachFunctor(const AnimationClipDataSingleton::IClipGeneratorForEachFunctor &);
    public:
        IClipGeneratorForEachFunctor() {}
        BSContainer::ForEachResult operator()(const BSFixedString &arClipGeneratorNameC, const ClipGeneratorData &arClipGeneratorDataC) const {
            return ClipGeneratorDataOperator(arClipGeneratorNameC, arClipGeneratorDataC);
        }
    private:
        AnimationClipDataSingleton::IClipGeneratorForEachFunctor &operator=(const AnimationClipDataSingleton::IClipGeneratorForEachFunctor &);
    };
#endif
#ifdef BETAVERSION
    struct ClipGeneratorOutputData {
        ClipGeneratorOutputData(const char *apClipGeneratorName, const BSFixedString &arBoundAnimationName, const bool aDynamicC)
            : ClipGeneratorName(apClipGeneratorName), BoundAnimationName(arBoundAnimationName), Mirrored(false), Dynamic(aDynamicC) {}

        ClipGeneratorOutputData(const AnimationClipDataSingleton::ClipGeneratorOutputData &arCopy)
            : EventA(arCopy.EventA), ClipGeneratorName(arCopy.ClipGeneratorName), BoundAnimationName(arCopy.BoundAnimationName),
              fPlaybackSpeed(arCopy.fPlaybackSpeed), fCropStartTime(arCopy.fCropStartTime), fCropEndTime(arCopy.fCropEndTime),
              Mirrored(arCopy.Mirrored), Dynamic(arCopy.Dynamic) {}

        const BSFixedString &QBoundAnimation() const { return BoundAnimationName; }
        float QSpeed() const { return fPlaybackSpeed; }
        float QCropStartTime() const { return fCropStartTime; }
        float QCropEndTime() const { return fCropEndTime; }
        bool QMirrored() const { return Mirrored; }
        bool QDynamicallyLoadedClip() const { return Dynamic; }
        unsigned int QNumEvents() const { return EventA.QSize(); }

        template <class Functor>
        void ForEachEvent(const Functor &arFunctor) const {
            EventA.ForEach(arFunctor);
        }

        AnimationClipDataSingleton::ClipGeneratorOutputData &operator=(const AnimationClipDataSingleton::ClipGeneratorOutputData &);
        BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > EventA;
        BSFixedString ClipGeneratorName;
        BSFixedString BoundAnimationName;
        float fPlaybackSpeed;
        float fCropStartTime;
        float fCropEndTime;
        bool Mirrored;
        bool Dynamic;
    };
#endif
    class AnimationClipData {
    public:
        AnimationClipData() : pClipData(nullptr), pAnimData(nullptr) {}
        AnimationClipData(const ClipGeneratorData &arClipData, const BoundAnimationData &arAnimData) : pClipData(&arClipData), pAnimData(&arAnimData) {}
        AnimationClipData(const AnimationClipData &arCopy) : pClipData(arCopy.pClipData), pAnimData(arCopy.pAnimData) {}

        AnimationClipData &operator=(const AnimationClipData &arCopy) {
            pClipData = arCopy.pClipData;
            pAnimData = arCopy.pAnimData;
            return *this;
        }

        const ClipGeneratorData * QClipData() const { return pClipData; }
        const BoundAnimationData * QAnimData() const { return pAnimData; }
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
#ifdef BETAVERSION
public:
    void AddClipGeneratorData(const BSFixedString &arBehaviorNameC, const _FILETIME &arSavedTime, const BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> &arData);
    bool ReadClipGeneratorData(BSResourceNiBinaryStream &arFileToReadFrom, const _FILETIME &arSavedTime, const bool abShouldStoreC);
    bool AddBoundAnimationData(const BSFixedString &arAnimationPathC, const float aDurationC, const BSScrapArray<BSTTuple<float, NiPoint3> > &arTranslationDataC, const BSScrapArray<BSTTuple<float, NiQuaternion> > &arRotationDataC, const BSScrapArray<BSTTuple<float, BSFixedString> > &arEventAC, const bool aReplaceOldBindingsC, BSTSmartPointer<BoundAnimationData> &aspStoredBinding);
    void AddSubgraphData(const SubgraphIdentifier &arIdentifierC, const BSFixedString &arRootGraphNameC, BSTHashMap<BSFixedString, BSFixedString> &arOutputSubgraphFileToFilepath, BSTArray<BSTSmartPointer<BoundAnimationData>> &arBoundAnimationA, const _FILETIME &arSavedTimeC);
    bool GetBehaviorDataModifiedTime(const BSFixedString &arBehaviorFilenameC, _FILETIME &arOut) const;
    bool GetSubgraphDataModifiedTime(const SubgraphIdentifier &arIdentifierC, _FILETIME &arOut) const;
    void ForEachClipGeneratorData(const BSFixedString &arGraphFilepathC, const AnimationClipDataSingleton::IClipGeneratorForEachFunctor &arFunctor) const;
    void ForSubgraphMapping(const SubgraphIdentifier &arIdentifierC, const AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor &arFunctorC) const;
#endif
};

namespace AnimationClipDataTypes {

struct Event {
    Event() {}
    Event(const BSFixedString &aNameC, const float aTimeC, const bool abRelativeToEnd) : Name(aNameC), Time(aTimeC), bRelativeToEnd(abRelativeToEnd) {}
    BSFixedString Name;  // 0x0
    float Time;  // 0x8
    bool bRelativeToEnd;  // 0xc
};

}  // namespace AnimationClipDataTypes

class ClipGeneratorData {
public:
    static ClipGeneratorData * Create(const BSFixedString & arBoundAnimationName, const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > & arEvents, float aSpeed, float aCropStart, bool aMirrored, bool aDynamic);
    static void operator delete(void *, void *) {}
    static void operator delete(void *apMem) { ::operator delete(apMem); }
    const BSFixedString & QBoundAnimation() const { return BoundAnimationName; }
    float QSpeed() const { return Speed; }
    float QCropStartTime() const { return CropStartTime; }
    float QCropEndTime() const { return 0.0f; }
    bool QMirrored() const { return Mirrored; }
    bool QDynamicallyLoadedClip() const { return Dynamic; }
    unsigned int QNumEvents() const { return EventCount; }

    template <class Functor>
    void ForEachEvent(const Functor &arFunctor) const {
        for (unsigned int i = 0; i < EventCount; ++i)
            arFunctor(QEvents()[i]);
    }

    bool GetClipGeneratorEvent(const BSFixedString & arEventNameC, const float aDurationC, float & arOutTime) const;
private:
    ClipGeneratorData(const ClipGeneratorData &);
    ClipGeneratorData() {}

    // The events are in the same block of memory, behind the object.
    const AnimationClipDataTypes::Event * QEvents() const { return reinterpret_cast<const AnimationClipDataTypes::Event *>(this + 1); }
    AnimationClipDataTypes::Event * QEvents() { return reinterpret_cast<AnimationClipDataTypes::Event *>(this + 1); }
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
    static void operator delete(void *, void *) {}
    static void operator delete(void *apMem) { ::operator delete(apMem); }
    float QDuration() const { return Duration; }
    unsigned int QNumEvents() const { return EventCount; }
    const BSFixedString & QAnimationFilepath() const { return AnimationFilepath; }
    void GetTranslationAtTime(float afDelta, NiPoint3 & arOut) const;
    void GetRotationAtTime(float afDelta, NiQuaternion & arOut) const;
    const BSTInterpolatorData<NiPoint3> & QTranslation() const { return Translation; }
    const BSTInterpolatorData<NiQuaternion> & QRotation() const { return Rotation; }

    template <class Functor>
    void ForEachEvent(const Functor &arFunctor) const {
        for (unsigned int i = 0; i < EventCount; ++i)
            arFunctor(QEvents()[i]);
    }

    bool GetBoundAnimationEvent(const BSFixedString & arEventNameC, float & arOutTime) const;
    void AttachToSingleton();
    bool QAttachedToSingleton() const { return bBindingsAddedToSingleton; }
private:

    // The events are in the same block of memory, behind the object.
    const AnimationClipDataTypes::Event * QEvents() const { return reinterpret_cast<const AnimationClipDataTypes::Event *>(this + 1); }
    AnimationClipDataTypes::Event * QEvents() { return reinterpret_cast<AnimationClipDataTypes::Event *>(this + 1); }
    BoundAnimationData(const BoundAnimationData &);
    BoundAnimationData(const BSFixedString & arAnimationFilepathC, const float aDurationC, const BSScrapArray<BSTTuple<float, NiPoint3> > & arTranslationDataAC, const BSScrapArray<BSTTuple<float, NiQuaternion> > & arRotationDataAC, const unsigned char aEventCount, const bool abShouldBoundAnimationsAddToSingletonC);
    BoundAnimationData & operator=(const BoundAnimationData &);
    BSTInterpolatorData<NiPoint3> Translation;  // 0x8
    BSTInterpolatorData<NiQuaternion> Rotation;  // 0x18
    BSFixedString AnimationFilepath;  // 0x28
    float Duration;  // 0x30
    unsigned char EventCount;  // 0x34
    bool bBindingsAddedToSingleton;  // 0x35
#ifdef BETAVERSION
    bool bGeneratedAtRuntime;
#endif
#ifdef BETAVERSION
public:
    void SetGeneratedAtRuntime() { bGeneratedAtRuntime = true; }
    bool QGeneratedAtRuntime() const { return bGeneratedAtRuntime; }
#endif
};
