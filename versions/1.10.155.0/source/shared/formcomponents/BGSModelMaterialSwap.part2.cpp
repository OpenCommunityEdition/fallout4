#include "f4_common.h"
#include "Setting.h"

// @f4 0x140052f20
// BGSModelMaterialSwap::CopyComponent   bgsmodelmaterialswap.cpp:177
namespace f4m_140052f20 {
extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext
{
    int32_t previous;

    AutoMemContext(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previous;
    }
};

// src: RTTI
class BGSMaterialSwap;

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
};

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 0x140052f20
void BGSModelMaterialSwap::CopyComponent(BaseFormComponent* apCopyFC)
{
    AutoMemContext context(0x62);
    TESModel::CopyComponent(apCopyFC);
    BGSModelMaterialSwap* pOther = dynamic_cast<BGSModelMaterialSwap*>(apCopyFC);
    if (pOther) {
        fColorRemappingIndex = pOther->fColorRemappingIndex;
    }
}
}   // namespace f4m_140052f20

// @f4 0x1429a2910
// `dynamic initializer for 'bRenamePropertiesOnMaterialSwap''   bgsmodelmaterialswap.cpp:78
namespace f4m_1429a2920 {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace f4m_1429a2920

// @f4 0x142b52880
// `dynamic atexit destructor for 'bRenamePropertiesOnMaterialSwap''
namespace f4m_142b52890 {
// src: PC_PDB_2019 0x1429a2920: bRenamePropertiesOnMaterialSwap. One definition, two functions: its dynamic initializer 0x1429a2920 and its atexit
// destructor 0x142b52890.
SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap("bRenamePropertiesOnMaterialSwap:General", false);
}   // namespace f4m_142b52890
