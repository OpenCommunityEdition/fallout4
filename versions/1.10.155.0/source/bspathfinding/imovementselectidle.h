#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class IMovementPlayIdleResult;
class IMovementSelectIdle;
class MovementCorrection;
struct ISelectIdleFilter;
struct IdleMovementData;
struct IdleResultMovementData;
struct IdleSelectionMovementData;
template <class T, class U, int V> class BSTObjectArena;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T> struct BSTObjectArenaScrapAlignAlloc;

class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult(const unsigned int, bool) = 0;
private:
    virtual void SelectIdleResultIncRef();
    virtual unsigned int SelectIdleResultDecRef();
public:
    void IncRef() { SelectIdleResultIncRef(); }
    unsigned int DecRef() { return SelectIdleResultDecRef(); }
};

struct ISelectIdleFilter {
    virtual ~ISelectIdleFilter();
    virtual const IdleResultMovementData * operator()(const BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32> &) = 0;
    virtual bool QTweenabilityRequired() const { return true; }
};

enum SyncPointTypes : unsigned int {
    LeftFootSync,
    RightFootSync,
    SecondLeftFootSync,
    SecondRightFootSync,
    SyncPointCount,
};

class IMovementSelectIdle : public IMovementInterface {
public:
    enum SYNC_CHANNEL {
        SYNC_IDLE_LOCOMOTION,
        SYNC_DIRECTION,
    };
    enum MOVEMENT_IDLE_TYPE {
        MOVEMENT_IDLE_INVALID = -1,
        MOVEMENT_IDLE_PATH_START,
        MOVEMENT_IDLE_PATH_END,
        MOVEMENT_IDLE_LARGE_DELTA,
    };
    virtual bool SelectIdle(const IdleSelectionMovementData &, ISelectIdleFilter &, IdleResultMovementData &) = 0;
    virtual bool RetrieveIdleData(const unsigned int, const BSFixedString &, const IMovementSelectIdle::MOVEMENT_IDLE_TYPE &, IdleMovementData &) const = 0;
    virtual void PlayIdle(const unsigned int, const BSFixedString &, const MovementCorrection &, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual bool StopIdle(float) const = 0;
    virtual void FlushIdle() = 0;
    virtual bool IsWaitingForIdle() const = 0;
    virtual bool IsPlayingPathingInterruptibleIdle() const = 0;
    virtual bool GetAdjustedSpeedForIdle(const float, const float, const float (&)[4], float &) const = 0;
private:
    IMovementSelectIdle(const IMovementSelectIdle &);
public:
    IMovementSelectIdle() {}
    virtual ~IMovementSelectIdle();
    static const BSFixedString & QClassType() { return TypeString; }
    void PlayIdle(const unsigned int aIdleFormIDC, const BSFixedString & arDynamicIdleNameC, const MovementCorrection & arCorrectionC);
private:
    IMovementSelectIdle & operator=(const IMovementSelectIdle &);
public:
    static const BSFixedString TypeString;
};
