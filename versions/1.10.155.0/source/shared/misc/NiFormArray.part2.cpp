#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1401e2190
// NiFormArray::GetIndexForForm   niformarray.cpp:73
namespace f4m_1401e21a0 {
class TESForm;

// A list of forms.  src: modding community (Buffout 4 PDB)
class NiFormArray {
public:
    int32_t GetIndexForForm(TESForm* form);

    void* vtable;  // src: reasoned
    TESForm** forms;  // src: reasoned
    uint32_t capacity;  // src: reasoned
    uint32_t count;  // src: reasoned
};

// The form's index, or -1.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int32_t NiFormArray::GetIndexForForm(TESForm* form)
{
    if (form && count) {
        for (uint32_t i = 0; i < count; ++i) {
            if (forms[i] == form) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace f4m_1401e21a0
