#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <type_traits>
#include <atomic>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>

// @f4 0x141c8d6a0
// BSModelDB::NameContext::NameContext   bsmodeldb.cpp:41
namespace f4m_141c8d6b0 {
extern "C" {
    void* BSResource_PrepareName(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* BSModelDB_NameContext_ctor(TargetObject* self, void* param2) {
    const char* mesh_path = "meshes\\";
    void* result = BSResource_PrepareName(self, 0x104, (const char*)param2, mesh_path);
    ((TargetObject*)self)->unk_field_33 = result;
    return self;
}
}   // namespace f4m_141c8d6b0

// @f4 0x141c8d6e0
// BSModelDB::NameContext::~NameContext   bsmodeldb.cpp:43
namespace f4m_141c8d6f0 {
// Does nothing (an empty override or callback).
void BSModelDB_NameContext_dtor()
{
}
}   // namespace f4m_141c8d6f0

// @f4 0x141c8dbe0
// BSModelDB::DBTraits::Destroy   bsmodeldb.cpp:260
namespace f4m_141c8dbf0 {
class Counted_141c8dbf0 {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset). Name unknown.
void BSModelDB_DBTraits_Destroy(Counted_141c8dbf0** pointer)
{
    Counted_141c8dbf0* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_141c8dbf0

// @f4 0x141c8dc10
// BSModelDB::DBTraits::IsReleasable   bsmodeldb.cpp:255
namespace f4m_141c8dc20 {
struct Object_141c8dc20;
struct Object2_141c8dc20;

struct Object_141c8dc20
{
    Object2_141c8dc20* m0; // +0x0
};

struct Object2_141c8dc20
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern __declspec(thread) unsigned char DAT_146a8cb10;

bool BSModelDB_DBTraits_IsReleasable(void* apArg1, Object_141c8dc20* apArg2)
{
    if ((DAT_146a8cb10 == 0 && apArg2->m0 != 0) && apArg2->m0->m8 != 1)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_141c8dc20

// @f4 0x141c8dc50
// BSModelDB::BSModelProcessor::~BSModelProcessor   bsmodeldb.cpp:108
namespace f4m_141c8dc60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1458d3370;
extern void* DAT_142c57bc8[];

void BSModelDB_BSModelProcessor_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c57bc8;
	DAT_1458d3370 = 0;
}
}   // namespace f4m_141c8dc60

// @f4 0x141c8dc70
// BSModelDB::BSModelProcessor::PostCreate   bsmodeldb.cpp:115
namespace f4m_141c8dc80 {
struct Arg4;

struct Arg4
{
	unsigned int u0;
};



Arg4* BSModelDB_BSModelProcessor_PostCreate(void*, void*, void*, void*, Arg4* apArg4)
{
	apArg4->u0 = 0;
	return apArg4;
}
}   // namespace f4m_141c8dc80

// @f4 0x141c8dc90
// BSModelDB::InitSDM   bsmodeldb.cpp:283
namespace f4m_141c8dca0 {
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* DAT_1458cd0a0;
extern "C" uint8_t DAT_145e4fce0;
extern "C" uint32_t DAT_145e4fcd4;

extern "C" void BSModelDB_InitSDM()
{
    uint64_t local;
    BSResource_GetLocationRoot(&local, 0);
    void* ptr = DAT_1458cd0a0;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_ctor(&DAT_145e4fce0);
        DAT_1458cd0a0 = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = local;
    BSResource_RegisterDBForExtension(DAT_145e4fcd4, DAT_1458cd0a0);
}
}   // namespace f4m_141c8dca0

// @f4 0x141c8dcf0
// BSModelDB::KillSDM   bsmodeldb.cpp:293
namespace f4m_141c8dd00 {
class NiNode;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void Shutdown();
    };

    struct EntryBase
    {
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    bool UnregisterDBExtension(unsigned int auiExt, IEntryDB*& arpDB);

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        unsigned char pad00[0x18];
        void Push(TEntry* apEntry);
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB;

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;

        RHandleType() : pEntry(0) {}
        inline ~RHandleType();
    };
}

namespace BSModelDB
{
    struct DBTraits {};

    typedef BSResource::EntryDB<DBTraits> ModelDBType;
    typedef BSResource::EntryDBTraits<DBTraits, ModelDBType> ModelDBTraits;
    typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;
    typedef BSResource::RHandleType<ModelEntry, ModelDBType> ModelHandle;

    void KillSDM();
}

extern "C" void BSResource_EntryBucketQueue_Process(void* apBucketQueue, void** appBase);
extern "C" void BSResource_REntryCache_ForEach(void* apCache, void* apVisitor);

namespace BSResource
{
    struct EntryDBBaseImpl
    {
        unsigned char pad00[0x80];
        unsigned char Cache[0x88580];
        EntryQueue<BSModelDB::ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;
    };

    template <>
    class EntryDB<BSModelDB::DBTraits> : public IEntryDB
    {
    public:
        unsigned char pad08[0xF8];
        EntryDBBaseImpl Base;
    };
}

extern unsigned int DAT_145e4fcd4;
extern BSModelDB::ModelDBType* DAT_1458cd0a0;
extern __declspec(thread) bool DAT_146a8cb10;

template <>
inline BSResource::RHandleType<BSModelDB::ModelEntry, BSModelDB::ModelDBType>::~RHandleType()
{
    BSModelDB::ModelEntry* p = pEntry;
    if (p)
    {
        BSModelDB::ModelDBType* pDB = DAT_1458cd0a0;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(p))
        {
            unsigned int uiPrev = pDB->Base.uiQueueIndex;
            // Q14: prevent MSVC from folding (uiQueueIndex - 1) & 511 into dec; and
            for (int i = 0; i < 1; ++i)
                uiPrev += 511;
            pDB->Base.aQueues[uiPrev & 511].Push(p);
        }
    }
}

struct BoolWrap { bool v; };
struct ClearCacheVisitor
{
    BoolWrap& rbFound;
    BSModelDB::ModelHandle& rHandle;
    ClearCacheVisitor(BoolWrap& a, BSModelDB::ModelHandle& b) : rbFound(a), rHandle(b) {}
};

// src: PC_PDB_2019 0x141c8dd00
void BSModelDB::KillSDM()
{
    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(DAT_145e4fcd4, pDB);
    DAT_1458cd0a0->Shutdown();

    {
        DAT_146a8cb10 = true;
        BSResource::EntryDBBaseImpl* pBase = &DAT_1458cd0a0->Base;
        BSResource::EntryQueue<ModelEntry>* pQueues = pBase->aQueues;
        for (int i = 0; i < 512; ++i)
            BSResource_EntryBucketQueue_Process(pQueues, reinterpret_cast<void**>(&pBase));
        DAT_146a8cb10 = false;

        BoolWrap bFound = {};
        ModelHandle hEntry;
        ClearCacheVisitor visitor(bFound, hEntry);
        BSResource_REntryCache_ForEach(DAT_1458cd0a0->Base.Cache, &visitor);
    }

    if (DAT_1458cd0a0)
    {
        DAT_1458cd0a0->~EntryDB();
        DAT_1458cd0a0 = 0;
    }
}
}   // namespace f4m_141c8dd00

// @f4 0x141c8de10
// BSModelDB::Request   bsmodeldb.cpp:360
namespace f4m_141c8de20 {
// src: PC_PDB_2019
class NiNode;
template <class T>
class NiPointer;

enum ENUM_LOD_MULT : int;

namespace BSModelDB
{
    // src: PC_PDB_2019
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    // src: PC_PDB_2019 type; reasoned names for values
    enum ErrorCode
    {
        kSuccess = 0,
        kNotExist = 1,
        kBusy = 6
    };

