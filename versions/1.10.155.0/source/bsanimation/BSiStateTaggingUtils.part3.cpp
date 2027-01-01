#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1418b0ff0
// BSiStateTaggingUtils::TagStateMachinesForiState   bsistatetaggingutils.cpp:92
namespace f4m_1418b1000 {
// The iStateTaggingFunctor vtable.  src: RTTI (??_7iStateTaggingFunctor...)
extern "C" char DAT_142dce638[];

// The tagging functor.  src: PC_PDB_2019
struct iStateTaggingFunctor
{
    void* m_pVtable;   // 0x00
};

// The tagging parameters.  src: PC_PDB_2019
struct TaggingConfiguration
{
    float m_f0;            // 0x00
    unsigned char m_b4;    // 0x04
    unsigned char m_b5;    // 0x05
    unsigned char m_b6;    // 0x06
    unsigned char m_b7;    // 0x07
    unsigned char m_b8;    // 0x08
    unsigned char m_b9;    // 0x09
    unsigned char m_bA;    // 0x0a
    unsigned char m_bB;    // 0x0b
    unsigned char m_bC;    // 0x0c
};

// Runs the graph inspection.  src: PC_PDB_2019
extern "C" bool BShkbUtils_GraphInspection(TaggingConfiguration* a1, void* a2, iStateTaggingFunctor* a3);

// Tags the state machines for the character.
// src: PC_PDB_2019
bool BSiStateTaggingUtils_TagStateMachinesForiState(void* arCharacterToLink)
{
    TaggingConfiguration taggingConfiguration;
    taggingConfiguration.m_f0 = 0.0f;
    taggingConfiguration.m_b4 = 0;
    taggingConfiguration.m_b5 = 1;
    taggingConfiguration.m_b6 = 1;
    taggingConfiguration.m_b7 = 1;
    taggingConfiguration.m_b8 = 0;
    taggingConfiguration.m_b9 = 1;
    taggingConfiguration.m_bB = 0;
    taggingConfiguration.m_bC = 0;
    taggingConfiguration.m_bA = 1;

    iStateTaggingFunctor taggingFunctor;
    taggingFunctor.m_pVtable = DAT_142dce638;

    return BShkbUtils_GraphInspection(&taggingConfiguration, arCharacterToLink, &taggingFunctor);
}
}   // namespace f4m_1418b1000

// @f4 0x1418b1060
// <lambda_32d618c3b93023c7dc7a4c80551e128d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1418b1070 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_32d618c3_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1418b1070

// @f4 0x1418b10f0
// <lambda_fc4d154b933763602051642b1c037e80>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1418b1100 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1418b1100 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1418b1100 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1418b1100* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1418b1100* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_fc4d154b_op_call(void* context, Entry1418b1100** item)
{
    EntryManager1418b1100* manager = DAT_1438ccfd0;
    Entry1418b1100* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1418b1100

// @f4 0x1418b1140
// <lambda_fc4d154b933763602051642b1c037e80>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1418b1150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fc4d154b(ManagedObject* const& object)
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
}   // namespace f4m_1418b1150

// @f4 0x1418b1270
// `anonymous namespace'::iStateTaggingFunctor::operator()   bsistatetaggingutils.cpp:68
namespace f4m_1418b1280 {
void iStateTaggingFunctor_op_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (value1 != 0x15) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0x90);
    if (value2 == 0) {
        return;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x43);
    if (value3 != 4) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value2 + 0x30) = 8;
    return;
}
}   // namespace f4m_1418b1280

// @f4 0x1418b12a0
// `anonymous namespace'::iStateTaggingFunctor::`scalar deleting destructor'
namespace f4m_1418b12b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (.?AViStateTaggingFunctor@?A0x027b6e5d@@; in an anonymous namespace in the original)
class iStateTaggingFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~iStateTaggingFunctor() {}
};

// src: RTTI (slot 0 of iStateTaggingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(iStateTaggingFunctor* object, unsigned int flags)
{
    object->iStateTaggingFunctor::~iStateTaggingFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1418b12b0

// @f4 0x142ae2230
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ae2240 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ae2240
