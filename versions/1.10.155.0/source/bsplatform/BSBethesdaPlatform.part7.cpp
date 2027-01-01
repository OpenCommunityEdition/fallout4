#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <memory>
#include <map>
#include "BSSpinLock.h"
#include <Windows.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <emmintrin.h>
#include <windows.h>

// @f4 0x142576d60
// BSPlatform::BSBethesdaPlatform::GetBNetResultString   bsbethesdaplatform.cpp:3498
namespace f4m_142576d70 {
void BSPlatform_GetBNetResultString();

void BSPlatform_BSBethesdaPlatform_GetBNetResultString(void)
{
    BSPlatform_GetBNetResultString();
    return;
}
}   // namespace f4m_142576d70

// @f4 0x142576d70
// BSPlatform::BSBethesdaPlatform::GetBNetResultUserMessage   bsbethesdaplatform.cpp:3508
namespace f4m_142576d80 {
void BSPlatform_GetBNetResultUserMessage();

void BSPlatform_BSBethesdaPlatform_GetBNetResultUserMessage(void)
{
    BSPlatform_GetBNetResultUserMessage();
    return;
}
}   // namespace f4m_142576d80

// @f4 0x142576d80
// BSPlatform::BSBethesdaPlatform::SetCountryCode   bsbethesdaplatform.cpp:3539
namespace f4m_142576d90 {
extern "C" {
__declspec(dllimport) long __stdcall GetUserGeoID(unsigned long GeoClass);
__declspec(dllimport) int __stdcall GetGeoInfoW(long Location, unsigned long GeoType, wchar_t* lpGeoData, int cchData, unsigned short LangId);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
__declspec(dllimport) int __cdecl _strupr_s(char* str, size_t numberOfElements);
}

struct FixedString_142576d90;
void BSStringT_Set(FixedString_142576d90* target, const char* value, int mode);

struct FixedString_142576d90 {
    char* data;
    uint16_t length;

    void SetUppercase(const char* value)
    {
        BSStringT_Set(this, value, 2);
        if (data != 0)
            _strupr_s(data, length + 1);
    }
};

struct Target_142576d90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    FixedString_142576d90 name;
};

extern const char DAT_142c4bb83[];

char* bnet_CountryEnumToString(uint32_t id);

void BSPlatform_BSBethesdaPlatform_SetCountryCode(Target_142576d90* object, const char* suppliedName)
{
    FixedString_142576d90* name = &object->name;
    BSStringT_Set(name, DAT_142c4bb83, 0);

    if (suppliedName != 0 && *suppliedName != 0) {
        name->SetUppercase(suppliedName);
    } else {
        wchar_t wide[16] = { 0 };
        long geoId = GetUserGeoID(16);
        GetGeoInfoW(geoId, 4, wide, 32, 0);
        if (wide[0] != 0) {
            char narrow[16] = { 0 };
            WideCharToMultiByte(65001, 0, wide, -1, narrow, 16, 0, 0);
            name->SetUppercase(narrow);
        }
    }

    if (object->name.length == 0) {
        const char* fallback = bnet_CountryEnumToString(0xe2);
        name->SetUppercase(fallback);
    }
}
}   // namespace f4m_142576d90

// @f4 0x142576ee0
// BSPlatform::BSBethesdaPlatform::SetLanguageCode   bsbethesdaplatform.cpp:3598
namespace f4m_142576ef0 {
class DynamicMemoryManagementPol;  // src: symbol registry

template <class T, int32_t N, class Policy>
class BSStringT  // src: symbol registry
{
public:
	bool Set(const T* a_string, uint64_t a_length);

	void MakeLower()
	{
		if (data)
			_strlwr_s(data, length + 1);
	}

	T*       data;     // 00
	uint16_t length;   // 08
	uint16_t maxSize;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
	const char* GetBDKLanguageFromBGSLanguage(const char* a_language);
}

int32_t bnet_LanguageStringToEnum(const char* a_language);  // language id
const char* bnet_LanguageEnumToString(int32_t a_id);  // language code

extern const char DAT_142c4bb83[];  // ""

class LanguageSettings
{
public:
	void BSPlatform_BSBethesdaPlatform_SetLanguageCode(const char* a_language);

	uint8_t  unk00[0x90];
	BSString language;  // 90
};

void LanguageSettings::BSPlatform_BSBethesdaPlatform_SetLanguageCode(const char* a_language)
{
	language.Set(DAT_142c4bb83, 0);
	if (a_language && *a_language)
		language.Set(bnet_LanguageEnumToString(bnet_LanguageStringToEnum(BSPlatform::GetBDKLanguageFromBGSLanguage(a_language))), 0);
	if (language.length == 0)
		language.Set(bnet_LanguageEnumToString(2), 2);
	language.MakeLower();
}
}   // namespace f4m_142576ef0

// @f4 0x142576fa0
// BSPlatform::BSBethesdaPlatform::AddRequest   bsbethesdaplatform.cpp:3671
namespace f4m_142576fb0 {
struct BSCriticalSection {
    CRITICAL_SECTION cs;
    void Lock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
};

struct BSCriticalSectionLock {
    BSCriticalSection* pLock;
    explicit BSCriticalSectionLock(BSCriticalSection& lock) : pLock(&lock) {
        pLock->Lock();
    }
    ~BSCriticalSectionLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

template <class T, class Op>
class BSTSingletonSDM {
    uint8_t pad[1];
};

struct BSTSingletonSDMOpStaticBuffer {};

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    uint8_t asyncProxy[32];
    __int64 iCreateTime;
    uint64_t sName;
    unsigned int uNameCrc32;
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~BSBethesdaPlatform();

    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    uint8_t Environment[112];
    uint8_t sCountryCode[16];
    uint8_t sLanguageCode[16];
    void* pAccountManager;
    void* pModsManager;
    void* pCreationClubManager;
    void* pCoreServicesManager;
    uint8_t BizIntEventManager[136];
    std::map<unsigned __int64, BSAsyncRequestBase*> AsyncRequests;
    BSCriticalSection AsyncRequestsCS;
    void* pTerminatedCallback;

private:
    bool AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest);
};

// src: PC_PDB_2019 0x142576fb0
bool BSBethesdaPlatform::AddRequest(unsigned __int64 auiRequestId, BSAsyncRequestBase* apRequest) {
    if (auiRequestId == static_cast<unsigned __int64>(-1) || !apRequest) {
        return false;
    }

    BSCriticalSectionLock lock(AsyncRequestsCS);
    return AsyncRequests.insert(std::make_pair(auiRequestId, apRequest)).second;
}

}
}   // namespace f4m_142576fb0
