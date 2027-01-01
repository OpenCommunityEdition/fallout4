#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1410d9b20
// CombatBehaviorTreeActionEquipmentSelector::Initialize   combatbehavioractiontree.cpp:68
namespace f4m_1410d9b30 {
// CombatBehaviorTreeActionEquipmentSelector, virtual function slot 0: builds the equipment selection behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_op_assign(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class CombatInventoryItem {
public:
    enum TYPE {
        kTypeNone = 0,
        kTypeMelee = 1,
        kTypeRanged = 2,
        kTypeShield = 3,
        kTypeMagic = 4,
        kTypeStaff = 6,
        kTypePotion = 7,
        kTypeScroll = 8
    };
};
enum COMBAT_WEAPON_TYPE {
    kWeaponBow = 1,
    kWeaponGun = 2,
    kWeaponGrenade = 3,
    kWeaponThrown = 4
};
template <class T> class NiPointer;

class CombatBehaviorEquipContext {
public:
    bool CombatBehaviorEquipContext_EquipItem();
    bool CombatBehaviorEquipContext_CheckEquipmentChanged();
    bool CombatBehaviorEquipContext_CanEquipItem() const;
    CombatInventoryItem::TYPE CombatBehaviorEquipContext_GetEquipmentType() const;
    const NiPointer<CombatInventoryItem>& CombatBehaviorEquipContext_QEquippedItem() const;
};
COMBAT_WEAPON_TYPE GetWeaponType(const CombatInventoryItem* item);

// Names of two linked trees (short texts the checker cannot bind by content).
extern "C" const char DAT_142c6be74[];
extern "C" const char DAT_142c53014[];

