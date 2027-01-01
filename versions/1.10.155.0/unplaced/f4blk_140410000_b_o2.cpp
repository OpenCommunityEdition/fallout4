#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"


// 1.10.163: 0x14041be80
namespace f4m_14041be80 {
struct Form;
struct FormResolver;

struct FormEntry
{
    Form* form;
    uintptr_t value;
};

void* FUN_1400ba4a0(FormResolver* resolver, FormEntry* entry, bool resolve);

struct FormMatch
{
    bool* matched;
    Form* const* target;

    void Apply(const FormEntry& entry)
    {
        *matched = entry.form == *target;
    }
};

struct FormVisitor
{
    FormMatch* match;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t Visit(FormEntry& entry)
    {
        FUN_1400ba4a0(resolver, &entry, *resolve);
        FormMatch* predicate = match;
        predicate->Apply(entry);
        return *predicate->matched ? 1u : 0u;
    }
};

struct FormArray
{
    uint32_t capacityAndFlags;
    union
    {
        FormEntry inlineEntry;
        FormEntry* allocatedEntries;
    };
    uint32_t count;

    FormEntry* IteratorAt(uint32_t index)
    {
        if (!count)
            return 0;
        FormEntry* entries = capacityAndFlags & 0x80000000u ? &inlineEntry : allocatedEntries;
        return entries + index;
    }

    uint32_t FUN_14041be80(FormVisitor& visitor);
};

uint32_t FormArray::FUN_14041be80(FormVisitor& visitor)
{
    FormEntry* entry = IteratorAt(0);
    FormEntry* end = IteratorAt(count);
    uint32_t status = 1;
    for (; entry != end; ++entry)
    {
        status = visitor.Visit(*entry);
        if (status != 1)
            break;
    }
    return status;
}
}   // namespace f4m_14041be80
