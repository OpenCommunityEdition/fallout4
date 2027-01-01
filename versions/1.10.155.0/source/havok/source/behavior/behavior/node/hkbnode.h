#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbNode;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;

namespace NodeOptimizationUserDataFlags {

enum NodeOptimizationFlagBits {
    FLAG_NO_UPDATE = 1,
    FLAG_NO_GENERATE,
};

}  // namespace NodeOptimizationUserDataFlags

enum hkbNodeType {
    HKB_NODE_TYPE_INVALID,
    HKB_NODE_TYPE_FIRST_GENERATOR,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = 1,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR,
    HKB_NODE_TYPE_BLENDER_GENERATOR,
    HKB_NODE_TYPE_CLIP_GENERATOR,
    HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR,
    HKB_NODE_TYPE_MODIFIER_GENERATOR,
    HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR,
    HKB_NODE_TYPE_STATE_MACHINE,
    HKB_NODE_TYPE_SCRIPT_GENERATOR,
    HKB_NODE_TYPE_LAYER_GENERATOR,
    HKB_NODE_TYPE_END_OF_SPU_GENERATORS,
    HKB_NODE_TYPE_DOCKING_GENERATOR = 11,
    HKB_NODE_TYPE_PARAMETRIC_MOTION_GENERATOR,
    HKB_NODE_TYPE_PIN_BONE_GENERATOR,
    HKB_NODE_TYPE_OTHER_GENERATOR,
    HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT = 48,
    HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 48,
    HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT,
    HKB_NODE_TYPE_END_OF_SPU_TRANSITION_EFFECTS,
    HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT = 50,
    HKB_NODE_TYPE_FIRST_MODIFIER = 64,
    HKB_NODE_TYPE_ATTACHMENT_MODIFIER = 64,
    HKB_NODE_TYPE_ATTRIBUTE_MODIFIER,
    HKB_NODE_TYPE_CHARACTER_CONTROLLER_MODIFIER,
    HKB_NODE_TYPE_COMBINE_TRANSFORMS_MODIFIER,
    HKB_NODE_TYPE_COMPUTE_DIRECTION_MODIFIER,
    HKB_NODE_TYPE_COMPUTE_ROTATION_FROM_AXIS_ANGLE_MODIFIER,
    HKB_NODE_TYPE_COMPUTE_ROTATION_TO_TARGET_MODIFIER,
    HKB_NODE_TYPE_DAMPING_MODIFIER,
    HKB_NODE_TYPE_DELAYED_MODIFIER,
    HKB_NODE_TYPE_EVALUATE_EXPRESSION_MODIFIER,
    HKB_NODE_TYPE_EVENTS_FROM_RANGE_MODIFIER,
    HKB_NODE_TYPE_EVENT_DRIVEN_MODIFIER,
    HKB_NODE_TYPE_FOOT_IK_CONTROLS_MODIFIER,
    HKB_NODE_TYPE_GET_WORLD_FROM_MODEL_MODIFIER,
    HKB_NODE_TYPE_HAND_IK_CONTROLS_MODIFIER,
    HKB_NODE_TYPE_KEYFRAME_BONES_MODIFIER,
    HKB_NODE_TYPE_LOOK_AT_MODIFIER,
    HKB_NODE_TYPE_MIRROR_MODIFIER,
    HKB_NODE_TYPE_MODIFIER_LIST,
    HKB_NODE_TYPE_MOVE_BONE_ATTACHMENT_MODIFIER,
    HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER,
    HKB_NODE_TYPE_POWERED_RAGDOLL_CONTROLS_MODIFIER,
    HKB_NODE_TYPE_RIGID_BODY_RAGDOLL_CONTROLS_MODIFIER,
    HKB_NODE_TYPE_ROTATE_CHARACTER_MODIFIER,
    HKB_NODE_TYPE_SET_WORLD_FROM_MODEL_MODIFIER,
    HKB_NODE_TYPE_TIMER_MODIFIER,
    HKB_NODE_TYPE_TRANSFORM_VECTOR_MODIFIER,
    HKB_NODE_TYPE_TWIST_MODIFIER,
    HKB_NODE_TYPE_END_OF_SPU_MODIFIERS,
    HKB_NODE_TYPE_DETECT_CLOSE_TO_GROUND_MODIFIER = 92,
    HKB_NODE_TYPE_EVALUATE_HANDLE_MODIFIER,
    HKB_NODE_TYPE_GET_HANDLE_ON_BONE_MODIFIER,
    HKB_NODE_TYPE_GET_UP_MODIFIER,
    HKB_NODE_TYPE_JIGGLER_MODIFIER,
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER,
    HKB_NODE_TYPE_SEQUENCE,
    HKB_NODE_TYPE_AI_STEERING_MODIFIER,
    HKB_NODE_TYPE_AI_CONTROL_MODIFIER,
    HKB_NODE_TYPE_ROCKETBOX_CHARACTER_CONTROLLER_MODIFIER,
    HKB_NODE_TYPE_LEAN_ROCKETBOX_CHARACTER_CONTROLLER_MODIFIER,
    HKB_NODE_TYPE_OTHER_MODIFIER,
};

class hkbNode : public hkbBindable {
public:
    enum GetChildrenFlagBits {
        FLAG_ACTIVE_ONLY = 1,
        FLAG_GENERATORS_ONLY = 4,
        FLAG_IGNORE_REFERENCED_BEHAVIORS = 8,
    };
    struct ChildrenInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        ChildrenInfo(hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> & childInfos);
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> & m_childInfos;  // 0x0
    };
    class BoundVariablesCollector : public hkbBindableCollector {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual void collectBindable(hkbBindable *);
        hkPointerMap<int, bool, hkContainerHeapAllocator> * m_variablesMap;  // 0x8
    };
    enum CloneState {
        CLONE_STATE_DEFAULT,
        CLONE_STATE_TEMPLATE,
        CLONE_STATE_CLONE,
    };
    enum TemplateOrClone {
        NODE_IS_TEMPLATE,
        NODE_IS_CLONE,
    };
    typedef int GetChildrenFlags;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    virtual void setInternalStateUser(const hkbContext &, const hkReferencedObject &, hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> &);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
protected:
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbNode(hkFinishLoadedObjectFlag);
protected:
    hkbNode(const hkbNode &);
public:
    hkbNode(hkbNodeType);
    void getActiveVariables(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    bool canBeTemplate() const;
    bool canBeClone() const;
    hkbNodeType getType() const;
    bool isGenerator() const;
    bool isModifier() const;
    bool isTransitionEffect() const;
    hkbNodeInfo & accessNodeInfo();
    hkbNodeInfo & createAndAccessNodeInfo();
    const hkbNodeInfo & getNodeInfo() const;
    bool hasNodeInfo() const;
    void discardNodeInfo();
protected:
    static void insertSymbolId(int, hkPointerMap<int, bool, hkContainerHeapAllocator> &);
public:
    hkbNode::CloneState getCloneState() const;
    void setCloneState(hkbNode::CloneState);
    static const hkInternalClassMember Members[0];
    unsigned __int64 m_userData;  // 0x30
    hkStringPtr m_name;  // 0x38
    unsigned short m_id;  // 0x40
protected:
    hkEnum<hkbNode::CloneState, signed char> m_cloneState;  // 0x42
    hkEnum<hkbNodeType, unsigned char> m_type;  // 0x43
    hkbNodeInfo * m_nodeInfo;  // 0x48
};
