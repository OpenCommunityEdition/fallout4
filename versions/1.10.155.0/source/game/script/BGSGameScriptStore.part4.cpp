#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x1413580a0
// GameScript::Store::~Store   bgsgamescriptstore.cpp:222
namespace f4m_1413580b0 {
extern "C" void GameScript_Store_Close(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSStorage_dtor(void* self);
extern "C" void* DAT_142d91318;
extern "C" void* DAT_142d912a8;

struct Cls_1413580b0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
};

struct RefCounted_1413580b0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void GameScript_Store_dtor(Cls_1413580b0* self)
{
    self->vtable = &DAT_142d91318;
    GameScript_Store_Close(self);
    BSFixedString_dtor(&self->unk30);
    RefCounted_1413580b0* rc = static_cast<RefCounted_1413580b0*>(self->unk28);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            long prev = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
            eax = prev;
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &DAT_142d912a8;
    BSStorage_dtor(self);
}
}   // namespace f4m_1413580b0

// @f4 0x1413584b0
// GameScript::Store::Seek   bgsgamescriptstore.cpp:342
namespace f4m_1413584c0 {
namespace BSStorageDefs {
    enum ErrorCode {
        kErrorCode_None = 0,
        kErrorCode_InvalidState = 1
    };

    enum SeekMode {
        kSeekMode_Set = 0,
        kSeekMode_Cur = 1,
        kSeekMode_End = 2
    };
}

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };

    enum SeekMode {
        kSeekSet = 0,
        kSeekCur = 1,
        kSeekEnd = 2
    };

    class Stream {
    public:
        virtual ~Stream();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual void vfunc3();
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arNewPos) const;
    };
}

namespace BSScript {
    class IStore {
    public:
        virtual ~IStore();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual bool IsOpen() const;
        virtual bool IsGood() const;
        virtual bool HasError() const;

        uint8_t pad08[0x18];
    };
}

namespace GameScript {
    class Store : public BSScript::IStore {
    public:
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

        mutable unsigned __int64 ulCurPos;
        BSResource::Stream* spStream;
        const char* sResourceName;
        bool bOpen;
        bool bGood;
    };
}

// src: PC_PDB_2019 0x1413584c0
BSStorageDefs::ErrorCode GameScript::Store::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const {
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kErrorCode_InvalidState;
    if (IsOpen() && IsGood() && !HasError()) {
        BSResource::SeekMode eMode = BSResource::kSeekCur;
        switch (aeSeekMode) {
        case BSStorageDefs::kSeekMode_Set:
            eMode = BSResource::kSeekSet;
            break;
        case BSStorageDefs::kSeekMode_End:
            eMode = BSResource::kSeekEnd;
            break;
        default:
            break;
        }
        if (spStream->DoSeek(aiOffset, eMode, ulCurPos) == BSResource::kNone) {
            eResult = BSStorageDefs::kErrorCode_None;
        }
    }
    return eResult;
}
}   // namespace f4m_1413584c0

// @f4 0x141358550
// GameScript::Store::Read   bgsgamescriptstore.cpp:374
namespace f4m_141358560 {
// src: PDB 1.10.155 GameScript::Store::Read
// GameScript_Store_Read: GameScript::Store::Read (virtual function slot 4)

void memset(void* dst, int val, size_t count);

namespace BSStorageDefs {
    enum ErrorCode : int {
        NONE = 0,
        PARAM_ERROR = 1,
        NOTSUPPORTED = 2
    };
    enum SeekMode : int {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}

namespace BSResource {
    struct Stream {
        virtual ~Stream() = 0;
        virtual int DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() = 0;
        virtual int DoGetInfo(void*) = 0;
        virtual void DoClone(void*) = 0;
        virtual int DoRead(void* pBuffer, uint64_t uiNumBytes, uint64_t* puiBytesRead) = 0;

        uint32_t uiTotalSize; // +0x08
        uint32_t uiFlags;     // +0x0C
    };
}

namespace GameScript {
    struct Store {
        virtual ~Store() = 0;                                                               // slot 0
        virtual size_t GetSize() = 0;                                                       // slot 1
        virtual size_t GetPosition() = 0;                                                   // slot 2
        virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) = 0;        // slot 3
        virtual BSStorageDefs::ErrorCode GameScript_Store_Read(size_t auiNumBytes, uint8_t *aucBytes); // slot 4 // src: PDB 1.10.155
        virtual BSStorageDefs::ErrorCode Write(size_t, const uint8_t *) = 0;                // slot 5
        virtual bool Open(const char *) = 0;                                                // slot 6
        virtual void Close() = 0;                                                           // slot 7
        virtual const void* StoreName() = 0;                                                // slot 8
        virtual bool GetIsOpen() = 0;                                                       // slot 9
        virtual bool GetIsGood() = 0;                                                       // slot 10
        virtual bool GetIsEOS() = 0;                                                        // slot 11

