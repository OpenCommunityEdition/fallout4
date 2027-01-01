#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c4c0
// BSSystemUtility::Initialize   bssystemutility.cpp:51
namespace f4m_14292c4d0 {
struct BSSysInfoSystemUtility;
struct BSGameDataSystemUtility;
struct BSCacheDriveSystemUtility;

struct BSDiscBootSystemUtility {
    virtual ~BSDiscBootSystemUtility();
    virtual void Initialize(const char* defaultTitleID, unsigned int defaultParentalLevel, bool allowDiscEjectChange);
};

struct BSSaveDataSystemUtility {
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
};

struct BSSystemUtilitiesStrings {
    virtual ~BSSystemUtilitiesStrings();
    virtual void Initialize();
};

BSSysInfoSystemUtility& BSSysInfoSystemUtility_QInstance();
BSGameDataSystemUtility& BSGameDataSystemUtility_QInstance();
BSDiscBootSystemUtility& BSDiscBootSystemUtility_QInstance();
BSSaveDataSystemUtility& BSSaveDataSystemUtility_QInstance();
BSSystemUtilitiesStrings& BSSystemUtilitiesStrings_QInstance();
BSCacheDriveSystemUtility& BSCacheDriveSystemUtility_QInstance();
void BSSysInfoSystemUtility_Initialize(BSSysInfoSystemUtility*);
void BSGameDataSystemUtility_Initialize(BSGameDataSystemUtility*);
void BSCacheDriveSystemUtility_Initialize(BSCacheDriveSystemUtility*, bool);

struct BSSystemUtility {
    virtual ~BSSystemUtility();
    virtual void Update();
    virtual void Shutdown();
    virtual void InitializePlatform(const char* title, const char* defaultTitleID,
        unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive);
    void Destroy();
    void Initialize(const char*, const char*, unsigned int, bool, bool, const void*, const void*);

    char titleName[128];
    const void* networkId;
    const void* networkSignature;
};

// src: PC_PDB_2019 0x14292c4d0
void BSSystemUtility::Initialize(const char* title, const char* defaultTitleID,
    unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive,
    const void* titleNetworkId, const void* titleNetworkSignature)
{
    Destroy();
    if (title) {
        size_t length = strlen(title);
        const size_t maxLength = sizeof(titleName) - 1;
        length = length > maxLength ? maxLength : length;
        strncpy_s(titleName, length + 1, title, length);
    }

    networkId = titleNetworkId;
    networkSignature = titleNetworkSignature;
    BSSysInfoSystemUtility_Initialize(&BSSysInfoSystemUtility_QInstance());
    BSGameDataSystemUtility_Initialize(&BSGameDataSystemUtility_QInstance());
    BSDiscBootSystemUtility_QInstance().Initialize(defaultTitleID, defaultParentalLevel, allowDiscEjectChange);
    BSSaveDataSystemUtility_QInstance().Initialize();
    BSSystemUtilitiesStrings_QInstance().Initialize();
    BSCacheDriveSystemUtility_Initialize(&BSCacheDriveSystemUtility_QInstance(), clearCacheDrive);
    InitializePlatform(title, defaultTitleID, defaultParentalLevel, allowDiscEjectChange,
        clearCacheDrive);
}
}   // namespace f4m_14292c4d0
