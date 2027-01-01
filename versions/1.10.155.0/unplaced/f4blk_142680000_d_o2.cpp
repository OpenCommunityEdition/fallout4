#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <utility>
#include <vector>


// 1.10.163: 0x14268d080
namespace f4m_14268d080 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_14268d080(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_14268d080

// 1.10.163: 0x14268d550
namespace f4m_14268d550 {
extern "C" void FUN_14268c030(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_14268d550 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void FUN_14268d550(Cls_14268d550* self)
{
    if (self == nullptr) {
        return;
    }
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    FUN_14268c030(rbx);
                }
                rbx += 0x4bd8;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_14268d550

// 1.10.163: 0x14268d5d0
namespace f4m_14268d5d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14268d550();

void FUN_14268d5d0(void)
{
    FUN_14268d550();
    return;
}
}   // namespace f4m_14268d5d0

// 1.10.163: 0x14268d5e0
namespace f4m_14268d5e0 {
namespace std {
// src: MSVC 2012 runtime
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// A std::vector of pointers as MSVC 2012 writes it; its out-of-line members keep their addresses.
// src: MSVC 2012 <vector> (reserve, push_back, _Inside)
template <class T>
class Unknown14268d5e0Vector {
public:
    size_t capacity() const { return m_pEnd - m_pFirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }

    void clear() { m_pLast = m_pFirst; }

    void reserve(size_t auiCount)
    {
        if (capacity() < auiCount) {
            if (max_size() < auiCount) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(auiCount);
        }
    }

    bool _Inside(const T* apValue) const { return apValue < m_pLast && m_pFirst <= apValue; }

    void push_back(const T& arValue)
    {
        if (_Inside(&arValue)) {
            size_t uiIndex = &arValue - m_pFirst;
            if (m_pLast == m_pEnd) {
                FUN_142626cf0(1);
            }
            ::new (static_cast<void*>(m_pLast)) T(m_pFirst[uiIndex]);
            ++m_pLast;
        } else {
            if (m_pLast == m_pEnd) {
                FUN_142626cf0(1);
            }
            ::new (static_cast<void*>(m_pLast)) T(arValue);
            ++m_pLast;
        }
    }

    // vector::_Reallocate.
    void FUN_142626b60(size_t auiCount);
    // vector::_Reserve.
    void FUN_142626cf0(size_t auiCount);

    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
};

namespace bnet {

// One element of a parsed reply.  src: bnet SDK (mangled names), layout from the code
class ElementNode {
public:
    enum ErrorCode {
        kOK = 0
    };

    // Finds the named child element of the given kind.
    ErrorCode FUN_14269fb20(const char* apName, const ElementNode*& arpChild, int aiKind) const;

    // Collects the children of the named array element (ElementNode::GetElementNodeArray for a std::vector).
    ErrorCode FUN_14268d5e0(const char* apName, Unknown14268d5e0Vector<const ElementNode*>& arNodes) const;

    // The children of an array element.
    struct Children {
        const ElementNode* begin() const { return pData; }
        const ElementNode* end() const { return pData + uiCount; }
        size_t size() const { return uiCount; }

        size_t uiCount;             // 30
        const ElementNode* pData;   // 38
    };

    char acHeader[0x30];
    Children m_kChildren;           // 30
    uint64_t m_uiUnused40;
};

// Collects the children of the named array element.
// src: reasoned from the code (bnet SDK ElementNode::GetElementNodeArray<std::vector>)
ElementNode::ErrorCode ElementNode::FUN_14268d5e0(const char* apName, Unknown14268d5e0Vector<const ElementNode*>& arNodes) const
{
    arNodes.clear();
    const ElementNode* pArray;
    ErrorCode eResult = FUN_14269fb20(apName, pArray, 2);
    if (eResult == kOK) {
        const ElementNode* pChild = pArray->m_kChildren.begin();
        arNodes.reserve(pArray->m_kChildren.size());
        for (; pChild != pArray->m_kChildren.end(); ++pChild) {
            arNodes.push_back(pChild);
        }
    }
    return eResult;
}

}  // namespace bnet
}   // namespace f4m_14268d5e0

// 1.10.163: 0x14268d950
namespace f4m_14268d950 {
// src: PC_PDB_2019 0x14268d950
// Copies a range of entries that each hold a key and two fixed-capacity strings.
template<unsigned long long N>
struct FixedStr
{
    char* pStart;
    char* pCur;
    char* pAlloc;
    unsigned long long uiLen;
    char acBuf[N];

    const char* Data() const { const char* p = pStart; if (pAlloc != p) return p; return acBuf; }
    void Clear() { uiLen = 0; acBuf[0] = 0; pCur = pStart; }
    void Append(const char* apData, unsigned long long auiLen);
    FixedStr& operator=(const FixedStr& arOther)
    {
        Clear();
        unsigned long long uiOtherLen = arOther.uiLen;
        Append(arOther.Data(), uiOtherLen);
        return *this;
    }
};

void FUN_1426715f0(FixedStr<200>* apThis, const char* apData, unsigned long long auiLen);
void FUN_142691140(FixedStr<1000>* apThis, const char* apData, unsigned long long auiLen);

template<> inline void FixedStr<200>::Append(const char* apData, unsigned long long auiLen) { FUN_1426715f0(this, apData, auiLen); }
template<> inline void FixedStr<1000>::Append(const char* apData, unsigned long long auiLen) { FUN_142691140(this, apData, auiLen); }

struct Entry
{
    int iKey;
    FixedStr<200> kName;
    FixedStr<1000> kValue;
};

Entry* FUN_14268d950(const Entry* apFirst, const Entry* apLast, Entry* apDest)
{
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268d950

// 1.10.163: 0x14268da50
namespace f4m_14268da50 {
void FUN_1425ab850(void*, const void*, void*);
void FUN_142690f50(void*, const char*, size_t);

struct StringMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x28];

    StringMember& operator=(const StringMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        FUN_1425ab850(this, rhs.limit == rhs.data ? (const void*)rhs.buffer : rhs.data, rhs.length);
        return *this;
    }
};

struct BufferMember
{
    void* data;
    void* size;
    void* limit;
    void* length;
    char buffer[0x18];

    BufferMember& operator=(const BufferMember& rhs)
    {
        length = 0;
        buffer[0] = 0;
        size = data;
        void* pData = rhs.data;
        void* pLength = rhs.length;
        FUN_142690f50(this, rhs.limit == pData ? rhs.buffer : (const char*)rhs.data, (size_t)pLength);
        return *this;
    }
};

struct FieldData
{
    StringMember name;
    BufferMember value;
    char rest[0x118];

    FieldData& operator=(const FieldData& rhs)
    {
        name = rhs.name;
        value = rhs.value;
        return *this;
    }
};

FieldData* FUN_14268da50(FieldData* first, FieldData* last, FieldData* dest)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}
}   // namespace f4m_14268da50

// 1.10.163: 0x14268db30
namespace f4m_14268db30 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// The map's DynFixedString_1426123e0: a FixedString of 16 characters (heap vector, length, characters in place).
class DynFixedString_1426123e0 {
public:
    DynFixedString_1426123e0& operator=(const DynFixedString_1426123e0& arOther) {
        Clear();
        Append(arOther.c_str(), arOther.size());
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    void Append(const char* apText, unsigned __int64 auiLength);

private:
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[16];
};

// An optional value: the value and whether it holds one.
template <class T>
struct Optional_14268db30 {
    Optional_14268db30& operator=(const Optional_14268db30& arOther) {
        if (bEngaged) {
            if (arOther.bEngaged) {
                Value() = arOther.Value();
            } else {
                Value().~T();
                bEngaged = false;
            }
        } else if (arOther.bEngaged) {
            ::new (&Value()) T(arOther.Value());
            bEngaged = true;
        }
        return *this;
    }
    T& Value() { return *reinterpret_cast<T*>(acValue); }
    const T& Value() const { return *reinterpret_cast<const T*>(acValue); }

    __declspec(align(8)) unsigned char acValue[sizeof(T)];
    bool bEngaged;
};

// The part of a record assigned out of line (0x240 bytes).
struct Details_14268db30 {
    Details_14268db30& FUN_1426122e0(const Details_14268db30& arOther);   // its copy assignment

    unsigned char acData[0x240];
};

// One 0x298-byte record, assigned member by member.
struct Record_14268db30 {
    Record_14268db30& operator=(const Record_14268db30& arOther) {
        iId = arOther.iId;
        kName = arOther.kName;
        kDetails.FUN_1426122e0(arOther.kDetails);
        iValue = arOther.iValue;
        bFlag = arOther.bFlag;
        kOptional = arOther.kOptional;
        return *this;
    }

    __int64 iId;                                   // 0x000
    DynFixedString_1426123e0 kName;                // 0x008
    Details_14268db30 kDetails;                    // 0x038
    __int64 iValue;                                // 0x278
    bool bFlag;                                    // 0x280
    Optional_14268db30<unsigned __int64> kOptional;  // 0x288
};

// src: reasoned name 0x14268db30: std::copy's loop over 0x298-byte records (each assigned member by member).
Record_14268db30* FUN_14268db30(const Record_14268db30* apFirst, const Record_14268db30* apLast, Record_14268db30* apDest) {
    for (; apFirst != apLast; ++apDest, ++apFirst)
        *apDest = *apFirst;
    return apDest;
}
}   // namespace f4m_14268db30
