#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/physics/dynamics/body/hknpbodyid.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
class hknpActionManager;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpBodyId;

class hknpAction : public hkReferencedObject {
public:
    enum Result {
        RESULT_OK,
        RESULT_REMOVE,
    };
    virtual void getBodies(const hknpBodyId *&, int &) const = 0;
    virtual void removeBody(hknpBodyId bodyId) {}
    virtual Result applyAction(hknpWorld *, float) = 0;
    virtual void onActionAdded(hknpActionManager *manager) {}
    virtual void onActionRemoved(hknpActionManager *manager) {}
    virtual void onWorldShifted(const hkVector4f &offset) {}
    HK_DECLARE_CLASS_ALLOCATOR(hknpAction);
    static const hkClass &staticClass();
    hknpAction(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpAction();
    virtual ~hknpAction() {}
    static const hkInternalClassMember Members[];
    unsigned __int64 m_userData;
};

class hknpUnaryAction : public hknpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpUnaryAction);
    static const hkClass &staticClass();
    hknpUnaryAction(hkFinishLoadedObjectFlag flag) : hknpAction(flag), m_bodyId(flag) {}
    hknpUnaryAction(hknpBodyId bodyId);
    virtual void getBodies(const hknpBodyId *&bodiesOut, int &numBodiesOut) const {
        bodiesOut = &m_bodyId;
        numBodiesOut = 1;
    }
    virtual void removeBody(hknpBodyId bodyId);
    static const hkInternalClassMember Members[];
    hknpBodyId m_bodyId;
};

class hknpBinaryAction : public hknpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpBinaryAction);
    static const hkClass &staticClass();
    hknpBinaryAction(hkFinishLoadedObjectFlag);
    hknpBinaryAction(hknpBodyId, hknpBodyId);
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);
    static const hkInternalClassMember Members[];
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

class hknpArrayAction : public hknpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpArrayAction);
    static const hkClass &staticClass();
    hknpArrayAction(hkFinishLoadedObjectFlag);
    hknpArrayAction(const hknpBodyId *, int);
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);
    static const hkInternalClassMember Members[];
protected:
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
};
