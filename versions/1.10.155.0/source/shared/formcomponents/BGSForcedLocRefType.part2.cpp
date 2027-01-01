#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>

// @f4 0x140049dc0
// BGSForcedLocRefType::InitComponent   bgsforcedlocreftype.cpp:68
namespace f4m_140049dc0 {
extern "C" uint64_t TESForm_GetFile(void*, int32_t);
extern "C" void TESForm_AddCompileIndex(uint32_t*, uint64_t);
class BGSLocationRefType : public TESForm { public: virtual ~BGSLocationRefType() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
struct S { char pad[8]; void* f8; };
void BGSForcedLocRefType_InitComponent(S* self, void* p)
{
    uint32_t v = *(uint32_t*)((uint8_t*)self + 8);
    if (!v || !p)
        return;
    uint64_t a = TESForm_GetFile(p, -1);
    TESForm_AddCompileIndex(&v, a);
    TESForm* f = TESForm_GetFormByNumericID(v);
    self->f8 = dynamic_cast<BGSLocationRefType*>(f);
}
}   // namespace f4m_140049dc0

// @f4 0x140049e30
// BGSForcedLocRefType::CopyComponent   bgsforcedlocreftype.cpp:79
namespace f4m_140049e30 {
void BGSForcedLocRefType_CopyComponent(void* self, void* arg)
{
    void** vt = *(void***)arg;
    uint32_t r = ((uint32_t (*)(void*))vt[1])(arg);
    if (r == 0x524c4643) {
        *(void**)((char*)self + 8) = *(void**)((char*)arg + 8);
    }
}
}   // namespace f4m_140049e30
