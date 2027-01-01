#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1407f1160
// BGSStoryManagerBranchNode::AddChild   bgsstorymanagerbranchnode.cpp:25
namespace f4m_1407f1170 {
struct T1170Node;

// A list of child nodes.
struct T1170Children {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// A node of the tree: its id at +0x14, its kind at +0x1A, its parent at +0x28, the previous sibling at +0x30 and
// its children at +0x48.
struct T1170Node {
    char unk00[0x14];                  // 00
    uint32_t id;                       // 14
    char unk18[0x02];                  // 18
    uint8_t kind;                      // 1A
    char unk1B[0x0D];                  // 1B
    T1170Node* parent;                 // 28
    T1170Node* previous;               // 30
    char unk38[0x10];                  // 38
    T1170Children children;            // 48
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);  // makes room for an item at an index

// The index of a child in the list, or -1.
__forceinline uint32_t T1170IndexOf(T1170Children* list, T1170Node* child)
{
    uint32_t found = 0xFFFFFFFF;
    const uint32_t size = list->base.size;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
        if (static_cast<T1170Node**>(list->allocator.data)[i] == child) {
            found = i;
        }
    }
    return found;
}

// src: reasoned name (adds a child to a tree node; the real name is not known yet).
// Puts the child at the index (or at the end for -1) unless it is the node itself; when linking, also sets its
// previous sibling, makes it the next one's previous sibling and sets its parent.
void BGSStoryManagerBranchNode_AddChild(T1170Node* parent, T1170Node* child, int32_t index, bool link)
{
    if (parent->kind == child->kind && parent->id == child->id) {
        return;
    }
    T1170Children* list = &parent->children;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    if (index == -1) {
        const uint32_t slot = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(T1170Node*));
        if (slot != 0xFFFFFFFF) {
            new (&static_cast<T1170Node**>(list->allocator.data)[slot]) T1170Node*(child);
        }
    } else if (BSTArrayBase_InsertUninitialized(&list->base, &functor, list->allocator.data, list->allocator.capacity, index,
                             sizeof(T1170Node*))) {
        new (&static_cast<T1170Node**>(list->allocator.data)[static_cast<uint32_t>(index)]) T1170Node*(child);
    }
    if (link) {
        const uint32_t position = index > -1 ? index : T1170IndexOf(list, child);
        child->previous = position ? static_cast<T1170Node**>(list->allocator.data)[position - 1] : NULL;
        if (static_cast<int32_t>(position) < static_cast<int32_t>(parent->children.base.size - 1)) {
            static_cast<T1170Node**>(list->allocator.data)[position + 1]->previous = child;
        }
        child->parent = parent;
    }
}
}   // namespace f4m_1407f1170

// @f4 0x1407f1290
// BGSStoryManagerBranchNode::RemoveChild   bgsstorymanagerbranchnode.cpp:47
namespace f4m_1407f12a0 {
// BSTArray<T, BSTArrayHeapAllocator>, reduced to what RemoveChild needs.  src: RTTI (class names), modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t iIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && iIndex == (uint32_t)-1; ++i)
        {
            if (((T*)this->data)[i] == item)
                iIndex = i;
        }
        return iIndex;
    }
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

    void RemoveAt(uint32_t index)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSStoryManagerBranchNode;

// src: PC_PDB_2019 (BGSStoryManagerNodeBase, reduced)
class BGSStoryManagerNodeBase
{
public:
    char treeFormData[0x28];                     // 00 BGSStoryManagerTreeForm
    BGSStoryManagerBranchNode* pParent;          // 28
    BGSStoryManagerNodeBase* pPrevSibling;       // 30
    uint32_t iMaxQuests;                         // 38
    uint32_t iFlags;                             // 3c
    void* Conditions;                            // 40 TESCondition
};

// src: PC_PDB_2019 (BGSStoryManagerBranchNode)
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    bool RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers);

    BSTArray<BGSStoryManagerNodeBase*> Children;   // 48
};

// src: PC_PDB_2019 0x1407f12a0
bool BGSStoryManagerBranchNode::RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers)
{
    int iIndex = Children.GetItemIndex(apChild);

    if (iIndex == -1)
        return false;

    if (abUpdatePointers && iIndex < (int)(Children.GetSize() - 1))
    {
        BGSStoryManagerNodeBase* pNext = Children[iIndex + 1];
        if (iIndex == 0)
            pNext->pPrevSibling = 0;
        else
            pNext->pPrevSibling = Children[iIndex - 1];
    }

    Children.RemoveAt(iIndex);
    apChild->pParent = 0;
    return true;
}
}   // namespace f4m_1407f12a0

// @f4 0x1407f1390
// BGSStoryManagerBranchNode::ClearData   bgsstorymanagerbranchnode.cpp:82
namespace f4m_1407f13a0 {
void BGSStoryManagerNodeBase_ClearData();

void BGSStoryManagerBranchNode_ClearData(void)
{
    BGSStoryManagerNodeBase_ClearData();
    return;
}
}   // namespace f4m_1407f13a0

// @f4 0x1407f13a0
// BGSStoryManagerBranchNode::InitItemImpl   bgsstorymanagerbranchnode.cpp:144
namespace f4m_1407f13b0 {
void TESForm_SetInitialized(void*, unsigned char);
void BGSStoryManagerNodeBase_InitItemImpl(void*);

void BGSStoryManagerBranchNode_InitItemImpl(void* apArg1)
{
    BGSStoryManagerNodeBase_InitItemImpl(apArg1);
    TESForm_SetInitialized(apArg1, 1);
}
}   // namespace f4m_1407f13b0

// @f4 0x1407f13d0
// BGSStoryManagerBranchNode::AcceptVisitor   bgsstorymanagerbranchnode.cpp:138
namespace f4m_1407f13e0 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08(void *value);
};

void BGSStoryManagerBranchNode_AcceptVisitor(void *value, VirtualObject *object) {
  object->Unknown08(value);
}
}   // namespace f4m_1407f13e0

// @f4 0x1407f13f0
// BGSStoryManagerBranchNode::GetQuestsStarted   bgsstorymanagerbranchnode.cpp:152
namespace f4m_1407f1400 {
struct Cls_1407f1400 {
    uint8_t unk00[0x48];
    void** items;
    uint8_t unk50[0x8];
    uint32_t count;
};

extern "C" uint32_t BGSStoryManagerBranchNode_GetQuestsStarted(Cls_1407f1400* self)
{
    uint32_t total = 0;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* obj = self->items[i];
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef uint32_t (__fastcall *Fn)(void*);
            total += reinterpret_cast<Fn>(vtbl[0x270 / 8])(obj);
            ++i;
        } while (i < self->count);
    }
    return total;
}
}   // namespace f4m_1407f1400

// @f4 0x142a6b1e0
// `anonymous namespace'::`dynamic initializer for 'sBranchNodeFactory''   bgsstorymanagerbranchnode.cpp:19
namespace f4m_142a6b1f0 {
extern unsigned char sBranchNodeFactory_f[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_f(void (*)());
void destroy_sBranchNodeFactory();

void init_sBranchNodeFactory()
{
    IFormFactory_RegisterFormFactory(0x74, sBranchNodeFactory_f);
    atexit_f(destroy_sBranchNodeFactory);
}
}   // namespace f4m_142a6b1f0
