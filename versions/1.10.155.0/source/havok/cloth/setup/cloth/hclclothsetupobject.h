#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclBufferSetupObject;
class hclClothSetupExecution;
class hclClothStateSetupObject;
class hclOperatorSetupObject;
class hclSimClothSetupObject;
class hclTransformSetSetupObject;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkArrayBase;

class hclClothSetupObject : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclClothSetupObject);
    static const hkClass &staticClass();
    hclClothSetupObject(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_name(flag),
        m_bufferSetupObjects(flag),
        m_transformSetSetupObjects(flag),
        m_simClothSetupObjects(flag),
        m_operatorSetupObjects(flag),
        m_clothStateSetupObjects(flag) {
    }
    hclClothSetupObject(const char *);
    virtual ~hclClothSetupObject();
    const char *getName() const;
    void addBufferSetupObject(const hclBufferSetupObject *);
    void addSimClothSetupObject(const hclSimClothSetupObject *);
    void addTransformSetSetupObject(const hclTransformSetSetupObject *);
    void addOperatorSetupObject(const hclOperatorSetupObject *);
    void addClothStateSetupObject(const hclClothStateSetupObject *);
    void _execute(hclClothSetupExecution &) const;
    const hkArrayBase<const hclBufferSetupObject *> &getBufferSetupObjects() const;
    const hkArrayBase<const hclTransformSetSetupObject *> &getTransformSetSetupObjects() const;
    const hkArrayBase<const hclSimClothSetupObject *> &getSimClothSetupObjects() const;
    const hkArrayBase<const hclOperatorSetupObject *> &getOperatorSetupObjects() const;
    const hkArrayBase<const hclClothStateSetupObject *> &getClothStateSetupObjects() const;
    static const hkInternalClassMember Members[];
protected:
    hkStringPtr m_name;
    hkArray<const hclBufferSetupObject *, hkContainerHeapAllocator> m_bufferSetupObjects;
    hkArray<const hclTransformSetSetupObject *, hkContainerHeapAllocator> m_transformSetSetupObjects;
    hkArray<const hclSimClothSetupObject *, hkContainerHeapAllocator> m_simClothSetupObjects;
    hkArray<const hclOperatorSetupObject *, hkContainerHeapAllocator> m_operatorSetupObjects;
    hkArray<const hclClothStateSetupObject *, hkContainerHeapAllocator> m_clothStateSetupObjects;
};
