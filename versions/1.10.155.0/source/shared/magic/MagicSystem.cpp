#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include "Setting.h"

// @f4 0x14007b8a0
// MagicSystem::SetShowMagicStats   magicsystem.cpp:239
namespace f4m_14007b8a0 {
extern "C" char DAT_1458d04e0;

// src: reasoned - stores a byte into a global
void MagicSystem_SetShowMagicStats(char value)
{
    DAT_1458d04e0 = value;
}
}   // namespace f4m_14007b8a0

// @f4 0x14007b8b0
// MagicSystem::GetShowMagicStats   magicsystem.cpp:246
namespace f4m_14007b8b0 {
extern uint8_t DAT_1458d04e0;

uint32_t MagicSystem_GetShowMagicStats()
{
    return DAT_1458d04e0;
}
}   // namespace f4m_14007b8b0

// @f4 0x14007b8c0
// MagicSystem::GetMagicFailureSound   magicsystem.cpp:292
namespace f4m_14007b8c0 {
struct SharedMagicDefaults;
extern SharedMagicDefaults* BSTSingletonImplicit_QInstance();

// src: reasoned name; selects a default form by category and validates its form type.
TESForm* SelectDefaultMagicForm(uint32_t category)
{
    SharedMagicDefaults* defaults = BSTSingletonImplicit_QInstance();
    TESForm* const* choices = reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x590);
    TESForm* form = choices[category == 11];
    if (form && form->cFormType == 0x84)
        return form;
    return 0;
}
}   // namespace f4m_14007b8c0

// @f4 0x14007b900
// MagicSystem::GetInvisibilityMaxRefraction   magicsystem.cpp:302
namespace f4m_14007b900 {
extern float DAT_1436d09d0;

float MagicSystem_GetInvisibilityMaxRefraction()
{
    return DAT_1436d09d0;
}
}   // namespace f4m_14007b900

// @f4 0x14007b910
// MagicSystem::GetInvisibilityMinRefraction   magicsystem.cpp:307
namespace f4m_14007b910 {
extern float DAT_1436d09e8;

float MagicSystem_GetInvisibilityMinRefraction()
{
    return DAT_1436d09e8;
}
}   // namespace f4m_14007b910

// @f4 0x14007b920
// MagicSystem::GetProjectileDistance   magicsystem.cpp:316
namespace f4m_14007b920 {
extern "C" float DAT_1436d0898, DAT_1436d08b0, DAT_1436d08c8, DAT_1436d08e0;
extern "C" float DAT_1436d08f8, DAT_1436d0910, DAT_1436d0928, DAT_1436d0940;

void MagicSystem_GetProjectileDistance(int mode, float* a, float* b)
{
    *a = 1000.0f;
    *b = 2000.0f;
    switch (mode) {
    case 1: *a = DAT_1436d08c8; *b = DAT_1436d08e0; break;
    case 2: *a = DAT_1436d08f8; *b = DAT_1436d0910; break;
    case 3: *a = DAT_1436d0928; *b = DAT_1436d0940; break;
    default: *a = DAT_1436d0898; *b = DAT_1436d08b0; break;
    }
}
}   // namespace f4m_14007b920

// @f4 0x14007b9b0
// MagicSystem::GetMagicNodeName   magicsystem.cpp:440
namespace f4m_14007b9b0 {
class BSFixedString;
extern BSFixedString FixedStrings_strHeadMagicNode;
extern BSFixedString FixedStrings_strLeftMagicNode;
extern BSFixedString FixedStrings_strRightMagicNode;

// src: the string initializers identify the left and right magic nodes and the head.
const BSFixedString& GetMagicCastingNodeName(unsigned int castingSource)
{
    switch (castingSource) {
    case 0:
        return FixedStrings_strLeftMagicNode;
    case 1:
        return FixedStrings_strRightMagicNode;
    default:
        return FixedStrings_strHeadMagicNode;
    }
}
}   // namespace f4m_14007b9b0

// @f4 0x14007b9e0
// MagicSystem::GetCastingSourceName   magicsystem.cpp:257
namespace f4m_14007b9e0 {
extern const char* const DAT_1436d0538[];

// src: the table contains the names Left, Right, Voice, Instant.
const char* GetCastingSourceName(int source)
{
    if (source < 4)
        return DAT_1436d0538[source];
    return "unknown";
}
}   // namespace f4m_14007b9e0

// @f4 0x14007ba10
// MagicSystem::GetWardStateName   magicsystem.cpp:265
namespace f4m_14007ba10 {
extern const char* const DAT_1436d0558[];

// src: the table contains the names None, Absorb, Break.
const char* GetWardStateName(int state)
{
    if (state < 3)
        return DAT_1436d0558[state];
    return "unknown";
}
}   // namespace f4m_14007ba10

// @f4 0x14007ba40
// MagicSystem::CheckBoundItemEffects   magicsystem.cpp:419
namespace f4m_14007ba40 {
struct Inner7040 { char pad[0x70]; unsigned int flags; };
struct Obj7040 { char pad[0x10]; Inner7040* inner; };
__inline bool bit18(unsigned int f) { unsigned int s = f >> 18; return (s & 1) != 0; }
bool MagicSystem_CheckBoundItemEffects(Obj7040* a, Obj7040* b)
{
    return a && b && bit18(a->inner->flags) && bit18(b->inner->flags);
}
}   // namespace f4m_14007ba40

// @f4 0x14007ba80
// MagicSystem::GetMagicCasterTargetUpdateInterval   magicsystem.cpp:502
namespace f4m_14007ba80 {
extern float DAT_1436d0a00;

float MagicSystem_GetMagicCasterTargetUpdateInterval()
{
    return DAT_1436d0a00;
}
}   // namespace f4m_14007ba80

// @f4 0x14007ba90
// MagicSystem::GetCannotCastString   magicsystem.cpp:529
namespace f4m_14007ba90 {
typedef void* Ptr;
extern "C" Ptr DAT_1436d0a30, DAT_1436d0a48, DAT_1436d0a60, DAT_1436d0a78;
extern "C" Ptr DAT_1436d0a90, DAT_1436d0aa8, DAT_1436d0ac0, DAT_1436d0ad8;
extern "C" uint32_t DAT_1458d0518;

typedef void* (*Fn)();
extern "C" Fn* EffectNoCastReasonsA_f;

void* MagicSystem_GetCannotCastString(int idx)
{
    switch (idx) {
    case 1: return DAT_1436d0a48;
    case 2: return DAT_1436d0a60;
    case 3: return DAT_1436d0a78;
    case 4: return DAT_1436d0a90;
    case 5: return DAT_1436d0ad8;
    case 7: return DAT_1436d0aa8;
    case 6: return DAT_1436d0ac0;
    }
    if (idx >= 100) {
        uint32_t k = (uint32_t)(idx - 100);
        if (k < DAT_1458d0518) {
            Fn f = EffectNoCastReasonsA_f[k];
            if (f) return f();
        }
    }
    return DAT_1436d0a30;
}
}   // namespace f4m_14007ba90

// @f4 0x14007bb40
// MagicSystem::RegisterNoCastReason   magicsystem.cpp:512
namespace f4m_14007bb40 {
extern "C" {
extern BSTArrayHeapAllocator EffectNoCastReasonsA_f;
extern BSTArrayBase DAT_1458d0518;
}

// src: reasoned name
uint32_t AppendPointerAndGetId(void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&EffectNoCastReasonsA_f);
    uint32_t index = DAT_1458d0518.AddUninitialized(
        allocator, EffectNoCastReasonsA_f.capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        void** slot = static_cast<void**>(EffectNoCastReasonsA_f.data) + index;
        new (slot) void*(value);
    }
    return index + 100;
}
}   // namespace f4m_14007bb40

// @f4 0x14007bbd0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007bbd0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007bbd0

// @f4 0x14007bc20
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007bc20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14007bc20

// @f4 0x14007bc90
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14007bc90 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14007bc90

// @f4 0x14007bcf0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14007bcf0 {
struct S { uint8_t* flag; void* obj; };
int lambda_8070c6ed_op_call(S* self, void* a, void* b) {
    if (b) {
        void* obj = self->obj;
        uint8_t* flag = self->flag;
        void** vt = *(void***)obj;
        bool r = ((bool(*)(void*, void*))vt[4])(obj, b);
        *flag &= (uint8_t)r;
    }
    return 1;
}
}   // namespace f4m_14007bcf0

// @f4 0x14007bd40
// MagicSystem::MagicSkillToSchool   magicsystem.cpp:283
namespace f4m_14007bd40 {
// mov eax, 5. // src: reasoned name

int MagicSystem_MagicSkillToSchool(void)
{
    return 5;
}
}   // namespace f4m_14007bd40

// @f4 0x14007bd50
// MagicSystem::GetMagicItemDescription   magicsystem.cpp:495
namespace f4m_14007bd50 {
struct MagicItem;
struct EffectItem;
struct DescriptionBuffer;

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : traversalStateLow(0), traversalStateHigh(0) {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual unsigned int GetMagicItemDescriptionFunctor_op_call(EffectItem* effect) = 0;

private:
    unsigned int traversalStateLow;
    unsigned int traversalStateHigh;
};

class GetMagicItemDescriptionFunctor : public MagicItemTraversalFunctor {
public:
    GetMagicItemDescriptionFunctor(DescriptionBuffer* output, void* context, void* options)
        : description(output), effectContext(context), descriptionOptions(options), hasText(false) {}
    virtual unsigned int GetMagicItemDescriptionFunctor_op_call(EffectItem* effect);

private:
    DescriptionBuffer* description;
    void* effectContext;
    void* descriptionOptions;
    bool hasText;
};

extern "C" unsigned int MagicItem_Traverse(MagicItem* item, MagicItemTraversalFunctor* visitor);

extern "C" void MagicSystem_GetMagicItemDescription(DescriptionBuffer* description, MagicItem* item, void* context, void* options)
{
    GetMagicItemDescriptionFunctor visitor(description, context, options);
    MagicItem_Traverse(item, &visitor);
}
}   // namespace f4m_14007bd50