class CombatBehaviorTreeNode_FUN_1410cb900;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_FUN_1410cb900* parent, CombatBehaviorTreeNode_FUN_1410cb900* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_FUN_1410cb900 {
public:
    CombatBehaviorTreeNode_FUN_1410cb900() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_FUN_1410cb900* parent;
    CombatBehaviorTreeNode_FUN_1410cb900** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_FUN_1410cb900 TreeNode;

class CombatBehaviorTree {};

class CombatBehaviorPause;
class CombatBehaviorSequence;
class CombatBehaviorEquipObject;
class CombatBehaviorEquipSpell;
class CombatBehaviorEquipRangedWeapon;
class CombatBehaviorRepeat;
class CombatBehaviorDynamicConditionalNode;
class ValueChildSelector;
template <class S> class CombatBehaviorChildSelector;
struct OpNot;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E, class O>
class CombatBehaviorUnaryExpression : public E {
public:
    CombatBehaviorUnaryExpression(const E& e) : E(e) {}
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class E>
class CombatBehaviorTreeNodeEvaluateFunction : public TreeNode {
public:
    CombatBehaviorTreeNodeEvaluateFunction(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_FUN_1410c95a0 {
public:
    TreeBuilder_FUN_1410c95a0(const char* name, TreeNode* node) throw();
    ~TreeBuilder_FUN_1410c95a0() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_FUN_1410c95a0& CombatBehaviorTree_TreeBuilder_op_convert(const TreeBuilder_FUN_1410c95a0& sibling) throw();
    TreeBuilder_FUN_1410c95a0& CombatBehaviorTree_TreeBuilder_op_at(const TreeBuilder_FUN_1410c95a0& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_FUN_1410c95a0 TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();

// Makes a node that links to the tree with the given name.
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class E>
inline TreeNode* CreateEvaluate(const E& e) {
    return new CombatBehaviorTreeNodeEvaluateFunction<E>(e);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_op_assign(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_op_assign(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()> ContextFunc;
typedef CombatBehaviorExpression<ContextFunc> ContextTest;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> ContextConstFunc;
typedef CombatBehaviorExpression<ContextConstFunc> ContextConstTest;
typedef CombatBehaviorUnaryExpression<ContextFunc, OpNot> ContextNotFunc;
typedef CombatBehaviorExpression<ContextNotFunc> ContextNot;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> ItemTypeFunc;
typedef CombatBehaviorExpression<ItemTypeFunc> ItemType;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> ItemFunc;
typedef CombatBehaviorExpression<ItemFunc> Item;
typedef CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), Item> WeaponTypeFunc;
typedef CombatBehaviorExpression<WeaponTypeFunc> WeaponType;
typedef CombatBehaviorChildSelector<ValueChildSelector> ValueSelector;
typedef CombatInventoryItem::TYPE ItemKind;

inline Item ContextItem(const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*func)() const) {
    return ItemFunc(func);
}

template <class F, class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > ItemValue(F func, const A& arg) {
    return CombatBehaviorFunc1<F, A>(func, arg);
}

void CombatBehaviorTreeActionEquipmentSelector_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_op_at(
            CreateValueNode<CombatBehaviorDynamicConditionalNode, unsigned int, ContextNot>("!Action Equipment Dynamic Conditional Node", ContextNotFunc(ContextFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_CheckEquipmentChanged)), CreateObject<CombatBehaviorDynamicConditionalNode>()).CombatBehaviorTree_TreeBuilder_op_at(
                TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_op_at(
                    CreateConditional<CombatBehaviorSequence, ContextConstTest>("Check Equip", ContextConstFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_CanEquipItem), false, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                        CreateValueNode<ValueSelector, unsigned int, ItemType>("Action Equipment Selector", ItemTypeFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_GetEquipmentType), CreateObject<ValueSelector>()).CombatBehaviorTree_TreeBuilder_op_at(
                            CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Melee Sequence", CombatInventoryItem::kTypeMelee, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                TreeBuilder("Equip Weapon", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                    TreeBuilder("Melee Link", CombatBehaviorTree_CreateLink("Melee"))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Ranged Sequence", CombatInventoryItem::kTypeRanged, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Ranged Weapon", CreateObject<CombatBehaviorEquipRangedWeapon>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                        CreateValueNode<ValueSelector, unsigned int, WeaponType>("Ranged Weapon Selector", ItemValue(GetWeaponType, ContextItem(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_QEquippedItem)), CreateObject<ValueSelector>()).CombatBehaviorTree_TreeBuilder_op_at(
                                            CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Gun Link", kWeaponGun, CombatBehaviorTree_CreateLink(DAT_142c53014)).CombatBehaviorTree_TreeBuilder_op_convert(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Grenade Link", kWeaponGrenade, CombatBehaviorTree_CreateLink("Grenade"))).CombatBehaviorTree_TreeBuilder_op_convert(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Thrown Link", kWeaponThrown, CombatBehaviorTree_CreateLink("Throw"))).CombatBehaviorTree_TreeBuilder_op_convert(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Bow Link", kWeaponBow, CombatBehaviorTree_CreateLink(DAT_142c6be74)))))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Shield Sequence", CombatInventoryItem::kTypeShield, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Shield", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Block Link", CombatBehaviorTree_CreateLink("Block")))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Magic Sequence", CombatInventoryItem::kTypeMagic, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Magic", CreateObject<CombatBehaviorEquipSpell>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Magic Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Potion Sequence", CombatInventoryItem::kTypePotion, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Potion", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_EquipItem))).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Potion Link", CombatBehaviorTree_CreateLink("UsePotion")))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Staff Sequence", CombatInventoryItem::kTypeStaff, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Staff", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Staff Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Scroll Sequence", CombatInventoryItem::kTypeScroll, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Scroll", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Scroll Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_op_convert(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Empty Sequence", CombatInventoryItem::kTypeNone, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_op_at(
                                    TreeBuilder("Equip Empty", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_EquipItem))).CombatBehaviorTree_TreeBuilder_op_convert(
                                        TreeBuilder("Equip Pause", CreateObject<CombatBehaviorPause>())))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace f4m_1410d9b30

