#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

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
    virtual void removeBody(hknpBodyId bodyId);
    virtual hknpAction::Result applyAction(hknpWorld *, float) = 0;
    virtual void onActionAdded(hknpActionManager * manager);
    virtual void onActionRemoved(hknpActionManager * manager);
    virtual void onWorldShifted(const hkVector4f & offset);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpAction(hkFinishLoadedObjectFlag);
    hknpAction();
    virtual ~hknpAction();
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_userData;  // 0x10
};

class hknpUnaryAction : public hknpAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpUnaryAction(hkFinishLoadedObjectFlag bodyId);
    hknpUnaryAction(hknpBodyId bodyId);
    virtual void getBodies(const hknpBodyId *& bodiesOut, int & numBodiesOut) const;
    virtual void removeBody(hknpBodyId bodyId);
    static const hkInternalClassMember Members[0];
    hknpBodyId m_bodyId;  // 0x18
};

class hknpBinaryAction : public hknpAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBinaryAction(hkFinishLoadedObjectFlag);
    hknpBinaryAction(hknpBodyId, hknpBodyId);
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);
    static const hkInternalClassMember Members[0];
    hknpBodyId m_bodyIdA;  // 0x18
    hknpBodyId m_bodyIdB;  // 0x1c
};

class hknpArrayAction : public hknpAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpArrayAction(hkFinishLoadedObjectFlag);
    hknpArrayAction(const hknpBodyId *, int);
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);
    static const hkInternalClassMember Members[0];
protected:
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;  // 0x18
};
