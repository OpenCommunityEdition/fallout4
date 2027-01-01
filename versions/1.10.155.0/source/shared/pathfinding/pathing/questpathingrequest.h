#pragma once
#include "bspathfinding/bspathingrequest.h"
#include "shared/pathfinding/pathing/teleportpath.h"

class BSPathingLocation;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class QuestPathingRequest;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class QuestPathingRequest : public BSPathingRequest {
public:
    QuestPathingRequest();
    virtual ~QuestPathingRequest();
    void Init();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    void SetStraightLinePath(bool aStraightLine);
    bool GetStraightLinePath();
    void AddOptionalStart(const BSPathingLocation & aOrigin, bool abUseInitialHeading, float afInitialPathHeading, const bool aStartsMovingC);
    void SetFallbackStartAndEnd(BSPathingLocation & aFallbackStart, BSPathingLocation & aFallbackEnd);
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    TeleportPath * GetTeleportPath() { return &TelPath; }
    void SetWorldMapOnly(bool abValue) { TelPath.bWorldMapOnly = abValue; }
    bool QWorldMapOnly();
private:
    TeleportPath TelPath;  // 0x140
};

class QuestPathingRequestBuilder {
public:
    bool BuildPath(const BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspSolution) const;
    static unsigned int GetClassType();
private:
    bool BuildPathInternal(const BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, BSPathingLocation & arPathingStart, BSPathingLocation & arPathingEnd, bool aUseStraightLinePath) const;
};
