#pragma once
#include "bssystem/bstsmartpointer.h"

class BSPathingActorAttributes;
class BSPathingLockData;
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
    BSPathingActorAttributes();
    ~BSPathingActorAttributes();
    const BSPathingActorAttributes & operator=(const BSPathingActorAttributes & arAttributes);
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
    void SetBipedShape(float afRadius, float afHeight);
    void SetQuadrupedShape(float, float);
    void SetPointShape(float, float);
    BSPathingActorAttributes::ACTOR_SHAPE_TYPE QShapeType() const;
    float QHeight() const;
    float QRadius() const;
    float QFloatHeight() const;
    void SetRadius(float afRadius);
    void SetHeight(float afHeight);
    void SetFloatHeight(float afFloatHeight);
    void SetLockData(BSPathingActorAttributes::LOCK_HANDLING_TYPE aeType, const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & aspLock);
    const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & QLockData() const;
    BSPathingActorAttributes::LOCK_HANDLING_TYPE QLockHandlingType() const;
    void SetLockHandlingType(BSPathingActorAttributes::LOCK_HANDLING_TYPE aeType);
    bool QFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag) const;
    void SetFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag);
    void ClearFlag(BSPathingActorAttributes::ATTRIBUTE aeFlag);
    unsigned char QTraversalFlags() const;
    void SetTraversalFlags(const unsigned char aucTraversalFlags);
    bool QTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag) const;
    void SetTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag);
    void ClearTraversalFlag(const BSPathingActorAttributes::TRAVERSAL_TYPE aeFlag);
    void SetDisableRepathing(bool abDisable);
    bool QDisableRepathing() const;
    void SetStaticPathing(bool abIsStatic);
    bool QStaticPathing() const;
    void SetSkipRepathRestrictions(bool abSkip);
    bool QSkipRepathRestrictions() const;
    void SetAllowWarpOnConsecutiveFailure(bool abAllow);
    bool QAllowWarpOnConsecutiveFailure() const;
    static const unsigned char ucDefaultActorTraversalFlagsSC;
    static const unsigned int uiDisableRepathingFlagSC;
    static const unsigned int uiSkipRepathRestrictionsFlagSC;
    static const unsigned int uiSetAllowWarpFlagSC;
    static const unsigned int uiStaticPathingFlagSC;
private:
    float fRadius;  // 0x0
    float fHeight;  // 0x4
    float fFloatHeight;  // 0x8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;  // 0x10
    unsigned int uiData;  // 0x18
    unsigned char ucTraversalFlags;  // 0x1c
};
