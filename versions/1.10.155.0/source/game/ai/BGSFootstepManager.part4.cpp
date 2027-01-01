#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140e8f940
// <lambda_c1bcd173dcbcd77def9afa440c2e39a4>::operator()   bgsfootstepmanager.cpp:31
namespace f4m_140e8f950 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t lambda_c1bcd173_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(arg2 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl(reinterpret_cast<uintptr_t>(DAT_143795270), arg2 + 0x20, arg2 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f950

// @f4 0x140e8f9a0
// <lambda_c1bcd173dcbcd77def9afa440c2e39a4>::<helper_func_cdecl>   bgsfootstepmanager.cpp:38
namespace f4m_140e8f9b0 {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl(uint64_t, uint64_t, uint64_t);

extern unsigned char DAT_143795270[];

uint32_t lambda_c1bcd173(uint64_t arg1)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(arg1 + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl(reinterpret_cast<uintptr_t>(DAT_143795270), arg1 + 0x20, arg1 + 0x20);
        }
    }
    return 1;
}
}   // namespace f4m_140e8f9b0

// @f4 0x140e8fb00
// TESDataHandler::ForEachFormOfType<<lambda_c1bcd173dcbcd77def9afa440c2e39a4> >   tesdatahandler.h:413
namespace f4m_140e8fb10 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0xc];
    uint8_t extra[0x10];
};

struct ExtraList;
int32_t BSFixedString_QLength(ExtraList* list);
extern uint8_t DAT_143795270;
void BSTScatterTableBase_SetAtImpl(uint8_t* registry, ExtraList* first, ExtraList* second);

struct FormArray {
    struct iterator {
        explicit iterator(TESForm** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        TESForm* operator*() const { return *current; }
        TESForm** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    TESForm** data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct FormGroups {
    void TESDataHandler_ForEachFormOfType(int32_t group);

    uint8_t unk00[0x68];
    FormArray groups[1];
};

// Registers the extra data of every live form in the group.
void FormGroups::TESDataHandler_ForEachFormOfType(int32_t group) {
    FormArray& forms = groups[group];
    for (FormArray::iterator it = forms.begin(), last = forms.end(); it != last; ++it) {
        TESForm* form = *it;
        if (form && !form->IsDeleted()) {
            ExtraList* extra = reinterpret_cast<ExtraList*>(form->extra);
            if (BSFixedString_QLength(extra)) {
                BSTScatterTableBase_SetAtImpl(&DAT_143795270, extra, extra);
            }
        }
    }
}
}   // namespace f4m_140e8fb10

// @f4 0x142aa9210
// `anonymous namespace'::`dynamic initializer for 'ValidFootstepTags''   bgsfootstepmanager.cpp:20
namespace f4m_142aa9220 {
void destroy_ValidFootstepTags();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidFootstepTags()
{
    atexit_f(destroy_ValidFootstepTags);
}
}   // namespace f4m_142aa9220

// @f4 0x142aa9220
// `anonymous namespace'::`dynamic initializer for 'ValidMidairTags''   bgsfootstepmanager.cpp:21
namespace f4m_142aa9230 {
void destroy_ValidMidairTags();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidMidairTags()
{
    atexit_f(destroy_ValidMidairTags);
}
}   // namespace f4m_142aa9230

// @f4 0x142bdfeb0
// `anonymous namespace'::`dynamic atexit destructor for 'ValidFootstepTags''
namespace f4m_142bdfec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143795270;
void BSTScatterTableBase_dtor(void *object);

void destroy_ValidFootstepTags() { BSTScatterTableBase_dtor(&DAT_143795270); }
}   // namespace f4m_142bdfec0

// @f4 0x142bdfec0
// `anonymous namespace'::`dynamic atexit destructor for 'ValidMidairTags''
namespace f4m_142bdfed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437952a0;
void BSTScatterTableBase_dtor(void *object);

void destroy_ValidMidairTags() { BSTScatterTableBase_dtor(&DAT_1437952a0); }
}   // namespace f4m_142bdfed0
