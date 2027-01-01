#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/collide/shapes/hkcdshape.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/collide/agent/hkpcollisionqualityinfo.h"
#include "havok/physics2012/collide/agent3/hkpagent3.h"

class hkTransformf;
class hkVector4f;
class hkpCdBody;
class hkpCdBodyPairCollector;
class hkpCdPointCollector;
class hkpCollisionAgent;
class hkpConstraintOwner;
class hkpContactMgr;
class hkpContactMgrFactory;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkpAgent3Input;
struct hkpAgent3ProcessInput;
struct hkpAgentEntry;
struct hkpCollisionInput;
struct hkpLinearCastCollisionInput;
struct hkpProcessCollisionOutput;

enum hkpCollisionDispatcherAgentType {
    HK_AGENT_TYPE_NULL,
    HK_AGENT_TYPE_BRIDGE,
};

class hkpCollisionDispatcher : public hkReferencedObject {
public:
    enum IsAgentPredictive {
        IS_NOT_PREDICTIVE,
        IS_PREDICTIVE,
    };
    struct AgentFuncs {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AgentFuncs);
        AgentFuncs();
        hkpCollisionAgent *(*m_createFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
        void (*m_getPenetrationsFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
        void (*m_getClosestPointFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
        void (*m_linearCastFunc)(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
        hkBool m_isFlipped;
        hkBool m_isPredictive;
    };
    struct Agent3Funcs {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Agent3Funcs);
        Agent3Funcs();
        void *(*m_createFunc)(const hkpAgent3Input &, hkpAgentEntry *, void *);
        void (*m_destroyFunc)(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *);
        void *(*m_cleanupFunc)(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &);
        void (*m_removePointFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_commitPotentialFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_createZombieFunc)(hkpAgentEntry *, void *, unsigned short);
        void (*m_updateFilterFunc)(hkpAgentEntry *, void *, const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *, hkpConstraintOwner &);
        void (*m_invalidateTimFunc)(hkpAgentEntry *, void *, const hkpCollisionInput &);
        void (*m_warpTimeFunc)(hkpAgentEntry *, void *, float, float, const hkpCollisionInput &);
        void (*m_sepNormalFunc)(const hkpAgent3Input &, hkpAgentEntry *, void *, hkVector4f &);
        void *(*m_processFunc)(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &);
        hkBool m_isPredictive;
        hkBool m_ignoreSymmetricVersion;
        hkBool m_reusePreviousEntry;
    };
    struct InitCollisionQualityInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InitCollisionQualityInfo);
        float m_gravityLength;
        float m_collisionTolerance;
        float m_minDeltaTime;
        float m_maxLinearVelocity;
        float m_numToisTillAllowedPenetrationSimplifiedToi;
        float m_numToisTillAllowedPenetrationToi;
        float m_numToisTillAllowedPenetrationToiHigher;
        float m_numToisTillAllowedPenetrationToiForced;
        unsigned short m_defaultConstraintPriority;
        unsigned short m_toiConstraintPriority;
        unsigned short m_toiHigherConstraintPriority;
        unsigned short m_toiForcedConstraintPriority;
        hkBool m_wantContinuousCollisionDetection;
        hkBool m_enableNegativeManifoldTims;
        hkBool m_enableNegativeToleranceToCreateNon4dContacts;
        hkBool m_enableToiWeldRejection;
    };
    struct ShapeInheritance {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ShapeInheritance);
        hkcdShapeType::ShapeTypeEnum m_primaryType;
        hkcdShapeType::ShapeTypeEnum m_alternateType;
    };
    struct AgentEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AgentEntry);
        hkcdShapeType::ShapeTypeEnum m_typeA;
        hkcdShapeType::ShapeTypeEnum m_typeB;
        hkBool m_checkEnabled;
        AgentFuncs m_createFunc;
    };
    struct Agent3Entry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Agent3Entry);
        hkcdShapeType::ShapeTypeEnum m_typeA;
        hkcdShapeType::ShapeTypeEnum m_typeB;
        hkBool m_checkEnabled;
        Agent3Funcs m_funcs;
    };
    struct Agent3FuncsIntern : public Agent3Funcs {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Agent3FuncsIntern);
        hkAgent3::Symmetric m_symmetric;
    };
    struct DebugEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DebugEntry);
        char m_typeA;
        char m_typeB;
        char m_priority;
    };
    enum CollisionQualityLevel {
        COLLISION_QUALITY_INVALID,
        COLLISION_QUALITY_PSI,
        COLLISION_QUALITY_SIMPLIFIED_TOI,
        COLLISION_QUALITY_TOI,
        COLLISION_QUALITY_TOI_HIGHER,
        COLLISION_QUALITY_TOI_FORCED,
        COLLISION_QUALITY_CHARACTER,
        COLLISION_QUALITY_TMP_EXPAND_MANIFOLD,
    };
    typedef hkpCollisionAgent *(*CreateFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    typedef void (*GetPenetrationsFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    typedef void (*GetClosestPointsFunc)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    typedef void (*LinearCastFunc)(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    typedef hkpCollisionAgent *(*CollisionAgentCreationFunction)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    typedef signed char CollisionQualityIndex;
    typedef DebugEntry DebugTable[35][35];
    HK_DECLARE_CLASS_ALLOCATOR(hkpCollisionDispatcher);
    hkpCollisionDispatcher(hkpCollisionAgent *(*)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *), hkpContactMgrFactory *);
    virtual ~hkpCollisionDispatcher();
    void registerAlternateShapeType(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum);
    unsigned int hasAlternateType(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum);
    void registerCollisionAgent(AgentFuncs &, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum);
    void registerCollisionAgent2(AgentFuncs &, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum);
    void setEnableChecks(hkBool);
    void debugPrintTable();
    void disableDebugging();
    hkpCollisionAgent *getNewCollisionAgent(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *) const;
    hkpCollisionAgent *(*getCollisionAgentCreationFunction(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, IsAgentPredictive) const)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    void (*getGetPenetrationsFunc(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum) const)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdBodyPairCollector &);
    void (*getGetClosestPointsFunc(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum) const)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpCdPointCollector &);
    void (*getLinearCastFunc(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum) const)(const hkpCdBody &, const hkpCdBody &, const hkpLinearCastCollisionInput &, hkpCdPointCollector &, hkpCdPointCollector *);
    hkBool getIsFlipped(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum) const;
    int registerAgent3(Agent3Funcs &, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum);
    int getAgent3Type(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, unsigned int) const;
    void *(*getAgent3CreateFunc(int))(const hkpAgent3Input &, hkpAgentEntry *, void *);
    void (*getAgent3DestroyFunc(int))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &, hkpCollisionDispatcher *);
    void *(*getAgent3CleanupFunc(int))(hkpAgentEntry *, void *, hkpContactMgr *, hkpConstraintOwner &);
    void (*getAgent3RemovePointFunc(int))(hkpAgentEntry *, void *, unsigned short);
    void (*getAgent3CommitPotentialFunc(int))(hkpAgentEntry *, void *, unsigned short);
    void (*getAgent3CreateZombieFunc(int))(hkpAgentEntry *, void *, unsigned short);
    void (*getAgent3UpdateFilterFunc(int) const)(hkpAgentEntry *, void *, const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *, hkpConstraintOwner &);
    void (*getAgent3InvalidateTimFunc(int))(hkpAgentEntry *, void *, const hkpCollisionInput &);
    void (*getAgent3WarpTimeFunc(int))(hkpAgentEntry *, void *, float, float, const hkpCollisionInput &);
    void *(*getAgent3ProcessFunc(int))(const hkpAgent3ProcessInput &, hkpAgentEntry *, void *, hkVector4f *, hkpProcessCollisionOutput &);
    void (*getAgent3SepNormalFunc(int))(const hkpAgent3Input &, hkpAgentEntry *, void *, hkVector4f &);
    hkAgent3::Symmetric getAgent3Symmetric(int);
    void registerContactMgrFactory(hkpContactMgrFactory *, int, int);
    hkpContactMgrFactory *getContactMgrFactory(int, int) const;
    void registerContactMgrFactoryWithAll(hkpContactMgrFactory *, int);
    signed char getCollisionQualityIndex(hkpCollidableQualityType, hkpCollidableQualityType);
    hkpCollisionQualityInfo *getCollisionQualityInfo(signed char);
    void initCollisionQualityInfo(InitCollisionQualityInfo &);
    void getClosestPoints(const hkpShape *, const hkTransformf &, const hkpShape *, const hkTransformf &, float, hkpCdPointCollector &);
    void getPenetrations(const hkpShape *, const hkTransformf &, const hkpShape *, const hkTransformf &, float, hkpCdBodyPairCollector &);
