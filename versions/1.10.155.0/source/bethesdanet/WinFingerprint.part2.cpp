#include "f4_common.h"
#include <windows.h>
#include <wbemcli.h>
#include <intrin.h>

// @f4 0x142648290
// ??0Fingerprint@bnet@@QEAA@XZ
namespace f4m_1426482a0 {
// bnet::Fingerprint  // src: PDB 1.10.155
struct Fingerprint;

void CryptLibrary_Hasher_ctor(Fingerprint* self);
void bnet_Fingerprint_retrieveDeviceInformation(Fingerprint* self);
void bnet_Fingerprint_retrieveMachineGuid(Fingerprint* self);
void bnet_Fingerprint_retrieveMacAddress(Fingerprint* self);
void CryptLibrary_Hasher_EndDataAndGetHashString(Fingerprint* self, char* text, uint32_t capacity);
uint64_t impl_StringUtil_CodePointLength(const char* text);
void impl_FixedWString_Set(void* dest, const char* text, uint64_t length);

// The hash as text, empty until the hash is known.
struct HashText {
    volatile uint64_t value;
    volatile uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint16_t field40;

    HashText()
    {
        value = 0;
        field28 = 0;
        field30 = 0;
        field38 = 0;
        field40 = 0;
        field28 = value;
    }
    ~HashText();
};

struct HasherBase {
    uint64_t value;
    HasherBase() { CryptLibrary_Hasher_ctor(reinterpret_cast<Fingerprint*>(this)); }
    ~HasherBase();
};

struct Fingerprint : HasherBase {
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    HashText field20;

    Fingerprint();
};

Fingerprint::Fingerprint()
    : field08(0), field10(0), field18(0)
{
    char hash[48];


    bnet_Fingerprint_retrieveDeviceInformation(this);
    bnet_Fingerprint_retrieveMachineGuid(this);
    bnet_Fingerprint_retrieveMacAddress(this);

    CryptLibrary_Hasher_EndDataAndGetHashString(this, hash, 41);
    uint64_t length = impl_StringUtil_CodePointLength(hash);
    impl_FixedWString_Set(&this->field20, hash, length + 1);
}
}   // namespace f4m_1426482a0

// @f4 0x142648b50
// ?Set@?$FixedWString@$0DB@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_142648b60 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
void detail_FixedString_Append(void* self, const char* src, size_t len) throw(...);
size_t impl_StringUtil_CharToWChar(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void detail_FixedString_resize(void* self, size_t newLen) throw(...);
void bnet_Logger_Log(int level, const char* fmt, ...);
}

