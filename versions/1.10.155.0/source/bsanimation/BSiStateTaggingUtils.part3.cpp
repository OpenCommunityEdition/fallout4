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
