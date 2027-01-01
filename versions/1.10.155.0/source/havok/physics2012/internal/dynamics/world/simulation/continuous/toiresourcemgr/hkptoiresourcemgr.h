#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"

class hkContactPoint;
class hkpConstraintInstance;
class hkpContactPointProperties;
class hkpEntity;
struct hkContainerHeapAllocator;
struct hkResult;
struct hkpToiEvent;
template <class T, class U> class hkArray;

enum hkpToiResourceMgrResponse {
    HK_TOI_RESOURCE_MGR_RESPONSE_CONTINUE,
    HK_TOI_RESOURCE_MGR_RESPONSE_DO_NOT_EXPAND_AND_CONTINUE,
    HK_TOI_RESOURCE_MGR_RESPONSE_BACKSTEP,
};

struct hkpToiResources {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpToiResources);
    hkpToiResources();
    hkpConstraintInstance::ConstraintPriority m_minPriorityToProcess;
    int m_maxNumEntities;
    int m_maxNumActiveEntities;
    int m_maxNumConstraints;
    int m_numToiSolverIterations;
    int m_numForcedToiFinalSolverIterations;
    char *m_scratchpad;
    int m_scratchpadSize;
    const unsigned char *m_priorityClassMap;
    const float *m_priorityClassRatios;
};

class hkpToiResourceMgr : public hkReferencedObject {
public:
    struct ConstraintViolationInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintViolationInfo);
        hkpEntity *getEntityA();
        hkpEntity *getEntityB();
        hkpConstraintInstance *m_constraint;
        const hkContactPoint *m_contactPoint;
        const hkpContactPointProperties *m_contactPointProperties;
    };
    virtual hkResult beginToiAndSetupResources(const hkpToiEvent &, const hkArray<hkpToiEvent, hkContainerHeapAllocator> &, hkpToiResources &) = 0;
    virtual hkpToiResourceMgrResponse cannotSolve(hkArray<ConstraintViolationInfo, hkContainerHeapAllocator> &);
    virtual hkpToiResourceMgrResponse resourcesDepleted();
    virtual void endToiAndFreeResources(const hkpToiEvent &, const hkArray<hkpToiEvent, hkContainerHeapAllocator> &, const hkpToiResources &) = 0;
    virtual int getScratchpadCapacity() = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpToiResourceMgr);
    virtual ~hkpToiResourceMgr();
};
