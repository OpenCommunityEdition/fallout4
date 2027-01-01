#include "f4_common.h"
#include <new>
#include <xutility>
#include <utility>
#include <vector>
#include <string.h>
#include <algorithm>

// @f4 0x1426d0730
// ??$?RV?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVAssociat
namespace f4m_1426d0740 {
extern void (*DAT_1465a34c0)(void*);   // bnet free hook

namespace bnet {

class ElementNode;

namespace _impl {

template <class T>
class StdAllocator
{
public:
    void deallocate(T* apData) { DAT_1465a34c0(apData); }
};

// A vector with N inline elements (raw storage); the heap vector (begin, end, capacity end) is used once it grows.
template <class T, int N, int GROW, class A>
class FixedVector
{
public:
    FixedVector() : m_pBegin(0), m_pEnd(0), m_pCapacityEnd(0), m_uiCount(0) {}
    ~FixedVector()
    {
        if (m_pBegin)
            A().deallocate(m_pBegin);
    }

    size_t size() const { return m_uiCount; }
    size_t capacity() const { return m_pBegin != m_pEnd ? (size_t)(m_pCapacityEnd - m_pBegin) : N; }
    T* begin() { return m_pBegin != m_pEnd ? m_pBegin : (T*)m_aStorage; }
    T* end() { return m_pBegin != m_pEnd ? m_pBegin + m_uiCount : (T*)m_aStorage + m_uiCount; }

    T* m_pBegin;
    T* m_pEnd;
    T* m_pCapacityEnd;
    size_t m_uiCount;
    unsigned char m_aStorage[sizeof(T) * N];
};

}  // namespace _impl

class ElementNode
{
public:
    enum ErrorCode
    {
        kErrorNone = 0
    };

