#include "f4_common.h"
#include <new>
#include <stdarg.h>
#include <vector>
#include <stdint.h>
#include <xutility>
#include <cstdarg>
#include <functional>
#include <memory>
#include "MemoryManager.h"

// @f4 0x1425e5f40
// BSPlatform::BSUploadRequest::BSUploadRequest   bsasyncrequest.cpp:55
namespace f4m_1425e5f50 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
};

struct Arg1
{
	char pad00[0x60];
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
};

extern void* DAT_14304af38[];
void BSPlatform_BSAsyncRequest_ctor();

Object* BSPlatform_BSUploadRequest_ctor(Object* apThis, Arg1* apArg1)
{
	BSPlatform_BSAsyncRequest_ctor();
	apThis->pVtable = DAT_14304af38;
	unsigned __int64 v0 = apArg1->u60;
	apArg1->u60 = 0;
	apThis->u60 = v0;
	apThis->u68 = apArg1->u68;
	unsigned __int64 v1 = apArg1->u70;
	apArg1->u70 = 0;
	apThis->u70 = v1;
	apThis->u78 = apArg1->u78;
	apThis->u80 = apArg1->u80;
	apThis->u88 = apArg1->u88;
	apThis->u90 = apArg1->u90;
	apArg1->u68 = 0;
	apArg1->u78 = 0;
	apArg1->u80 = 0;
	apArg1->u88 = 0;
	apArg1->u90 = 0;
	return apThis;
}
}   // namespace f4m_1425e5f50

// @f4 0x1425e6600
// BSPlatform::BSDownloadRequest::~BSDownloadRequest
namespace f4m_1425e6610 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game's array delete goes to the memory manager.
inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

// src: PC_PDB_2019 (DynamicMemoryManagementPol)
struct DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>, reduced)
template <class CharT, int MaxLen, class MemoryPolicy>
class BSStringT
{
public:
    ~BSStringT()
    {
        CharT* pOld = pString;
        if (pOld)
        {
            MemoryManager::GetSingleton().Deallocate(pOld, false);
            pString = 0;
        }
    }

    CharT* pString;         // 00
    unsigned short sLen;    // 08
    unsigned short sMaxLen; // 0a
};

// src: PC_PDB_2019 (BSStorage)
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

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced: its destructor is not inlined here)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSDownloadRequest)
class __declspec(novtable) BSDownloadRequest : public BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const char*)> >
{
public:
    virtual ~BSDownloadRequest();

    std::unique_ptr<unsigned char[]> upBuffer;                       // 60
    unsigned __int64 uiBufferSize;                                   // 68
    unsigned __int64 uiDownloadSize;                                 // 70
    std::unique_ptr<BSStorage> upStorageOut;                         // 78
    BSStringT<char, -1, DynamicMemoryManagementPol> sFileName;       // 80
};

// src: PC_PDB_2019 0x1425e6610
BSDownloadRequest::~BSDownloadRequest()
{
}
}   // namespace BSPlatform
}   // namespace f4m_1425e6610

// @f4 0x1425e69c0
// BSPlatform::BSUploadRequest::`scalar deleting destructor'
namespace f4m_1425e69d0 {
extern char DAT_1438cc980[];                                  // MemoryManager::cbuffer (PC_PDB_2019 data name)
extern unsigned int DAT_1438cce00;                            // MemoryManager::uiinitFence
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence); // MemoryManager::UpdateInitState

inline MemoryManager& QMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

inline void __cdecl operator delete(void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }
inline void __cdecl operator delete[](void* apMemory) throw() { QMemoryManager().Deallocate(apMemory, false); }

class BSStorage
{
public:
    virtual ~BSStorage();
};

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint64_t uiUnk08;
        uint64_t uiUnk10;
        uint64_t uiUnk18;
        uint64_t uiUnk20;
        uint64_t uiUnk28;
        uint64_t uiUnk30;
        uint64_t uiUnk38;
    };

    template <class T_Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequest();

        T_Callback fCallback;  // 0x40
    };

    class BSUploadRequest : public BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >
    {
    public:
        void* BSPlatform_BSUploadRequest_scalar_deleting_destructor(unsigned int auiFlags);

        std::unique_ptr<BSStorage> upSource;               // 0x60
        unsigned __int64 uiUploadDataSize;                 // 0x68
        std::unique_ptr<unsigned char[]> upChunkBuffer;    // 0x70
        unsigned __int64 uiCurrentChunkSize;               // 0x78
        unsigned __int64 uiTotalChunks;                    // 0x80
        unsigned __int64 uiTotalBytesUploaded;             // 0x88
        unsigned __int64 uiTotalChunksUploaded;            // 0x90
    };
}

// src: PC_PDB_2019 0x1425e69d0
// Q14: BSPlatform::BSUploadRequest::`scalar deleting destructor' (compiler-generated), written by hand
void* BSPlatform::BSUploadRequest::BSPlatform_BSUploadRequest_scalar_deleting_destructor(unsigned int auiFlags)
{
    this->BSUploadRequest::~BSUploadRequest();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1425e69d0