// @f4 0x14007bdb0
// MagicSystem::CheckEffectFlares   magicsystem.cpp:369
namespace f4m_14007bdb0 {
// Returns zero.
int MagicSystem_CheckEffectFlares()
{
    return 0;
}
}   // namespace f4m_14007bdb0

// @f4 0x14007bdc0
// MagicSystem::CheckEffectTriggersFlare   magicsystem.cpp:395
namespace f4m_14007bdc0 {
uint32_t MagicSystem_CheckEffectTriggersFlare()
{
    return 0;
}
}   // namespace f4m_14007bdc0

// @f4 0x14007bdd0
// <lambda_37dac662bb45a72ba2489df78107c162>::<lambda_37dac662bb45a72ba2489df78107c162>   bgsequipslot.h:67
namespace f4m_14007bdd0 {
void* lambda_37dac662_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14007bdd0

// @f4 0x14007bde0
// <lambda_37dac662bb45a72ba2489df78107c162>::operator()   bgsequipslot.h:67
namespace f4m_14007bde0 {
// Compares a doubly-dereferenced pointer with a field of another object. // src: reasoned name

int CompareNested(void* self, void* other)
{
    void* p = *(void**)self;
    p = *(void**)p;
    return *(void**)((char*)other + 0x40) != p;
}
}   // namespace f4m_14007bde0

// @f4 0x14007be00
// <lambda_ad1cfdba0b6eb9cd8749ec3fcb0e2afc>::<lambda_ad1cfdba0b6eb9cd8749ec3fcb0e2afc>   bsqueuedresourcecollection.h:216
namespace f4m_14007be00 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_ad1cfdba_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14007be00

// @f4 0x14007be10
// <lambda_ad1cfdba0b6eb9cd8749ec3fcb0e2afc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007be10 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ad1cfdba_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007be10

// @f4 0x14007be90
// <lambda_ef215d61ccb8a58cef12ce5a804320c8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007be90 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ef215d61_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007be90

// @f4 0x14007bf10
// <lambda_39ad0faf449c32fdc95729ff28c4255c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14007bf10 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_39ad0faf_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14007bf10

// @f4 0x14007bfa0
// <lambda_aa5dea73572e3e115ef82eac9521e139>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007bfa0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_aa5dea73_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14007bfa0

// @f4 0x14007bfc0
// <lambda_aa5dea73572e3e115ef82eac9521e139>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007bfc0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_aa5dea73(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14007bfc0

// @f4 0x14007bff0
// <lambda_a16b2b78da832b569179f4452d6fbc53>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007bff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a16b2b78_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14007bff0

// @f4 0x14007c040
// <lambda_a16b2b78da832b569179f4452d6fbc53>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007c040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a16b2b78(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14007c040

// @f4 0x14007c0c0
// <lambda_bdfd0690983580e60f216121ae8b9d95>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14007c0c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bdfd0690_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14007c0c0

// @f4 0x14007c110
// <lambda_bdfd0690983580e60f216121ae8b9d95>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14007c110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bdfd0690(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14007c110

// @f4 0x14007c230
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_c92b0049a38c91eb0d516ec4218fe10c> >   bstarray.h:712
namespace f4m_14007c230 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_14007c230

// @f4 0x14007c2b0
// BGSEquipSlot::ForEachBaseSlot<<lambda_15c2dda6139ee87d6761ea95acd555e3>,<lambda_37dac662bb45a72ba2489df78107c162> >   bgsequipslot.h:126
namespace f4m_14007c2b0 {
// Visits a tree of nodes: a leaf answers whether its value differs from the one wanted; an inner node that is
// switched off answers 1 at once, otherwise its children are visited in order until one answers other than 1.


class Visitor;
class Value;

class Node
{
public:
    // The children, a BSTArray of node pointers.
    class ChildArray
    {
    public:
        bool empty() const { return items.size == 0; }
        Node** begin() const { return empty() ? 0 : reinterpret_cast<Node**>(allocator.data); }
        Node** end() const { return empty() ? 0 : reinterpret_cast<Node**>(allocator.data) + items.size; }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase items;
    };

    bool IsEnabled() const { return (flags & 2) == 0; }

    uint32_t BGSEquipSlot_ForEachBaseSlot(Visitor* visitor, Value** const& wanted);

    unsigned char unknown000[0x20];
    ChildArray children;
    uint32_t flags;
    Value* value;
};

uint32_t Node::BGSEquipSlot_ForEachBaseSlot(Visitor* visitor, Value** const& wanted)
{
    if (!children.empty())
    {
        if (IsEnabled())
        {
            uint32_t result = 1;
            for (Node* child : children)
            {
                result = child->BGSEquipSlot_ForEachBaseSlot(visitor, wanted);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return value != *wanted;
}
}   // namespace f4m_14007c2b0

// @f4 0x14007c380
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14007c380 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_14007c380

// @f4 0x14007c3e0
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::~BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14007c3e0 {
struct Char_Void;  // char*_(*)(void)
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Char_VoidArray::BSTArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14007c3e0

// @f4 0x14007c480
// GetMagicItemDescriptionFunctor::operator()   magicsystem.cpp:467
namespace f4m_14007c480 {
// src: PC_PDB_2019 0x14007c480 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d68;
extern uint8_t DAT_142c4bb83[];
extern uint8_t DAT_142c50118[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* BSStringT_op_add(uint8_t*, uint8_t*);
void EffectItem_GetDescription(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float, float);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

int32_t GetMagicItemDescriptionFunctor_op_call(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t v0;
    uint64_t v1;
    uint8_t* v2;
    uint8_t* v3;
    uint64_t v4;
    float t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint64_t t8;
    t0 = DAT_142c48d68;
    t1 = *(uint64_t*)(self + 0x20);
    t2 = *(uint64_t*)(self + 0x18);
    ((uint64_t*)((uint8_t*)l18))[0] = (uint64_t)0;
    *(uint32_t*)((uint8_t*)l18 + 0x8) = 0;
    EffectItem_GetDescription(a1, ((uint8_t*)l18), (uint8_t*)t2, (uint8_t*)t1, t0, t0);
    if (((uint16_t)*(uint16_t*)((uint8_t*)l18 + 0x8) == (uint16_t)0xffff)) {
        v0 = ((uint64_t)(uint32_t)*(uint16_t*)((uint8_t*)l18 + 0x8) | 0xffffffffffffffffull);
        do {
            v0 = (v0 + (uint64_t)1);
        } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l18) + v0)) != (uint8_t)0x0));
        v1 = v0;
    } else {
        v1 = (uint64_t)(uint32_t)(uint16_t)*(uint16_t*)((uint8_t*)l18 + 0x8);
    }
    if (((uint32_t)v1 != 0)) {
        if ((*(uint8_t*)(self + 0x28) != (uint8_t)0x0)) {
            t3 = *(uint64_t*)(self + 0x10);
            r4 = BSStringT_op_add((uint8_t*)t3, DAT_142c50118);
            v2 = r4;
        } else {
            v2 = (uint8_t*)v1;
        }
        t5 = *(uint64_t*)((uint8_t*)l18);
        t6 = *(uint64_t*)(self + 0x10);
        r7 = BSStringT_op_add((uint8_t*)t6, (uint8_t*)((t5 != (uint64_t)0) ? t5 : (uint64_t)DAT_142c4bb83));
        *(uint8_t*)(self + 0x28) = (uint8_t)0x1;
        v3 = r7;
    } else {
        v3 = 0;
    }
    t8 = *(uint64_t*)((uint8_t*)l18);
    if ((t8 != (uint64_t)0)) {
        if ((*(uint32_t*)DAT_1438cce00 != 2)) {
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t8, false);
        v4 = t8;
    } else {
        v4 = (uint64_t)0;
    }
    return (int32_t)1;
}
}   // namespace f4m_14007c480

// @f4 0x14007c590
// GetMagicItemDescriptionFunctor::`scalar deleting destructor'
#pragma push_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")
namespace f4m_14007c590 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
#define MagicItemTraversalFunctor_DESTRUCTOR_DECLARED
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};
#endif

MagicItemTraversalFunctor* GetMagicItemDescriptionFunctor_scalar_deleting_destructor(MagicItemTraversalFunctor* object, unsigned int flags)
{
    object->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14007c590
#pragma pop_macro("MagicItemTraversalFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14007c5e0
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14007c5e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14007c5e0

// @f4 0x14007c640
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14007c640 {
struct Char_Void;  // char*_(*)(void)

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Char_VoidArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(char*_(*)(void)) */);
}
}   // namespace f4m_14007c640

