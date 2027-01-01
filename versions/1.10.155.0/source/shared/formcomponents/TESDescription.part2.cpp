#include "f4_common.h"


// @f4 0x14014fa50
// TESDescription::CopyComponent   tesdescription.cpp:129
namespace f4m_14014fa60 {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

class BaseFormComponent {
public:
    virtual void Slot0();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: reasoned (stand-in layout)
class TESDescription : public BaseFormComponent {
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t DescriptionText;
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 0x14014fa60
void TESDescription::CopyComponent(BaseFormComponent* apCopyFC) {
    MemoryContextScope scope(0x62);
    TESDescription* pCopy = dynamic_cast<TESDescription*>(apCopyFC);
    if (pCopy) {
        DescriptionText = pCopy->DescriptionText;
        uiFileOffset = pCopy->uiFileOffset;
        uiChunkOffset = pCopy->uiChunkOffset;
    }
}
}   // namespace f4m_14014fa60
