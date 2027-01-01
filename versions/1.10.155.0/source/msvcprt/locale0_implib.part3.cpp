#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1429367d4
// std::_Fac_node::_Fac_node   locale0.cpp:21
namespace f4m_1429367e4 {
class StubPair {
public:
    StubPair* std_Fac_node_ctor(void* apFirst, void* apSecond);
    void* pFirst;
    void* pSecond;
};

StubPair* StubPair::std_Fac_node_ctor(void* apFirst, void* apSecond)
{
    pFirst = apFirst;
    pSecond = apSecond;
    return this;
}
}   // namespace f4m_1429367e4

// @f4 0x1429367e0
// std::_Fac_node::~_Fac_node   locale0.cpp:25
namespace f4m_1429367f0 {
struct Tag {};

struct Resource
{
    virtual void Release(int flags);
    virtual void Reserved1();
    virtual Resource* GetOwned();
};

struct Holder
{
    uint8_t pad0[0x8];
    Resource* inner;
};

void std_Fac_node_dtor(Holder* apHolder, Tag)
{
    Resource* owned = apHolder->inner->GetOwned();
    if (owned != nullptr)
    {
        owned->Release(1);
    }
}
}   // namespace f4m_1429367f0

// @f4 0x142936854
// std::_Fac_node::`scalar deleting destructor'
namespace f4m_142936864 {
class Object_142936864 {
public:
    virtual ~Object_142936864();
};
class Owner_142936864 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual Object_142936864* Detach();  // slot 2
};
struct Node_142936864 {
    void* next;               // 00
    Owner_142936864* owner;   // 08
};
void op_delete(void* memory);

// Destroys the node: its owner gives up its object (slot 2), which is deleted; frees the node when flags bit 0 is set.
Node_142936864* std_Fac_node_scalar_deleting_destructor(Node_142936864* node, uint32_t flags)
{
    Object_142936864* object = node->owner->Detach();
    if (object) {
        delete object;
    }
    if (flags & 1) {
        op_delete(node);
    }
    return node;
}
}   // namespace f4m_142936864

// @f4 0x14293689c
// std::_Facet_Register   locale0.cpp:55
namespace f4m_1429368ac {
struct Node_1429368ac {
    Node_1429368ac* next;  // 00
    void* value;           // 08
};
extern Node_1429368ac* Fac_head;
void* op_new(size_t size);

// Pushes value onto the list at 0x1467347a8 (the head becomes null when the allocation fails).
void std_Facet_Register(void* value)
{
    Node_1429368ac* node = static_cast<Node_1429368ac*>(op_new(0x10));
    if (node) {
        node->next = Fac_head;
        node->value = value;
    }
    Fac_head = node;
}
}   // namespace f4m_1429368ac

// @f4 0x142b511ac
// std::`dynamic initializer for '_Fac_tidy_reg''   locale0.cpp:48
namespace f4m_142b511bc {
void std_destroy_Fac_tidy_reg();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void std_init_Fac_tidy_reg()
{
    atexit_f(std_destroy_Fac_tidy_reg);
}
}   // namespace f4m_142b511bc