// @f4 0x14007c680
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14007c680 {
struct Char_Void;  // char*_(*)(void)

// BSTArray<char*_(*)(void), BSTArrayHeapAllocator>
struct Char_VoidArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Char_VoidArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14007c680

// @f4 0x14007c6b0
// BSTArray<char const * (__cdecl*)(void),BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14007c6b0 {
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14007c6b0

// @f4 0x14007c6c0
// BGSEquipSlot::QConditionActorValue   bgsequipslot.h:60
namespace f4m_14007c6c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BGSEquipSlot_QConditionActorValue(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14007c6c0

// @f4 0x14007c6d0
// FixedStrings::QHeadMagicNode   globalfunc.h:570
namespace f4m_14007c6d0 {
// src: reasoned name

extern unsigned char FixedStrings_strHeadMagicNode[];

void* FixedStrings_QHeadMagicNode()
{
    return FixedStrings_strHeadMagicNode;
}
}   // namespace f4m_14007c6d0

// @f4 0x14007c6e0
// FixedStrings::QLeftMagicNode   globalfunc.h:571
namespace f4m_14007c6e0 {
// src: reasoned name

extern unsigned char FixedStrings_strLeftMagicNode[];

void* FixedStrings_QLeftMagicNode()
{
    return FixedStrings_strLeftMagicNode;
}
}   // namespace f4m_14007c6e0

// @f4 0x14007c6f0
// BGSEquipSlot::QParentCount   bgsequipslot.h:98
namespace f4m_14007c6f0 {
// Returns the 32-bit field at offset 0x30 of the object.
int BGSEquipSlot_QParentCount(int* object)
{
    return object[12];
}
}   // namespace f4m_14007c6f0

// @f4 0x14007c700
// BGSEquipSlot::QParentsOptional   bgsequipslot.h:51
namespace f4m_14007c700 {
struct Object_14007c700
{
    uint32_t BGSEquipSlot_QParentsOptional() const;

    uint8_t unk00[0x38];
    uint32_t unkBits : 1; // 0x38
    uint32_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object_14007c700::BGSEquipSlot_QParentsOptional() const
{
    return flag;
}
}   // namespace f4m_14007c700

// @f4 0x14007c710
// FixedStrings::QRightMagicNode   globalfunc.h:572
namespace f4m_14007c710 {
// src: reasoned name

extern unsigned char FixedStrings_strRightMagicNode[];

void* FixedStrings_QRightMagicNode()
{
    return FixedStrings_strRightMagicNode;
}
}   // namespace f4m_14007c710

// @f4 0x14007c720
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_14007c720 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_14007c720 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_14007c720* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_14007c720

// @f4 0x14007c740
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_14007c740 {
struct S740 { void** data; char pad[8]; uint32_t count; };

void** BSTArray_end(S740* self, void** out)
{
    uint32_t n = self->count;
    if (n == 0) { *out = 0; return out; }
    *out = self->data + n;
    return out;
}
}   // namespace f4m_14007c740

// @f4 0x1429a43f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429a4400 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429a4400

// @f4 0x1429a4420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429a4430 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429a4430

// @f4 0x1429a4430
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a4440 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a4440

// @f4 0x1429a4440
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a4450 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a4450

// @f4 0x1429a4450
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429a4460 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a4460

// @f4 0x1429a4460
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429a4470 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429a4470

// @f4 0x1429a4480
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429a4490 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429a4490

// @f4 0x1429a44a0
// `dynamic initializer for 'EffectNoCastReasonsA''   magicsystem.cpp:506
namespace f4m_1429a44b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);
void destroy_EffectNoCastReasonsA();
void atexit_f(void (*destructor)());

extern unsigned char EffectNoCastReasonsA_f[];
extern unsigned char DAT_1458d0518[];

void init_EffectNoCastReasonsA()
{
    BSTArrayHeapAllocator_ctor(EffectNoCastReasonsA_f);
    BSTArrayBase_ctor(DAT_1458d0518);
    atexit_f(destroy_EffectNoCastReasonsA);
}
}   // namespace f4m_1429a44b0

// @f4 0x1429a44d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a44e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a44e0

// @f4 0x1429a44e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a44f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a44f0

// @f4 0x1429a4500
// `dynamic initializer for 'fInvisibilityMaxRefraction''   magicsystem.cpp:103
namespace f4m_1429a4510 {
// src: PC_PDB_2019 0x1429a4510: fInvisibilityMaxRefraction. One definition, two functions: its dynamic initializer 0x1429a4510 and its atexit
// destructor 0x142b533e0.
SettingT<GameSettingCollection> fInvisibilityMaxRefraction("fInvisibilityMaxRefraction", 1.0f);
}   // namespace f4m_1429a4510

// @f4 0x1429a4570
// `dynamic initializer for 'fInvisibilityMinRefraction''   magicsystem.cpp:104
namespace f4m_1429a4580 {
// src: PC_PDB_2019 0x1429a4580: fInvisibilityMinRefraction. One definition, two functions: its dynamic initializer 0x1429a4580 and its atexit
// destructor 0x142b53420.
SettingT<GameSettingCollection> fInvisibilityMinRefraction("fInvisibilityMinRefraction", 0.01f);
}   // namespace f4m_1429a4580

// @f4 0x1429a45e0
// `dynamic initializer for 'fMagicBallMaximumDistance''   magicsystem.cpp:89
namespace f4m_1429a45f0 {
// src: PC_PDB_2019 0x1429a45f0: fMagicBallMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a45f0 and its atexit
// destructor 0x142b53460.
SettingT<GameSettingCollection> fMagicBallMaximumDistance("fMagicBallMaximumDistance", 2000.0f);
}   // namespace f4m_1429a45f0

// @f4 0x1429a4650
// `dynamic initializer for 'fMagicBallOptimalDistance''   magicsystem.cpp:88
namespace f4m_1429a4660 {
// src: PC_PDB_2019 0x1429a4660: fMagicBallOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4660 and its atexit
// destructor 0x142b534a0.
SettingT<GameSettingCollection> fMagicBallOptimalDistance("fMagicBallOptimalDistance", 1000.0f);
}   // namespace f4m_1429a4660

// @f4 0x1429a46c0
// `dynamic initializer for 'fMagicBoltMaximumDistance''   magicsystem.cpp:91
namespace f4m_1429a46d0 {
// src: PC_PDB_2019 0x1429a46d0: fMagicBoltMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a46d0 and its atexit
// destructor 0x142b534e0.
SettingT<GameSettingCollection> fMagicBoltMaximumDistance("fMagicBoltMaximumDistance", 2000.0f);
}   // namespace f4m_1429a46d0

// @f4 0x1429a4730
// `dynamic initializer for 'fMagicBoltOptimalDistance''   magicsystem.cpp:90
namespace f4m_1429a4740 {
// src: PC_PDB_2019 0x1429a4740: fMagicBoltOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4740 and its atexit
// destructor 0x142b53520.
SettingT<GameSettingCollection> fMagicBoltOptimalDistance("fMagicBoltOptimalDistance", 1000.0f);
}   // namespace f4m_1429a4740

// @f4 0x1429a47a0
// `dynamic initializer for 'fMagicCasterTargetUpdateInterval''   magicsystem.cpp:106
namespace f4m_1429a47b0 {
// src: PC_PDB_2019 0x1429a47b0: fMagicCasterTargetUpdateInterval. One definition, two functions: its dynamic initializer 0x1429a47b0 and its atexit
// destructor 0x142b53560.
SettingT<GameSettingCollection> fMagicCasterTargetUpdateInterval("fMagicCasterTargetUpdateInterval", 0.25f);
}   // namespace f4m_1429a47b0

// @f4 0x1429a4810
// `dynamic initializer for 'fMagicDefaultCEBarterFactor''   magicsystem.cpp:108
namespace f4m_1429a4820 {
// src: PC_PDB_2019 0x1429a4820: fMagicDefaultCEBarterFactor. One definition, two functions: its dynamic initializer 0x1429a4820 and its atexit
// destructor 0x142b535a0.
SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);
}   // namespace f4m_1429a4820

// @f4 0x1429a4880
// `dynamic initializer for 'fMagicFogMaximumDistance''   magicsystem.cpp:95
namespace f4m_1429a4890 {
// src: PC_PDB_2019 0x1429a4890: fMagicFogMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4890 and its atexit
// destructor 0x142b535e0.
SettingT<GameSettingCollection> fMagicFogMaximumDistance("fMagicFogMaximumDistance", 500.0f);
}   // namespace f4m_1429a4890

// @f4 0x1429a48f0
// `dynamic initializer for 'fMagicFogOptimalDistance''   magicsystem.cpp:94
namespace f4m_1429a4900 {
// src: PC_PDB_2019 0x1429a4900: fMagicFogOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4900 and its atexit
// destructor 0x142b53620.
SettingT<GameSettingCollection> fMagicFogOptimalDistance("fMagicFogOptimalDistance", 300.0f);
}   // namespace f4m_1429a4900

// @f4 0x1429a4960
// `dynamic initializer for 'fMagicSprayMaximumDistance''   magicsystem.cpp:93
namespace f4m_1429a4970 {
// src: PC_PDB_2019 0x1429a4970: fMagicSprayMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4970 and its atexit
// destructor 0x142b53660.
SettingT<GameSettingCollection> fMagicSprayMaximumDistance("fMagicSprayMaximumDistance", 1000.0f);
}   // namespace f4m_1429a4970

// @f4 0x1429a49d0
// `dynamic initializer for 'fMagicSprayOptimalDistance''   magicsystem.cpp:92
namespace f4m_1429a49e0 {
// src: PC_PDB_2019 0x1429a49e0: fMagicSprayOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a49e0 and its atexit
// destructor 0x142b536a0.
SettingT<GameSettingCollection> fMagicSprayOptimalDistance("fMagicSprayOptimalDistance", 500.0f);
}   // namespace f4m_1429a49e0

// @f4 0x1429a4a40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429a4a50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429a4a50

// @f4 0x1429a4a60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429a4a70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429a4a70

// @f4 0x1429a4a80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429a4a90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429a4a90

// @f4 0x1429a4aa0
// `dynamic initializer for 'iWortcraftMaxEffectsApprentice''   magicsystem.cpp:98
namespace f4m_1429a4ab0 {
// src: PC_PDB_2019 0x1429a4ab0: iWortcraftMaxEffectsApprentice. One definition, two functions: its dynamic initializer 0x1429a4ab0 and its atexit
// destructor 0x142b536e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice("iWortcraftMaxEffectsApprentice", 2);
}   // namespace f4m_1429a4ab0

// @f4 0x1429a4b00
// `dynamic initializer for 'iWortcraftMaxEffectsExpert''   magicsystem.cpp:100
namespace f4m_1429a4b10 {
// src: PC_PDB_2019 0x1429a4b10: iWortcraftMaxEffectsExpert. One definition, two functions: its dynamic initializer 0x1429a4b10 and its atexit
// destructor 0x142b53720.
SettingT<GameSettingCollection> iWortcraftMaxEffectsExpert("iWortcraftMaxEffectsExpert", 4);
}   // namespace f4m_1429a4b10

// @f4 0x1429a4b60
// `dynamic initializer for 'iWortcraftMaxEffectsJourneyman''   magicsystem.cpp:99
namespace f4m_1429a4b70 {
// src: PC_PDB_2019 0x1429a4b70: iWortcraftMaxEffectsJourneyman. One definition, two functions: its dynamic initializer 0x1429a4b70 and its atexit
// destructor 0x142b53760.
SettingT<GameSettingCollection> iWortcraftMaxEffectsJourneyman("iWortcraftMaxEffectsJourneyman", 3);
}   // namespace f4m_1429a4b70

