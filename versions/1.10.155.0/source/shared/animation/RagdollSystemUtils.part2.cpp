#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140821060
// RagdollSystemUtils::HasRagdollFunctor::operator()   ragdollsystemutils.cpp:17
namespace f4m_140821070 {
// src: reasoned name. An object tested through virtual slot 1.
class SlotOneTested {
public:
    virtual void Unk00();
    virtual bool Test();  // 01 (reasoned name)
};

// src: reasoned name. A visitor remembering whether an object passed.
struct FirstPassedVisitor {
    bool found;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether an object passes the test; asks for the
// next one until one has.
uint32_t RagdollSystemUtils_HasRagdollFunctor_op_call(FirstPassedVisitor* visitor, SlotOneTested** object)
{
    if (*object) {
        visitor->found = visitor->found || (*object)->Test();
    }
    return visitor->found == false;
}
}   // namespace f4m_140821070

// @f4 0x1408210b0
// RagdollSystemUtils::RemoveRagdollFromWorldFunctor::operator()   ragdollsystemutils.cpp:26
namespace f4m_1408210c0 {
struct Object_1408210c0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool Check();
};

struct Visitor_1408210c0
{
    bool found;

    int RagdollSystemUtils_RemoveRagdollFromWorldFunctor_op_call(Object_1408210c0** entry);
};

int Visitor_1408210c0::RagdollSystemUtils_RemoveRagdollFromWorldFunctor_op_call(Object_1408210c0** entry)
{
    Object_1408210c0* object = *entry;
    if (object)
        found = found || object->Check();
    return 1;
}
}   // namespace f4m_1408210c0

// @f4 0x140821100
// RagdollSystemUtils::AddRagdollToWorldFunctor::operator()   ragdollsystemutils.cpp:35
namespace f4m_140821110 {
// src: reasoned name. An object tested through virtual slot 3.
class SlotThreeTested {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool Test();  // 03 (reasoned name)
};

// src: reasoned name. A visitor remembering whether any object passed.
struct AnyPassedVisitor {
    bool any;  // 00
};

// src: reasoned name (one instance of a visitor template). Remembers whether any object passes the test; always
// asks for the next one.
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_op_call(AnyPassedVisitor* visitor, SlotThreeTested** object)
{
    if (*object) {
        visitor->any = visitor->any || (*object)->Test();
    }
    return 1;
}
}   // namespace f4m_140821110

// @f4 0x140821150
// RagdollSystemUtils::SetPhysicsWorldFunctor::operator()   ragdollsystemutils.cpp:44
namespace f4m_140821160 {
// src: reasoned name. The items visited (virtual slot 5).
class VisitedSlot5_140821160 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Visit(void* argument);  // 05 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821160 {
    void* argument;  // 00
    bool visited;  // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetPhysicsWorldFunctor_op_call(VisitFunctor_140821160* functor, VisitedSlot5_140821160* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821160

// @f4 0x140821180
// RagdollSystemUtils::ResetRagdollFunctor::operator()   ragdollsystemutils.cpp:56
namespace f4m_140821190 {
// src: reasoned name. An item whose virtual slot 6 is run by the visitor.
class FlaggedVisitItem {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Run();  // 06 (reasoned name)
};

// src: reasoned name. A visitor that runs each item and records that it saw one.
struct FlaggedRunVisitor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a visitor template). Runs the item when there is one, marks the visitor as
// having seen an item, and asks for the next.
uint32_t RagdollSystemUtils_ResetRagdollFunctor_op_call(FlaggedRunVisitor* visitor, FlaggedVisitItem** item)
{
    if (*item) {
        (*item)->Run();
        visitor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821190

// @f4 0x1408211b0
// RagdollSystemUtils::InitRagdollFunctor::operator()   ragdollsystemutils.cpp:68
namespace f4m_1408211c0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 7.
class VisitedObjectSlot7 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Visit();  // 07 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_InitRagdollFunctor_op_call(VisitAnyFunctor* functor, VisitedObjectSlot7** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408211c0

// @f4 0x1408211e0
// RagdollSystemUtils::UpdateRagdollConstraints::operator()   ragdollsystemutils.cpp:80
namespace f4m_1408211f0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 8.
class VisitedObjectSlot8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Visit();  // 08 (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraints_op_call(VisitAnyFunctor* functor, VisitedObjectSlot8** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408211f0

// @f4 0x140821210
// RagdollSystemUtils::SetRagdollGraphSyncFunctor::operator()   ragdollsystemutils.cpp:104
namespace f4m_140821220 {
// src: reasoned name. An object whose virtual at slot 0xc (+0x60) takes a mode byte.
class ModeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void SetMode(uint8_t mode);  // slot 0xc
};

// src: reasoned name. A visitor that applies its mode to each object and remembers that it did.
struct ApplyModeVisitor {
    uint32_t RagdollSystemUtils_SetRagdollGraphSyncFunctor_op_call(ModeTarget* const& target);

    bool applied;  // 00
    uint8_t mode;  // 01
};

// Applies the mode to a non-null object, notes it, and asks for the next one.
uint32_t ApplyModeVisitor::RagdollSystemUtils_SetRagdollGraphSyncFunctor_op_call(ModeTarget* const& target)
{
    ModeTarget* object = target;
    if (object) {
        object->SetMode(mode);
        applied = true;
    }
    return 1;
}
}   // namespace f4m_140821220

// @f4 0x140821240
// RagdollSystemUtils::ChangeMotionOnAttachments::operator()   ragdollsystemutils.cpp:92
namespace f4m_140821250 {
// src: reasoned name. The items visited (virtual slot 9).
class VisitedSlot9_140821250 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Visit(uint32_t argument);  // 09 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821250 {
    uint32_t argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_ChangeMotionOnAttachments_op_call(VisitFunctor_140821250* functor, VisitedSlot9_140821250* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821250

// @f4 0x140821270
// RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor::operator()   ragdollsystemutils.cpp:152
namespace f4m_140821280 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 10.
class VisitedObjectSlot10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Visit();  // 0A (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RemoveAttachmentsFromWorldFunctor_op_call(VisitAnyFunctor* functor, VisitedObjectSlot10** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821280