// @f4 0x1410dbf20
// CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext,bool (__cdecl CombatBehaviorEquipContext::*)(void)const> > >   combatbehaviortree.inl:26
namespace f4m_1410dbf30 {
// CombatBehaviorTree_AddConditionalSequenceNode: creates a node with CombatBehaviorTree_CreateConditionalNode, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_op_assign(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_142d0ca68[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode(Result* result, const char* name, Creator* creator, Context* context)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode(creator, 0);
    char text[0x104];
    FormatTextBuffer(text, sizeof(text), DAT_142d0ca68, name);
    node->name.BSFixedString_op_assign(BSFixedString(text));
    CombatBehaviorTreeNode_AddChild(node, context);
    CombatBehaviorTree_AddNode(result, name, context);
    return result;
}
}   // namespace f4m_1410dbf30

// @f4 0x1410dc070
// CombatBehaviorTree::AddValueNodeT<unsigned int,CombatBehaviorExpression<CombatBehaviorFunc1<enum COMBAT_WEAPON_TYPE (__cdecl*)(CombatInventoryItem const *),CombatBehaviorExpression<CombatBehaviorMembe   combatbehaviortree.inl:86
namespace f4m_1410dc080 {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeData
{
    void* first;
    void* second;
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d67da8;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_op_assign(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT(void* result, const char* name, const NodeData* data, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    NodeBase* memory = static_cast<NodeBase*>(DAT_1438cc980.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = owner;
        memory->vtable = &DAT_142d67da8;
        memory->data = *data;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_op_assign(owner->registry, BSFixedString(name));
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, label, node);
    return result;
}
}   // namespace f4m_1410dc080

// @f4 0x1410dc350
// CombatBehaviorTree::AddValueNodeT<unsigned int,enum COMBAT_WEAPON_TYPE>   combatbehaviortree.inl:86
namespace f4m_1410dc360 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& BSFixedString_op_assign(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@6B@
// at DAT_142d67e08, the vtable installed here).
extern const void* const DAT_142d67e08;

// The combat weapon type (its enumerators are not used here).
enum COMBAT_WEAPON_TYPE
{
};

// The value expression: a constant combat weapon type.
typedef COMBAT_WEAPON_TYPE WeaponTypeConstantExpression;

struct CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct WeaponTypeConstantValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	WeaponTypeConstantExpression m_expression;     // 30

	WeaponTypeConstantValueNode(CombatBehaviorTreeNode* a_child, const WeaponTypeConstantExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &DAT_142d67e08;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_2(const char* a_name, const WeaponTypeConstantExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	WeaponTypeConstantValueNode* node = new (DAT_1438cc980.Allocate(sizeof(WeaponTypeConstantValueNode), 0, false)) WeaponTypeConstantValueNode(a_child, *a_expression);

	a_child->m_name.BSFixedString_op_assign(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return CombatBehaviorTree_AddNode(buffer, node);
}
}   // namespace f4m_1410dc360

// @f4 0x1410dc580
// CombatBehaviorStack::Allocate<CombatBehaviorDynamicConditionalNode>   combatbehaviorstack.inl:74
namespace f4m_1410dc590 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A node that checks its condition again while it runs.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorDynamicConditionalNode(float interval = 0.0f) { CombatBehaviorDynamicConditionalNode_ctor(interval); }

    // CombatBehaviorDynamicConditionalNode::CombatBehaviorDynamicConditionalNode(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorDynamicConditionalNode* CombatBehaviorDynamicConditionalNode_ctor(float interval);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorDynamicConditionalNode on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicConditionalNode>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDynamicConditionalNode) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDynamicConditionalNode();
    return object;
}
}   // namespace f4m_1410dc590

// @f4 0x1410de920
// CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext,CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread,unsigned int (__cdecl CombatBehaviorThread::*)(void)const> > >::E   combatbehaviortreenode.inl:379
namespace f4m_1410de930 {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> void* Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        uint32_t uiOld = uiSize;
        uiSize = uiNewSize;
        return pDataBuffer + uiOld;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* p = (T*)(pDataBuffer + uiSize);
        uiSize = uiNewSize;
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    CombatBehaviorStack::ObjectPtr ContextPtr; // +0x128
    const void* pCurrentNode;
    const void* pPreviousNode;
    uint32_t eStatus; // +0x148
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct SingletonArray_1410dfad0
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();

class CombatBehaviorEquipContext
{
public:
    CombatBehaviorEquipContext(uint32_t auiArg);