// @f4 0x1429a4bc0
// `dynamic initializer for 'iWortcraftMaxEffectsMaster''   magicsystem.cpp:101
namespace f4m_1429a4bd0 {
// src: PC_PDB_2019 0x1429a4bd0: iWortcraftMaxEffectsMaster. One definition, two functions: its dynamic initializer 0x1429a4bd0 and its atexit
// destructor 0x142b537a0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsMaster("iWortcraftMaxEffectsMaster", 5);
}   // namespace f4m_1429a4bd0

// @f4 0x1429a4c20
// `dynamic initializer for 'iWortcraftMaxEffectsNovice''   magicsystem.cpp:97
namespace f4m_1429a4c30 {
// src: PC_PDB_2019 0x1429a4c30: iWortcraftMaxEffectsNovice. One definition, two functions: its dynamic initializer 0x1429a4c30 and its atexit
// destructor 0x142b537e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsNovice("iWortcraftMaxEffectsNovice", 1);
}   // namespace f4m_1429a4c30

// @f4 0x1429a4c80
// `dynamic initializer for 'sMagicCastCastWhileShouting''   magicsystem.cpp:522
namespace f4m_1429a4c90 {
// src: PC_PDB_2019 0x1429a4c90: sMagicCastCastWhileShouting. One definition, two functions: its dynamic initializer 0x1429a4c90 and its atexit
// destructor 0x142b53820.
SettingT<GameSettingCollection> sMagicCastCastWhileShouting("sMagicCastCastWhileShouting", "You cannot cast a spell while shouting");
}   // namespace f4m_1429a4c90

// @f4 0x1429a4ce0
// `dynamic initializer for 'sMagicCastInsufficientItemCharge''   magicsystem.cpp:523
namespace f4m_1429a4cf0 {
// src: PC_PDB_2019 0x1429a4cf0: sMagicCastInsufficientItemCharge. One definition, two functions: its dynamic initializer 0x1429a4cf0 and its atexit
// destructor 0x142b53860.
SettingT<GameSettingCollection> sMagicCastInsufficientItemCharge("sMagicCastInsufficientItemCharge", "Your item has insufficient charge");
}   // namespace f4m_1429a4cf0

// @f4 0x1429a4d40
// `dynamic initializer for 'sMagicCastInsufficientMagicka''   magicsystem.cpp:517
namespace f4m_1429a4d50 {
// src: PC_PDB_2019 0x1429a4d50: sMagicCastInsufficientMagicka. One definition, two functions: its dynamic initializer 0x1429a4d50 and its atexit
// destructor 0x142b538a0.
SettingT<GameSettingCollection> sMagicCastInsufficientMagicka("sMagicCastInsufficientMagicka", "You don't have enough Magicka");
}   // namespace f4m_1429a4d50

// @f4 0x1429a4da0
// `dynamic initializer for 'sMagicCastMultiCast''   magicsystem.cpp:520
namespace f4m_1429a4db0 {
// src: PC_PDB_2019 0x1429a4db0: sMagicCastMultiCast. One definition, two functions: its dynamic initializer 0x1429a4db0 and its atexit
// destructor 0x142b538e0.
SettingT<GameSettingCollection> sMagicCastMultiCast("sMagicCastMultiCast", "You cannot cast this spell while casting another");
}   // namespace f4m_1429a4db0

// @f4 0x1429a4e00
// `dynamic initializer for 'sMagicCastOKText''   magicsystem.cpp:516
namespace f4m_1429a4e10 {
// src: PC_PDB_2019 0x1429a4e10: sMagicCastOKText. One definition, two functions: its dynamic initializer 0x1429a4e10 and its atexit
// destructor 0x142b53920.
SettingT<GameSettingCollection> sMagicCastOKText("sMagicCastOKText", "");
}   // namespace f4m_1429a4e10

// @f4 0x1429a4e60
// `dynamic initializer for 'sMagicCastPowerUsed''   magicsystem.cpp:518
namespace f4m_1429a4e70 {
// src: PC_PDB_2019 0x1429a4e70: sMagicCastPowerUsed. One definition, two functions: its dynamic initializer 0x1429a4e70 and its atexit
// destructor 0x142b53960.
SettingT<GameSettingCollection> sMagicCastPowerUsed("sMagicCastPowerUsed", "You can only cast Powers once per day");
}   // namespace f4m_1429a4e70

// @f4 0x1429a4ec0
// `dynamic initializer for 'sMagicCastRangedUnderwater''   magicsystem.cpp:519
namespace f4m_1429a4ed0 {
// src: PC_PDB_2019 0x1429a4ed0: sMagicCastRangedUnderwater. One definition, two functions: its dynamic initializer 0x1429a4ed0 and its atexit
// destructor 0x142b539a0.
SettingT<GameSettingCollection> sMagicCastRangedUnderwater("sMagicCastRangedUnderwater", "You cannot cast ranged spells underwater");
}   // namespace f4m_1429a4ed0

// @f4 0x1429a4f20
// `dynamic initializer for 'sMagicCastShoutWhileCasting''   magicsystem.cpp:521
namespace f4m_1429a4f30 {
// src: PC_PDB_2019 0x1429a4f30: sMagicCastShoutWhileCasting. One definition, two functions: its dynamic initializer 0x1429a4f30 and its atexit
// destructor 0x142b539e0.
SettingT<GameSettingCollection> sMagicCastShoutWhileCasting("sMagicCastShoutWhileCasting", "You cannot shout while casting a spell");
}   // namespace f4m_1429a4f30

// @f4 0x1429a4f80
// `dynamic initializer for 'sMagicConcentration''   magicsystem.cpp:75
namespace f4m_1429a4f90 {
// src: PC_PDB_2019 0x1429a4f90: sMagicConcentration. One definition, two functions: its dynamic initializer 0x1429a4f90 and its atexit
// destructor 0x142b53a20.
SettingT<GameSettingCollection> sMagicConcentration("sMagicConcentration", "Concentration");
}   // namespace f4m_1429a4f90

// @f4 0x1429a4fe0
// `dynamic initializer for 'sMagicConstantEffect''   magicsystem.cpp:73
namespace f4m_1429a4ff0 {
// src: PC_PDB_2019 0x1429a4ff0: sMagicConstantEffect. One definition, two functions: its dynamic initializer 0x1429a4ff0 and its atexit
// destructor 0x142b53a60.
SettingT<GameSettingCollection> sMagicConstantEffect("sMagicConstantEffect", "Constant Effect");
}   // namespace f4m_1429a4ff0

// @f4 0x1429a5040
// `dynamic initializer for 'sMagicDeliveryAimed''   magicsystem.cpp:79
namespace f4m_1429a5050 {
// src: PC_PDB_2019 0x1429a5050: sMagicDeliveryAimed. One definition, two functions: its dynamic initializer 0x1429a5050 and its atexit
// destructor 0x142b53aa0.
SettingT<GameSettingCollection> sMagicDeliveryAimed("sMagicDeliveryAimed", "Aimed");
}   // namespace f4m_1429a5050

// @f4 0x1429a50a0
// `dynamic initializer for 'sMagicDeliverySelf''   magicsystem.cpp:77
namespace f4m_1429a50b0 {
// src: PC_PDB_2019 0x1429a50b0: sMagicDeliverySelf. One definition, two functions: its dynamic initializer 0x1429a50b0 and its atexit
// destructor 0x142b53ae0.
SettingT<GameSettingCollection> sMagicDeliverySelf("sMagicDeliverySelf", "Self");
}   // namespace f4m_1429a50b0

// @f4 0x1429a5100
// `dynamic initializer for 'sMagicDeliveryTargetActor''   magicsystem.cpp:80
namespace f4m_1429a5110 {
// src: PC_PDB_2019 0x1429a5110: sMagicDeliveryTargetActor. One definition, two functions: its dynamic initializer 0x1429a5110 and its atexit
// destructor 0x142b53b20.
SettingT<GameSettingCollection> sMagicDeliveryTargetActor("sMagicDeliveryTargetActor", "Target Actor");
}   // namespace f4m_1429a5110

// @f4 0x1429a5160
// `dynamic initializer for 'sMagicDeliveryTargetLocation''   magicsystem.cpp:81
namespace f4m_1429a5170 {
// src: PC_PDB_2019 0x1429a5170: sMagicDeliveryTargetLocation. One definition, two functions: its dynamic initializer 0x1429a5170 and its atexit
// destructor 0x142b53b60.
SettingT<GameSettingCollection> sMagicDeliveryTargetLocation("sMagicDeliveryTargetLocation", "Target Location");
}   // namespace f4m_1429a5170

// @f4 0x1429a51c0
// `dynamic initializer for 'sMagicDeliveryTouch''   magicsystem.cpp:78
namespace f4m_1429a51d0 {
// src: PC_PDB_2019 0x1429a51d0: sMagicDeliveryTouch. One definition, two functions: its dynamic initializer 0x1429a51d0 and its atexit
// destructor 0x142b53ba0.
SettingT<GameSettingCollection> sMagicDeliveryTouch("sMagicDeliveryTouch", "Contact");
}   // namespace f4m_1429a51d0

// @f4 0x1429a5220
// `dynamic initializer for 'sMagicFireAndForget''   magicsystem.cpp:74
namespace f4m_1429a5230 {
// src: PC_PDB_2019 0x1429a5230: sMagicFireAndForget. One definition, two functions: its dynamic initializer 0x1429a5230 and its atexit
// destructor 0x142b53be0.
SettingT<GameSettingCollection> sMagicFireAndForget("sMagicFireAndForget", "Fire and Forget");
}   // namespace f4m_1429a5230

// @f4 0x1429a5280
// `dynamic initializer for 'sMagicProjectileTypeBall''   magicsystem.cpp:83
namespace f4m_1429a5290 {
// src: PC_PDB_2019 0x1429a5290: sMagicProjectileTypeBall. One definition, two functions: its dynamic initializer 0x1429a5290 and its atexit
// destructor 0x142b53c20.
SettingT<GameSettingCollection> sMagicProjectileTypeBall("sMagicProjectileTypeBall", "Ball");
}   // namespace f4m_1429a5290

