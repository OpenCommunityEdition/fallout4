#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_wstring.h"

namespace Scaleform { unsigned __int64 SFwcslen(const wchar_t *); }
namespace Scaleform { namespace UTF8Util { __int64 GetLength(const char *, __int64); } }
namespace Scaleform { namespace UTF8Util { unsigned __int64 DecodeString(wchar_t *, const char *, __int64); } }

namespace Scaleform {

WStringBuffer::~WStringBuffer() {
    if (pText != Reserved.pBuffer && pText)
        Memory::pGlobalHeap->Free(pText);
}

WStringBuffer &WStringBuffer::operator=(const WStringBuffer &arWStringBuffer) {
    wchar_t *pText2 = arWStringBuffer.pText;
    unsigned __int64 uiValue = arWStringBuffer.Length == 0xFFFFFFFFFFFFFFFF ? SFwcslen(pText2) : arWStringBuffer.Length;
    if (Resize(uiValue) && uiValue != 0)
        memcpy(pText, pText2, uiValue * 2 + 2);
    return *this;
}

WStringBuffer &WStringBuffer::operator=(const char *apString) {
    __int64 iLength = UTF8Util::GetLength(apString, -1);
    if (Resize(iLength) && iLength != 0)
        UTF8Util::DecodeString(pText, apString, -1);
    return *this;
}

void WStringBuffer::SetString(const wchar_t *apValue, unsigned __int64 aiValue) {
    unsigned __int64 uiValue = aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue;
    if (Resize(uiValue) && uiValue != 0)
        memcpy(pText, apValue, uiValue * 2 + 2);
}

}  // namespace Scaleform
