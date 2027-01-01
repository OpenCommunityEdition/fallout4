#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringBuf;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCompiledExpressionSet;
class hkbContext;
class hkbEvaluateExpressionModifier;
class hkbExpressionDataArray;
class hkbNode;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbExpressionData;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkStringMap;

struct hkbExpressionData {
    enum ExpressionEventMode {
        EVENT_MODE_SEND_ONCE,
        EVENT_MODE_SEND_ON_TRUE,
        EVENT_MODE_SEND_ON_FALSE_TO_TRUE,
        EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbExpressionData);
    static const hkClass & staticClass();
    hkbExpressionData(hkFinishLoadedObjectFlag flag) : m_expression(flag) {}
    hkbExpressionData();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_expression;  // 0x0
    int m_assignmentVariableIndex;  // 0x8
    int m_assignmentEventIndex;  // 0xc
    hkEnum<hkbExpressionData::ExpressionEventMode, signed char> m_eventMode;  // 0x10
    hkBool m_raisedEvent;  // 0x11
    hkBool m_wasTrueInPreviousFrame;  // 0x12
};

class hkbExpressionDataArray : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbExpressionDataArray);
    static const hkClass & staticClass();
    hkbExpressionDataArray(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_expressionsData(flag) {}
    hkbExpressionDataArray(const hkbExpressionDataArray &);
    hkbExpressionDataArray() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;  // 0x10
};

class hkbEvaluateExpressionModifier : public hkbModifier {
public:
    struct InternalExpressionData {
        static const hkClass & staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(InternalExpressionData);
        InternalExpressionData(hkFinishLoadedObjectFlag flag) {}
        InternalExpressionData() {}
        static const hkInternalClassMember Members[0];
        hkBool m_raisedEvent;  // 0x0
        hkBool m_wasTrueInPreviousFrame;  // 0x1
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbEvaluateExpressionModifier);
    static const hkClass & staticClass();

    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag)
        : hkbModifier(flag), m_expressions(flag), m_compiledExpressionSet(flag), m_internalExpressionsData(flag) {}

private:
    hkbEvaluateExpressionModifier(const hkbEvaluateExpressionModifier &);
public:
    hkbEvaluateExpressionModifier();
    virtual void update(const hkbContext &, float);
    virtual void activate(const hkbContext &);
    virtual void precompute(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void setInternalStateUser(const hkbContext &, const hkReferencedObject &, hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> &);
    hkbCompiledExpressionSet * getCompiledExpressionSet();
private:
    static bool parseLHS(hkStringBuf &, hkStringBuf &, int &, int &, const hkbContext *, const hkStringMap<int, hkContainerHeapAllocator> *);
    static int getEventId(hkbBehaviorGraph *, const char *);
    static void setVariableValue(int, const hkbContext &, float);
    static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf &);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbExpressionDataArray> m_expressions;  // 0x58
private:
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;  // 0x60
protected:
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // 0x68
};
