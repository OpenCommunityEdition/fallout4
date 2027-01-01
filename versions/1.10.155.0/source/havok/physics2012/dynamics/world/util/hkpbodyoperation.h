#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpRigidBody;

class hkpBodyOperation : public hkReferencedObject {
public:
    enum ExecutionState {
        EXECUTE_SINGLE_THREADED,
        EXECUTE_MULTI_THREADED,
    };
    struct UpdateInfo {
        UpdateInfo();
        hkBool m_bodyIsDeleted;
        hkBool m_bodyIsInWorld;
    };
    virtual void execute(hkpRigidBody *, UpdateInfo &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpBodyOperation);
    hkpBodyOperation();
    virtual ~hkpBodyOperation();
};
