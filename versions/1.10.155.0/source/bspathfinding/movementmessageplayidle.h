#pragma once
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementPlayIdleResult;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementMessagePlayIdle : public MovementMessage {
public:
    MovementMessagePlayIdle(const unsigned int aIdleFormIDC, const BSFixedString & arDynamicAnimationFilenameC, const MovementCorrection & arCorrectionC, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspRequesterC);
    MovementMessagePlayIdle();
    virtual ~MovementMessagePlayIdle();
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    const unsigned int & QIdleFormID() const { return IdleFormID; }
    const MovementCorrection & QCorrection() const { return Correction; }
    const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & QRequester() const { return spRequester; }
    const BSFixedString & QDynamicAnimationFilename() const { return DynamicAnimationFilename; }
private:
    MovementCorrection Correction;  // 0x10
    BSFixedString DynamicAnimationFilename;  // 0xa0
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spRequester;  // 0xa8
    unsigned int IdleFormID;  // 0xb0
};
