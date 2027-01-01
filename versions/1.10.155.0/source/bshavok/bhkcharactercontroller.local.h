#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/source/common/base/types/hkrefptr.h"

class NiPoint3A;
class bhkCharacterControllerShapeManager;
class bhkNPCollisionObject;
class hknpCapsuleShape;
class hknpConvexShape;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace hkTrait { template <int T> struct TraitBool; }

class bhkCharacterControllerShapeManager : public BSTSingletonSDM<bhkCharacterControllerShapeManager, BSTSingletonSDMOpStaticBuffer> {
public:
    struct ConvexKey {
        bool operator==(const bhkCharacterControllerShapeManager::ConvexKey & other);
        char operator==(const hkTrait::TraitBool<1> & other) const;
        NiPoint3 Top;  // 0x0
        NiPoint3 Bottom;  // 0xc
        float fRadius;  // 0x18
        float fStepHeight;  // 0x1c
        bool bShrinkConvex;  // 0x20
    };
    struct CapsuleKey {
        bool operator==(const bhkCharacterControllerShapeManager::CapsuleKey & other);
        char operator==(const hkTrait::TraitBool<1> & other) const;
        NiPoint3 VertA;  // 0x0
        NiPoint3 VertB;  // 0xc
        float fRadius;  // 0x18
    };
    bhkCharacterControllerShapeManager();
    hknpConvexShape * GetPencilShape(const NiPoint3A & arTop, const NiPoint3A & arBottom, float afRadius, float afStepHeight, bool abShrinkConvex);
    hknpCapsuleShape * GetCapsuleShape(const NiPoint3 & arVertA, const NiPoint3 & arVertB, float afRadius);
private:
    hknpConvexShape * CreatePencilShape(const NiPoint3A & arTop, const NiPoint3A & arBottom, float afRadius, float afStepHeight, bool abShrinkConvex);
    bhkCharacterControllerShapeManager::ConvexKey ConvexShapeIndicesA[10];  // 0x4
    hkRefPtr<hknpConvexShape> ConvexShapesA[10];  // 0x170
    unsigned int uiCurrentConvexSlot;  // 0x1c0
    bhkCharacterControllerShapeManager::CapsuleKey CapsuleShapeIndicesA[10];  // 0x1c4
    hkRefPtr<hknpCapsuleShape> CapsuleShapesA[10];  // 0x2e0
    unsigned int uiCurrentCapsuleSlot;  // 0x330
    BSReadWriteLock Lock;  // 0x334
};

namespace `anonymous-namespace' {

struct FindCharacterWorldObjFunctor {
private:
    FindCharacterWorldObjFunctor(const `anonymous-namespace'::FindCharacterWorldObjFunctor &);
public:
    FindCharacterWorldObjFunctor();
    bhkNPCollisionObject * QBumper() const;
    bool QMultipleBumpers() const;
    bool QNonCapsuleBumperFound() const;
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject *);
private:
    `anonymous-namespace'::FindCharacterWorldObjFunctor & operator=(const `anonymous-namespace'::FindCharacterWorldObjFunctor &);
public:
    BSScrapArray<NiPointer<bhkNPCollisionObject> > CollisionObjectA;  // 0x0
private:
    NiPointer<bhkNPCollisionObject> spBumper;  // 0x20
    bool bMultipleBumpers;  // 0x28
    bool bNonCapsuleBumperFound;  // 0x29
};

}  // namespace `anonymous-namespace'
