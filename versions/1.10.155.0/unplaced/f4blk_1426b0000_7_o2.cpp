#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <vector>
#include <windows.h>
#include <winhttp.h>


// 1.10.163: 0x1426b7280
namespace f4m_1426b7280 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7280;

struct DynArray_1426b7280;
extern void FUN_142598ad0(DynArray_1426b7280* self, size_t count);
extern void FUN_142598ce0(DynArray_1426b7280* self, size_t count);

static inline void Construct_1426b7280(Elem_1426b7280* dst, const Elem_1426b7280& src) { if (dst) *dst = src; }

struct DynArray_1426b7280 {
    Elem_1426b7280* m_first;
    Elem_1426b7280* m_last;
    Elem_1426b7280* m_end;
    size_t m_inlineSize;
    Elem_1426b7280 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7280::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142598ad0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7280& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142598ce0(this, 1);
            }
            Construct_1426b7280(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142598ce0(this, 1);
            }
            Construct_1426b7280(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7280

// 1.10.163: 0x1426b7360
namespace f4m_1426b7360 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7360;

struct DynArray_1426b7360;
extern void FUN_14261e710(DynArray_1426b7360* self, size_t count);
extern void FUN_14261e7a0(DynArray_1426b7360* self, size_t count);

static inline void Construct_1426b7360(Elem_1426b7360* dst, const Elem_1426b7360& src) { if (dst) *dst = src; }

struct DynArray_1426b7360 {
    Elem_1426b7360* m_first;
    Elem_1426b7360* m_last;
    Elem_1426b7360* m_end;
    size_t m_inlineSize;
    Elem_1426b7360 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7360::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7360& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7360(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7360(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7360

// 1.10.163: 0x1426b7440
namespace f4m_1426b7440 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_1426b7440;

struct DynArray_1426b7440;
extern void FUN_14261e710(DynArray_1426b7440* self, size_t count);
extern void FUN_14261e7a0(DynArray_1426b7440* self, size_t count);

static inline void Construct_1426b7440(Elem_1426b7440* dst, const Elem_1426b7440& src) { if (dst) *dst = src; }

struct DynArray_1426b7440 {
    Elem_1426b7440* m_first;
    Elem_1426b7440* m_last;
    Elem_1426b7440* m_end;
    size_t m_inlineSize;
    Elem_1426b7440 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426b7440::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_1426b7440& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7440(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_1426b7440(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_1426b7440

// 1.10.163: 0x1426b7b90
namespace f4m_1426b7b90 {
template <class T>
inline const T& Min_1426b7b90(const T& a, const T& b) { return b < a ? b : a; }

class Provider_1426b7b90
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual uint64_t GetValue();    // slot 10 (+0x50)
};

class Transport_1426b7b90
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual bool IsDone();          // slot 5 (+0x28)
};

class Secondary_1426b7b90
{
public:
    float FUN_1426b7b90();

    char pad00[0x30];
    Provider_1426b7b90* provider;   // 0x30
    char pad38[0x2fc8];
    uint64_t counter;               // 0x3000
};

float Secondary_1426b7b90::FUN_1426b7b90()
{
    Transport_1426b7b90* primary = (Transport_1426b7b90*)((char*)this - 0x18);
    float result = 0.0f;
    if (primary->IsDone())
        result = 1.0f;
    else if (provider->GetValue())
    {
        uint64_t c = counter;
        float maxRatio = 0.99f;
        float ratio = (float)c / (float)provider->GetValue();
        result = Min_1426b7b90(ratio, maxRatio);
    }
    return result;
}
}   // namespace f4m_1426b7b90

// 1.10.163: 0x1426b7e40
namespace f4m_1426b7e40 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

// bnet-style fixed string: std::vector<char> storage + length + inline buffer (see work/0x14268e6f0)
class FixedString_1426b7e40
{
public:
    void FUN_1426b94a0(size_t len);     // Resize
    char* data() { return m_data.empty() ? m_buffer : &m_data[0]; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct HttpRequest_1426b7e40
{
    char pad0[0x78];
    void* request;                      // 0x78
    char pad80[0x90 - 0x80];
    uint32_t error;                     // 0x90
    char pad94[0x1058 - 0x94];
    FixedString_1426b7e40 response;     // 0x1058

    void FUN_1426b6f30();               // finish
    void FUN_1426b7e40(uint32_t count);
};

void HttpRequest_1426b7e40::FUN_1426b7e40(uint32_t count)
{
    if (count == 0)
    {
        FUN_1426b6f30();
        return;
    }
    size_t offset = response.length();
    response.FUN_1426b94a0(offset + count);
    if (!WinHttpReadData(request, response.data() + offset, count, 0))
    {
        unsigned long err = GetLastError();
        if (error == 0 && err != 0)
        {
            error = err;
            FUN_1426b6f30();
        }
    }
}
}   // namespace f4m_1426b7e40

// 1.10.163: 0x1426b7f00
namespace f4m_1426b7f00 {
// bnet::impl::Vector<uchar, StdAllocator<uchar>>: begin, end, capacity end.
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCapacityEnd;

    void _Reserve(uint64_t uiCount);
};

// Byte buffer: inline storage while the vector is empty, the vector after it grows (guessed layout).
struct ByteVector_1426b7f00 : uchar_bnet_impl_StdAllocator_uchar_Vector {
    uint64_t uiSize;
    uint8_t aInline[0xFA0];     // FUN_1426b9540 switches to the vector above 0xFA0 bytes
};

// Http request wrapper (guessed name); only the fields this function touches are named.
struct HttpRequest_1426b7f00 {
    uint64_t uiUnknown00;       // meaning unknown
    uint64_t uiUnknown08;       // meaning unknown
    uint64_t uiUnknown10;       // meaning unknown
    uint64_t uiUnknown18;       // meaning unknown
    uint64_t uiUnknown20;       // meaning unknown
    uint64_t uiUnknown28;       // meaning unknown
    uint64_t uiUnknown30;       // meaning unknown
    uint64_t uiUnknown38;       // meaning unknown
    uint64_t uiUnknown40;       // meaning unknown
    uint64_t uiUnknown48;       // meaning unknown
    uint64_t uiUnknown50;       // meaning unknown
    uint64_t uiUnknown58;       // meaning unknown
    uint64_t uiUnknown60;       // meaning unknown
    uint64_t uiUnknown68;       // meaning unknown
    uint64_t uiUnknown70;       // meaning unknown
    HINTERNET hRequest;
    uint64_t uiUnknown80;       // meaning unknown
    uint64_t uiUnknown88;       // meaning unknown
    uint32_t uiError;
    uint32_t uiUnknown94;       // meaning unknown
    ByteVector_1426b7f00 kHeaders;
};

void FUN_1426b6f30(HttpRequest_1426b7f00* pRequest);
void FUN_1426b9540(ByteVector_1426b7f00* pVector, uint64_t uiLength);

// src: reasoned: the WinHttp status callback calls it for WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE (0x20000)
void HttpRequest_OnHeadersAvailable(HttpRequest_1426b7f00* pRequest)
{
    ByteVector_1426b7f00* pBuffer = &pRequest->kHeaders;

    // Clear the header buffer, then append one zero byte.
    uint8_t* pBegin = pBuffer->pBegin;
    if (pBegin != pBuffer->pEnd)
        pBuffer->pEnd = pBegin;
    uint8_t* pEnd = pBuffer->pEnd;
    pBuffer->uiSize = 0;
    uint8_t ucValue = 0;

    if (pBegin != pEnd) {
        uint8_t* pValue = &ucValue;
        if (pValue >= pEnd || pBegin > pValue) {
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = ucValue;
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        } else {
            // The value lives inside the vector: keep its offset across a reallocation.
            ptrdiff_t iOffset = pValue - pBegin;
            if (pEnd == pBuffer->pCapacityEnd)
                pBuffer->_Reserve(1);
            uint8_t* pDest = pBuffer->pEnd;
            if (pDest)
                *pDest = *(pBuffer->pBegin + iOffset);
            ++pBuffer->pEnd;
            pBuffer->uiSize = pBuffer->pEnd - pBuffer->pBegin;
        }
    } else {
        uint8_t* pDest = pBuffer->aInline;
        if (pDest)
            *pDest = ucValue;
        ++pBuffer->uiSize;
    }

    DWORD uiLength = 0;
    WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, WINHTTP_NO_OUTPUT_BUFFER, &uiLength, WINHTTP_NO_HEADER_INDEX);
    DWORD uiLastError = GetLastError();
    if (uiLastError != ERROR_INSUFFICIENT_BUFFER && pRequest->uiError == 0 && uiLastError != 0) {
        pRequest->uiError = uiLastError;
        FUN_1426b6f30(pRequest);
    }

    if (uiLength != 0) {
        FUN_1426b9540(pBuffer, uiLength);
        uint8_t* pData = pBuffer->pBegin;
        if (pData == pBuffer->pEnd)
            pData = pBuffer->aInline;
        if (pData) {
            if (!WinHttpQueryHeaders(pRequest->hRequest, WINHTTP_QUERY_RAW_HEADERS_CRLF, WINHTTP_HEADER_NAME_BY_INDEX, pData, &uiLength, WINHTTP_NO_HEADER_INDEX)) {
                DWORD uiQueryError = GetLastError();
                if (pRequest->uiError == 0 && uiQueryError != 0) {
                    pRequest->uiError = uiQueryError;
                    FUN_1426b6f30(pRequest);
                }
            }
        }
    }

    if (!WinHttpQueryDataAvailable(pRequest->hRequest, 0)) {
        DWORD uiDataError = GetLastError();
        if (pRequest->uiError == 0 && uiDataError != 0) {
            pRequest->uiError = uiDataError;
            FUN_1426b6f30(pRequest);
        }
    }
}
}   // namespace f4m_1426b7f00
