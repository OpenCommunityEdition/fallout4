#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14007e950
// ContainerItemExtra::Load   containeritemextra.cpp:85
namespace f4m_14007e950 {
extern "C" uint32_t TESFile_GetTESChunk(void*);
extern "C" void TESFile_GetChunkData(void*, void*, uint32_t);
struct Parsed { uint32_t a; uint32_t b; float c; };
struct Out { uint64_t a; uint32_t b; char pad[4]; float c; };
bool ContainerItemExtra_Load(Out* out, void* src)
{
    if (!src || TESFile_GetTESChunk(src) != 0x44454f43)
        return false;
    Parsed p;
    TESFile_GetChunkData(src, &p, 12);
    out->a = p.a;
    out->b = p.b;
    out->c = p.c;
    return true;
}
}   // namespace f4m_14007e950

// @f4 0x14007e9c0
// ContainerItemExtra::InitItem   containeritemextra.cpp:112
namespace f4m_14007e9c0 {
class TESFile;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x1a - 0x8];
    uint8_t formType;           // 0x1a
};

class TESGlobal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

struct FormPair_14007e9c0
{
    union
    {
        uint32_t firstId;
        TESForm* first;
    };
    union
    {
        uint32_t secondId;
        TESGlobal* second;
    };

    void ContainerItemExtra_InitItem(TESForm* owner);
};

void FormPair_14007e9c0::ContainerItemExtra_InitItem(TESForm* owner)
{
    if (first)
    {
        uint32_t id = firstId;
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        first = TESForm_GetFormByNumericID(id);
        if (first)
        {
            if (first->formType == 0x2d && second)
            {
                id = secondId;
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                second = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(id));
            }
            return;
        }
    }
    second = 0;
}
}   // namespace f4m_14007e9c0
