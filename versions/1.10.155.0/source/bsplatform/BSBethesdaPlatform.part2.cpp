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

// @f4 0x1425760e0
// BSPlatform::BSBethesdaPlatform::DeleteCreationAsync   bsbethesdaplatform.cpp:3250
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425760f0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425760f0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425760f0 Fn_t;
extern uint64_t BSPlatform_BSCreationClubManager_DeleteCreationAsync(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_1425760f0 {
    uint8_t dummy;
};

struct Platform_1425760f0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_1425760f0* pMgr;

    uint64_t DeleteCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards DeleteCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425760f0
uint64_t Platform_1425760f0::DeleteCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSCreationClubManager_DeleteCreationAsync(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425760f0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425761f0
// BSPlatform::BSBethesdaPlatform::GetAuthoredCreationsListAsync   bsbethesdaplatform.cpp:3298
namespace f4m_142576200 {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
enum BNetResult
{
};

class BSCreation;

class BSCreationClubManager
{
public:
    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;  // +0xb0
};

// src: PC_PDB_2019 0x142576200
unsigned __int64 BSBethesdaPlatform::GetAuthoredCreationsListAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
    {
        uiRequestID = pCreationClubManager->GetAuthoredCreationsListAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142576200

// @f4 0x1425762c0
// BSPlatform::BSBethesdaPlatform::UploadBinaryData   bsbethesdaplatform.cpp:1578
namespace f4m_1425762d0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


class BSStorage
{
public:
    virtual ~BSStorage();
};

namespace BSPlatform
{

enum BNetResult
{
};

class BSModsManager
{
public:
    BNetResult UploadBinaryData(char const* path, std::unique_ptr<BSStorage> storage);
};

class BSBethesdaPlatform
{
public:
    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x9e];
    BSModsManager* modsManager;
};

}

BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_UploadBinaryData(BSPlatform::BSBethesdaPlatform* object, char const* path, std::unique_ptr<BSStorage> storage)
{
    BSPlatform::BNetResult result;
    if (object->unknown009 != 0)
    {
        if (object->modsManager != NULL)
        {
            result = object->modsManager->UploadBinaryData(path, std::move(storage));
        }
        else
        {
            result = (BSPlatform::BNetResult)6;
        }
    }
    else
    {
        result = (BSPlatform::BNetResult)5;
    }
    return result;
}
}   // namespace f4m_1425762d0

// @f4 0x142576340
// BSPlatform::BSBethesdaPlatform::UploadBinaryDataAsync   bsbethesdaplatform.cpp:1608
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142576350 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

struct BinData_142576350 {
    virtual ~BinData_142576350() {}
};

typedef std::function<void(int32_t, uint64_t)> Fn_142576350;
typedef std::unique_ptr<BinData_142576350> BinPtr_142576350;

} // namespace BSPlatform

extern uint64_t BSPlatform_BSModsManager_UploadBinaryDataAsync(void* apMgr, const char* apName, BSPlatform::BinPtr_142576350 apData, BSPlatform::Fn_142576350 cb);

namespace BSPlatform {

struct Platform_142576350 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    void* pMgr;

    // Forwards UploadBinaryDataAsync request to the platform sub-manager when initialized.
    // src: PC_PDB_2019 0x142576350
    uint64_t UploadBinaryDataAsync(const char* apName, BinPtr_142576350 apData, Fn_142576350 cb);
};

uint64_t Platform_142576350::UploadBinaryDataAsync(const char* apName, BinPtr_142576350 apData, Fn_142576350 cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSModsManager_UploadBinaryDataAsync(pMgr, apName, std::move(apData), cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142576350
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142576480
// BSPlatform::BSBethesdaPlatform::DownloadBinaryDataAsync   bsbethesdaplatform.cpp:1665
namespace f4m_142576490 {
namespace BSPlatform {

enum class BNetResult : int {};

class BSModsManager {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* contentId, int projectId, int branchId,
                                              char const* fileName, unsigned __int64 fileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> callback);
};

// Stand-in for the bethesda platform object; only the fields this function reads are laid out.
class BSBethesdaPlatform {
public:
    unsigned __int64 DownloadBinaryDataAsync(char const* apContentId, int aiProjectId, int aiBranchId,
                                              char const* apFileName, unsigned __int64 auiFileSize,
                                              std::function<void(BNetResult, unsigned __int64, char const*)> aCallback);

private:
    char reserved0[9];
    bool bEnablePlatform;
    char reserved1[0xa8 - 10];
    BSModsManager* pModsManager;
};

}  // namespace BSPlatform

// src: PC_PDB_2019 0x142576490
unsigned __int64 BSPlatform::BSBethesdaPlatform::DownloadBinaryDataAsync(
    char const* apContentId, int aiProjectId, int aiBranchId, char const* apFileName, unsigned __int64 auiFileSize,
    std::function<void(BNetResult, unsigned __int64, char const*)> aCallback) {
    unsigned __int64 result = static_cast<unsigned __int64>(-1);
    if (bEnablePlatform && pModsManager) {
        result = pModsManager->DownloadBinaryDataAsync(apContentId, aiProjectId, aiBranchId, apFileName, auiFileSize, aCallback);
    }
    return result;
}
}   // namespace f4m_142576490
