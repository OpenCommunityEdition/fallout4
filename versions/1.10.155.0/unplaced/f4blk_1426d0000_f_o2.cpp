#include "f4_common.h"
#include <stdint.h>
#include <algorithm>
#include <utility>


// 1.10.163: 0x1426df1f0
namespace f4m_1426df1f0 {
struct Entry_1426df1f0 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
};
struct Predicate_1426df1f0 { char value; };
void FUN_1426df150(Entry_1426df1f0*, Entry_1426df1f0*, Entry_1426df1f0*, Predicate_1426df1f0);

void FUN_1426df1f0(Entry_1426df1f0* first, Entry_1426df1f0* middle, Entry_1426df1f0* last, Predicate_1426df1f0 comp)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_1426df150(first, first + step, first + 2 * step, comp);
        FUN_1426df150(middle - step, middle, middle + step, comp);
        FUN_1426df150(last - 2 * step, last - step, last, comp);
        FUN_1426df150(first + step, middle, last - step, comp);
    } else {
        FUN_1426df150(first, middle, last, comp);
    }
}
}   // namespace f4m_1426df1f0

// 1.10.163: 0x1426df310
namespace f4m_1426df310 {
struct FUN_1426df310_Entry
{
    uint32_t field00;
    uint32_t pad04;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
};

FUN_1426df310_Entry* FUN_1426df310(FUN_1426df310_Entry* begin, FUN_1426df310_Entry* end, FUN_1426df310_Entry* out)
{
    if (begin != end)
    {
        uint8_t* src = (uint8_t*)end + 0x30;
        FUN_1426df310_Entry* srcElem = end;
        FUN_1426df310_Entry* dstElem = out;
        ptrdiff_t delta = (uint8_t*)end - (uint8_t*)out - 0x18;
        uint64_t zero = 0;
        uint64_t* dst = &dstElem->field18;

        do
        {
            src -= 0x48;
            --srcElem;
            --dstElem;
            --out;

            dst = &dstElem->field18;

            out->field00 = *(uint32_t*)((uint8_t*)dst + delta);
            dstElem->field08 = *(uint64_t*)(src - 0x28);
            dst[-1] = *(uint64_t*)(src - 0x20);
            dst[0] = *(uint64_t*)(src - 0x18);
            dst[1] = *(uint64_t*)(src - 0x10);
            dst[2] = *(uint64_t*)(src - 8);
            dst[3] = *(uint64_t*)(src);
            dst[4] = *(uint64_t*)(src + 8);
            *(uint64_t*)(src) = zero;
            *(uint64_t*)(src + 8) = zero;
            dst[5] = srcElem->field40;
        } while ((uint8_t*)dst + delta != (uint8_t*)begin);
    }
    return out;
}
}   // namespace f4m_1426df310

// 1.10.163: 0x1426df570
namespace f4m_1426df570 {
int FUN_14259b790(const void* a, const void* b, unsigned __int64 n);

namespace bnet {

class NodeChildren
{
public:
    NodeChildren& operator=(NodeChildren&& rhs)
    {
        m_pBegin = rhs.m_pBegin;
        m_pEnd = rhs.m_pEnd;
        rhs.m_pBegin = 0;
        rhs.m_pEnd = 0;
        return *this;
    }

    void* m_pBegin;
    void* m_pEnd;
};

class ElementNode
{
public:
    ElementNode& operator=(ElementNode&& rhs)
    {
        m_uiType = rhs.m_uiType;
        m_pKey = rhs.m_pKey;
        m_uiKeyLength = rhs.m_uiKeyLength;
        m_uiValue0 = rhs.m_uiValue0;
        m_uiValue1 = rhs.m_uiValue1;
        m_uiValue2 = rhs.m_uiValue2;
        m_kChildren = static_cast<NodeChildren&&>(rhs.m_kChildren);
        m_uiFlags = rhs.m_uiFlags;
        return *this;
    }

    unsigned __int64 KeyLength() const { return m_uiKeyLength; }

    unsigned int m_uiType;
    const char* m_pKey;
    unsigned __int64 m_uiKeyLength;
    unsigned __int64 m_uiValue0;
    unsigned __int64 m_uiValue1;
    unsigned __int64 m_uiValue2;
    NodeChildren m_kChildren;
    unsigned __int64 m_uiFlags;
};

}

struct lessThanKey
{
    static int Compare(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight)
    {
        int iResult = FUN_14259b790(kLeft.m_pKey, kRight.m_pKey, std::min(kLeft.KeyLength(), kRight.KeyLength()));
        if (iResult == 0)
        {
            if (kLeft.m_uiKeyLength != kRight.m_uiKeyLength)
                return kLeft.m_uiKeyLength > kRight.m_uiKeyLength ? 1 : -1;
        }
        return iResult;
    }

    bool operator()(const bnet::ElementNode& kLeft, const bnet::ElementNode& kRight) const
    {
        return Compare(kLeft, kRight) < 0;
    }
};

void FUN_1426df570(bnet::ElementNode* pFirst, __int64 lHole, __int64 lTop, bnet::ElementNode&& kVal)
{
    lessThanKey kPred;
    __int64 lIdx = (lHole - 1) / 2;
    while (lTop < lHole && kPred(*(pFirst + lIdx), kVal))
    {
        *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(*(pFirst + lIdx));
        lHole = lIdx;
        lIdx = (lHole - 1) / 2;
    }
    *(pFirst + lHole) = static_cast<bnet::ElementNode&&>(kVal);
}
}   // namespace f4m_1426df570

// 1.10.163: 0x1426df8c0
namespace f4m_1426df8c0 {
struct HeapElem { char unk00[0x48]; };
struct HeapPred { };
void FUN_1426df460(HeapElem* first, HeapElem* last, HeapPred pred, int iZero);
// src: PC_PDB_2019 0x1426df8c0
void FUN_1426df8c0(HeapElem* first, HeapElem* last, HeapPred pred)
{
    while (last - first > 1)
    {
        FUN_1426df460(first, last, pred, 0);
        --last;
    }
}
}   // namespace f4m_1426df8c0