struct FixedStringBase_142648b60 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_142648b60() : heap(0), cap(0) {}
    ~FixedStringBase_142648b60() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_142648b60 : FixedStringBase_142648b60 {
    size_t len;
    char inlineBuf[64];
    FixedStringTmp_142648b60(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        detail_FixedString_Append(this, s, n);
    }
    ~FixedStringTmp_142648b60() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_142648b60 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_142648b60(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_142648b60::AssignChar_142648b60(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_142648b60 tmp(src, srcLen);
    size_t req = impl_StringUtil_CharToWChar(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
            if (bnet_Logger_s_maxDetail >= 1) {
                bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        detail_FixedString_resize(this, req);
        if (impl_StringUtil_CharToWChar(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5) {
                if (bnet_Logger_s_maxDetail >= 1) {
                    bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    bnet_Logger_Log(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_142648b60

// @f4 0x142648e00
// ?closeSha@Fingerprint@bnet@@AEAAXXZ
namespace f4m_142648e10 {
extern uint64_t security_cookie;
extern uint64_t impl_StringUtil_CodePointLength(uint64_t);
extern void CryptLibrary_Hasher_EndDataAndGetHashString(uint64_t, uint64_t, uint64_t);
extern void impl_FixedWString_Set(uint64_t, uint64_t, uint64_t);

void bnet_Fingerprint_closeSha(int64_t argument1)
{
  int64_t value1;
  uint8_t buffer68 [32];
  uint8_t buffer48 [48];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  CryptLibrary_Hasher_EndDataAndGetHashString((uint64_t)(argument1), (uint64_t)(buffer48), (uint64_t)(0x29));
  value1 = impl_StringUtil_CodePointLength((uint64_t)(buffer48));
  impl_FixedWString_Set((uint64_t)(argument1 + 0x20), (uint64_t)(buffer48), (uint64_t)(value1 + 1));
  return;
}
}   // namespace f4m_142648e10

// @f4 0x142649000
// ?handleWMIQueryResult@Fingerprint@bnet@@AEAA_NPEB_W0@Z
namespace f4m_142649010 {
namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};
}

extern void* bnet_Logger_s_logFct;
extern int32_t bnet_Logger_s_minSeverity;
extern int32_t bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];
extern const wchar_t DAT_1430589c8[];
extern const wchar_t DAT_1430589d8[];
extern void (*DAT_1465a34c0)(void* pMemory);

uint64_t impl_StringUtil_CodePointLength_2(const wchar_t* pText);

// Wide bnet FixedString with N characters of inline storage; the heap vector is used once it has content.
struct VectorW {
    wchar_t* pFirst;
    wchar_t* pLast;
    wchar_t* pEnd;

    VectorW() : pFirst(0), pLast(0), pEnd(0) {}
    ~VectorW() { if (pFirst) DAT_1465a34c0(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <uint32_t N>
struct FixedStringW {
    VectorW kVector;
    uint64_t uiSize;
    wchar_t aStorage[N];        // real inline buffer (Append caps at N - 1)

    FixedStringW(const wchar_t* pText);
    const wchar_t* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }
};

void detail_FixedString_Append_2(FixedStringW<256>* pString, const wchar_t* pText, uint64_t uiLength);

template <uint32_t N>
FixedStringW<N>::FixedStringW(const wchar_t* pText) : uiSize(0)
{
    aStorage[0] = 0;
    kVector.pLast = kVector.pFirst;
    if (!pText) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
    } else {
        detail_FixedString_Append_2(this, pText, impl_StringUtil_CodePointLength_2(pText));
    }
}

class Fingerprint;
bool bnet_Fingerprint_queryWMI(Fingerprint* pFingerprint, const wchar_t* pQuery, IEnumWbemClassObject** ppEnumerator);
void CryptLibrary_Hasher_AddData(Fingerprint* pFingerprint, const void* pData, uint32_t uiSize);

class Fingerprint {
public:
    bool AddWmiProperty(const wchar_t* pClass, const wchar_t* pProperty);
};

// src: reasoned: runs a WMI query for one property of a class and feeds the value into the fingerprint
bool Fingerprint::AddWmiProperty(const wchar_t* pClass, const wchar_t* pProperty)
{
    FixedStringW<256> kQuery(DAT_1430589c8);
    if (!pProperty) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
    } else {
        detail_FixedString_Append_2(&kQuery, pProperty, impl_StringUtil_CodePointLength_2(pProperty));
    }
    detail_FixedString_Append_2(&kQuery, DAT_1430589d8, impl_StringUtil_CodePointLength_2(DAT_1430589d8));
    if (!pClass) {
        if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet::Logger::Log<bnet::BdkMemoryLogT>((bnet::LoggerSeverity)4, DAT_1430383c0, "Appending FixedString with nullptr");
    } else {
        detail_FixedString_Append_2(&kQuery, pClass, impl_StringUtil_CodePointLength_2(pClass));
    }

    IEnumWbemClassObject* pEnumerator = 0;
    if (bnet_Fingerprint_queryWMI(this, kQuery.c_str(), &pEnumerator)) {
        IWbemClassObject* pObject = 0;
        ULONG uiReturned = 0;
        if (pEnumerator) {
            if (SUCCEEDED(pEnumerator->Next(WBEM_INFINITE, 1, &pObject, &uiReturned)) && pObject && uiReturned) {
                VARIANT kValue;
                if (SUCCEEDED(pObject->Get(pProperty, 0, &kValue, 0, 0))) {
                    const void* pData;
                    uint32_t uiSize = 0;
                    switch (kValue.vt) {
                    case VT_EMPTY:
                    case VT_NULL:
                        pData = 0;
                        break;
                    case VT_I4:
                        pData = &kValue.lVal;
                        uiSize = 4;
                        break;
                    case VT_BSTR:
                        pData = kValue.bstrVal;
                        uiSize = lstrlenW(kValue.bstrVal) * 2;
                        break;
                    default:
                        pData = 0;
                        break;
                    }
                    if (pData)
                        CryptLibrary_Hasher_AddData(this, pData, uiSize);
                    VariantClear(&kValue);
                }
                pObject->Release();
            }
        }
        pEnumerator->Release();
        pEnumerator = 0;
        return true;
    }
    pEnumerator->Release();
    pEnumerator = 0;
    return false;
}
}   // namespace f4m_142649010

// @f4 0x142649770
// ?retrieveDeviceInformationFallback@Fingerprint@bnet@@AEAA_NXZ
namespace f4m_142649780 {
extern "C" void* (*impl_Memory_s_allocator)(unsigned __int64);
extern "C" void (*DAT_1465a34c0)(void*);
extern "C" void CryptLibrary_Hasher_AddData(void* a, void* b, unsigned int c);
extern "C" unsigned int (*DAT_142649954)(char* dir, unsigned int nSize);

extern "C" bool bnet_Fingerprint_retrieveDeviceInformationFallback(void* pThis)
{
    int info[4];
    __cpuid(info, 0);
    int maxLeaf = info[0];
    unsigned int* buf = (unsigned int*)impl_Memory_s_allocator((unsigned __int64)(maxLeaf * 4 + 4) << 2);
    for (int i = 0; i <= maxLeaf; i++) {
        __cpuid((int*)&buf[i * 4], i);
    }
    buf[4] &= 0xffff0fffu;
    buf[5] &= 0x9ce20fu;
    buf[7] &= 0x9feffbffu;
    CryptLibrary_Hasher_AddData(pThis, buf, (unsigned int)(maxLeaf * 4 + 4));
    DAT_1465a34c0(buf);
    char dir[0x100];
    if (GetSystemDirectoryA(dir, 0x100) <= 0x100) {
        dir[3] = 0;
        DWORD serial;
        GetVolumeInformationA(dir, 0, 0, &serial, 0, 0, 0, 0);
        CryptLibrary_Hasher_AddData(pThis, &serial, 4);
    }
    return true;
}
}   // namespace f4m_142649780

// @f4 0x142649960
// ?retrieveMachineGuid@Fingerprint@bnet@@AEAAXXZ
#pragma push_macro("ERROR_SUCCESS")
#pragma push_macro("HKEY_LOCAL_MACHINE")
#pragma push_macro("KEY_READ")
#pragma push_macro("KEY_WOW64_64KEY")
#pragma push_macro("REG_SZ")
namespace f4m_142649970 {
// Win32 registry API (advapi32), declared here since the build has no Windows SDK headers.
struct HKEY__;
typedef HKEY__* HKEY;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
#define HKEY_LOCAL_MACHINE ((HKEY)(__int64)(long)0x80000002)
#define KEY_READ           0x20019
#define KEY_WOW64_64KEY    0x0100
#define ERROR_SUCCESS      0L
#define REG_SZ             1
extern "C" __declspec(dllimport) long __stdcall RegOpenKeyExA(HKEY hKey, const char* lpSubKey, DWORD ulOptions, DWORD samDesired, HKEY* phkResult);
extern "C" __declspec(dllimport) long __stdcall RegQueryValueExA(HKEY hKey, const char* lpValueName, DWORD* lpReserved, DWORD* lpType, BYTE* lpData, DWORD* lpcbData);

class MachineIdHasher;

// Adds bytes to the hash (forwards to the hasher implementation).
void CryptLibrary_Hasher_AddData(MachineIdHasher* hasher, const void* data, unsigned int size);

// Feeds the Windows machine GUID (HKLM\SOFTWARE\Microsoft\Cryptography\MachineGuid, 64-bit registry view
// first) into a machine id hash.
// src: reasoned name (STRING "MachineGuid"; called from the machine id hash constructor) 0x142649970
void HashMachineGuid(MachineIdHasher* hasher)
{
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ | KEY_WOW64_64KEY, &hKey) == ERROR_SUCCESS
        || RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", 0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD size = 50;
        DWORD type = REG_SZ;
        char guid[50];
        if (RegQueryValueExA(hKey, "MachineGuid", 0, &type, reinterpret_cast<BYTE*>(guid), &size) == ERROR_SUCCESS)
            CryptLibrary_Hasher_AddData(hasher, guid, size);
    }
}
}   // namespace f4m_142649970
#pragma pop_macro("ERROR_SUCCESS")
#pragma pop_macro("HKEY_LOCAL_MACHINE")
#pragma pop_macro("KEY_READ")
#pragma pop_macro("KEY_WOW64_64KEY")
#pragma pop_macro("REG_SZ")
