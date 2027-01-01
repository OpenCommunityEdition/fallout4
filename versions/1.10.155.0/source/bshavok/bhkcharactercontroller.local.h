#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/types/hkrefptr.h"

class NiPoint3A;
class bhkCharacterControllerShapeManager;
class bhkNPCollisionObject;
class hknpCapsuleShape;
class hknpConvexShape;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace hkTrait { template <bool B> struct TraitBool; }

class bhkCharacterControllerShapeManager : public BSTSingletonSDM<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ConvexKey {
        bool operator==(const ConvexKey &other);
        char operator==(const hkTrait::TraitBool<1> &other) const;
        NiPoint3 Top;
        NiPoint3 Bottom;
        float fRadius;
        float fStepHeight;
        bool bShrinkConvex;
    };
    struct CapsuleKey {
        bool operator==(const CapsuleKey &other);
        char operator==(const hkTrait::TraitBool<1> &other) const;
        NiPoint3 VertA;
        NiPoint3 VertB;
        float fRadius;
    };
    bhkCharacterControllerShapeManager();
    hknpConvexShape *GetPencilShape(const NiPoint3A &arTop, const NiPoint3A &arBottom, float afRadius, float afStepHeight, bool abShrinkConvex);
    hknpCapsuleShape *GetCapsuleShape(const NiPoint3 &arVertA, const NiPoint3 &arVertB, float afRadius);
private:
    hknpConvexShape *CreatePencilShape(const NiPoint3A &arTop, const NiPoint3A &arBottom, float afRadius, float afStepHeight, bool abShrinkConvex);
    ConvexKey ConvexShapeIndicesA[10];
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];
    unsigned int uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    hkRefPtr<hknpCapsuleShape> CapsuleShapesA[10];
    unsigned int uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
};

namespace {

struct FindCharacterWorldObjFunctor {
private:
    FindCharacterWorldObjFunctor(const FindCharacterWorldObjFunctor &);
public:
    FindCharacterWorldObjFunctor();
    bhkNPCollisionObject *QBumper() const;
    bool QMultipleBumpers() const;
    bool QNonCapsuleBumperFound() const;
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject *);
private:
    FindCharacterWorldObjFunctor &operator=(const FindCharacterWorldObjFunctor &);
public:
    BSScrapArray<NiPointer<bhkNPCollisionObject> > CollisionObjectA;
private:
    NiPointer<bhkNPCollisionObject> spBumper;
    bool bMultipleBumpers;
    bool bNonCapsuleBumperFound;
};

}  // namespace