    // src: PC_PDB_2019 type; reasoned names for the hashed path components
    struct ID
    {
        explicit ID(const char* name);

        unsigned int file;
        unsigned int extension;
        unsigned int directory;
    };

    // src: PC_PDB_2019
    const char* PrepareName(char* buffer, unsigned int capacity, const char* name, const char* prefix);

    // src: reasoned from the prepared name and its backing storage
    struct NameContext
    {
        char buffer[260];
        const char* name;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class CreationArgs>
    class Entry;

    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        EntryType* pEntry;
    };

    typedef EntryDB<BSModelDB::DBTraits> ModelDatabase;
    typedef EntryDBTraits<BSModelDB::DBTraits, ModelDatabase> ModelEntryTraits;
    typedef Entry<NiPointer<NiNode>, ModelEntryTraits::CArgs> ModelEntry;
    typedef RHandleType<ModelEntry, ModelDatabase> ModelHandle;

}

namespace BSModelDB
{
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

namespace BSResource
{
    // src: PC_PDB_2019
    template <class Traits>
    class EntryDBBase
    {
        ErrorCode Request(const char* name, const ID& id, ModelHandle& result, bool useName,
                          unsigned int priority, const BSModelDB::DBTraits::ArgsType& args);

        friend ErrorCode BSModelDB::Request(const char*, ModelHandle&, const BSModelDB::DBTraits::ArgsType&,
                                            unsigned int);
    };