    // A header template in the game, so its unit sees that it keeps no pointer to arOut; noalias states that
    // here (the game never reloads the node array after later calls).
    template <class V>
    __declspec(noalias) ErrorCode GetElementNodeArray(const char* apName, V& arOut) const;
};

}  // namespace bnet

typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 1, 1, bnet::_impl::StdAllocator<const bnet::ElementNode*> > NodeArray_1426d0740;

// One element of the target array (0x4F8 bytes).
struct Element_1426d0740
{
    uint8_t aData[0x4F8];
};

typedef bnet::_impl::FixedVector<Element_1426d0740, 1, 1, bnet::_impl::StdAllocator<Element_1426d0740> > ElementArray_1426d0740;

void std_vector_reserve(ElementArray_1426d0740* apArray, size_t auiCount);       // heap vector reserve
void impl_FixedVector_emplace_back(ElementArray_1426d0740* apArray);                        // emplace_back
Element_1426d0740* impl_FixedVector_back(ElementArray_1426d0740* apArray);          // back
void detail_FixedString_format(void* apLogger, const char* apFormat, ...);

// Parse state handed to every element reader.
struct JsonContext_1426d0740
{
    const char* pTypeName;               // 00
    const bnet::ElementNode* pNode;      // 08
    uint64_t* pError;                    // 10
    void* pLogger;                       // 18
};

typedef void (*ElementReader_1426d0740)(const bnet::ElementNode* apNode, Element_1426d0740* apOut, uint64_t* apError, void* apLogger);

bool ConversionUtil_ConvertArrayT_operator(JsonContext_1426d0740* apContext, const char* apName, ElementReader_1426d0740 apReader, ElementArray_1426d0740* apOut, bool abOptional)
{
    NodeArray_1426d0740 nodes;
    if (apContext->pNode->GetElementNodeArray(apName, nodes) == bnet::ElementNode::kErrorNone)
    {
        size_t uiCount = nodes.size();
        if (uiCount > apOut->capacity())
            std_vector_reserve(apOut, uiCount);

        for (const bnet::ElementNode** it = nodes.begin(), **itEnd = nodes.end(); it != itEnd; ++it)
        {
            impl_FixedVector_emplace_back(apOut);
            apReader(*it, impl_FixedVector_back(apOut), apContext->pError, apContext->pLogger);
            if (*apContext->pError != 0)
                return false;
        }
    }
    else if (!abOptional)
    {
        detail_FixedString_format(apContext->pLogger, "%s: \"%s\" not found in JSON", apContext->pTypeName, apName);
        *apContext->pError = 0x2000000000005ULL;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d0740

// @f4 0x1426d08c0
// ??$?RV?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVItem@F
namespace f4m_1426d08d0 {
extern void* (__cdecl* impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void std_Uninit_move(const void* apFirst, const void* apLast, void* apDest);

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kArray = 2 };   // guess: the type bnet_ElementNode_GetNodeReference must find

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 1, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext_1426d08d0
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x298-byte records, the first one stored inline.
struct RecordArray_1426d08d0
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn_1426d08d0)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void std_vector_reserve_2(RecordArray_1426d08d0* apArray, uint64_t auiCount);
void impl_FixedVector_emplace_back_2(RecordArray_1426d08d0* apArray);
void detail_FixedString_format(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride298(const uint64_t* apFirst);

bool ConversionUtil_ConvertArrayT_operator_2(ParseContext_1426d08d0* apCtx, const char* apName, RecordFn_1426d08d0 apFn, RecordArray_1426d08d0* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x298) : 1;
        if (kNodes.uiSize > uiCapacity)
            std_vector_reserve_2(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            impl_FixedVector_emplace_back_2(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride298((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        detail_FixedString_format(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d08d0

// @f4 0x1426d0a50
// ??$?RV?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVPrice@VCCS@2@AEAW4BNetError@
namespace f4m_1426d0a60 {
extern void* (__cdecl* impl_Memory_s_allocator)(uint64_t);
extern void (__cdecl* DAT_1465a34c0)(void*);

void std_Uninit_move(const void* apFirst, const void* apLast, void* apDest);

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*); }

namespace bnet
{
    class ElementNode;

    namespace _impl
    {
        template <class T> class StdAllocator {};

        template <class T, unsigned N, bool B, class A>
        class FixedVector
        {
        public:
            T* pFirst;
            T* pLast;
            T* pEnd;
            uint64_t uiSize;
            char aStorage[N * sizeof(T)];   // inline storage for the first N items

            FixedVector() : pFirst(0), pLast(0), pEnd(0), uiSize(0) {}
            ~FixedVector()
            {
                if (pFirst)
                    DAT_1465a34c0(pFirst);
            }

            bool UsesHeap() const { return pFirst != pLast; }
            T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
            T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }
            uint64_t capacity() const { return UsesHeap() ? (uint64_t)(pEnd - pFirst) : N; }

            void clear()
            {
                if (UsesHeap())
                    pLast = pFirst;
                uiSize = 0;
            }

            void reserve(uint64_t auiCount)
            {
                if (auiCount > capacity())
                {
                    if ((uint64_t)(pEnd - pFirst) < auiCount)
                    {
                        if (auiCount > (uint64_t)-1 / sizeof(T))
                            std::_Xlength_error("vector<T> too long");
                        Reallocate(auiCount);
                    }
                }
            }

            void Reallocate(uint64_t auiCount)
            {
                T* pNew = (T*)impl_Memory_s_allocator(auiCount * sizeof(T));
                std_Uninit_move(pFirst, pLast, pNew);
                uint64_t uiOld = pLast - pFirst;
                if (pFirst)
                    DAT_1465a34c0(pFirst);
                pEnd = pNew + auiCount;
                pLast = pNew + uiOld;
                pFirst = pNew;
            }
            void HeapReserve(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pFirst) < auiCount)
                {
                    if (auiCount > (uint64_t)-1 / sizeof(T))
                        std::_Xlength_error("vector<T> too long");
                    Reallocate(auiCount);
                }
            }
            void GrowBy(uint64_t auiCount)
            {
                if ((uint64_t)(pEnd - pLast) < auiCount)
                {
                    if ((uint64_t)-1 / sizeof(T) - (uint64_t)(pLast - pFirst) < auiCount)
                        std::_Xlength_error("vector<T> too long");
                    uint64_t uiWanted = (pLast - pFirst) + auiCount;
                    uint64_t uiCapacity = pEnd - pFirst;
                    uiCapacity = ((uint64_t)-1 / sizeof(T) - uiCapacity / 2 < uiCapacity) ? 0 : uiCapacity + uiCapacity / 2;
                    if (uiCapacity < uiWanted)
                        uiCapacity = uiWanted;
                    Reallocate(uiCapacity);
                }
            }
            void ReserveAndCopy(uint64_t auiCount)
            {
                HeapReserve(auiCount);
                for (uint64_t i = 0; i < uiSize; ++i)
                    HeapPushBack(((T*)aStorage)[i]);
            }
            void HeapPushBack(const T& arValue)
            {
                if (&arValue < pLast && pFirst <= &arValue)
                {
                    uint64_t uiIndex = &arValue - pFirst;
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(pFirst[uiIndex]);
                    ++pLast;
                }
                else
                {
                    if (pLast == pEnd)
                        GrowBy(1);
                    ::new ((void*)pLast) T(arValue);
                    ++pLast;
                }
            }

            void push_back(const T& arValue)
            {
                if (UsesHeap())
                {
                    HeapPushBack(arValue);
                    uiSize = pLast - pFirst;
                }
                else
                {
                    uint64_t uiNewSize = uiSize + 1;
                    if (uiNewSize > N)
                    {
                        ReserveAndCopy(uiNewSize);
                        HeapPushBack(arValue);
                        uiSize = pLast - pFirst;
                    }
                    else
                    {
                        ::new ((void*)((T*)aStorage + uiNewSize - 1)) T(arValue);
                        ++uiSize;
                    }
                }
            }
        };
    }

    class ElementNode
    {
    public:
        enum ErrorCode { kOk = 0 };
        enum Type { kObject = 1, kArray = 2 };   // guess

        uint32_t eType;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiChildCount;
        ElementNode* pChildren;
        uint64_t uiUnknown40;   // meaning unknown

        template <class V>
        ErrorCode GetElementNodeArray(const char* apName, V& arResult) const;
    };

    ElementNode::ErrorCode bnet_ElementNode_GetNodeReference(const ElementNode* apNode, const char* apName, const ElementNode** appResult, ElementNode::Type aeType);

    template <class V>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray(const char* apName, V& arResult) const
    {
        arResult.clear();
        const ElementNode* pArray;
        ErrorCode eError = bnet_ElementNode_GetNodeReference(this, apName, &pArray, kArray);
        if (eError == kOk)
        {
            const ElementNode* pChild = pArray->pChildren;
            arResult.reserve(pArray->uiChildCount);
            for (; pChild != pArray->pChildren + pArray->uiChildCount; ++pChild)
                arResult.push_back(pChild);
        }
        return eError;
    }

    typedef _impl::FixedVector<const ElementNode*, 8, true, _impl::StdAllocator<const ElementNode*> > ElementNodeVector;

}

struct ParseContext_1426d0a60
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Growable array of 0x710-byte records, eight of them stored inline.
struct RecordArray_1426d0a60
{
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;
    uint64_t uiCount;
};

typedef void (*RecordFn_1426d0a60)(const bnet::ElementNode* apNode, uint64_t* apRecord, uint64_t* apErrorOut, void* apLog);

void std_vector_reserve_3(RecordArray_1426d0a60* apArray, uint64_t auiCount);
void impl_FixedVector_emplace_back_3(RecordArray_1426d0a60* apArray);
void detail_FixedString_format(void* apLog, const char* apFormat, const char* apA, const char* apB);
uint64_t LastSlotAddressStride710(const uint64_t* apFirst);

bool ConversionUtil_ConvertArrayT_operator_3(ParseContext_1426d0a60* apCtx, const char* apName, RecordFn_1426d0a60 apFn, RecordArray_1426d0a60* apArray, bool abQuiet)
{
    bnet::ElementNodeVector kNodes;
    if (apCtx->pNode->GetElementNodeArray(apName, kNodes) == bnet::ElementNode::kOk)
    {
        uint64_t uiCapacity = (apArray->pBegin != apArray->pEnd) ? (uint64_t)((apArray->pCapacityEnd - apArray->pBegin) / 0x710) : 8;
        if (kNodes.uiSize > uiCapacity)
            std_vector_reserve_3(apArray, kNodes.uiSize);

        const bnet::ElementNode** ppIt = kNodes.begin();
        const bnet::ElementNode** ppEnd = kNodes.end();
        for (; ppIt != ppEnd; ++ppIt)
        {
            impl_FixedVector_emplace_back_3(apArray);
            apFn(*ppIt, (uint64_t*)LastSlotAddressStride710((const uint64_t*)apArray), apCtx->pErrorOut, apCtx->pLog);
            if (*apCtx->pErrorOut != 0)
                return false;
        }
        return true;
    }

    if (!abQuiet)
    {
        detail_FixedString_format(apCtx->pLog, "%s: \"%s\" not found in JSON", apCtx->pName, apName);
        *apCtx->pErrorOut = 0x2000000000005ull;
        return false;
    }
    return true;
}
}   // namespace f4m_1426d0a60

// @f4 0x1426d1f70
// ?ConvertLocalizationData@Converter@Catalog@VCCS@bnet@@SAXAEBVElementNode@4@AEAVLocalizationData@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426d1f80 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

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
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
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

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// FixedString<char,N,1,1,StdAllocator<char>>: the heap vector, the length and the characters in place.
template <size_t N>
struct FixedStringData_1426d1f80 {
    FixedStringData_1426d1f80() : uiLength(0) { acBuffer[0] = 0; Clear(); }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }
    unsigned __int64 size() const { return uiLength; }
    unsigned __int64 MaxSize() const { return kHeap.capacity() ? kHeap.capacity() - 1 : N - 1; }
    static bool LogEnabled() { return bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= bnet::kLoggerSeverity_Error && bnet_Logger_s_maxDetail >= 0; }

    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// FixedString<char,40,1,1,StdAllocator<char>>.
struct FixedString40_1426d1f80 : FixedStringData_1426d1f80<40> {
    FixedString40_1426d1f80() {}
    FixedString40_1426d1f80(const FixedString40_1426d1f80& arOther) { *this = arOther; }
    FixedString40_1426d1f80& operator=(const FixedString40_1426d1f80& arOther) { Clear(); detail_FixedString_Append(arOther.c_str(), arOther.size()); return *this; }
    FixedString40_1426d1f80& operator=(FixedString40_1426d1f80&& arOther) {
        Clear();
        if (arOther.kHeap.capacity()) {
            kHeap = std::move(arOther.kHeap);
            uiLength = arOther.uiLength;
        } else {
            detail_FixedString_Append(arOther.acBuffer, arOther.uiLength);
        }
        arOther.Clear();
        return *this;
    }
    void detail_FixedString_Append(const char* apText, unsigned __int64 auiLength);   // Append
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString40_1426d1f80::detail_FixedString_Append(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// FixedString<char,300,1,1,StdAllocator<char>>.
struct FixedString300_1426d1f80 : FixedStringData_1426d1f80<300> {
    FixedString300_1426d1f80() {}
    FixedString300_1426d1f80(const FixedString300_1426d1f80& arOther) { *this = arOther; }
    FixedString300_1426d1f80& operator=(const FixedString300_1426d1f80& arOther) { Clear(); detail_FixedString_Append_2(arOther.c_str(), arOther.size()); return *this; }
    void detail_FixedString_Append_2(const char* apText, unsigned __int64 auiLength);   // Append
    template <size_t M>
    void Append(const char (&acText)[M]) { detail_FixedString_Append_2(acText, M - 1); }
};

// Appends text: moves to the heap once the text outgrows the characters in place.
void FixedString300_1426d1f80::detail_FixedString_Append_2(const char* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiNewLength = uiLength + auiLength;
    const bool bDynamic = kHeap.capacity() != 0;
    if (bDynamic || uiNewLength > MaxSize()) {
        kHeap.resize(uiNewLength + 1);
        if (!bDynamic) {
            if (LogEnabled())
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "FixedString size exceeded original capacity, memory will be allocated");
            memcpy(&*kHeap.begin(), acBuffer, uiLength + 1);
            acBuffer[0] = 0;
        }
        memcpy(&*kHeap.begin() + uiLength, apText, auiLength);
        kHeap[uiNewLength] = 0;
        uiLength = uiNewLength;
    } else {
        if (MaxSize() < uiNewLength && LogEnabled())
            bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Source is bigger than available space on buffer");
        const unsigned __int64 uiCopy = std::min(auiLength, MaxSize() - uiLength);
        memcpy(acBuffer + uiLength, apText, uiCopy);
        uiLength += uiCopy;
        acBuffer[uiLength] = 0;
    }
}

// ConvertUTF16toUTF8Code: the code unit of four hex digits.
unsigned short impl_StringUtil_ConvertUTF16toUTF8Code(const char* apHexDigits);

// UTF16toUTF8<FixedString<300>>: decodes \uXXXX escapes into the string, returns the characters it used.
unsigned __int64 impl_StringUtil_UTF16toUTF8(const char* apText, unsigned __int64 auiLength, FixedString300_1426d1f80& arDest)
{
    const char* pEnd = apText + auiLength;
    for (const char* pCur = apText; pCur != pEnd; ++pCur) {
        if (*pCur == '\\' && (unsigned __int64)(pEnd - pCur) >= 6 && pCur[1] == 'u') {
            const char* pHex = pCur + 2;
            const unsigned short uiCode = impl_StringUtil_ConvertUTF16toUTF8Code(pHex);
            if (uiCode < 0x80) {
                char acUtf8[2] = { (char)uiCode, 0 };
                arDest.Append(acUtf8);
            } else if (uiCode < 0x800) {
                char acUtf8[3] = { (char)((uiCode >> 6) | 0xC0), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            } else if ((unsigned short)(uiCode - 0xD800) > 0x7FF) {
                char acUtf8[4] = { (char)((uiCode >> 12) | 0xE0), (char)(((uiCode >> 6) & 0x3F) | 0x80), (char)((uiCode & 0x3F) | 0x80), 0 };
                arDest.Append(acUtf8);
            }
            pCur = pHex + 3;
        } else {
            arDest.detail_FixedString_Append_2(pCur, 1);
        }
    }
    return pEnd - apText;
}

// The character an escape sequence stands for.
char bnet_JsonSubString_GetSpecialChar(char acEscaped);
// The language the session runs in.
unsigned int bnet_GlobalInfo_GetLanguage(void* apScratch);
// The name the catalog uses for a language.
const char* bnet_LanguageEnumToString(int aiLanguage);

// A range of characters in the reply text.
struct StringRef_1426d1f80 {
    StringRef_1426d1f80() : pText(0), uiLength(0) {}
    FixedString40_1426d1f80 bnet_BasicSubString_str() const;   // a FixedString copy of the text

    const char* pText;
    unsigned __int64 uiLength;
};

// One node of a parsed reply (0x48 bytes).
struct ElementNode_1426d1f80 {
    int iType;                                  // 0x00
    StringRef_1426d1f80 kName;                  // 0x08
    StringRef_1426d1f80 kValue;                 // 0x18
    unsigned __int64 uiValue;                   // 0x28
    unsigned __int64 uiChildCount;              // 0x30
    ElementNode_1426d1f80* pChildren;           // 0x38
    unsigned __int64 uiReserved;                // 0x40

    const ElementNode_1426d1f80* begin() const { return pChildren; }
    const ElementNode_1426d1f80* end() const { return pChildren + uiChildCount; }
};

// The text of a string child at a path below a node.
int bnet_ElementNode_GetString(const ElementNode_1426d1f80* apNode, const char* apPath, StringRef_1426d1f80* apValue);

// LocalizationData::FieldData: a field's name and its localized text.
struct StringPair_14268ed30 {
    StringPair_14268ed30() {}
    StringPair_14268ed30(const StringPair_14268ed30& arOther);

    FixedString40_1426d1f80 kName;              // 0x000
    FixedString300_1426d1f80 kValue;            // 0x048
};

StringPair_14268ed30::StringPair_14268ed30(const StringPair_14268ed30& arOther) : kName(arOther.kName), kValue(arOther.kValue)
{
}

// The map's name for the pushed element.
struct Item_1426d34b0 : StringPair_14268ed30 {
};

// The heap part of the field list.
struct Vec_1426d34b0 : std::vector<Item_1426d34b0, bnet::_impl::StdAllocator<Item_1426d34b0> > {
    void push_back(const Item_1426d34b0& arItem);
};

void Vec_1426d34b0::push_back(const Item_1426d34b0& arItem)
{
    if (_Inside(&arItem)) {
        const size_type uiIndex = &arItem - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, _Myfirst[uiIndex]);
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        _Getal().construct(_Mylast, arItem);
        ++_Mylast;
    }
}

// FixedVector<FieldData, 5>: the heap vector, the count and five fields in place.
struct LocalizationData_1426d1f80 : Vec_1426d34b0 {
    enum { Capacity = 5 };

    bool IsUsingStaticBuffer() const { return empty(); }
    void std_vector_reserve_4(unsigned __int64 auiCount);   // reserve
    void impl_FixedVector_CopyStaticToDynamic(unsigned __int64 auiCount);   // move the fields in place to the heap

    void PushBack(const Item_1426d34b0& arItem) {
        if (!IsUsingStaticBuffer()) {
            Vec_1426d34b0::push_back(arItem);
            uiCount = size();
        } else {
            const unsigned __int64 uiNewCount = uiCount + 1;
            if (uiNewCount > Capacity) {
                impl_FixedVector_CopyStaticToDynamic(uiNewCount);
                Vec_1426d34b0::push_back(arItem);
                uiCount = size();
            } else {
                get_allocator().construct(&acStatic[uiNewCount - 1], arItem);
                ++uiCount;
            }
        }
    }

    unsigned __int64 uiCount;
    StringPair_14268ed30 acStatic[Capacity];
};

// src: reasoned name 0x1426d1f80: Converter::ConvertLocalizationData, the localized text of every field for the session's language.
void Catalog_Converter_ConvertLocalizationData(const ElementNode_1426d1f80& arNode, LocalizationData_1426d1f80& arData, __int64& arError)
{
    arError = 0;

    const ElementNode_1426d1f80* const* const pChildrenField = &arNode.pChildren;
    const unsigned __int64* const pCountField = &arNode.uiChildCount;
    char cChar;
    const unsigned int uiLanguage = bnet_GlobalInfo_GetLanguage(&cChar);
    const unsigned __int64 uiCount = arNode.uiChildCount;
    if (uiCount > (!arData.empty() ? arData.capacity() : 5))
        arData.std_vector_reserve_4(uiCount);


    for (const ElementNode_1426d1f80* pChild = arNode.pChildren; pChild != *pChildrenField + *pCountField; ++pChild) {

        Item_1426d34b0 kField;
        const char* pLanguageName = bnet_LanguageEnumToString(uiLanguage);
        StringRef_1426d1f80 kText;
        if (bnet_ElementNode_GetString(pChild, pLanguageName, &kText) == 0) {
            const char* pText = kText.pText;
            const char* pEnd = kText.pText + kText.uiLength;
            bool bEscaped = false;
            for (; pText != pEnd; ++pText) {
                char cOut;
                if (bEscaped) {
                    if (*pText == 'u') {
                        pText = pText - 2 + impl_StringUtil_UTF16toUTF8(pText - 1, 6, kField.kValue);
                        bEscaped = false;
                        continue;
                    }
                    bEscaped = false;
                    cOut = bnet_JsonSubString_GetSpecialChar(*pText);
                } else {
                    cOut = *pText;
                    if (cOut == '\\') {
                        bEscaped = true;
                        continue;
                    }
                }
                cChar = cOut;
                kField.kValue.detail_FixedString_Append_2(&cChar, 1);
            }
            kField.kName = pChild->kName.bnet_BasicSubString_str();
            arData.PushBack(kField);
        }
    }
}
}   // namespace f4m_1426d1f80
