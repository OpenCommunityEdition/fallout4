#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/modifier/manifoldeventcreator/hknpmanifoldeventcreator.h"
#include "havok/physics/physics/collide/modifier/welding/hknpweldingmodifier.h"
#include "havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpcompositecompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpconvexcompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancefieldcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/trigger/hknptriggercollisiondetector.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpconstraintforceeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/constraintforceexceeded/hknpconstraintforceexceededeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/contactimpulse/hknpcontactimpulseeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/eventcreators/contactimpulseclipped/hknpcontactimpulseclippedeventcreator.h"
#include "havok/physics/physics/dynamics/modifier/masschanger/hknpmasschangermodifier.h"
#include "havok/physics/physics/dynamics/modifier/restitution/hknprestitutionmodifier.h"
#include "havok/physics/physics/dynamics/modifier/softcontact/hknpsoftcontactmodifier.h"
#include "havok/physics/physics/dynamics/modifier/surfacevelocity/hknpsurfacevelocitymodifier.h"
#include "havok/physics/physics/dynamics/modifier/trigger/hknptriggermodifier.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"

class hknpDefaultModifierSet : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpManifoldEventCreator m_manifoldEventCreator;  // 0x10
    hknpContactImpulseEventCreator m_contactImpulseEventCreator;  // 0x18
    hknpContactImpulseClippedEventCreator m_clippedImpulseEventCreator;  // 0x20
    hknpConstraintForceEventCreator m_constraintForceEventCreator;  // 0x28
    hknpConstraintForceExceededEventCreator m_constraintForceExceededEventCreator;  // 0x30
    hknpNeighborWeldingModifier m_neighborWeldingModifier;  // 0x38
    hknpMotionWeldingModifier m_motionWeldingModifier;  // 0x40
    hknpTriangleWeldingModifier m_triangleWeldingModifier;  // 0x48
    hknpRestitutionModifier m_restitutionModifier;  // 0x50
    hknpSoftContactModifier m_softContactModifier;  // 0x58
    hknpTriggerModifier m_triggerModifier;  // 0x60
    hknpSurfaceVelocityModifier m_surfaceVelocityModifier;  // 0x68
    hknpMassChangerModifier m_massChangerModifier;  // 0x70
    hknpShapeKeyArrayCacheCdDetector m_shapeKeyArrayCacheCdDetector;  // 0x78
    hknpSetShapeKeyACdDetector m_setShakeKeyACdDetector;  // 0x88
    hknpConvexConvexCollisionDetector m_cvxCvxCdDetector;  // 0x98
    hknpConvexCompositeCollisionDetector m_cvxCompositeCdDetector;  // 0xa8
    hknpCompositeCompositeCollisionDetector m_compositeCompositeCdDetector;  // 0xb8
    hknpSignedDistanceFieldCollisionDetector m_signedDistanceFieldCdDetector;  // 0xc8
    hknpTriggerCollisionDetector m_triggerCdDetector;  // 0xd8
};
