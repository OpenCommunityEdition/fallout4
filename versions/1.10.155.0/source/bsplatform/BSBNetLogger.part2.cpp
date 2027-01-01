#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1425c3ef0
// BSPlatform::BSAsyncRequestBase::SetName   bsasyncrequest.h:140
namespace f4m_1425c3f00 {
// src: PC_PDB_2019 0x1425c3f00

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

namespace BSCRC32 {
    enum ForceCaseMode {
        FORCE_NONE = 0
    };
    uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, uint32_t auiSeed);
}

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    void SetName(const char* apName);

private:
    uint8_t reserved08[0x28];
    BSFixedString strName;      // 0x30
    uint32_t uiNameCRC;         // 0x38
};

// Stores the request name and caches its CRC for fast lookups.
void BSAsyncRequestBase::SetName(const char* apName) {
    strName = BSFixedString(apName);
    const char* pName = strName.QString();
    BSCRC32::GenerateCRC(uiNameCRC, pName, BSCRC32::FORCE_NONE, 0);
}

}
}   // namespace f4m_1425c3f00