    // src: reasoned layout of the opaque state preceding the request database
    struct __declspec(align(256)) EntryDBState
    {
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        EntryDBState state;
        // src: reasoned from the request interface within the singleton
        EntryDBBase<ModelEntryTraits> requests;
    };
}

extern BSResource::ModelDatabase* DAT_1458cd0a0;
// src: reasoned name use flag
extern bool BSModelDB_bCreateIfNotExist;
// src: reasoned notification callback
extern void (*DAT_1436d8c38)();

namespace BSModelDB
{
    // src: PC_PDB_2019
    void Prepare(BSResource::ModelHandle& result, const DBTraits::ArgsType& args);

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority)
    {
        BSResource::ErrorCode result = BSResource::kNotExist;
        if (apNameText && *apNameText)
        {
            BSResource::NameContext ctx;
            ctx.name = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
            BSResource::ID id(ctx.name);

            const bool useName = BSModelDB_bCreateIfNotExist;
            if (useName)
            {
                // Q14: Fetch the singleton before constructing the name-based ID.
                BSResource::ModelDatabase* database = DAT_1458cd0a0;
                const char* name = ctx.name;
                result = database->requests.Request(name, BSResource::ID(name), arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    DAT_1436d8c38();
            }
            else
            {
                result = DAT_1458cd0a0->requests.Request(nullptr, id, arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    DAT_1436d8c38();
            }
        }

        if (result == BSResource::kSuccess)
            Prepare(arResult, arArgs);

        return result;
    }
}
}   // namespace f4m_141c8de20

// @f4 0x141c8e0b0
// BSModelDB::Demand   bsmodeldb.cpp:473
namespace f4m_141c8e0c0 {
class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRhs)
    {
        if (m_pObject != arRhs.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arRhs.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs
> ModelEntry;

typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad256K { Pad32K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad256K p00000;
        Pad256K p40000;
        Pad32K p80000;
        Pad512 p88000;
        Pad512 p88200;
        Pad512 p88400;
        Pad64 p88600;
        Pad64 p88640;
        Pad64 p88680;
        Pad64 p886c0;
        EntryQueue<ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;

        void QueueRelease(ModelEntry* apEntry)
        {
            const unsigned long long& uiPrev = uiQueueIndex + 511;  // Q14: preserves add ecx, 0x1ff instead of dec eax
            aQueues[uiPrev & 511].Push(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apNameText, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs);

    // src: PC_PDB_2019 0x141c8e0c0
    BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiNode>& arResult, const DBTraits::ArgsType& arArgs)
    {
        ModelHandle handle;
        handle.pEntry = 0;
        BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
        if (eResult == BSResource::EC_NONE)
        {
            arResult = handle.pEntry->Result;
        }
        else
        {
            arResult = 0;
        }
        if (handle.pEntry)
        {
            BSResource::EntryDB<DBTraits>* pDB = DAT_1458cd0a0;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(handle.pEntry))
            {
                pDB->QueueRelease(handle.pEntry);
            }
        }
        return eResult;
    }
}
}   // namespace f4m_141c8e0c0

// @f4 0x141c8e180
// BSModelDB::GetCached   bsmodeldb.cpp:492
namespace f4m_141c8e190 {
namespace BSResource
{
    struct ID
    {
        ID(const char* apName);
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    struct Entry;

