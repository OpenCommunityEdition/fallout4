#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>


// 1.10.163: 0x1426b8d60
namespace f4m_1426b8d60 {
typedef void* HINTERNET;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) int __stdcall WinHttpWriteData(HINTERNET hRequest, const void* lpBuffer, DWORD dwNumberOfBytesToWrite, DWORD* lpdwNumberOfBytesWritten);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);

// A request body: its bytes and their count, sent in chunks of 32 KB.
class RequestBody_1426b8d60 {
public:
    virtual ~RequestBody_1426b8d60();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual const unsigned char* GetData();     // 0x48
    const unsigned char* GetChunk(unsigned __int64 auiChunk) { return GetData() + (auiChunk << 15); }
    virtual unsigned __int64 GetSize();         // 0x50

    unsigned __int64 GetChunkCount() { return (GetSize() >> 15) + ((GetSize() & 0x7fff) > 0 ? 1 : 0); }
};

// The WinHTTP transport of a request.
class HttpTransport_1426b8d60 {
public:
    bool FUN_1426b8d60();   // writes the next chunk of the body
    void FUN_1426b6f30();   // reports the transport error

    unsigned char acHeader[0x48];
    RequestBody_1426b8d60* pBody;      // 0x48
    unsigned char acData050[0x28];
    HINTERNET hRequest;                // 0x78
    unsigned char acData080[0x10];
    DWORD dwError;                     // 0x90
    unsigned char acData094[0x3028 - 0x94];
    int iChunk;                        // 0x3028
};

// src: reasoned name 0x1426b8d60: sends the next 32 KB chunk of the request body; false when all are sent.
bool HttpTransport_1426b8d60::FUN_1426b8d60()
{
    ++iChunk;
    if (iChunk >= static_cast<int>(pBody->GetChunkCount()))
        return false;
    const unsigned __int64 uiChunk = iChunk;
    unsigned __int64 uiSize = 0;
    const unsigned __int64 uiCount = pBody->GetChunkCount();
    if (uiChunk < uiCount) {
        if (uiChunk == uiCount - 1) {
            uiSize = pBody->GetSize() & 0x7fff;
            uiSize = uiSize == 0 ? 0x8000 : uiSize;
        } else {
            uiSize = 0x8000;
        }
    }
    if (!WinHttpWriteData(hRequest, pBody->GetChunk(uiChunk), static_cast<DWORD>(uiSize), 0)) {
        const DWORD dwLastError = GetLastError();
        if (dwError == 0 && dwLastError != 0) {
            dwError = dwLastError;
            FUN_1426b6f30();
        }
    }
    return true;
}
}   // namespace f4m_1426b8d60
