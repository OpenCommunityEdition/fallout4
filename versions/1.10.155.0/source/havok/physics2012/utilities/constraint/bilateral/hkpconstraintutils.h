#pragma once

class hkBool;
class hkpConstraintInstance;
class hkpConstraintMotor;
class hkpEntity;
class hkpRigidBody;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpConstraintUtils {
public:
    struct CollectConstraintsFilter {
        virtual ~CollectConstraintsFilter();
        virtual hkBool collectConstraint(hkpConstraintInstance *);
    };
    static hkpConstraintInstance *convertToPowered(const hkpConstraintInstance *, hkpConstraintMotor *, hkBool);
    static hkpConstraintInstance *convertToLimits(hkpConstraintInstance *);
    static hkBool checkAndFixConstraint(const hkpConstraintInstance *, float, float);
    static void setHingePivotToOptimalPosition(hkpConstraintInstance *);
    static void collectConstraints(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &, CollectConstraintsFilter *);
    static hkpConstraintInstance *createMatchingHingeConstraintFromCogWheelConstraint(const hkpConstraintInstance *, int, hkpRigidBody *, bool);
    static hkpConstraintInstance *createMatchingPrismaticConstraintFromRackAndPinionConstraint(hkpConstraintInstance *, hkpRigidBody *);
    static hkpConstraintInstance *createMatchingHingeConstraintFromRackAndPinionConstraint(hkpConstraintInstance *, hkpRigidBody *, bool);
};