protected:
    void internalRegisterCollisionAgent(unsigned char (*)[35], int, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, DebugEntry (*)[35][35], int);
    void updateHasAlternateType(hkcdShapeType::ShapeTypeEnum, hkcdShapeType::ShapeTypeEnum, int);
    void resetCreationFunctions();
public:
    hkpCollisionAgent *(*m_defaultCollisionAgent)(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *);
    hkpContactMgrFactory *m_contactMgrFactory[8][8];
    __declspec(align(16)) unsigned int m_hasAlternateType[35];
    int m_numAgent2Types;
    unsigned char m_agent2Types[35][35];
    unsigned char m_agent2TypesPred[35][35];
    AgentFuncs m_agent2Func[64];
    int m_numAgent3Types;
    __declspec(align(16)) unsigned char m_agent3Types[35][35];
    __declspec(align(16)) unsigned char m_agent3TypesPred[35][35];
    Agent3FuncsIntern m_agent3Func[18];
    signed char m_collisionQualityTable[10][10];
    hkpCollisionQualityInfo m_collisionQualityInfo[8];
    hkBool m_collisionAgentRegistered;
    hkBool m_agent3Registered;
    hkBool m_midphaseAgent3Registered;
    hkBool m_checkEnabled;
    hkArray<ShapeInheritance, hkContainerHeapAllocator> m_shapeInheritance;
    DebugEntry (*m_debugAgent2Table)[35][35];
    DebugEntry (*m_debugAgent2TablePred)[35][35];
    DebugEntry (*m_debugAgent3Table)[35][35];
    DebugEntry (*m_debugAgent3TablePred)[35][35];
    float m_expectedMaxLinearVelocity;
    float m_expectedMinPsiDeltaTime;
};