    class RHandleType
    {
    public:
        Entry* pEntry;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apPrefix);
}

struct EntryCache_141c8e190
{
    char data[1];
};

BSResource::Entry* BSResource_REntryCache_AcquireIfAvail(EntryCache_141c8e190* cache, const BSResource::ID& arID);
BSResource::RHandleType* BSResource_RHandleType_op_assign(BSResource::RHandleType* handle, BSResource::Entry* apEntry);

struct EntryDB_141c8e190
{
    char pad00[0x180];
    EntryCache_141c8e190 cache;     // 0x180
};

extern EntryDB_141c8e190* DAT_1458cd0a0;     // BSResource::EntryDB<BSModelDB::DBTraits>::pinstance

struct Ctx_141c8e190
{
    char buffer[0x104];
    const char* pcName;
};

bool BSModelDB_GetCached(const char* apNameText, BSResource::RHandleType& arResult)
{
    if (apNameText && *apNameText)
    {
        Ctx_141c8e190 ctx;
        ctx.pcName = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
        EntryDB_141c8e190* db = DAT_1458cd0a0;
        BSResource::Entry* entry = BSResource_REntryCache_AcquireIfAvail(&db->cache, BSResource::ID(ctx.pcName));
        bool found = entry != 0;
        if (arResult.pEntry == entry)
            BSResource_RHandleType_op_assign(&arResult, 0);
        BSResource_RHandleType_op_assign(&arResult, entry);
        return found;
    }
    return false;
}
}   // namespace f4m_141c8e190

// @f4 0x141c8e300
// BSModelDB::AddModel   bsmodeldb.cpp:520
namespace f4m_141c8e310 {
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil;
}
namespace BSResource { char const * PrepareName(char *, unsigned int, char const *, char const *); }
void BSModelDB_AddModel(char *a1,uint8_t *a2, uint8_t *a3);
namespace BSResource {
class EntryDBBaseUtil {
public:
    static void PostDemandEntryAction(BSResource::EntryBase *);
};
}

extern int64_t DAT_1458cd0a0;
uint8_t * BSResource_RHandleType_op_assign(uint8_t *, uint8_t *);

uint64_t BSResource_ID_ctor(uint8_t *, char *);

uint8_t * BSResource_REntryCache_AcquireFresh(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v2 + 8))(v2,v3);
    }
    return count;
}

void BSModelDB_AddModel(char *a1,uint8_t *a2, uint8_t *a3)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *v4;
    uint8_t s128[16];
    struct { char f0 [264]; char *f1; } m_s118;

    if ((a1 != (char *)0x0) && (*a1 != '\0')) {
        m_s118.f1 = ((char *)(BSResource::PrepareName(m_s118.f0, 0x104, (char const *)(a1), (char const *)("meshes\\"))));
        BSResource_ID_ctor(s128,m_s118.f1);
        v4 = BSResource_REntryCache_AcquireFresh((uint8_t *)(DAT_1458cd0a0 + 0x180),s128);
        BSResource_RHandleType_op_assign(a3,v4);
        v2 = *(int64_t **)(v4 + 0x20);
        v3 = *(int64_t **)a2;
        if (v2 != v3) {
            if (v3 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            *(int64_t **)(v4 + 0x20) = v3;
            if (v2 != (int64_t *)0x0) {
                v1 = v2 + 1;
                decref_21(v1, v2, v3);
            }
        }
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase *)((uint8_t *)v4));
    }
    return;
}
}   // namespace f4m_141c8e310

// @f4 0x141c8e3e0
// BSModelDB::OutputCache   bsmodeldb.cpp:533
namespace f4m_141c8e3f0 {
extern unsigned char DAT_1458cd0a0[];
void BSResource_EntryQueue_Push(__int64, __int64);
void BSResource_REntryCache_ForEach_2(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BSModelDB_OutputCache(__int64 a0, int a1)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(a0));
    v1004 = (__int64)((__int64)(*(__int64*)DAT_1458cd0a0));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(a1));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        BSResource_REntryCache_ForEach_2((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)DAT_1458cd0a0));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 571136));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)511);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)511);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)69856);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace f4m_141c8e3f0

// @f4 0x141c8e490
// BSModelDB::QueuedHandles::~QueuedHandles   bsmodeldb.cpp:539
namespace f4m_141c8e4a0 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSModelDB::QueuedHandles
extern void* DAT_142c4f638[];
extern void* DAT_142c4f6f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142c4f638;
        LockBase::vtable = DAT_142c4f6f0;
    }
    HandleArray handles;
};

void BSModelDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c8e4a0

// @f4 0x141c8ea60
// BSModelDB::QueuedHandles::AddRequestList   bsmodeldb.cpp:595
namespace f4m_141c8ea70 {
struct PathNode
{
    const char* path;
    PathNode* next;
};

struct PathResolver;
struct ResolveContext;

void BSModelDB_QueuedHandles_AddRequest(PathResolver* resolver, const char* path, ResolveContext* context);

void BSModelDB_QueuedHandles_AddRequestList(PathResolver* resolver, const PathNode* paths, const char* prefix,
                  ResolveContext* context)
{
    if (paths)
    {
        char fullPath[260];
        do
        {
            const char* path = paths->path;
            if (path)
            {
                if (prefix)
                {
                    strcpy_s(fullPath, sizeof(fullPath), prefix);
                    strcat_s(fullPath, sizeof(fullPath), path);
                    path = fullPath;
                }
                BSModelDB_QueuedHandles_AddRequest(resolver, path, context);
            }
            paths = paths->next;
        } while (paths);
    }
}
}   // namespace f4m_141c8ea70

// @f4 0x141c8eb10
// BSModelDB::QueuedHandles::OnErrorImpl   bsmodeldb.cpp:621
namespace f4m_141c8eb20 {
class QueuedActor;

void BSModelDB_QueuedHandles_OnErrorImpl(QueuedActor*)
{
}
}   // namespace f4m_141c8eb20

// @f4 0x141c8eb20
// BSModelDB::QueuedHandles::TryCompleteTask   bsmodeldb.cpp:628
namespace f4m_141c8eb30 {
struct ModelAnimationHandles {
    char base[0x78];
    unsigned int pendingRequests;
};

extern void BSQueuedResourceCollection_ProcessBusyHandles(ModelAnimationHandles*, unsigned int*);

bool BSModelDB_QueuedHandles_TryCompleteTask(ModelAnimationHandles* handles)
{
    unsigned int previousState;
    BSQueuedResourceCollection_ProcessBusyHandles(handles, &previousState);
    handles->pendingRequests = 0;
    return true;
}
}   // namespace f4m_141c8eb30

// @f4 0x141c8eb50
// BSModelDB::RegisterErrorStream   bsmodeldb.cpp:100
namespace f4m_141c8eb60 {
// Always false (a trivial override).
bool BSModelDB_RegisterErrorStream()
{
    return false;
}
}   // namespace f4m_141c8eb60

// @f4 0x141c8ebc0
// BSModelDB::Prepare   bsmodeldb.cpp:310
namespace f4m_141c8ebd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue_141c8ebd0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct ModelEntry_141c8ebd0
{
    bool IsValid() const
    {
        unsigned int uiState = uiCtrl.value & 0x70000000u;
        return !((uiState + 0xD0000000u) & 0xEFFFFFFFu);
    }

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141c8ebd0<volatile long> uiCtrl;
    unsigned int unk10;
    unsigned int unk14;
    void* pNext;
    void* pData;
    long lUserFlags;
};

struct ModelHandle_141c8ebd0
{
    ModelEntry_141c8ebd0* pEntry;
};

struct ModelArgs_141c8ebd0
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
};

void BSModelDB_Prepare(ModelHandle_141c8ebd0& arHandle, const ModelArgs_141c8ebd0& arArgs)
{
    if (!arArgs.bPrepareAfterLoad)
        return;
    ModelEntry_141c8ebd0* pEntry = arHandle.pEntry;
    if (!pEntry->IsValid())
        return;

    BSSafeSleep kSleeper;
    unsigned int uiState = pEntry->lUserFlags;
    for (;;)
    {
        switch (uiState)
        {
        case 0:
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
            {
                uiState = _InterlockedCompareExchange(&pEntry->lUserFlags, 1, 0);
                if (uiState != 0)
                    continue;
            }
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                _InterlockedCompareExchange(&pEntry->lUserFlags, 2, 1);
            _mm_mfence();
            return;
        case 1:
            kSleeper.DoSleep();
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                uiState = pEntry->lUserFlags;
            else
                uiState = 0;
            break;
        case 2:
            return;
        }
    }
}
}   // namespace f4m_141c8ebd0

