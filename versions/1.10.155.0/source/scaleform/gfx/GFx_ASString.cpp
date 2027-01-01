#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { namespace UTF8Util { __int64 GetLength(const char *, __int64); } }

namespace Scaleform { namespace GFx {

unsigned long ASConstString::HashFunction(const char *apString, unsigned __int64 aiValue) {
    return String::BernsteinHashFunctionCIS(apString, aiValue, 0x1505) & 0xFFFFFF;
}

unsigned int ASConstString::GetLength() const {
    unsigned int uiSize = pNode->Size;
    if ((pNode->HashFlags & 0x8000000) != 0)
        return uiSize;
    __int64 iLength = UTF8Util::GetLength(pNode->pData, uiSize);
    if (static_cast<unsigned int>(iLength) == uiSize)
        pNode->HashFlags |= 0x8000000;
    return static_cast<unsigned int>(iLength);
}

ASStringNode *ASConstString::ToLowerNode() const {
    if (!pNode->pLower)
        pNode->ResolveLowercase_Impl();
    if (!pNode->pLower)
        return pNode->pManager->GetEmptyStringNode();
    return pNode->pLower;
}

bool operator==(ASStringNode *apLhs, const ASStringKey &aRhs) {
    if (apLhs->Size != aRhs.Length)
        return false;
    return strncmp(apLhs->pData, aRhs.pStr, aRhs.Length) == 0;
}

void ASStringManager::ReleaseBuiltinArray(ASStringNodeHolder *apASStringNodeHolder, unsigned int auiValue) {
    for (unsigned int i = 0; i < auiValue; ++i) {
        ASStringNode *pNode = apASStringNodeHolder[i].pNode;
        --pNode->RefCount;
        if (pNode->RefCount == 0)
            pNode->ReleaseNode();
        apASStringNodeHolder[i].pNode = 0;
    }
}

}}  // namespace Scaleform::GFx
