#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/physics/physics/hknptypes.h"

class hknpCollisionDetector;
class hknpCollisionFilter;
class hknpConstraintSolver;
class hknpMaterial;
class hknpModifierSharedData;
class hknpMotionProperties;
class hknpSimulationThreadContext;
class hknpWeldingModifier;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;
template <class T, class U> class hkFlags;

class hknpModifierManager {
public:
    struct ModifierEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ModifierEntry);
        hknpCollisionFlags m_enablingFlags;
        hknpModifier *m_modifier;
    };
    struct ModifierEntries {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ModifierEntries);
        ModifierEntries();
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };
    enum Priority {
        PRIORITY_HIGHER,
        PRIORITY_LOWER,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpModifierManager);
    hknpModifierManager();
    ~hknpModifierManager();
protected:
    void addModifier(hknpCollisionFlags, hknpModifier *, unsigned int, Priority);
public:
    void addModifier(hknpCollisionFlags, hknpModifier *, Priority);
    void removeModifier(hknpModifier *);
    unsigned int isFunctionRegistered(hknpModifier::FunctionType functionType, hknpCollisionFlags filter) const {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpMotionProperties *motionProperties) const;
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const;
    hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *materials, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpMotionProperties *motionProperties) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *materials, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const;
    void setSolver(hknpConstraintSolverType::Enum, hknpConstraintSolver *);
    void setCollisionDetector(hknpCollisionCacheType::Enum, hknpCollisionDetector *);
    void setCollisionFilter(hknpCollisionFilter *);
    hknpCollisionFilter *getCollisionFilter() const { return m_collisionFilter; }
    void incrementGlobalBodyFlags(hknpCollisionFlags);
    void decrementGlobalBodyFlags(hknpCollisionFlags);
    hknpCollisionFlags getGlobalBodyFlags() const;
    void checkConsistency();
    void fireWeldingModifier(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> qualityFlags, const hknpCdBody &cdBodyA, hknpCdBody *cdBodyB, hknpManifold *manifolds, int numManifolds);
    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier *m_neighborWeldingModifier;
    hknpWeldingModifier *m_motionWeldingModifier;
    hknpWeldingModifier *m_triangleWeldingModifier;
    hknpConstraintSolver *m_constraintSolvers[8];
    hknpCollisionDetector *m_collisionDetectors[8];
protected:
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];
};

#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.inl"
