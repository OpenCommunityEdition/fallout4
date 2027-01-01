#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"

extern const hkClass hkbContextClass;
extern const hkClass hkbBehaviorGraphClass;
extern const hkClass hkbGeneratorOutputListenerClass;
extern const hkTypeInfo hkbContextTypeInfo;

const hkInternalClassMember hkbContext::Members[] = {
    {"character", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_character), 0},
    {"rootBehavior", &hkbBehaviorGraphClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbContext, m_rootBehavior), 0},
    {"behavior", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_behavior), 0},
    {"nodeToIndexMap", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_nodeToIndexMap), 0},
    {"eventQueue", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_eventQueue), 0},
    {"sharedEventQueue", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_sharedEventQueue), 0},
    {"generatorOutputListener", &hkbGeneratorOutputListenerClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbContext, m_generatorOutputListener), 0},
    {"syncVariableSetup", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_syncVariableSetup), 0},
    {"eventTriggeredTransition", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_eventTriggeredTransition), 0},
    {"nodeIdToInternalState", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_nodeIdToInternalState), 0},
    {"physicsInterface", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_physicsInterface), 0},
    {"attachmentManager", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbContext, m_attachmentManager), 0},
};

const hkClass hkbContextClass(
    "hkbContext",
    0,
    sizeof(hkbContext),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbContext::Members),
    12,
    0,
    0,
    0,
    2);

const hkClass &hkbContext::staticClass() {
    return hkbContextClass;
}

static void cleanupLoadedObjecthkbContext(void *p) {
    static_cast<hkbContext *>(p)->~hkbContext();
}

const hkTypeInfo hkbContextTypeInfo(
    "hkbContext",
    "!hkbContext",
    0,
    cleanupLoadedObjecthkbContext,
    0,
    sizeof(hkbContext));
