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

}}  // namespace Scaleform::GFx

bool Scaleform::GFx::ASString::operator<(const Scaleform::GFx::ASString &apArg2) const {
    if (pNode == apArg2.pNode)
        return false;
    unsigned int uiValue = apArg2.pNode->Size;
    unsigned int uiOtherValue = pNode->Size;
    int iValue = memcmp(pNode->pData, apArg2.pNode->pData, pNode->Size < apArg2.pNode->Size ? pNode->Size : apArg2.pNode->Size);
    if (iValue)
        return iValue < 0;
    return uiOtherValue < uiValue;
}

namespace Scaleform { namespace GFx {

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

}}  // namespace Scaleform::GFx

void Scaleform::GFx::ASString::operator=(const char *pstr) {
    ASStringManager *pmgr = pNode->pManager;
    unsigned __int64 len = strlen(pstr);
    ASStringNode *pnew = pmgr->CreateStringNode(pstr, len);
    ++pnew->RefCount;
    ASStringNode *pold = pNode;
    if (!--pold->RefCount)
        pold->ReleaseNode();
    pNode = pnew;
}

void Scaleform::GFx::ASString::Append(const char *apArg2, unsigned __int64 apArg3) {
    ASStringManager *hoist = pNode->pManager;
    ASStringNode *pASStringNode = hoist->CreateStringNode(pNode->pData, pNode->Size, apArg2, apArg3);
    ++pASStringNode->RefCount;
    ASStringNode *pOtherASStringNode = pNode;
    if (!--pNode->RefCount) {
        pOtherASStringNode->ReleaseNode();
        pNode = pASStringNode;
        return;
    }
    pNode = pASStringNode;
}

void Scaleform::GFx::ASString::Append(const Scaleform::GFx::ASString &apArg2) {
    ASStringManager *t = pNode->pManager;
    ASStringNode *pASStringNode = t->CreateStringNode(pNode->pData, pNode->Size, apArg2.pNode->pData, apArg2.pNode->Size);
    ++pASStringNode->RefCount;
    ASStringNode *pOtherASStringNode = pNode;
    if (!--pNode->RefCount)
        pOtherASStringNode->ReleaseNode();
    pNode = pASStringNode;
}

Scaleform::GFx::ASStringNode *Scaleform::GFx::ASConstString::AppendStringNode(const Scaleform::GFx::ASConstString &apArg2) const {
    ASStringManager *hoist = pNode->pManager;
    ASStringNode *pASStringNode = hoist->CreateStringNode(pNode->pData, pNode->Size, apArg2.pNode->pData, apArg2.pNode->Size);
    if (pNode->HashFlags & 0x8000000 && apArg2.pNode->HashFlags & 0x8000000)
        pASStringNode->HashFlags |= 0x8000000;
    return pASStringNode;
}

namespace Scaleform { namespace GFx {

bool operator==(ASStringNode *apLhs, const ASStringKey &aRhs) {
    if (apLhs->Size != aRhs.Length)
        return false;
    return strncmp(apLhs->pData, aRhs.pStr, aRhs.Length) == 0;
}

}}  // namespace Scaleform::GFx

Scaleform::GFx::ASStringNode *Scaleform::GFx::ASStringManager::CreateStringNode(const char *pstr) {
    if (!pstr)
        return &EmptyStringNode;
    return CreateStringNode(pstr, strlen(pstr));
}

namespace Scaleform { namespace GFx {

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
