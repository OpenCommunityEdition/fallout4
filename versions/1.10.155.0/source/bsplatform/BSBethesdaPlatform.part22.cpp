#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>

// @f4 0x142572dc0
// BSPlatform::BSBethesdaPlatform::Logout   bsbethesdaplatform.cpp:548
namespace f4m_142572dd0 {
struct FUN_142572dd0_Target
{
    uint8_t unk00[0x9];
    uint8_t flag;
    uint8_t unk0a[0x90];
    void* unk0a0;
};

extern "C" int32_t BSPlatform_BSBNetAccountManager_Logout(void* self);

extern "C" int32_t BSPlatform_BSBethesdaPlatform_Logout(FUN_142572dd0_Target* self)
{
    if (self->flag != 0)
    {
        if (self->unk0a0 != nullptr)
        {
            return BSPlatform_BSBNetAccountManager_Logout(self->unk0a0);
        }

        return 6;
    }

    return 5;
}
}   // namespace f4m_142572dd0

// @f4 0x142572df0
// BSPlatform::BSBethesdaPlatform::GetDefaultNewsOptIn   bsbethesdaplatform.cpp:575
namespace f4m_142572e00 {
extern const char DAT_142c4bb83;
extern const char* bnet_CountryEnumToString(uint32_t id);

struct LocalizedForm_142572e00
{
    uint8_t unk00[0x80];
    const char* name;
    uint16_t nameLength;
};

static inline const char* nameOf_142572e00(LocalizedForm_142572e00* form)
{
    return form->name != 0 ? form->name : &DAT_142c4bb83;
}

bool BSPlatform_BSBethesdaPlatform_GetDefaultNewsOptIn(LocalizedForm_142572e00* form)
{
    bool result = false;
    if (form->nameLength != 0) {
        if (_stricmp(nameOf_142572e00(form), bnet_CountryEnumToString(0xe2)) == 0 || _stricmp(nameOf_142572e00(form), bnet_CountryEnumToString(0x1d)) == 0 || _stricmp(nameOf_142572e00(form), bnet_CountryEnumToString(0xaf)) == 0 || _stricmp(nameOf_142572e00(form), bnet_CountryEnumToString(0xd9)) == 0)
            result = true;
    }
    return result;
}
}   // namespace f4m_142572e00

// @f4 0x142572f30
// BSPlatform::BSBethesdaPlatform::CreateQuickAccountAsync   bsbethesdaplatform.cpp:680
namespace f4m_142572f40 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountInfo;

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142572f40
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->CreateQuickAccountAsync(arAccountInfo, aCallback);
        return id;
    }
}
}   // namespace f4m_142572f40
