#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdint.h>
#include "Setting.h"
#include <string.h>
#include <functional>
#include <utility>
#include <chrono>
#include <type_traits>

// @f4 0x1425b2470
// BSPlatform::BSBNetEnvironment::ApplyINIOverrides   bsbnetenvironment.cpp:466
namespace f4m_1425b2480 {
extern const char DAT_142c4bb83[];
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned alignment, bool aligned);
};
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);

template<class T, int N>
class DynamicMemoryManagementPol {
protected:
    size_t Allocate(size_t count, T*& buffer) {
        if (count > static_cast<size_t>(N))
            count = static_cast<size_t>(N);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        buffer = static_cast<T*>(reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(count * sizeof(T), 0, false));
        return buffer ? count : 0;
    }
    void Deallocate(T*& buffer) {
        T* allocation = buffer;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), allocation, false);
        buffer = 0;
    }
};

template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0) {
        size_t length = apString ? strlen(apString) : 0;
        size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
        T* old = pString;
        if (required > sMaxLen) {
            size_t capacity = this->Allocate(required, pString);
            sMaxLen = static_cast<unsigned short>(capacity > 65535 ? 65535 : capacity);
            if (required > sMaxLen)
                required = sMaxLen;
        }
        if (required <= length)
            length = required - 1;
        if (pString) {
            if (apString && sMaxLen) {
                size_t bound = length > sMaxLen ? sMaxLen : length;
                if (apString + length > pString && pString + bound > apString)
                    memmove_s(pString, bound, apString, length);
                else
                    memcpy_s(pString, bound, apString, length);
                pString[length] = 0;
                sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
            } else {
                if (!apString) {
                    if (required)
                        *pString = 0;
                    else {
                        pString = 0;
                        sMaxLen = 0;
                    }
                }
                sLen = 0;
            }
            if (old && old != pString)
                this->Deallocate(old);
        }
        return length != 0;
    }

    explicit BSStringT(const T* text) : pString(0), sLen(0), sMaxLen(0) {
        Set(text);
    }

    ~BSStringT() {
        if (pString)
            this->Deallocate(pString);
    }

    BSStringT& operator=(const BSStringT& rhs) {
        Set(rhs.c_str());
        return *this;
    }
    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

extern SettingT<INISettingCollection> sBethesdaBeamKey, sBethesdaOAuthId, iBethesdaEntitlementsProductId, iBethesdaMotdProductId;
extern SettingT<INISettingCollection> sBethesdaLoggingKey, iBethesdaLoggingProductId, iEnableLogging, iMinHttpResonseStatusToLog_f;
extern SettingT<INISettingCollection> iEnableEventLogging, iIsLiveEventLogging, sAccountsURL_f, sModsURL_f;

namespace BSPlatform {
enum EnvironmentType : int;
class BSBNetEnvironment {
    EnvironmentType eEnvironment;
    BSString sBeamKey;
    BSString sOAuthId;
    int iEntitlementsProductId;
    int iMotdProductId;
    BSString sLoggingKey;
    int iLoggingProductId;
    bool bEnableLogging;
    int iMinHttpResonseStatusToLog;
    bool bEnableEventLogging;
    bool bIsLiveEventLogging;
    BSString sAccountsURL;
    BSString sModsURL;

    void ApplyINIOverrides();
};

// src: PC_PDB_2019 0x1425b2480
void BSBNetEnvironment::ApplyINIOverrides() {
    BSString sbethesdaBeamKey(sBethesdaBeamKey.uValue.str);
    if (sbethesdaBeamKey.sLen)
        sBeamKey = sbethesdaBeamKey;

    BSString sbethesdaOAuthId(sBethesdaOAuthId.uValue.str);
    if (sbethesdaOAuthId.sLen)
        sOAuthId = sbethesdaOAuthId;

    if (iBethesdaEntitlementsProductId.uValue.i > 0)
        iEntitlementsProductId = iBethesdaEntitlementsProductId.uValue.i;
    if (iBethesdaMotdProductId.uValue.i > 0)
        iMotdProductId = iBethesdaMotdProductId.uValue.i;

    BSString sbethesdaLoggingKey(sBethesdaLoggingKey.uValue.str);
    if (sbethesdaLoggingKey.sLen)
        sLoggingKey = sbethesdaLoggingKey;

    if (iBethesdaLoggingProductId.uValue.i > 0)
        iLoggingProductId = iBethesdaLoggingProductId.uValue.i;
    if (iEnableLogging.uValue.i >= 0)
        bEnableLogging = iEnableLogging.uValue.i != 0;
    if (iMinHttpResonseStatusToLog_f.uValue.i != 0)
        iMinHttpResonseStatusToLog = iMinHttpResonseStatusToLog_f.uValue.i;
    if (iEnableEventLogging.uValue.i >= 0)
        bEnableEventLogging = iEnableEventLogging.uValue.i != 0;
    if (iIsLiveEventLogging.uValue.i >= 0)
        bIsLiveEventLogging = iIsLiveEventLogging.uValue.i != 0;

    BSString saccountsURL(sAccountsURL_f.uValue.str);
    if (saccountsURL.sLen)
        sAccountsURL = saccountsURL;

    BSString smodsURL(sModsURL_f.uValue.str);
    if (smodsURL.sLen)
        sModsURL = smodsURL;
}
}
}   // namespace f4m_1425b2480
