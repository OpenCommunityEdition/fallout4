#pragma once
#include <float.h>
#include "bspathfinding/bspathinglockdata.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingActorAttributes;
class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BSPathingActorAttributes {
public:
    enum ACTOR_SHAPE_TYPE {
        ACTOR_SHAPE_POINT,
        ACTOR_SHAPE_BIPED,
        ACTOR_SHAPE_QUADRUPED,
        ACTOR_SHAPE_MASK,
    };
    enum LOCK_HANDLING_TYPE {
        LOCK_HANDLING_IGNORE = 4,
        LOCK_HANDLING_CANT_OPEN = 8,
        LOCK_HANDLING_USE_LOCK_DATA = 12,
        LOCK_HANDLING_MASK = 12,
    };
    enum ATTRIBUTE {
        WAIT_IF_PLAYER_WAITS = 128,
    };
    enum TRAVERSAL_TYPE {
        CAN_WALK = 1,
        CAN_SWIM,
        CAN_FLY = 4,
        CAN_FLOAT = 8,
        IS_LARGE = 16,
        CAN_JUMP = 32,
    };
    BSPathingActorAttributes(const BSPathingActorAttributes &);
    BSPathingActorAttributes() :
        fRadius(FLT_MAX), fHeight(FLT_MAX), fFloatHeight(0.0f), uiData(LOCK_HANDLING_IGNORE), ucTraversalFlags(CAN_WALK | CAN_SWIM) {}
    ~BSPathingActorAttributes() {}
    const BSPathingActorAttributes & operator=(const BSPathingActorAttributes & arAttributes);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void SetBipedShape(float afRadius, float afHeight) {
        uiData &= ~0x2;
        uiData |= 1;
        fRadius = afRadius;
        fHeight = afHeight;
    }
    void SetQuadrupedShape(float, float);
    void SetPointShape(float, float);
    BSPathingActorAttributes::ACTOR_SHAPE_TYPE QShapeType() const;
    float QHeight() const { return fHeight; }
    float QRadius() const { return fRadius; }
    float QFloatHeight() const { return fFloatHeight; }
    void SetRadius(float afRadius) { fRadius = afRadius; }
    void SetHeight(float afHeight) { fHeight = afHeight; }
    void SetFloatHeight(float afFloatHeight) { fFloatHeight = afFloatHeight; }
    void SetLockData(BSPathingActorAttributes::LOCK_HANDLING_TYPE aeType, const BSTSmartPointer<BSPathingLockData,
                     BSTSmartPointerIntrusiveRefCount> & aspLock) {
        SetLockHandlingType(aeType);
        spLockData = aspLock;
    }
    const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & QLockData() const { return spLockData; }
    BSPathingActorAttributes::LOCK_HANDLING_TYPE QLockHandlingType() const {
        return static_cast<BSPathingActorAttributes::LOCK_HANDLING_TYPE>(uiData & 0xC);
    }
    void SetLockHandlingType(BSPathingActorAttributes::LOCK_HANDLING_TYPE aeType) {
        uiData &= ~0xC;
        uiData |= aeType;
    }
    bool QFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag) const { return (uiData & aeFlag) != 0; }
    void SetFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag) { uiData |= aeFlag; }
    void ClearFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag) { uiData &= ~aeFlag; }
    unsigned char QTraversalFlags() const { return ucTraversalFlags; }
    void SetTraversalFlags(const unsigned char aucTraversalFlags);
    bool QTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag) const { return (ucTraversalFlags & aeFlag) != 0; }
    void SetTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag) { ucTraversalFlags |= aeFlag; }
    void ClearTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag) { ucTraversalFlags &= ~aeFlag; }
    void SetDisableRepathing(bool abDisable) {
        if (abDisable)
            uiData |= 0x100;
        else
            uiData &= ~0x100;
    }
    bool QDisableRepathing() const { return (uiData >> 8) & 1; }
    void SetStaticPathing(bool abIsStatic) {
        if (abIsStatic)
            uiData |= 0x800;
        else
            uiData &= ~0x800;
    }
    bool QStaticPathing() const { return (uiData >> 11) & 1; }
    void SetSkipRepathRestrictions(bool abSkip) {
        if (abSkip)
            uiData |= 0x200;
        else
            uiData &= ~0x200;
    }
    bool QSkipRepathRestrictions() const { return (uiData >> 9) & 1; }
    void SetAllowWarpOnConsecutiveFailure(bool abAllow) {
        if (abAllow)
            uiData |= 0x400;
        else
            uiData &= ~0x400;
    }
    bool QAllowWarpOnConsecutiveFailure() const { return (uiData >> 10) & 1; }
    static const unsigned char ucDefaultActorTraversalFlagsSC;
    static const unsigned int uiDisableRepathingFlagSC;
    static const unsigned int uiSkipRepathRestrictionsFlagSC;
    static const unsigned int uiSetAllowWarpFlagSC;
    static const unsigned int uiStaticPathingFlagSC;
private:
#ifdef BETAVERSION
public:
    unsigned int uiRequesterID;
private:
#endif
    float fRadius;  // 0x0
    float fHeight;  // 0x4
    float fFloatHeight;  // 0x8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;  // 0x10
    unsigned int uiData;  // 0x18
    unsigned char ucTraversalFlags;  // 0x1c
};

// Whether an actor can go on a triangle with these flags: large creatures, water and ground for those that float are special.
inline bool TraversalFlagsAreCompatible(unsigned char aucActorTraversalFlags, unsigned char aucNavmeshTraversalFlags) {
    bool bActorCanTraverseNoLargeCreature = (aucActorTraversalFlags & BSPathingActorAttributes::IS_LARGE) == 0;
    bool bActorCanTraverseFloat = (aucActorTraversalFlags & BSPathingActorAttributes::CAN_FLOAT) != 0;
    bool bActorCanSwim = (aucActorTraversalFlags & BSPathingActorAttributes::CAN_SWIM) != 0;
    bool bNavmeshIsNoLargeCreature = (aucNavmeshTraversalFlags & 1) != 0;
    bool bNavmeshIsWater = (aucNavmeshTraversalFlags & 4) != 0;
    return (!(aucNavmeshTraversalFlags & 16) || bActorCanTraverseFloat) &&
           (!bNavmeshIsNoLargeCreature || bActorCanTraverseNoLargeCreature) &&
           (!bNavmeshIsWater || bActorCanSwim || bActorCanTraverseFloat);
}