    static uint32_t GetStackSize() { return ((GetSingletonArray_1410dfad0()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorEquipContext); }

    uint8_t pad00[0x18];
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread; return (pThread->*pFunc)();
    }

    F pFunc;
};

template <class F>
class CombatBehaviorExpression
{
public:
    template <class R> operator R() const { return kFunc; }

    F kFunc;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Enter(CombatBehaviorThread* apThread) const;

    uint8_t pad08[0x20];
};

template <class T, class A>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    A kArg;
};

template <class T, class A>
void CombatBehaviorTreeCreateContextNode1<T, A>::Enter(CombatBehaviorThread* apThread) const
{
    new (apThread->Stack.Allocate<T>()) T((uint32_t)kArg);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorStack::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

// src: PC_PDB_2019 0x1410de930
template class CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, uint32_t (CombatBehaviorThread::*)() const> > >;
}   // namespace f4m_1410de930

// @f4 0x1410dea00
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Enter   combatbehaviortreenode.inl:260
namespace f4m_1410dea10 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
class CombatBehaviorContextBase;
// src: RTTI (class key)
class CombatBehaviorEquipContext;

// src: modding community (Buffout 4 PDB)
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase;

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase> ContextBlackboard;

// A singleton made on first use.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSingletonImplicit {
public:
    static T* QInstance();
};

// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorEquipContext...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance(); }
};

// The blackboard part of a context.  src: modding community (Buffout 4 PDB)
template <class Blackboard>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard() { CombatStaticBlackboard_ctor(); }

    // CombatStaticBlackboard<...EquipContext...>::CombatStaticBlackboard(void)  // src: modding community (Buffout 4 PDB)
    CombatStaticBlackboard* CombatStaticBlackboard_ctor();
};

// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI (name); layout src: reasoned (24 bytes)
class CombatBehaviorEquipContext : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorEquipContext() : item(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint64_t unset;  // src: reasoned (not set by the constructor)
    void* item;  // src: reasoned (cleared by the constructor)
    uint64_t unset10;  // src: reasoned
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorEquipContext) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorEquipContext();
    EnterContext(thread, object);
}
}   // namespace f4m_1410dea10

// @f4 0x1410df820
// CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::LoadGame   combatbehaviortreenode.inl:367
namespace f4m_1410df830 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual uint8_t GetVersion();
    void LoadDataEndian(void* apDst, uint32_t auiSize, uint32_t auiElemSize);
    bool LoadFormID(uint32_t& aruiFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatBehaviorTreeNode;

class CombatBehaviorContextBase {};

template <class DerivedT, class BaseT>
class CombatBehaviorStaticBlackboardBase {};

template <class T>
class CombatStaticBlackboardMemberArray {
public:
    uint64_t aBase[3];
    uint32_t uiDataSize;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T>
class CombatStaticBlackboard {
public:
    CombatStaticBlackboard();
    void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;
class CombatObjectSharedSaveLoadManager;

class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray_1410dfad0 { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();
class CombatBehaviorEquipContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase> > {
public:
    uint64_t u00;
    uint64_t u08;
    uint32_t u10;
    __forceinline CombatBehaviorEquipContext() : u08(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void CheckBuffer(uint32_t auiNewSize);
};

class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410df830
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray_1410dfad0()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x15) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorEquipContext();
    reinterpret_cast<CombatBehaviorEquipContext*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace f4m_1410df830