// @f4 0x1429a52e0
// `dynamic initializer for 'sMagicProjectileTypeBolt''   magicsystem.cpp:84
namespace f4m_1429a52f0 {
// src: PC_PDB_2019 0x1429a52f0: sMagicProjectileTypeBolt. One definition, two functions: its dynamic initializer 0x1429a52f0 and its atexit
// destructor 0x142b53c60.
SettingT<GameSettingCollection> sMagicProjectileTypeBolt("sMagicProjectileTypeBolt", "Bolt");
}   // namespace f4m_1429a52f0

// @f4 0x1429a5340
// `dynamic initializer for 'sMagicProjectileTypeFog''   magicsystem.cpp:86
namespace f4m_1429a5350 {
// src: PC_PDB_2019 0x1429a5350: sMagicProjectileTypeFog. One definition, two functions: its dynamic initializer 0x1429a5350 and its atexit
// destructor 0x142b53ca0.
SettingT<GameSettingCollection> sMagicProjectileTypeFog("sMagicProjectileTypeFog", "Fog");
}   // namespace f4m_1429a5350

// @f4 0x1429a53a0
// `dynamic initializer for 'sMagicProjectileTypeSpray''   magicsystem.cpp:85
namespace f4m_1429a53b0 {
// src: PC_PDB_2019 0x1429a53b0: sMagicProjectileTypeSpray. One definition, two functions: its dynamic initializer 0x1429a53b0 and its atexit
// destructor 0x142b53ce0.
SettingT<GameSettingCollection> sMagicProjectileTypeSpray("sMagicProjectileTypeSpray", "Spray");
}   // namespace f4m_1429a53b0

// @f4 0x1429a5400
// `dynamic initializer for 'sMagicSchoolAlteration''   magicsystem.cpp:52
namespace f4m_1429a5410 {
// src: PC_PDB_2019 0x1429a5410: sMagicSchoolAlteration. One definition, two functions: its dynamic initializer 0x1429a5410 and its atexit
// destructor 0x142b53d20.
SettingT<GameSettingCollection> sMagicSchoolAlteration("sMagicSchoolAlteration", "Alteration");
}   // namespace f4m_1429a5410

// @f4 0x1429a5460
// `dynamic initializer for 'sMagicSchoolConjuration''   magicsystem.cpp:53
namespace f4m_1429a5470 {
// src: PC_PDB_2019 0x1429a5470: sMagicSchoolConjuration. One definition, two functions: its dynamic initializer 0x1429a5470 and its atexit
// destructor 0x142b53d60.
SettingT<GameSettingCollection> sMagicSchoolConjuration("sMagicSchoolConjuration", "Conjuration");
}   // namespace f4m_1429a5470

// @f4 0x1429a54c0
// `dynamic initializer for 'sMagicSchoolDestruction''   magicsystem.cpp:54
namespace f4m_1429a54d0 {
// src: PC_PDB_2019 0x1429a54d0: sMagicSchoolDestruction. One definition, two functions: its dynamic initializer 0x1429a54d0 and its atexit
// destructor 0x142b53da0.
SettingT<GameSettingCollection> sMagicSchoolDestruction("sMagicSchoolDestruction", "Destruction");
}   // namespace f4m_1429a54d0

// @f4 0x1429a5520
// `dynamic initializer for 'sMagicSchoolIllusion''   magicsystem.cpp:55
namespace f4m_1429a5530 {
// src: PC_PDB_2019 0x1429a5530: sMagicSchoolIllusion. One definition, two functions: its dynamic initializer 0x1429a5530 and its atexit
// destructor 0x142b53de0.
SettingT<GameSettingCollection> sMagicSchoolIllusion("sMagicSchoolIllusion", "Illusion");
}   // namespace f4m_1429a5530

// @f4 0x1429a5580
// `dynamic initializer for 'sMagicSchoolRestoration''   magicsystem.cpp:56
namespace f4m_1429a5590 {
// src: PC_PDB_2019 0x1429a5590: sMagicSchoolRestoration. One definition, two functions: its dynamic initializer 0x1429a5590 and its atexit
// destructor 0x142b53e20.
SettingT<GameSettingCollection> sMagicSchoolRestoration("sMagicSchoolRestoration", "Restoration");
}   // namespace f4m_1429a5590

// @f4 0x1429a55e0
// `dynamic initializer for 'sMagicTypeAbility''   magicsystem.cpp:59
namespace f4m_1429a55f0 {
// src: PC_PDB_2019 0x1429a55f0: sMagicTypeAbility. One definition, two functions: its dynamic initializer 0x1429a55f0 and its atexit
// destructor 0x142b53e60.
SettingT<GameSettingCollection> sMagicTypeAbility("sMagicTypeAbility", "Ability");
}   // namespace f4m_1429a55f0

// @f4 0x1429a5640
// `dynamic initializer for 'sMagicTypeAddiction''   magicsystem.cpp:68
namespace f4m_1429a5650 {
// src: PC_PDB_2019 0x1429a5650: sMagicTypeAddiction. One definition, two functions: its dynamic initializer 0x1429a5650 and its atexit
// destructor 0x142b53ea0.
SettingT<GameSettingCollection> sMagicTypeAddiction("sMagicTypeAddiction", "Addiction");
}   // namespace f4m_1429a5650

// @f4 0x1429a56a0
// `dynamic initializer for 'sMagicTypeDisease''   magicsystem.cpp:60
namespace f4m_1429a56b0 {
// src: PC_PDB_2019 0x1429a56b0: sMagicTypeDisease. One definition, two functions: its dynamic initializer 0x1429a56b0 and its atexit
// destructor 0x142b53ee0.
SettingT<GameSettingCollection> sMagicTypeDisease("sMagicTypeDisease", "Disease");
}   // namespace f4m_1429a56b0

// @f4 0x1429a5700
// `dynamic initializer for 'sMagicTypeEnchantment''   magicsystem.cpp:64
namespace f4m_1429a5710 {
// src: PC_PDB_2019 0x1429a5710: sMagicTypeEnchantment. One definition, two functions: its dynamic initializer 0x1429a5710 and its atexit
// destructor 0x142b53f20.
SettingT<GameSettingCollection> sMagicTypeEnchantment("sMagicTypeEnchantment", "Enchantment");
}   // namespace f4m_1429a5710

// @f4 0x1429a5760
// `dynamic initializer for 'sMagicTypeLesserPower''   magicsystem.cpp:61
namespace f4m_1429a5770 {
// src: PC_PDB_2019 0x1429a5770: sMagicTypeLesserPower. One definition, two functions: its dynamic initializer 0x1429a5770 and its atexit
// destructor 0x142b53f60.
SettingT<GameSettingCollection> sMagicTypeLesserPower("sMagicTypeLesserPower", "Lesser Power");
}   // namespace f4m_1429a5770

// @f4 0x1429a57c0
// `dynamic initializer for 'sMagicTypeLevelled''   magicsystem.cpp:67
namespace f4m_1429a57d0 {
// src: PC_PDB_2019 0x1429a57d0: sMagicTypeLevelled. One definition, two functions: its dynamic initializer 0x1429a57d0 and its atexit
// destructor 0x142b53fa0.
SettingT<GameSettingCollection> sMagicTypeLevelled("sMagicTypeLevelled", "Levelled Spell");
}   // namespace f4m_1429a57d0

// @f4 0x1429a5820
// `dynamic initializer for 'sMagicTypePoison''   magicsystem.cpp:63
namespace f4m_1429a5830 {
// src: PC_PDB_2019 0x1429a5830: sMagicTypePoison. One definition, two functions: its dynamic initializer 0x1429a5830 and its atexit
// destructor 0x142b53fe0.
SettingT<GameSettingCollection> sMagicTypePoison("sMagicTypePoison", "Poison");
}   // namespace f4m_1429a5830

// @f4 0x1429a5880
// `dynamic initializer for 'sMagicTypePotion''   magicsystem.cpp:65
namespace f4m_1429a5890 {
// src: PC_PDB_2019 0x1429a5890: sMagicTypePotion. One definition, two functions: its dynamic initializer 0x1429a5890 and its atexit
// destructor 0x142b54020.
SettingT<GameSettingCollection> sMagicTypePotion("sMagicTypePotion", "Potion");
}   // namespace f4m_1429a5890

// @f4 0x1429a58e0
// `dynamic initializer for 'sMagicTypePower''   magicsystem.cpp:62
namespace f4m_1429a58f0 {
// src: PC_PDB_2019 0x1429a58f0: sMagicTypePower. One definition, two functions: its dynamic initializer 0x1429a58f0 and its atexit
// destructor 0x142b54060.
SettingT<GameSettingCollection> sMagicTypePower("sMagicTypePower", "Power");
}   // namespace f4m_1429a58f0

// @f4 0x1429a5940
// `dynamic initializer for 'sMagicTypeScroll''   magicsystem.cpp:71
namespace f4m_1429a5950 {
// src: PC_PDB_2019 0x1429a5950: sMagicTypeScroll. One definition, two functions: its dynamic initializer 0x1429a5950 and its atexit
// destructor 0x142b540a0.
SettingT<GameSettingCollection> sMagicTypeScroll("sMagicTypeScroll", "Scroll");
}   // namespace f4m_1429a5950

// @f4 0x1429a59a0
// `dynamic initializer for 'sMagicTypeSpell''   magicsystem.cpp:58
namespace f4m_1429a59b0 {
// src: PC_PDB_2019 0x1429a59b0: sMagicTypeSpell. One definition, two functions: its dynamic initializer 0x1429a59b0 and its atexit
// destructor 0x142b540e0.
SettingT<GameSettingCollection> sMagicTypeSpell("sMagicTypeSpell", "Spell");
}   // namespace f4m_1429a59b0

// @f4 0x1429a5a00
// `dynamic initializer for 'sMagicTypeStaffEnchantment''   magicsystem.cpp:70
namespace f4m_1429a5a10 {
// src: PC_PDB_2019 0x1429a5a10: sMagicTypeStaffEnchantment. One definition, two functions: its dynamic initializer 0x1429a5a10 and its atexit
// destructor 0x142b54120.
SettingT<GameSettingCollection> sMagicTypeStaffEnchantment("sMagicTypeStaffEnchantment", "Staff Enchantment");
}   // namespace f4m_1429a5a10