        char pad08[0x18];                  // +0x08 (BSStorage)
        uint64_t ulCurPos;                 // +0x20
        BSResource::Stream* spStream;      // +0x28
        void* sResourceName;               // +0x30
        bool bOpen;                        // +0x38
        bool bGood;                        // +0x39
    };
}

BSStorageDefs::ErrorCode GameScript::Store::GameScript_Store_Read(size_t auiNumBytes, uint8_t *aucBytes) {
    if (auiNumBytes != 0) {
        memset(aucBytes, 0, auiNumBytes);
        BSStorageDefs::ErrorCode error = (BSStorageDefs::ErrorCode)(this->GetIsEOS() != 0);
        if (error == BSStorageDefs::NONE) {
            size_t bytesReadTotal = 0;
            do {
                BSResource::Stream* stream = this->spStream;
                uint64_t bytesRead = 0;
                if ((stream->uiFlags & 1) != 0 || stream->DoRead(&aucBytes[bytesReadTotal], auiNumBytes, &bytesRead) != 0) {
                    this->bGood = false;
                }
                this->ulCurPos += bytesRead;
                bytesReadTotal += bytesRead;
                auiNumBytes -= bytesRead;
            } while (auiNumBytes != 0 && !this->GetIsEOS());

            if (!this->GetIsGood() || auiNumBytes != 0) {
                return (BSStorageDefs::ErrorCode)1;
            }
            return BSStorageDefs::NONE;
        }
        return error;
    }
    return BSStorageDefs::NONE;
}
}   // namespace f4m_141358560

// @f4 0x141358640
// GameScript::`anonymous namespace'::ConvertObjNameToPath   bgsgamescriptstore.cpp:46
namespace f4m_141358650 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class ScrapHeap {
public:
    void* Allocate(size_t a_size, size_t a_alignment);
    void Deallocate(void* a_mem);
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();
};

class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

namespace BSResource {
    unsigned int QPathSeparator();
}

namespace GameScript {
    namespace {
        // src: PC_PDB_2019 0x141358650
        void ConvertObjNameToPath(const char* asObjName, BSFixedString& arsObjPath) {
            const char* colon = strchr(asObjName, ':');
            if (colon) {
                const uint32_t len = static_cast<uint32_t>(strlen(asObjName));
                char* buf = static_cast<char*>(MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(len + 1, 8));
                strcpy_s(buf, len + 1, asObjName);
                for (char* p = buf + (colon - asObjName); p; p = strchr(p, ':')) {
                    *p = static_cast<char>(BSResource::QPathSeparator());
                }
                arsObjPath = buf;
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(buf);
            } else {
                arsObjPath = asObjName;
            }
        }
    }
}
}   // namespace f4m_141358650

// @f4 0x141358980
// GameScript::`anonymous namespace'::LoadScriptFromFullFilename   bgsgamescriptstore.cpp:137
namespace f4m_141358990 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

void BSFixedString_ctor(void*);
void GameScript_ConvertObjPathToName(void*, void*);
const char* BSFixedString_QString(void*);
void BSFixedString_dtor(void*);

struct RefObject {
    void** vtbl;
    uint32_t pad;
};

void GameScript_LoadScriptFromFullFilename(void* self, void* other)
{
    uint64_t name;
    RefObject* out;
    BSFixedString_ctor(&name);
    GameScript_ConvertObjPathToName(self, &name);
    if (_stricmp(BSFixedString_QString(&name), "ScriptArchiveOrder") != 0)
    {
        out = 0;
        (*(void(***)(void*, void*, RefObject**))other)[8](other, &name, &out);
        RefObject* obj = out;
        if (obj)
        {
            if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
            {
                ((void(*)(RefObject*, int))obj->vtbl[0])(obj, 1);
            }
        }
    }
    BSFixedString_dtor(&name);
}
}   // namespace f4m_141358990

// @f4 0x142ad47d0
// GameScript::`anonymous namespace'::`dynamic initializer for 'kScriptID''   bgsgamescriptstore.cpp:32
namespace f4m_142ad47e0 {
extern unsigned char DAT_145add0f8[];
void BSResource_ID_ctor(void*, const char*);

void GameScript_init_kScriptID()
{
    BSResource_ID_ctor(DAT_145add0f8, ".pex");
}
}   // namespace f4m_142ad47e0
