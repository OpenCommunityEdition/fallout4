#pragma once
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/modifier/hknpmodifier.h"
#include "havok/source/physics/physics/hknptypes.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpCollisionFlags m_enablingFlags;  // 0x0
        hknpModifier * m_modifier;  // 0x8
    };
    struct ModifierEntries {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ModifierEntries();
        int m_allEnablingFlags;  // 0x0
        int m_numModifiers;  // 0x4
        hknpModifierManager::ModifierEntry m_entries[8];  // 0x8
    };
    enum Priority {
        PRIORITY_HIGHER,
        PRIORITY_LOWER,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpModifierManager();
    ~hknpModifierManager();
protected:
    void addModifier(hknpCollisionFlags, hknpModifier *, unsigned int, hknpModifierManager::Priority);
public:
    void addModifier(hknpCollisionFlags, hknpModifier *, hknpModifierManager::Priority);
    void removeModifier(hknpModifier *);
    unsigned int isFunctionRegistered(hknpModifier::FunctionType functionType, hknpCollisionFlags filter) const;
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB, const hknpMotionProperties * motionProperties) const;
    hknpCollisionFlags getCombinedBodyFlags(const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB) const;
    hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase & cdBodyA, const hknpCdBodyBase & cdBodyB) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpMotionProperties *) const;
    hknpCollisionFlags getCombinedBodyRootFlags(const hknpMaterial *, const hknpCdBodyBase &, const hknpCdBodyBase &) const;
    void setSolver(hknpConstraintSolverType::Enum, hknpConstraintSolver *);
    void setCollisionDetector(hknpCollisionCacheType::Enum, hknpCollisionDetector *);
    void setCollisionFilter(hknpCollisionFilter *);
    hknpCollisionFilter * getCollisionFilter() const;
    void incrementGlobalBodyFlags(hknpCollisionFlags);
    void decrementGlobalBodyFlags(hknpCollisionFlags);
    hknpCollisionFlags getGlobalBodyFlags() const;
    void checkConsistency();
    void fireWeldingModifier(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>, const hknpCdBody &, hknpCdBody *, hknpManifold *, int);
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];  // 0x0
    hknpWeldingModifier * m_neighborWeldingModifier;  // 0x550
    hknpWeldingModifier * m_motionWeldingModifier;  // 0x558
    hknpWeldingModifier * m_triangleWeldingModifier;  // 0x560
    hknpConstraintSolver * m_constraintSolvers[8];  // 0x568
    hknpCollisionDetector * m_collisionDetectors[8];  // 0x5a8
protected:
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;  // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;  // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];  // 0x5f4
};