// @f4 0x1429a5a60
// `dynamic initializer for 'sMagicTypeVoicePower''   magicsystem.cpp:69
namespace f4m_1429a5a70 {
// src: PC_PDB_2019 0x1429a5a70: sMagicTypeVoicePower. One definition, two functions: its dynamic initializer 0x1429a5a70 and its atexit
// destructor 0x142b54160.
SettingT<GameSettingCollection> sMagicTypeVoicePower("sMagicTypeVoicePower", "Voice Power");
}   // namespace f4m_1429a5a70

// @f4 0x1429a5ac0
// `dynamic initializer for 'sMagicTypeWortcraft''   magicsystem.cpp:66
namespace f4m_1429a5ad0 {
// src: PC_PDB_2019 0x1429a5ad0: sMagicTypeWortcraft. One definition, two functions: its dynamic initializer 0x1429a5ad0 and its atexit
// destructor 0x142b541a0.
SettingT<GameSettingCollection> sMagicTypeWortcraft("sMagicTypeWortcraft", "Wortcraft");
}   // namespace f4m_1429a5ad0

// @f4 0x1429a5b20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a5b30 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458d0534;
extern "C" float DAT_1458d0538;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458d0534 = v;
    DAT_1458d0538 = v;
}
}   // namespace f4m_1429a5b30

// @f4 0x1429a5b50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a5b60 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458d0524;
extern "C" float DAT_1458d0528;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458d0524 = v;
    DAT_1458d0528 = v;
}
}   // namespace f4m_1429a5b60

