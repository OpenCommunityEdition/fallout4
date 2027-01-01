#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>
#include <string.h>
#include "BSPathingLocation.h"
#include "BSSpinLock.h"

// @f4 0x140854df0
// CombatBehaviorTree::AddValueNodeT<unsigned int,int>   combatbehaviortree.inl:86
namespace f4m_140854e00 {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor(BSFixedString* a_other);
	BSFixedString& BSFixedString_op_assign(BSFixedString&& a_other);

	const char* m_data;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IH@@6B@
// at DAT_142d0bf28, the vtable installed here).
extern const void* const DAT_142d0bf28;

// The value expression: a constant int.
typedef int ConstantIntExpression;

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	void* unk10;                  // 10
	void* unk18;                  // 18
	void* unk20;                  // 20
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// The value node built here: the base node, the child it decides for and its expression. The constructor runs the
// base part's constructor (CombatBehaviorTreeNode_ctor) first.
struct ConstantIntValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	ConstantIntExpression m_expression;     // 30

	ConstantIntValueNode(CombatBehaviorTreeNode* a_child, const ConstantIntExpression& a_expression)
	{
		CombatBehaviorTreeNode_ctor(this);
		m_child = a_child;
		m_vtable = &DAT_142d0bf28;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT(const char* a_name, const ConstantIntExpression* a_expression, CombatBehaviorTreeNode* a_child)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ConstantIntValueNode* node = new (DAT_1438cc980.Allocate(sizeof(ConstantIntValueNode), 0, false)) ConstantIntValueNode(a_child, *a_expression);

	a_child->m_name.BSFixedString_op_assign(BSFixedString(a_name));
	char buffer[260];
	FormatTextBuffer(buffer, 260, "ValueNode - %s", a_name);
	return CombatBehaviorTree_AddNode(buffer, node);
}
}   // namespace f4m_140854e00

// @f4 0x1408559b0
// CombatBehaviorStack::Allocate<CombatBehaviorIdle>   combatbehaviorstack.inl:74
namespace f4m_1408559c0 {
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

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { CombatBehaviorIdle_ctor(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* CombatBehaviorIdle_ctor(float duration);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle();
    return object;
}
}   // namespace f4m_1408559c0

// @f4 0x140855a10
// CombatBehaviorStack::Allocate<CombatBehaviorIdle,float>   combatbehaviorstack.inl:86
namespace f4m_140855a20 {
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

    template <class T, class A1>
    ObjectPtr Allocate(A1& a1);

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { CombatBehaviorIdle_ctor(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* CombatBehaviorIdle_ctor(float duration);

    uint8_t data[8];
};

// Makes room for a CombatBehaviorIdle on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIdle, float>(float& a1)
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorIdle) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorIdle(a1);
    return object;
}
}   // namespace f4m_140855a20

// @f4 0x14085b260
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BSTTuple<unsigned char,bool>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_14085b270 {
typedef uint32_t ScatterKey_14085b270;

struct ScatterVal_14085b270 {
    uint8_t a;
    bool b;

    __forceinline ScatterVal_14085b270(const ScatterVal_14085b270& o) : a(o.a), b(o.b) {}
    __forceinline ScatterVal_14085b270& operator=(const ScatterVal_14085b270& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
        }
        return *this;
    }
};

struct ScatterEntry_14085b270 {
    ScatterKey_14085b270 key;
    ScatterVal_14085b270 val;
    ScatterEntry_14085b270* next;
    ScatterEntry_14085b270(const ScatterKey_14085b270& k, const ScatterVal_14085b270& v, ScatterEntry_14085b270* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_14085b270* BSTScatterTableKernel_GetNewEntry(void* table, ScatterEntry_14085b270* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, ScatterKey_14085b270 key, uint32_t seed);
}

struct ScatterTable_14085b270 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_14085b270* sentinel;

    bool SetAt(ScatterEntry_14085b270* entries, uint32_t hash, const ScatterKey_14085b270& key, const ScatterVal_14085b270& val, void* functor);
};

// src: PC_PDB_2019 0x14085b270
bool ScatterTable_14085b270::SetAt(ScatterEntry_14085b270* entries, uint32_t hash, const ScatterKey_14085b270& key, const ScatterVal_14085b270& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_14085b270* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry_14085b270(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_14085b270* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_14085b270* spare = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
                    ScatterEntry_14085b270* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_14085b270(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_14085b270* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_14085b270), slot, sizeof(ScatterEntry_14085b270));
                        prev->next = spare;
                        new (slot) ScatterEntry_14085b270(key, val, sentinel);
                    }
                    inserted = true;
                } else {
                    inserted = false;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14085b270

// @f4 0x140871530
// CombatBehaviorTreeValueNode<unsigned int>::GetClassType   combatbehaviortreenode.inl:244
namespace f4m_140871540 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString DAT_145a5c7b8;
extern unsigned int DAT_145a5c7c0;
void GetClassType_2_destroy_type();
extern "C" int atexit(void (*apFunc)());

extern type_info DAT_14374dd48;
extern __type_info_node type_info_root_node;

// src: PC_PDB_2019 0x140871540
template <>
const BSFixedString& CombatBehaviorTreeValueNode<unsigned int>::GetClassType()
{
    BSFixedString& type = DAT_145a5c7b8;
    if (!(DAT_145a5c7c0 & 1)) {
        DAT_145a5c7c0 |= 1;
        new (&type) BSFixedString;
        atexit(GetClassType_2_destroy_type);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), DAT_14374dd48._name_internal_method(&type_info_root_node));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace f4m_140871540

// @f4 0x140871630
// CombatBehaviorTreeValueNode<float>::GetClassType   combatbehaviortreenode.inl:244
namespace f4m_140871640 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;

private:
    const char* pData;
};

struct __type_info_node;

class type_info
{
public:
    __declspec(dllimport) const char* _name_internal_method(__type_info_node* apRoot) const;
};

template <class T>
class CombatBehaviorTreeValueNode
{
public:
    static const BSFixedString& GetClassType();
};

extern BSFixedString DAT_145a5c7c8;
extern unsigned int DAT_145a5c7d0;
void GetClassType_2_destroy_type_2();
extern "C" int atexit(void (*apFunc)());

extern type_info DAT_14374dd60;
extern __type_info_node type_info_root_node;

// src: PC_PDB_2019 0x140871640
template <>
const BSFixedString& CombatBehaviorTreeValueNode<float>::GetClassType()
{
    BSFixedString& type = DAT_145a5c7c8;
    if (!(DAT_145a5c7d0 & 1)) {
        DAT_145a5c7d0 |= 1;
        new (&type) BSFixedString;
        atexit(GetClassType_2_destroy_type_2);
    }

    const char* ptype = type.QString();
    if (!ptype || !*ptype) {
        char name[260] = "CombatBehaviorTreeValueNode - ";
        strcat_s(name, sizeof(name), DAT_14374dd60._name_internal_method(&type_info_root_node));
        type = BSFixedString(name);
    }
    return type;
}
}   // namespace f4m_140871640
