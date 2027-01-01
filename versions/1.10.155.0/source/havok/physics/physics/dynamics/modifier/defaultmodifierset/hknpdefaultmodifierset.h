#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/collide/modifier/manifoldeventcreator/hknpmanifoldeventcreator.h"
#include "havok/physics/physics/collide/modifier/welding/hknpweldingmodifier.h"
#include "havok/physics/physics/collide/narrowphase/detector/compositecomposite/hknpcompositecompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpconvexcompositecollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisiondetector.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisiondetector.h"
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

class hknpDefaultModifierSet : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpDefaultModifierSet);
    hknpManifoldEventCreator m_manifoldEventCreator;
    hknpContactImpulseEventCreator m_contactImpulseEventCreator;
    hknpContactImpulseClippedEventCreator m_clippedImpulseEventCreator;
    hknpConstraintForceEventCreator m_constraintForceEventCreator;
    hknpConstraintForceExceededEventCreator m_constraintForceExceededEventCreator;
    hknpNeighborWeldingModifier m_neighborWeldingModifier;
    hknpMotionWeldingModifier m_motionWeldingModifier;
    hknpTriangleWeldingModifier m_triangleWeldingModifier;
    hknpRestitutionModifier m_restitutionModifier;
    hknpSoftContactModifier m_softContactModifier;
    hknpTriggerModifier m_triggerModifier;
    hknpSurfaceVelocityModifier m_surfaceVelocityModifier;
    hknpMassChangerModifier m_massChangerModifier;
    hknpShapeKeyArrayCacheCdDetector m_shapeKeyArrayCacheCdDetector;
    hknpSetShapeKeyACdDetector m_setShakeKeyACdDetector;
    hknpConvexConvexCollisionDetector m_cvxCvxCdDetector;
    hknpConvexCompositeCollisionDetector m_cvxCompositeCdDetector;
    hknpCompositeCompositeCollisionDetector m_compositeCompositeCdDetector;
    hknpSignedDistanceFieldCollisionDetector m_signedDistanceFieldCdDetector;
    hknpTriggerCollisionDetector m_triggerCdDetector;
};