// @f4 0x141c8edf0
// <lambda_3089cd02c40afa1af3961374c3fee944>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141c8ee00 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3089cd02_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c8ee00

// @f4 0x141c8eea0
// <lambda_1b5e23ef8f169d0b81f5ed1b4698f84e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141c8eeb0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1b5e23ef_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c8eeb0

// @f4 0x141c8eec0
// <lambda_1b5e23ef8f169d0b81f5ed1b4698f84e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141c8eed0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_1b5e23ef(void* item)
{
    BSResource_EntryDB_Force(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141c8eed0

// @f4 0x141c8ef40
// <lambda_cdbd77e48f0500ccdc810a5af2a065af>::operator()   bsresourceentrydb.h:1147
namespace f4m_141c8ef50 {
void BSResource_RHandleType_op_assign(void* first, void* second);

uint32_t lambda_cdbd77e4_op_call(void* self, void* arg1, void* arg2)
{
    BSResource_RHandleType_op_assign(*(void**)((uint8_t*)self + 8), arg2);
    return 1;
}
}   // namespace f4m_141c8ef50

// @f4 0x141c8ef80
// <lambda_bfaa8ed0eb542d4b393c8390bb768ea9>::operator()   bsresourceentrydb.h:1160
namespace f4m_141c8ef90 {
void BSResource_RHandleType_op_assign(void* apA, void* apB);
void BSModelDB_OutputModelInfoFunctor_op_call(void* apA, void* apB, void* apC);

void lambda_bfaa8ed0_op_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_op_assign(apThis[1], apB);
	BSModelDB_OutputModelInfoFunctor_op_call(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_141c8ef90

// @f4 0x141c8efc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire<<l   bsresourceentrycache.h:415
namespace f4m_141c8efd0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class NiNode;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_5a6cca6903e991b2f0c042d7dbd7efc4 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1436d4100;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x141c8efd0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_5a6cca6903e991b2f0c042d7dbd7efc4>(
    const ID &arID, const lambda_5a6cca6903e991b2f0c042d7dbd7efc4 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1436d4100);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436d4100;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1436d4100)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_141c8efd0

// @f4 0x141c8f410
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::CachedForEach<BSModelDB::OnShutdownFunctor>   bsresourceentrydb.h:1143
namespace f4m_141c8f420 {
// src: PC_PDB_2019 0x141c8f420
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push(void *apBucket, Entry *apEntry);
extern "C" void BSResource_REntryCache_ForEach(void *apLock, Query *apQuery);

extern "C" void *DAT_1458cd0a0;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderA
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderA::Release(Entry *apEntry)
{
    Entry *found = 0;

    Query query;
    query.m_pEntry = apEntry;
    query.m_ppOut  = &found;

    BSResource_REntryCache_ForEach(&m_lock, &query);

    if (found)
    {
        Entry *entry = found;
        EntryDBBase *db = (EntryDBBase *)DAT_1458cd0a0;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            BSResource_EntryQueue_Push(bucket, entry);
        }
    }
}
}   // namespace f4m_141c8f420

// @f4 0x141c8f4a0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<l   bsresourceentrycache.h:388
namespace f4m_141c8f4b0 {
struct _141c8f4b0_VolInt {
    volatile long v;
    _141c8f4b0_VolInt() {}
    explicit _141c8f4b0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c8f4b0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c8f4b0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl(_141c8f4b0_Lock* self, void* arg);
}


struct _141c8f4b0_Lock {
    _141c8f4b0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c8f4b0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c8f4b0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c8f4b0(void* arg);
};


void _141c8f4b0_Lock::WithReadLock_141c8f4b0(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c8f4b0

// @f4 0x141c8f550
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEach<<l   bsresourceentrycache.h:388
namespace f4m_141c8f560 {
struct _141c8f560_VolInt {
    volatile long v;
    _141c8f560_VolInt() {}
    explicit _141c8f560_VolInt(long x) : v(x) {}
};

static __forceinline long _141c8f560_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c8f560_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_2(_141c8f560_Lock* self, void* arg);
}


struct _141c8f560_Lock {
    _141c8f560_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c8f560_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c8f560_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c8f560(void* arg);
};


void _141c8f560_Lock::WithReadLock_141c8f560(void* arg) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_2(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c8f560

// @f4 0x141c8f600
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImp   bsresourceentrycache.h:218
namespace f4m_141c8f610 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange_141c8f610(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire_141c8f610(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange_141c8f610(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_op_assign(void* extra, StatefulObject* object);
uint32_t BSModelDB_OutputModelInfoFunctor_op_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject DAT_1436d4100;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects_141c8f610(StatefulObjectArray* objects, VisitContext* context)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &DAT_1436d4100 && TryAcquire_141c8f610(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_op_assign(context->extra, current);
            result = BSModelDB_OutputModelInfoFunctor_op_call(context->target, current, context->extra);
        }
    }
}
}   // namespace f4m_141c8f610

// @f4 0x141c8f6f0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::ForEachImp   bsresourceentrycache.h:218
namespace f4m_141c8f700 {
struct StreamedResource141c8f700 {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable141c8f700 {
    void* unk00;
    StreamedResource141c8f700** slots;
    uint32_t slotCount;

    void CopyLoadedResources_141c8f700(ResourceSlotTable141c8f700* target);
};

inline uint32_t AtomicCompareExchange141c8f700(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource141c8f700 DAT_1436d4100;
extern void BSResource_RHandleType_op_assign(StreamedResource141c8f700** dest, StreamedResource141c8f700* resource);

// src: reasoned name
void ResourceSlotTable141c8f700::CopyLoadedResources_141c8f700(ResourceSlotTable141c8f700* target)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource141c8f700* resource = slots[i];
        if (resource && resource != &DAT_1436d4100) {
            StreamedResource141c8f700* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange141c8f700(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_op_assign(target->slots, slots[i]);
        }
    }
}
}   // namespace f4m_141c8f700

// @f4 0x141c8f8c0
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::ProcessBusyHandles<<lambda_01b159edad53bc303da88c6dac0bad5c> >   bsqueuedresourcecollection.h:192
namespace f4m_141c8f8d0 {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;
        char pad_handle_array[0x18];

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    };
    HandleArray HandlesA;
    uint32_t BusyList;

    uint32_t BSQueuedResourceCollection_ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* DAT_1458cd0a0;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::BSQueuedResourceCollection_ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = DAT_1458cd0a0;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace f4m_141c8f8d0

// @f4 0x141c8fa30
// BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>,2>::ProcessBusyHandles<<lambda_632a59486d6a431e0379b57df52c1a58> >   bsqueuedresourcecollection.h:192
namespace f4m_141c8fa40 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry(void*, void*, uint32_t);
}
extern void* DAT_1458cd0a0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_2(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141c8fa40

// @f4 0x141c8fe30
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,B   bstlocklessqueue.h:386
namespace f4m_141c8fe40 {
struct _141c8fe40_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c8fe40_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c8fe40_Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c8fe40_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_141c8fe40_Ring* r, _141c8fe40_Entry* e);

struct LockFreeEntryMap_141c8fe40 {
    _141c8fe40_Entry entries[4096];
    _141c8fe40_Ring ring1;
    _141c8fe40_Ring ring2;

    LockFreeEntryMap_141c8fe40();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap_141c8fe40::LockFreeEntryMap_141c8fe40() {
    for (int i = 0; i < 4096; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c8fe40

// @f4 0x141c90460
// BSModelDB::`anonymous namespace'::OutputModelInfoFunctor::operator()   bsmodeldb.cpp:68
namespace f4m_141c90470 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* fixedString) throw();
void NiBinaryStream_PutS(void* callback, char* text);
extern const char DAT_142d01958[];
extern const char DAT_142d01948[];

class NiRefObject_141c90470
{
public:
    virtual ~NiRefObject_141c90470();
    virtual void DeleteThis();
    uint32_t refCount;           // 0x08
    char pad0c[4];
    char name[8];                     // 0x10 (BSFixedString)
    char pad18[0x6c - 0x18];
    float value;                      // 0x6c
};

struct Owner_141c90470
{
    NiRefObject_141c90470* unused00;
    char pad[0x20 - 8];
    NiRefObject_141c90470* node;      // 0x20
};

struct Reporter_141c90470
{
    void* callback;                   // 0x00
    char text[0x184];                 // 0x08
    uint32_t threshold;               // 0x18c

    int BSModelDB_OutputModelInfoFunctor_op_call(void* unused, Owner_141c90470** ownerPtr);
};

int Reporter_141c90470::BSModelDB_OutputModelInfoFunctor_op_call(void* unused, Owner_141c90470** ownerPtr)
{
    NiRefObject_141c90470* node = (*ownerPtr)->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > threshold) {
        const char* name = BSFixedString_QString(node->name);
        FormatTextBuffer(text, 0x184, DAT_142d01958, node->refCount, name ? name : DAT_142d01948, (double)node->value);
        if (callback)
            NiBinaryStream_PutS(callback, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->DeleteThis();
    return 1;
}
}   // namespace f4m_141c90470

// @f4 0x141c90960
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireIfA   bsresourceentrycache.h:254
namespace f4m_141c90970 {
struct _141c90970_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c90970_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4100[];
_141c90970_Key** BSResource_REntryCache_Search(void* self, const _141c90970_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailable(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c90970(void* self, const _141c90970_Key* key) {
    _141c90970_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4100);
    if (p && *p && *p != (_141c90970_Key*)DAT_1436d4100) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c90970

// @f4 0x141c90a90
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs,BSResource::DAP,64> >::AcquireIfA   bsresourceentrycache.h:275
namespace f4m_141c90aa0 {
struct _141c90aa0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c90aa0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436d4100[];
_141c90aa0_Key** BSResource_REntryCache_Search(void* self, const _141c90aa0_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c90aa0(void* self, const _141c90aa0_Key* key) {
    _141c90aa0_Key** p = BSResource_REntryCache_Search(self, key, DAT_1436d4100);
    if (p && *p && *p != (_141c90aa0_Key*)DAT_1436d4100) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c90aa0

// @f4 0x141c91580
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:478
namespace f4m_141c91590 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BSModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BSModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<NiPointer<NiNode>, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][24];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x141c91590
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = BSTIntrusiveRBTree_Search(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(this, &pdead.head);
}

} // namespace BSResource
}   // namespace f4m_141c91590

// @f4 0x142af4280
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142af4290 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142af4290

// @f4 0x142af4290
// BSModelDB::`dynamic initializer for 'ErrorObjectName''   bsmodeldb.cpp:35
namespace f4m_142af42a0 {
extern unsigned char BSModelDB_ErrorObjectName[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void BSModelDB_destroy_ErrorObjectName();

void BSModelDB_init_ErrorObjectName()
{
    BSFixedString_ctor(BSModelDB_ErrorObjectName, "Meshes\\Marker_Error.NIF");
    atexit_f(BSModelDB_destroy_ErrorObjectName);
}
}   // namespace f4m_142af42a0

// @f4 0x142af42c0
// BSModelDB::`dynamic initializer for 'NifExt''   bsmodeldb.cpp:32
namespace f4m_142af42d0 {
extern unsigned char BSModelDB_NifExt[];
void BSResource_ID_ctor(void*, const char*);

void BSModelDB_init_NifExt()
{
    BSResource_ID_ctor(BSModelDB_NifExt, ".nif");
}
}   // namespace f4m_142af42d0

// @f4 0x142af42e0
// BSModelDB::`anonymous namespace'::`dynamic initializer for 'NifID''   bsmodeldb.cpp:54
namespace f4m_142af42f0 {
extern unsigned char DAT_145e4fcd0[];
void BSResource_ID_ctor(void*, const char*);

void BSModelDB_init_NifID()
{
    BSResource_ID_ctor(DAT_145e4fcd0, ".nif");
}
}   // namespace f4m_142af42f0

// @f4 0x142bfe2e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfe2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bfe2f0

// @f4 0x142bfe2f0
// BSModelDB::`dynamic atexit destructor for 'ErrorObjectName''
namespace f4m_142bfe300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSModelDB_ErrorObjectName;
void BSFixedString_dtor(void *object);

void BSModelDB_destroy_ErrorObjectName() { BSFixedString_dtor(&BSModelDB_ErrorObjectName); }
}   // namespace f4m_142bfe300
