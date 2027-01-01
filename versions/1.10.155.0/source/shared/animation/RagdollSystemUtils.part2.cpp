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

// @f4 0x1408212a0
// RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor::operator()   ragdollsystemutils.cpp:164
namespace f4m_1408212b0 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 11.
class VisitedObjectSlot11 {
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
    virtual void Visit();  // 0B (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_RestoreOriginalMassInRagdollFunctor_op_call(VisitAnyFunctor* functor, VisitedObjectSlot11** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408212b0

// @f4 0x1408212d0
// RagdollSystemUtils::EaseInRagdollConstraints::operator()   ragdollsystemutils.cpp:116
namespace f4m_1408212e0 {
// src: reasoned name. The items visited (virtual slot 13).
class VisitedSlot13_1408212e0 {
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
    virtual void Unk0C();
    virtual void Visit(float argument);  // 0D (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_1408212e0 {
    float argument;  // 00
    bool visited;  // 04
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_EaseInRagdollConstraints_op_call(VisitFunctor_1408212e0* functor, VisitedSlot13_1408212e0* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_1408212e0

// @f4 0x140821300
// RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor::operator()   ragdollsystemutils.cpp:128
namespace f4m_140821310 {
// src: reasoned name. The items visited (virtual slot 14).
class VisitedSlot14_140821310 {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Visit(uint8_t argument);  // 0E (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821310 {
    bool visited;     // 00
    uint8_t argument; // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor_op_call(VisitFunctor_140821310* functor, VisitedSlot14_140821310* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821310

// @f4 0x140821330
// RagdollSystemUtils::UpdateRagdollConstraintStateFunctor::operator()   ragdollsystemutils.cpp:140
namespace f4m_140821340 {
// src: reasoned name. The objects the functor visits; it calls their virtual slot 15.
class VisitedObjectSlot15 {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Visit();  // 0F (reasoned name)
};

// src: reasoned name. A functor that remembers whether it visited anything.
struct VisitAnyFunctor {
    bool visited;  // 00
};

// src: reasoned name (one instance of a functor template). Visits the object when there is one and notes it;
// always asks to continue.
uint32_t RagdollSystemUtils_UpdateRagdollConstraintStateFunctor_op_call(VisitAnyFunctor* functor, VisitedObjectSlot15** object)
{
    if (*object) {
        (*object)->Visit();
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821340

// @f4 0x140821360
// RagdollSystemUtils::GetRagdollPoseAABBFunctor::operator()   ragdollsystemutils.cpp:176
namespace f4m_140821370 {
// src: reasoned name. The items visited (virtual slot 16).
class VisitedSlot16_140821370 {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Visit(void* argument);  // 10 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821370 {
    void* argument;  // 00
    bool visited;   // 08
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_GetRagdollPoseAABBFunctor_op_call(VisitFunctor_140821370* functor, VisitedSlot16_140821370* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821370

// @f4 0x1408213a0
// RagdollSystemUtils::GetRagdollPhysicsWorldFunctor::operator()   ragdollsystemutils.cpp:188
namespace f4m_1408213b0 {
class QueryVisitor;

// src: reasoned name. An object asked through its virtual at slot 0x11 (+0x88) to fill in the visitor's result.
class QueriedObject {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Fill(QueryVisitor* visitor, void** extra);  // slot 0x11
};

// src: reasoned name. A visitor that asks each object to fill in a result and stops once it has one.
class QueryVisitor {
public:
    bool RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_op_call(QueriedObject* const& object);

    void* result;  // 00
    void* extra;   // 08
    bool asked;    // 10
};

// Lets a non-null object fill in the result and the extra field, notes that it asked, and returns whether there is
// still no result.
bool QueryVisitor::RagdollSystemUtils_GetRagdollPhysicsWorldFunctor_op_call(QueriedObject* const& object)
{
    QueriedObject* target = object;
    if (target) {
        target->Fill(this, &extra);
        asked = true;
    }
    return result == 0;
}
}   // namespace f4m_1408213b0

// @f4 0x1408213e0
// RagdollSystemUtils::RagdollInstanceCreated::operator()   ragdollsystemutils.cpp:200
namespace f4m_1408213f0 {
class OfferedValue;

// src: reasoned name. An object whose virtual at slot 0x12 (+0x90) is offered the visitor's value.
class OfferTarget {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Offer(OfferedValue* value);  // slot 0x12
};

// src: reasoned name. A visitor that offers its value to each object and remembers that it did.
struct OfferVisitor {
    uint32_t RagdollSystemUtils_RagdollInstanceCreated_op_call(OfferTarget* const& target);

    OfferedValue* value;  // 00
    bool offered;         // 08
};

// Offers the value to a non-null object, notes it, and asks for the next one.
uint32_t OfferVisitor::RagdollSystemUtils_RagdollInstanceCreated_op_call(OfferTarget* const& target)
{
    OfferTarget* object = target;
    if (object) {
        object->Offer(value);
        offered = true;
    }
    return 1;
}
}   // namespace f4m_1408213f0

// @f4 0x140821420
// RagdollSystemUtils::SetRagdollInWorldCacheValue::operator()   ragdollsystemutils.cpp:214
namespace f4m_140821430 {
// src: reasoned name. The items visited (virtual slot 21).
class VisitedSlot21_140821430 {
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
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Visit(uint8_t argument);  // 15 (reasoned name)
};

// src: reasoned name. A functor holding the argument and whether it visited anything.
struct VisitFunctor_140821430 {
    uint8_t argument;  // 00
    bool visited;   // 01
};

// src: reasoned name (one instance of a functor template). Visits the item with the stored argument when there is
// one and notes it; asks to continue.
uint32_t RagdollSystemUtils_SetRagdollInWorldCacheValue_op_call(VisitFunctor_140821430* functor, VisitedSlot21_140821430* const* item)
{
    if (*item) {
        (*item)->Visit(functor->argument);
        functor->visited = true;
    }
    return 1;
}
}   // namespace f4m_140821430

// @f4 0x140821470
// <lambda_c8dd2d1f1254748daec752c69fae3cb7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140821480 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_c8dd2d1f_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140821480

// @f4 0x140821500
// <lambda_176288468c5d30a3376b20996b120995>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140821510 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140821510 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140821510 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140821510* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140821510* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_17628846_op_call(void* context, Entry140821510** item)
{
    EntryManager140821510* manager = DAT_1438ccfd0;
    Entry140821510* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140821510

// @f4 0x140821550
// <lambda_176288468c5d30a3376b20996b120995>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140821560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_17628846(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140821560

// @f4 0x142a6ca70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6ca80 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6ca80

// @f4 0x142a6ca80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6ca90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6ca90

// @f4 0x142bc2b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc2b10