// @f4 0x142b532e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b532f0 {
class BSHandleRefObject142b532f0 {
public:
    virtual ~BSHandleRefObject142b532f0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b532f0 {
    BSHandleRefObject142b532f0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b532f0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b532f0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b532f0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b532f0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b532f0

// @f4 0x142b53340
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b53350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b53350

// @f4 0x142b53350
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b53360 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b53360

// @f4 0x142b53360
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b53370 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b53370

// @f4 0x142b53370
// `dynamic atexit destructor for 'EffectNoCastReasonsA''
namespace f4m_142b53380 {
struct Entry;

struct ArrayAllocator
{
    Entry* entries;
    uint32_t capacity;
};

struct EntryArray
{
    ArrayAllocator allocator;
    uint32_t count;
};

extern EntryArray EffectNoCastReasonsA_f;

void BSTArray_DestructItems(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(ArrayAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayAllocator* allocator);

void destroy_EffectNoCastReasonsA()
{
    EntryArray& array = EffectNoCastReasonsA_f;
    if (array.allocator.entries)
    {
        BSTArray_DestructItems(&array, 0, array.count);
        BSTArrayHeapAllocator_Deallocate(&array.allocator);
        array.count = 0;
    }
    BSTArrayBase_dtor(&array.count);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}
}   // namespace f4m_142b53380

// @f4 0x142b533d0
// `dynamic atexit destructor for 'fInvisibilityMaxRefraction''
namespace f4m_142b533e0 {
// src: PC_PDB_2019 0x1429a4510: fInvisibilityMaxRefraction. One definition, two functions: its dynamic initializer 0x1429a4510 and its atexit
// destructor 0x142b533e0.
SettingT<GameSettingCollection> fInvisibilityMaxRefraction("fInvisibilityMaxRefraction", 1.0f);
}   // namespace f4m_142b533e0

// @f4 0x142b53410
// `dynamic atexit destructor for 'fInvisibilityMinRefraction''
namespace f4m_142b53420 {
// src: PC_PDB_2019 0x1429a4580: fInvisibilityMinRefraction. One definition, two functions: its dynamic initializer 0x1429a4580 and its atexit
// destructor 0x142b53420.
SettingT<GameSettingCollection> fInvisibilityMinRefraction("fInvisibilityMinRefraction", 0.01f);
}   // namespace f4m_142b53420

// @f4 0x142b53450
// `dynamic atexit destructor for 'fMagicBallMaximumDistance''
namespace f4m_142b53460 {
// src: PC_PDB_2019 0x1429a45f0: fMagicBallMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a45f0 and its atexit
// destructor 0x142b53460.
SettingT<GameSettingCollection> fMagicBallMaximumDistance("fMagicBallMaximumDistance", 2000.0f);
}   // namespace f4m_142b53460

// @f4 0x142b53490
// `dynamic atexit destructor for 'fMagicBallOptimalDistance''
namespace f4m_142b534a0 {
// src: PC_PDB_2019 0x1429a4660: fMagicBallOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4660 and its atexit
// destructor 0x142b534a0.
SettingT<GameSettingCollection> fMagicBallOptimalDistance("fMagicBallOptimalDistance", 1000.0f);
}   // namespace f4m_142b534a0

// @f4 0x142b534d0
// `dynamic atexit destructor for 'fMagicBoltMaximumDistance''
namespace f4m_142b534e0 {
// src: PC_PDB_2019 0x1429a46d0: fMagicBoltMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a46d0 and its atexit
// destructor 0x142b534e0.
SettingT<GameSettingCollection> fMagicBoltMaximumDistance("fMagicBoltMaximumDistance", 2000.0f);
}   // namespace f4m_142b534e0

// @f4 0x142b53510
// `dynamic atexit destructor for 'fMagicBoltOptimalDistance''
namespace f4m_142b53520 {
// src: PC_PDB_2019 0x1429a4740: fMagicBoltOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4740 and its atexit
// destructor 0x142b53520.
SettingT<GameSettingCollection> fMagicBoltOptimalDistance("fMagicBoltOptimalDistance", 1000.0f);
}   // namespace f4m_142b53520

// @f4 0x142b53550
// `dynamic atexit destructor for 'fMagicCasterTargetUpdateInterval''
namespace f4m_142b53560 {
// src: PC_PDB_2019 0x1429a47b0: fMagicCasterTargetUpdateInterval. One definition, two functions: its dynamic initializer 0x1429a47b0 and its atexit
// destructor 0x142b53560.
SettingT<GameSettingCollection> fMagicCasterTargetUpdateInterval("fMagicCasterTargetUpdateInterval", 0.25f);
}   // namespace f4m_142b53560

// @f4 0x142b53590
// `dynamic atexit destructor for 'fMagicDefaultCEBarterFactor''
namespace f4m_142b535a0 {
// src: PC_PDB_2019 0x1429a4820: fMagicDefaultCEBarterFactor. One definition, two functions: its dynamic initializer 0x1429a4820 and its atexit
// destructor 0x142b535a0.
SettingT<GameSettingCollection> fMagicDefaultCEBarterFactor("fMagicDefaultCEBarterFactor", 1.0f);
}   // namespace f4m_142b535a0

// @f4 0x142b535d0
// `dynamic atexit destructor for 'fMagicFogMaximumDistance''
namespace f4m_142b535e0 {
// src: PC_PDB_2019 0x1429a4890: fMagicFogMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4890 and its atexit
// destructor 0x142b535e0.
SettingT<GameSettingCollection> fMagicFogMaximumDistance("fMagicFogMaximumDistance", 500.0f);
}   // namespace f4m_142b535e0

// @f4 0x142b53610
// `dynamic atexit destructor for 'fMagicFogOptimalDistance''
namespace f4m_142b53620 {
// src: PC_PDB_2019 0x1429a4900: fMagicFogOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a4900 and its atexit
// destructor 0x142b53620.
SettingT<GameSettingCollection> fMagicFogOptimalDistance("fMagicFogOptimalDistance", 300.0f);
}   // namespace f4m_142b53620

// @f4 0x142b53650
// `dynamic atexit destructor for 'fMagicSprayMaximumDistance''
namespace f4m_142b53660 {
// src: PC_PDB_2019 0x1429a4970: fMagicSprayMaximumDistance. One definition, two functions: its dynamic initializer 0x1429a4970 and its atexit
// destructor 0x142b53660.
SettingT<GameSettingCollection> fMagicSprayMaximumDistance("fMagicSprayMaximumDistance", 1000.0f);
}   // namespace f4m_142b53660

// @f4 0x142b53690
// `dynamic atexit destructor for 'fMagicSprayOptimalDistance''
namespace f4m_142b536a0 {
// src: PC_PDB_2019 0x1429a49e0: fMagicSprayOptimalDistance. One definition, two functions: its dynamic initializer 0x1429a49e0 and its atexit
// destructor 0x142b536a0.
SettingT<GameSettingCollection> fMagicSprayOptimalDistance("fMagicSprayOptimalDistance", 500.0f);
}   // namespace f4m_142b536a0

// @f4 0x142b536d0
// `dynamic atexit destructor for 'iWortcraftMaxEffectsApprentice''
namespace f4m_142b536e0 {
// src: PC_PDB_2019 0x1429a4ab0: iWortcraftMaxEffectsApprentice. One definition, two functions: its dynamic initializer 0x1429a4ab0 and its atexit
// destructor 0x142b536e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsApprentice("iWortcraftMaxEffectsApprentice", 2);
}   // namespace f4m_142b536e0

// @f4 0x142b53710
// `dynamic atexit destructor for 'iWortcraftMaxEffectsExpert''
namespace f4m_142b53720 {
// src: PC_PDB_2019 0x1429a4b10: iWortcraftMaxEffectsExpert. One definition, two functions: its dynamic initializer 0x1429a4b10 and its atexit
// destructor 0x142b53720.
SettingT<GameSettingCollection> iWortcraftMaxEffectsExpert("iWortcraftMaxEffectsExpert", 4);
}   // namespace f4m_142b53720

// @f4 0x142b53750
// `dynamic atexit destructor for 'iWortcraftMaxEffectsJourneyman''
namespace f4m_142b53760 {
// src: PC_PDB_2019 0x1429a4b70: iWortcraftMaxEffectsJourneyman. One definition, two functions: its dynamic initializer 0x1429a4b70 and its atexit
// destructor 0x142b53760.
SettingT<GameSettingCollection> iWortcraftMaxEffectsJourneyman("iWortcraftMaxEffectsJourneyman", 3);
}   // namespace f4m_142b53760

// @f4 0x142b53790
// `dynamic atexit destructor for 'iWortcraftMaxEffectsMaster''
namespace f4m_142b537a0 {
// src: PC_PDB_2019 0x1429a4bd0: iWortcraftMaxEffectsMaster. One definition, two functions: its dynamic initializer 0x1429a4bd0 and its atexit
// destructor 0x142b537a0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsMaster("iWortcraftMaxEffectsMaster", 5);
}   // namespace f4m_142b537a0

// @f4 0x142b537d0
// `dynamic atexit destructor for 'iWortcraftMaxEffectsNovice''
namespace f4m_142b537e0 {
// src: PC_PDB_2019 0x1429a4c30: iWortcraftMaxEffectsNovice. One definition, two functions: its dynamic initializer 0x1429a4c30 and its atexit
// destructor 0x142b537e0.
SettingT<GameSettingCollection> iWortcraftMaxEffectsNovice("iWortcraftMaxEffectsNovice", 1);
}   // namespace f4m_142b537e0

// @f4 0x142b53810
// `dynamic atexit destructor for 'sMagicCastCastWhileShouting''
namespace f4m_142b53820 {
// src: PC_PDB_2019 0x1429a4c90: sMagicCastCastWhileShouting. One definition, two functions: its dynamic initializer 0x1429a4c90 and its atexit
// destructor 0x142b53820.
SettingT<GameSettingCollection> sMagicCastCastWhileShouting("sMagicCastCastWhileShouting", "You cannot cast a spell while shouting");
}   // namespace f4m_142b53820

// @f4 0x142b53850
// `dynamic atexit destructor for 'sMagicCastInsufficientItemCharge''
namespace f4m_142b53860 {
// src: PC_PDB_2019 0x1429a4cf0: sMagicCastInsufficientItemCharge. One definition, two functions: its dynamic initializer 0x1429a4cf0 and its atexit
// destructor 0x142b53860.
SettingT<GameSettingCollection> sMagicCastInsufficientItemCharge("sMagicCastInsufficientItemCharge", "Your item has insufficient charge");
}   // namespace f4m_142b53860

// @f4 0x142b53890
// `dynamic atexit destructor for 'sMagicCastInsufficientMagicka''
namespace f4m_142b538a0 {
// src: PC_PDB_2019 0x1429a4d50: sMagicCastInsufficientMagicka. One definition, two functions: its dynamic initializer 0x1429a4d50 and its atexit
// destructor 0x142b538a0.
SettingT<GameSettingCollection> sMagicCastInsufficientMagicka("sMagicCastInsufficientMagicka", "You don't have enough Magicka");
}   // namespace f4m_142b538a0

// @f4 0x142b538d0
// `dynamic atexit destructor for 'sMagicCastMultiCast''
namespace f4m_142b538e0 {
// src: PC_PDB_2019 0x1429a4db0: sMagicCastMultiCast. One definition, two functions: its dynamic initializer 0x1429a4db0 and its atexit
// destructor 0x142b538e0.
SettingT<GameSettingCollection> sMagicCastMultiCast("sMagicCastMultiCast", "You cannot cast this spell while casting another");
}   // namespace f4m_142b538e0

// @f4 0x142b53910
// `dynamic atexit destructor for 'sMagicCastOKText''
namespace f4m_142b53920 {
// src: PC_PDB_2019 0x1429a4e10: sMagicCastOKText. One definition, two functions: its dynamic initializer 0x1429a4e10 and its atexit
// destructor 0x142b53920.
SettingT<GameSettingCollection> sMagicCastOKText("sMagicCastOKText", "");
}   // namespace f4m_142b53920

// @f4 0x142b53950
// `dynamic atexit destructor for 'sMagicCastPowerUsed''
namespace f4m_142b53960 {
// src: PC_PDB_2019 0x1429a4e70: sMagicCastPowerUsed. One definition, two functions: its dynamic initializer 0x1429a4e70 and its atexit
// destructor 0x142b53960.
SettingT<GameSettingCollection> sMagicCastPowerUsed("sMagicCastPowerUsed", "You can only cast Powers once per day");
}   // namespace f4m_142b53960

// @f4 0x142b53990
// `dynamic atexit destructor for 'sMagicCastRangedUnderwater''
namespace f4m_142b539a0 {
// src: PC_PDB_2019 0x1429a4ed0: sMagicCastRangedUnderwater. One definition, two functions: its dynamic initializer 0x1429a4ed0 and its atexit
// destructor 0x142b539a0.
SettingT<GameSettingCollection> sMagicCastRangedUnderwater("sMagicCastRangedUnderwater", "You cannot cast ranged spells underwater");
}   // namespace f4m_142b539a0

// @f4 0x142b539d0
// `dynamic atexit destructor for 'sMagicCastShoutWhileCasting''
namespace f4m_142b539e0 {
// src: PC_PDB_2019 0x1429a4f30: sMagicCastShoutWhileCasting. One definition, two functions: its dynamic initializer 0x1429a4f30 and its atexit
// destructor 0x142b539e0.
SettingT<GameSettingCollection> sMagicCastShoutWhileCasting("sMagicCastShoutWhileCasting", "You cannot shout while casting a spell");
}   // namespace f4m_142b539e0

// @f4 0x142b53a10
// `dynamic atexit destructor for 'sMagicConcentration''
namespace f4m_142b53a20 {
// src: PC_PDB_2019 0x1429a4f90: sMagicConcentration. One definition, two functions: its dynamic initializer 0x1429a4f90 and its atexit
// destructor 0x142b53a20.
SettingT<GameSettingCollection> sMagicConcentration("sMagicConcentration", "Concentration");
}   // namespace f4m_142b53a20

// @f4 0x142b53a50
// `dynamic atexit destructor for 'sMagicConstantEffect''
namespace f4m_142b53a60 {
// src: PC_PDB_2019 0x1429a4ff0: sMagicConstantEffect. One definition, two functions: its dynamic initializer 0x1429a4ff0 and its atexit
// destructor 0x142b53a60.
SettingT<GameSettingCollection> sMagicConstantEffect("sMagicConstantEffect", "Constant Effect");
}   // namespace f4m_142b53a60

// @f4 0x142b53a90
// `dynamic atexit destructor for 'sMagicDeliveryAimed''
namespace f4m_142b53aa0 {
// src: PC_PDB_2019 0x1429a5050: sMagicDeliveryAimed. One definition, two functions: its dynamic initializer 0x1429a5050 and its atexit
// destructor 0x142b53aa0.
SettingT<GameSettingCollection> sMagicDeliveryAimed("sMagicDeliveryAimed", "Aimed");
}   // namespace f4m_142b53aa0

// @f4 0x142b53ad0
// `dynamic atexit destructor for 'sMagicDeliverySelf''
namespace f4m_142b53ae0 {
// src: PC_PDB_2019 0x1429a50b0: sMagicDeliverySelf. One definition, two functions: its dynamic initializer 0x1429a50b0 and its atexit
// destructor 0x142b53ae0.
SettingT<GameSettingCollection> sMagicDeliverySelf("sMagicDeliverySelf", "Self");
}   // namespace f4m_142b53ae0

// @f4 0x142b53b10
// `dynamic atexit destructor for 'sMagicDeliveryTargetActor''
namespace f4m_142b53b20 {
// src: PC_PDB_2019 0x1429a5110: sMagicDeliveryTargetActor. One definition, two functions: its dynamic initializer 0x1429a5110 and its atexit
// destructor 0x142b53b20.
SettingT<GameSettingCollection> sMagicDeliveryTargetActor("sMagicDeliveryTargetActor", "Target Actor");
}   // namespace f4m_142b53b20

// @f4 0x142b53b50
// `dynamic atexit destructor for 'sMagicDeliveryTargetLocation''
namespace f4m_142b53b60 {
// src: PC_PDB_2019 0x1429a5170: sMagicDeliveryTargetLocation. One definition, two functions: its dynamic initializer 0x1429a5170 and its atexit
// destructor 0x142b53b60.
SettingT<GameSettingCollection> sMagicDeliveryTargetLocation("sMagicDeliveryTargetLocation", "Target Location");
}   // namespace f4m_142b53b60

// @f4 0x142b53b90
// `dynamic atexit destructor for 'sMagicDeliveryTouch''
namespace f4m_142b53ba0 {
// src: PC_PDB_2019 0x1429a51d0: sMagicDeliveryTouch. One definition, two functions: its dynamic initializer 0x1429a51d0 and its atexit
// destructor 0x142b53ba0.
SettingT<GameSettingCollection> sMagicDeliveryTouch("sMagicDeliveryTouch", "Contact");
}   // namespace f4m_142b53ba0

// @f4 0x142b53bd0
// `dynamic atexit destructor for 'sMagicFireAndForget''
namespace f4m_142b53be0 {
// src: PC_PDB_2019 0x1429a5230: sMagicFireAndForget. One definition, two functions: its dynamic initializer 0x1429a5230 and its atexit
// destructor 0x142b53be0.
SettingT<GameSettingCollection> sMagicFireAndForget("sMagicFireAndForget", "Fire and Forget");
}   // namespace f4m_142b53be0

// @f4 0x142b53c10
// `dynamic atexit destructor for 'sMagicProjectileTypeBall''
namespace f4m_142b53c20 {
// src: PC_PDB_2019 0x1429a5290: sMagicProjectileTypeBall. One definition, two functions: its dynamic initializer 0x1429a5290 and its atexit
// destructor 0x142b53c20.
SettingT<GameSettingCollection> sMagicProjectileTypeBall("sMagicProjectileTypeBall", "Ball");
}   // namespace f4m_142b53c20

// @f4 0x142b53c50
// `dynamic atexit destructor for 'sMagicProjectileTypeBolt''
namespace f4m_142b53c60 {
// src: PC_PDB_2019 0x1429a52f0: sMagicProjectileTypeBolt. One definition, two functions: its dynamic initializer 0x1429a52f0 and its atexit
// destructor 0x142b53c60.
SettingT<GameSettingCollection> sMagicProjectileTypeBolt("sMagicProjectileTypeBolt", "Bolt");
}   // namespace f4m_142b53c60

// @f4 0x142b53c90
// `dynamic atexit destructor for 'sMagicProjectileTypeFog''
namespace f4m_142b53ca0 {
// src: PC_PDB_2019 0x1429a5350: sMagicProjectileTypeFog. One definition, two functions: its dynamic initializer 0x1429a5350 and its atexit
// destructor 0x142b53ca0.
SettingT<GameSettingCollection> sMagicProjectileTypeFog("sMagicProjectileTypeFog", "Fog");
}   // namespace f4m_142b53ca0

// @f4 0x142b53cd0
// `dynamic atexit destructor for 'sMagicProjectileTypeSpray''
namespace f4m_142b53ce0 {
// src: PC_PDB_2019 0x1429a53b0: sMagicProjectileTypeSpray. One definition, two functions: its dynamic initializer 0x1429a53b0 and its atexit
// destructor 0x142b53ce0.
SettingT<GameSettingCollection> sMagicProjectileTypeSpray("sMagicProjectileTypeSpray", "Spray");
}   // namespace f4m_142b53ce0

// @f4 0x142b53d10
// `dynamic atexit destructor for 'sMagicSchoolAlteration''
namespace f4m_142b53d20 {
// src: PC_PDB_2019 0x1429a5410: sMagicSchoolAlteration. One definition, two functions: its dynamic initializer 0x1429a5410 and its atexit
// destructor 0x142b53d20.
SettingT<GameSettingCollection> sMagicSchoolAlteration("sMagicSchoolAlteration", "Alteration");
}   // namespace f4m_142b53d20

// @f4 0x142b53d50
// `dynamic atexit destructor for 'sMagicSchoolConjuration''
namespace f4m_142b53d60 {
// src: PC_PDB_2019 0x1429a5470: sMagicSchoolConjuration. One definition, two functions: its dynamic initializer 0x1429a5470 and its atexit
// destructor 0x142b53d60.
SettingT<GameSettingCollection> sMagicSchoolConjuration("sMagicSchoolConjuration", "Conjuration");
}   // namespace f4m_142b53d60

// @f4 0x142b53d90
// `dynamic atexit destructor for 'sMagicSchoolDestruction''
namespace f4m_142b53da0 {
// src: PC_PDB_2019 0x1429a54d0: sMagicSchoolDestruction. One definition, two functions: its dynamic initializer 0x1429a54d0 and its atexit
// destructor 0x142b53da0.
SettingT<GameSettingCollection> sMagicSchoolDestruction("sMagicSchoolDestruction", "Destruction");
}   // namespace f4m_142b53da0

// @f4 0x142b53dd0
// `dynamic atexit destructor for 'sMagicSchoolIllusion''
namespace f4m_142b53de0 {
// src: PC_PDB_2019 0x1429a5530: sMagicSchoolIllusion. One definition, two functions: its dynamic initializer 0x1429a5530 and its atexit
// destructor 0x142b53de0.
SettingT<GameSettingCollection> sMagicSchoolIllusion("sMagicSchoolIllusion", "Illusion");
}   // namespace f4m_142b53de0

// @f4 0x142b53e10
// `dynamic atexit destructor for 'sMagicSchoolRestoration''
namespace f4m_142b53e20 {
// src: PC_PDB_2019 0x1429a5590: sMagicSchoolRestoration. One definition, two functions: its dynamic initializer 0x1429a5590 and its atexit
// destructor 0x142b53e20.
SettingT<GameSettingCollection> sMagicSchoolRestoration("sMagicSchoolRestoration", "Restoration");
}   // namespace f4m_142b53e20

// @f4 0x142b53e50
// `dynamic atexit destructor for 'sMagicTypeAbility''
namespace f4m_142b53e60 {
// src: PC_PDB_2019 0x1429a55f0: sMagicTypeAbility. One definition, two functions: its dynamic initializer 0x1429a55f0 and its atexit
// destructor 0x142b53e60.
SettingT<GameSettingCollection> sMagicTypeAbility("sMagicTypeAbility", "Ability");
}   // namespace f4m_142b53e60

// @f4 0x142b53e90
// `dynamic atexit destructor for 'sMagicTypeAddiction''
namespace f4m_142b53ea0 {
// src: PC_PDB_2019 0x1429a5650: sMagicTypeAddiction. One definition, two functions: its dynamic initializer 0x1429a5650 and its atexit
// destructor 0x142b53ea0.
SettingT<GameSettingCollection> sMagicTypeAddiction("sMagicTypeAddiction", "Addiction");
}   // namespace f4m_142b53ea0

// @f4 0x142b53ed0
// `dynamic atexit destructor for 'sMagicTypeDisease''
namespace f4m_142b53ee0 {
// src: PC_PDB_2019 0x1429a56b0: sMagicTypeDisease. One definition, two functions: its dynamic initializer 0x1429a56b0 and its atexit
// destructor 0x142b53ee0.
SettingT<GameSettingCollection> sMagicTypeDisease("sMagicTypeDisease", "Disease");
}   // namespace f4m_142b53ee0

// @f4 0x142b53f10
// `dynamic atexit destructor for 'sMagicTypeEnchantment''
namespace f4m_142b53f20 {
// src: PC_PDB_2019 0x1429a5710: sMagicTypeEnchantment. One definition, two functions: its dynamic initializer 0x1429a5710 and its atexit
// destructor 0x142b53f20.
SettingT<GameSettingCollection> sMagicTypeEnchantment("sMagicTypeEnchantment", "Enchantment");
}   // namespace f4m_142b53f20

// @f4 0x142b53f50
// `dynamic atexit destructor for 'sMagicTypeLesserPower''
namespace f4m_142b53f60 {
// src: PC_PDB_2019 0x1429a5770: sMagicTypeLesserPower. One definition, two functions: its dynamic initializer 0x1429a5770 and its atexit
// destructor 0x142b53f60.
SettingT<GameSettingCollection> sMagicTypeLesserPower("sMagicTypeLesserPower", "Lesser Power");
}   // namespace f4m_142b53f60

// @f4 0x142b53f90
// `dynamic atexit destructor for 'sMagicTypeLevelled''
namespace f4m_142b53fa0 {
// src: PC_PDB_2019 0x1429a57d0: sMagicTypeLevelled. One definition, two functions: its dynamic initializer 0x1429a57d0 and its atexit
// destructor 0x142b53fa0.
SettingT<GameSettingCollection> sMagicTypeLevelled("sMagicTypeLevelled", "Levelled Spell");
}   // namespace f4m_142b53fa0

// @f4 0x142b53fd0
// `dynamic atexit destructor for 'sMagicTypePoison''
namespace f4m_142b53fe0 {
// src: PC_PDB_2019 0x1429a5830: sMagicTypePoison. One definition, two functions: its dynamic initializer 0x1429a5830 and its atexit
// destructor 0x142b53fe0.
SettingT<GameSettingCollection> sMagicTypePoison("sMagicTypePoison", "Poison");
}   // namespace f4m_142b53fe0

// @f4 0x142b54010
// `dynamic atexit destructor for 'sMagicTypePotion''
namespace f4m_142b54020 {
// src: PC_PDB_2019 0x1429a5890: sMagicTypePotion. One definition, two functions: its dynamic initializer 0x1429a5890 and its atexit
// destructor 0x142b54020.
SettingT<GameSettingCollection> sMagicTypePotion("sMagicTypePotion", "Potion");
}   // namespace f4m_142b54020

// @f4 0x142b54050
// `dynamic atexit destructor for 'sMagicTypePower''
namespace f4m_142b54060 {
// src: PC_PDB_2019 0x1429a58f0: sMagicTypePower. One definition, two functions: its dynamic initializer 0x1429a58f0 and its atexit
// destructor 0x142b54060.
SettingT<GameSettingCollection> sMagicTypePower("sMagicTypePower", "Power");
}   // namespace f4m_142b54060

// @f4 0x142b54090
// `dynamic atexit destructor for 'sMagicTypeScroll''
namespace f4m_142b540a0 {
// src: PC_PDB_2019 0x1429a5950: sMagicTypeScroll. One definition, two functions: its dynamic initializer 0x1429a5950 and its atexit
// destructor 0x142b540a0.
SettingT<GameSettingCollection> sMagicTypeScroll("sMagicTypeScroll", "Scroll");
}   // namespace f4m_142b540a0

// @f4 0x142b540d0
// `dynamic atexit destructor for 'sMagicTypeSpell''
namespace f4m_142b540e0 {
// src: PC_PDB_2019 0x1429a59b0: sMagicTypeSpell. One definition, two functions: its dynamic initializer 0x1429a59b0 and its atexit
// destructor 0x142b540e0.
SettingT<GameSettingCollection> sMagicTypeSpell("sMagicTypeSpell", "Spell");
}   // namespace f4m_142b540e0

// @f4 0x142b54110
// `dynamic atexit destructor for 'sMagicTypeStaffEnchantment''
namespace f4m_142b54120 {
// src: PC_PDB_2019 0x1429a5a10: sMagicTypeStaffEnchantment. One definition, two functions: its dynamic initializer 0x1429a5a10 and its atexit
// destructor 0x142b54120.
SettingT<GameSettingCollection> sMagicTypeStaffEnchantment("sMagicTypeStaffEnchantment", "Staff Enchantment");
}   // namespace f4m_142b54120

// @f4 0x142b54150
// `dynamic atexit destructor for 'sMagicTypeVoicePower''
namespace f4m_142b54160 {
// src: PC_PDB_2019 0x1429a5a70: sMagicTypeVoicePower. One definition, two functions: its dynamic initializer 0x1429a5a70 and its atexit
// destructor 0x142b54160.
SettingT<GameSettingCollection> sMagicTypeVoicePower("sMagicTypeVoicePower", "Voice Power");
}   // namespace f4m_142b54160

// @f4 0x142b54190
// `dynamic atexit destructor for 'sMagicTypeWortcraft''
namespace f4m_142b541a0 {
// src: PC_PDB_2019 0x1429a5ad0: sMagicTypeWortcraft. One definition, two functions: its dynamic initializer 0x1429a5ad0 and its atexit
// destructor 0x142b541a0.
SettingT<GameSettingCollection> sMagicTypeWortcraft("sMagicTypeWortcraft", "Wortcraft");
}   // namespace f4m_142b541a0
