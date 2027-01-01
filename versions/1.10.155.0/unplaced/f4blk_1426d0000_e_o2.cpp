#include "f4_common.h"
#include <algorithm>
#include <utility>


// 1.10.163: 0x1426deb10
namespace f4m_1426deb10 {
int FUN_14259b790(const char* apFirst, const char* apSecond, unsigned __int64 auiCount);   // std::char_traits<char>::compare

// A view of a string: where it is and how long.
struct StringRef_1426deb10 {
    const char* data() const { return pText; }
    unsigned __int64 size() const { return uiLength; }
    int compare(const StringRef_1426deb10& arOther) const
    {
        int iResult = FUN_14259b790(data(), arOther.data(), std::min(size(), arOther.size()));
        if (iResult == 0 && size() != arOther.size())
            return size() > arOther.size() ? 1 : -1;
        return iResult;
    }

    const char* pText;
    unsigned __int64 uiLength;
};

struct ElementNode_1426deb10;

// A node's children: their count and where they are; moving hands them over.
struct ChildArray_1426deb10 {
    ChildArray_1426deb10& operator=(ChildArray_1426deb10&& arOther)
    {
        uiCount = arOther.uiCount;
        pNodes = arOther.pNodes;
        arOther.uiCount = 0;
        arOther.pNodes = 0;
        return *this;
    }

    unsigned __int64 uiCount;
    ElementNode_1426deb10* pNodes;
};

// One node of a parsed reply (0x48 bytes); moving it hands its children over.
struct ElementNode_1426deb10 {
    ElementNode_1426deb10& operator=(ElementNode_1426deb10&& arOther)
    {
        iType = arOther.iType;
        kName = arOther.kName;
        kValue = arOther.kValue;
        uiValue = arOther.uiValue;
        kChildren = std::move(arOther.kChildren);
        pParent = arOther.pParent;
        return *this;
    }

    int iType;                                  // 0x00
    StringRef_1426deb10 kName;                  // 0x08
    StringRef_1426deb10 kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    ChildArray_1426deb10 kChildren;             // 0x30

    ElementNode_1426deb10* pParent;             // 0x40
};

// Orders nodes by their names.
struct NameLess_1426deb10 {
    bool operator()(const ElementNode_1426deb10& arLeft, const ElementNode_1426deb10& arRight) const
    {
        return arLeft.kName.compare(arRight.kName) < 0;
    }
};

void FUN_1426df570(ElementNode_1426deb10* apFirst, __int64 aiHole, __int64 aiTop, ElementNode_1426deb10&& arValue, NameLess_1426deb10 akPred);   // std::_Push_heap

// src: reasoned name 0x1426deb10: std::_Adjust_heap over the nodes ordered by name (Visual C++ 2012 <algorithm>).
void FUN_1426deb10(ElementNode_1426deb10* _First, __int64 _Hole, __int64 _Bottom, ElementNode_1426deb10&& _Val, NameLess_1426deb10 _Pred)
{
    __int64 _Top = _Hole;
    __int64 _Idx = 2 * _Hole + 2;

    for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2) {
        if (_Pred(*(_First + _Idx), *(_First + (_Idx - 1))))
            --_Idx;
        *(_First + _Hole) = std::move(*(_First + _Idx));
        _Hole = _Idx;
    }

    if (_Idx == _Bottom) {
        *(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
        _Hole = _Bottom - 1;
    }
    FUN_1426df570(_First, _Hole, _Top, std::move(_Val), _Pred);
}
}   // namespace f4m_1426deb10
