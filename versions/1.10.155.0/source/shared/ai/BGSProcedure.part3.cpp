#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c0390
// BGSPackageFlagOverrides::Load   bgsprocedure.cpp:502
namespace f4m_1406c03a0 {
extern "C" void TESFile_GetChunkData(void* self, void* out, uint32_t size);
extern "C" void TESFile_NextChunk(void* self);

struct Cls_1406c03a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
};

struct Local_1406c03a0 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
    uint8_t unk0d;
    uint16_t unk0e;
};

extern "C" void BGSPackageFlagOverrides_Load(Cls_1406c03a0* self, void* src)
{
    Local_1406c03a0 local;
    local.unk00 = 0;
    local.unk04 = 0;
    local.unk08 = 0;
    local.unk0a = 0;
    local.unk0c = 0;
    local.unk0d = 0;
    local.unk0e = 0;
    TESFile_GetChunkData(src, &local, 0x10);
    TESFile_NextChunk(src);
    self->unk00 = local.unk00;
    self->unk04 = local.unk04;
    self->unk08 = local.unk08;
    self->unk0a = local.unk0a;
    self->unk0c = local.unk0c;
}
}   // namespace f4m_1406c03a0

// @f4 0x1406c0400
// BGSPackageFlagOverrides::Load_DEPRECATED   bgsprocedure.cpp:517
namespace f4m_1406c0410 {
extern "C" void TESFile_GetChunkData(void* self, void* out, uint32_t size);
extern "C" void TESFile_NextChunk(void* self);

struct Cls_1406c0410 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
    uint8_t unk0c;
};

struct Src_1406c0410 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" void BGSPackageFlagOverrides_Load_DEPRECATED(Cls_1406c0410* self, void* src)
{
    Src_1406c0410 tmp;
    tmp.unk00 = 0;
    tmp.unk04 = 0;
    tmp.unk08 = 0;
    tmp.unk0a = 0;
    TESFile_GetChunkData(src, &tmp, 0xc);
    TESFile_NextChunk(src);
    self->unk00 = tmp.unk00;
    self->unk0c = 2;
    self->unk04 = tmp.unk04;
    self->unk08 = tmp.unk08;
    self->unk0a = tmp.unk0a;
}
}   // namespace f4m_1406c0410

// @f4 0x1406c0470
// BGSProcedureBase::Load   bgsprocedure.cpp:99
namespace f4m_1406c0480 {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
    CHUNK_FNAM = 0x4D414E46,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019 (vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual uint32_t GetParameterCount() const;     // slot 17
    virtual void Load(TESFile* apFile);
};

// src: PC_PDB_2019
class BGSProcedureBase : public IProcedure
{
public:
    // src: PC_PDB_2019
    class ParameterArray
    {
    public:
        void Load(TESFile* apFile, uint32_t auiCount);

        uint8_t pad00[0x20];
    };

    virtual void Load(TESFile* apFile);

    ParameterArray Parameters;                  // 08
    uint32_t uiFlags;                           // 28
    BGSPackageFlagOverrides* pFlagOverrides;    // 30
};

// src: PC_PDB_2019 0x1406c0480
void BGSProcedureBase::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    if (apFile->GetTESChunk() == CHUNK_FNAM) {
        apFile->GetChunkData(&uiFlags, sizeof(uiFlags));
        apFile->NextChunk();
    }
    const uint32_t uiCount = GetParameterCount();
    Parameters.Load(apFile, uiCount);
    if (apFile->GetTESChunk() == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (apFile->GetTESChunk() == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace f4m_1406c0480

// @f4 0x1406c0620
// BGSProcedureBase::Validate   bgsprocedure.cpp:191
namespace f4m_1406c0630 {
// Provenance: BGSProcedureBase, virtual function slot 6 (RTTI).
struct ProcedureContext {
    void* field0;
    void* field8;
    void* field10;
};

struct ProcedureParam {
    void* data;
    void* context;
};

struct ProcedureEntry {
    unsigned char id;
    unsigned char pad[7];
};

void BGSPackageDataValidationContext_ctor(ProcedureParam* out, void* a, void* b);
void* BGSPackageDataList_GetByUID(void* manager, unsigned char id);

struct BGSProcedureVTable {
    void* slots[20];
    bool (*isValid)(void* self, uint32_t index);
};

struct BGSProcedureBase {
    BGSProcedureVTable* vtable;
    ProcedureEntry* entries;
    unsigned char gap10[8];
    uint32_t count;
    unsigned char gap1c[4];
    bool pointerEntries;
};

struct ProcedureVTable {
    void* slots[5];
    bool (*accept)(void* self, ProcedureParam* param);
};

struct ResolvedProcedure {
    ProcedureVTable* vtable;
};

bool BGSProcedureBase_Validate(BGSProcedureBase* self, ProcedureContext** ctx)
{
    ProcedureContext* context = *ctx;
    uint32_t count = self->count;
    void* manager = context->field10;
    void* second = context->field8;
    void* first = context->field0;

    bool ok = true;
    ProcedureParam param;
    BGSPackageDataValidationContext_ctor(&param, first, second);

    uint32_t i = 0;
    for (; i < count; ++i) {
        if (!self->vtable->isValid(self, i))
            continue;

        ProcedureEntry* entry = &self->entries[i];
        ResolvedProcedure* procedure;
        if (self->pointerEntries)
            procedure = *(ResolvedProcedure**)entry;
        else
            procedure = (ResolvedProcedure*)BGSPackageDataList_GetByUID(manager, entry->id);

        if (procedure && procedure->vtable->accept(procedure, &param)) {
            ok = true;
        } else {
            ok = false;
            i = count;
        }
    }
    return ok;
}
}   // namespace f4m_1406c0630

// @f4 0x1406c0770
// BGSProcedureBase::AllocateLocation   bgsprocedure.cpp:261
namespace f4m_1406c0780 {
struct Owner_140004370;
void* BSTFactoryManager_GetFactory_2(Owner_140004370* factories, const unsigned long long& key) throw();
Owner_140004370& BSTSingletonImplicit_QInstance_2() throw();

class IAIWorldLocation
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22();
    virtual const unsigned long long& GetFactoryKey() const;   // 0xb8
};

class IAIWorldLocationCreator
{
public:
    virtual void s0(); virtual void s1();
    virtual void Destroy(IAIWorldLocation* location);          // 0x10
};

class BGSProcessParams
{
public:
    void* field00;
    void* field08;
    struct BGSPackageDataList* pDataList;   // 0x10
};

class IProcedureTreeExecState;

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;              // 0x00
    IProcedureTreeExecState& rExecState;    // 0x08
    bool bNodeDone;                         // 0x10
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct AILocationContext_1406c0780
{
    void* first;
    void* second;
    void* third;
};

class IAIWorldLocationHandle
{
public:
    virtual void h0();
    virtual IAIWorldLocation* GetLocation(AILocationContext_1406c0780& context);   // 0x08 of vtable
};

class IPackageData
{
public:
    virtual void p0();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
public:
};

struct BGSPackageDataList
{
    IPackageData* GetByUID(uint8_t uid) const;
};

class IProcedure
{
public:
    virtual void p0();
};

class BGSProcedureBase : public IProcedure
{
public:
    IPackageDataAIWorldLocationHandle* AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const;

    struct ParameterArray
    {
        void** data;        // 0x08
        char pad[0x10];
        bool pointers;      // 0x20
    };

    ParameterArray Parameters;
};

// src: PC_PDB_2019 0x1406c0780
IPackageDataAIWorldLocationHandle* BGSProcedureBase::AllocateLocation(BGSProcessContext& arContext, uint32_t aiParamIndex, const IAIWorldLocation*& arpLocation) const
{
    const IAIWorldLocation* old = arpLocation;
    if (old)
    {
        IAIWorldLocationCreator* creator = (IAIWorldLocationCreator*)BSTFactoryManager_GetFactory_2(&BSTSingletonImplicit_QInstance_2(), old->GetFactoryKey());
        if (creator)
            creator->Destroy(const_cast<IAIWorldLocation*>(old));
    }
    arpLocation = 0;
    BGSPackageDataList* list = arContext.rParams.pDataList;
    IPackageData* data;
    void** slot = &Parameters.data[aiParamIndex];
    if (Parameters.pointers)
        data = *(IPackageData**)slot;
    else
        data = list->GetByUID(*(uint8_t*)slot);
    IPackageDataAIWorldLocationHandle* handle = static_cast<IPackageDataAIWorldLocationHandle*>(data);
    if (handle)
    {
        BGSProcessParams& p = arContext.rParams;
        void* a = p.field00; void* b = p.pDataList; void* c = p.field08;
        AILocationContext_1406c0780 locContext = { a, b, c };
        arpLocation = handle->GetLocation(locContext);
    }
    return handle;
}
}   // namespace f4m_1406c0780

// @f4 0x1406c09a0
// BGSProcedureBase::ParameterArray::GetParam   bgsprocedure.cpp:313
namespace f4m_1406c09b0 {
// name: 85 callers in package/procedure code

void* BGSPackageDataList_GetByUID(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt_1406c09b0(void* self, uint32_t index, void* arg)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[index];
    if (*reinterpret_cast<uint8_t*>(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return BGSPackageDataList_GetByUID(arg, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace f4m_1406c09b0

// @f4 0x1406c09d0
// BGSProcedureBase::ParameterArray::GetParam   bgsprocedure.cpp:332
namespace f4m_1406c09e0 {
// name: 85 callers in package/procedure code

void* BGSPackageDataList_GetByUID(void* target, uint32_t index);

// src: reasoned name (indexed element accessor: returns the stored pointer when the flag is set,

void* PackageDataArray_GetAt_1406c09e0(void* self, uint32_t index, void* arg)
{
    void** items = *static_cast<void***>(self);
    void** element = &items[index];
    if (*reinterpret_cast<uint8_t*>(static_cast<char*>(self) + 0x18) != 0) {
        return *element;
    }
    return BGSPackageDataList_GetByUID(arg, *reinterpret_cast<uint8_t*>(element));
}
}   // namespace f4m_1406c09e0

// @f4 0x1406c0a00
// BGSProcedureBase::ParameterArray::Load   bgsprocedure.cpp:441
namespace f4m_1406c0a10 {
// Chunk ids of a plugin file record (the four characters as they sit in the file).
enum CHUNK_ID {
    CHUNK_PKCU = 0x55434B50,  // "PKCU"
    CHUNK_PKC2 = 0x32434B50   // "PKC2"
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    bool SetSize(uint32_t auiSize);
};

class BGSProcedureBase {
public:
    class ParameterArray {
    public:
        union Parameter {
            unsigned char cIndex;
            void* pPointer;
        };

        void Load(TESFile* apFile, unsigned int aiNumParams);

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;
        bool bPointerMode;
    };
};

// src: PC_PDB_2019 0x1406c0a10
void BGSProcedureBase::ParameterArray::Load(TESFile* apFile, unsigned int aiNumParams)
{
    if (ParametersA.QSize() <= aiNumParams)
        ParametersA.SetSize(aiNumParams);

    for (unsigned int i = 0; i < aiNumParams; ++i) {
        CHUNK_ID eChunk = apFile->GetTESChunk();
        if (eChunk == CHUNK_PKCU) {
            unsigned int oldData;
            memset(&oldData, 0, sizeof(oldData));
            apFile->GetChunkData(&oldData, sizeof(oldData));
            apFile->NextChunk();
            ParametersA[i].cIndex = (unsigned char)oldData;
        } else if (eChunk == CHUNK_PKC2) {
            unsigned char data;
            memset(&data, 0, sizeof(data));
            apFile->GetChunkData(&data, sizeof(data));
            apFile->NextChunk();
            ParametersA[i].cIndex = data;
        } else {
            ParametersA[i].cIndex = 0xFF;
        }
    }

    CHUNK_ID eChunk = apFile->GetTESChunk();
    while (eChunk == CHUNK_PKCU || eChunk == CHUNK_PKC2) {
        apFile->NextChunk();
        eChunk = apFile->GetTESChunk();
    }
}
}   // namespace f4m_1406c0a10

// @f4 0x1406c0ae0
// BGSProcedureBase::ParameterArray::SetPointerMode   bgsprocedure.cpp:286
namespace f4m_1406c0af0 {
struct Resolver_1406c0af0;
struct Target_1406c0af0;

// Each entry holds an index until it is resolved into a pointer.
union Entry_1406c0af0
{
    uint8_t           index;
    Target_1406c0af0* target;
};

Target_1406c0af0* BGSPackageDataList_GetByUID(Resolver_1406c0af0* resolver, uint8_t index);

struct List_1406c0af0
{
    void BGSProcedureBase_ParameterArray_SetPointerMode(Resolver_1406c0af0* resolver);

    Entry_1406c0af0* begin() { return size == 0 ? NULL : entries; }
    Entry_1406c0af0* end() { return size == 0 ? NULL : entries + size; }

    Entry_1406c0af0* entries;  // 0x00
    uint64_t         unk08;
    uint32_t         size;     // 0x10
    uint32_t         unk14;
    bool             resolved; // 0x18
};

// Resolves every entry's index into its target, once.
void List_1406c0af0::BGSProcedureBase_ParameterArray_SetPointerMode(Resolver_1406c0af0* resolver)
{
    if (!resolved)
    {
        resolved = true;
        for (Entry_1406c0af0& entry : *this)
        {
            entry.target = BGSPackageDataList_GetByUID(resolver, entry.index);
        }
    }
}
}   // namespace f4m_1406c0af0

// @f4 0x1406c0b50
// BGSProcedureBase::ParameterArray::SetIndexMode   bgsprocedure.cpp:300
namespace f4m_1406c0b60 {
struct KeyLookup;

union CachedKey
{
    uint64_t lookupKey;
    uint8_t result;
};

struct CachedKeyArray
{
    CachedKey* entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    CachedKey* Iterator(uint32_t index, uint32_t available) const
    {
        CachedKey* current = 0;
        if (available)
            current = entries + index;
        return current;
    }
};

struct CachedKeys
{
    CachedKeyArray keys;
    bool needsRefresh;
};

uint8_t BGSPackageDataList_GetUIDForData(KeyLookup* lookup, uint64_t key);

void BGSProcedureBase_ParameterArray_SetIndexMode(CachedKeys* cache, KeyLookup* lookup)
{
    if (cache->needsRefresh)
    {
        cache->needsRefresh = false;
        const uint32_t count = cache->keys.count;
        CachedKey* current = cache->keys.Iterator(0, count);
        CachedKey* end = cache->keys.Iterator(count, count);
        if (current != end)
        {
            do
            {
                current->result = BGSPackageDataList_GetUIDForData(lookup, current->lookupKey);
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace f4m_1406c0b60

// @f4 0x1406c0cf0
// BGSProcedureBase::MountOrDismountHorse   bgsprocedure.cpp:55
namespace f4m_1406c0d00 {
extern "C" bool Actor_CanUseMount(void* self);
extern "C" bool Actor_InitiateMountPackage(void* self, bool flag);
extern "C" bool Actor_InitiateDismountPackage(void* self);

extern "C" bool BGSProcedureBase_MountOrDismountHorse(void** self, bool flag)
{
    void* obj = *static_cast<void**>(*self);
    if (flag) {
        if (Actor_CanUseMount(obj)) {
            return Actor_InitiateMountPackage(obj, false);
        }
        return false;
    }
    return Actor_InitiateDismountPackage(obj);
}
}   // namespace f4m_1406c0d00

// @f4 0x1406c0d50
// BGSProcedureDone::Process   bgsprocedure.cpp:534
namespace f4m_1406c0d60 {
struct Arg1;
struct Type1_0;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x30];
	unsigned char u30;
};

void BGSProcessContext_SetNodeSucceeded(Arg1*);

void BGSProcedureDone_Process(void*, Arg1* apArg1)
{
	BGSProcessContext_SetNodeSucceeded(apArg1);
	Type1_0* v0 = apArg1->p0;
	apArg1->p0->u30 = 1;
}
}   // namespace f4m_1406c0d60

// @f4 0x1406c0d80
// BGSProcedureDone::InitSDM   bgsprocedure.cpp:38
namespace f4m_1406c0d90 {
class BGSProcedureDone; // src: RTTI
class IProcedure;       // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_op_assign( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash( ProcedureFactoryTable* table );
extern "C" int  atexit_f( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_op_assign( this, BSFixedString_ctor( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDone, IProcedure>         ProcedureDoneCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_3();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName;
extern "C" uint64_t      autoRegBGSProcedureDone_f;
extern "C" uint32_t      DAT_145a04f88;
extern "C" void          InitSDM_2_destroy_autoRegBGSProcedureDone();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureDoneFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName.Assign( "Done" );

    if ( ( DAT_145a04f88 & 1 ) == 0 )
    {
        DAT_145a04f88 |= 1;
        void* self = new ( &autoRegBGSProcedureDone_f )
            AutoRegisterFactory<ProcedureDoneCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_3()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC( &crc, BGSProcedureTyped_ProcedureTypeName.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash( table );
        }
        new ( &autoRegBGSProcedureDone_f ) AutoRegisterCreator<BGSProcedureDone, ProcedureFactoryManager>();
        atexit_f( &InitSDM_2_destroy_autoRegBGSProcedureDone );
    }
}
}   // namespace f4m_1406c0d90

// @f4 0x1406c0f10
// UnitTestBGSProcedureFactory   bgsprocedure.cpp:543
namespace f4m_1406c0f20 {
struct BSFixedString_1406c0f20 {
    const char* data;
};

struct _Obj_1406c0f20 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406c0f20 {
    void** vtbl;
    _Obj_1406c0f20* GetObj() {
        typedef _Obj_1406c0f20* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406c0f20 {
    const char* key;
    _Val_1406c0f20* val;
    _Entry_1406c0f20* next;
};

extern "C" {
    extern BSFixedString_1406c0f20 BGSProcedureTyped_ProcedureTypeName;
    void BSCRC32_GenerateCRC(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406c0f20 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406c0f20* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406c0f20* entries;

    _Entry_1406c0f20* Find(uint32_t h, const BSFixedString_1406c0f20& key) {
        _Entry_1406c0f20* res = 0;
        if (entries) {
            _Entry_1406c0f20* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406c0f20* BSTSingletonImplicit_QInstance_3();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: PC_PDB_2019 0x1406c0f20
void DestroyNamedEntry_1406c0f20() {
    _Table_1406c0f20* tbl = BSTSingletonImplicit_QInstance_3();
    const BSFixedString_1406c0f20& k = BGSProcedureTyped_ProcedureTypeName;
    uint32_t h;
    BSCRC32_GenerateCRC(&h, k.data, 0);
    _Entry_1406c0f20* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406c0f20* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406c0f20

// @f4 0x142a57a00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a57a10 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a57a10

// @f4 0x142a57a90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57aa0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_2();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_2() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_2);
    atexit_f(destroy_TypeName_2);
}
}   // namespace f4m_142a57aa0

// @f4 0x142a57ab0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57ac0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_3();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_3() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_3);
    atexit_f(destroy_TypeName_3);
}
}   // namespace f4m_142a57ac0

// @f4 0x142a57ad0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57ae0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_4();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_4() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_4);
    atexit_f(destroy_TypeName_4);
}
}   // namespace f4m_142a57ae0

// @f4 0x142a57af0
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57b00 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_5();
extern uint64_t BGSTypedItem_TypeName_5;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_5() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_5);
    atexit_f(destroy_TypeName_5);
}
}   // namespace f4m_142a57b00

// @f4 0x142a57b10
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57b20 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_6();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_6() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_6);
    atexit_f(destroy_TypeName_6);
}
}   // namespace f4m_142a57b20

// @f4 0x142a57b30
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57b40 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_7();
extern uint64_t BGSTypedItem_TypeName_7;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_7() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_7);
    atexit_f(destroy_TypeName_7);
}
}   // namespace f4m_142a57b40

// @f4 0x142a57b50
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57b60 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_8();
extern uint64_t BGSTypedItem_TypeName_8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_8() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_8);
    atexit_f(destroy_TypeName_8);
}
}   // namespace f4m_142a57b60

// @f4 0x142a57b70
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57b80 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_9();
extern uint64_t BGSTypedItem_TypeName_9;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_9() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_9);
    atexit_f(destroy_TypeName_9);
}
}   // namespace f4m_142a57b80

// @f4 0x142a57b90
// `dynamic initializer for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''   bgstypeditem.h:57
namespace f4m_142a57ba0 {
void BSFixedString_ctor_2(void* object);
void atexit_f(void (*callback)());
void destroy_TypeName_10();
extern uint64_t BGSTypedItem_TypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_TypeName_10() {
    BSFixedString_ctor_2(&BGSTypedItem_TypeName_10);
    atexit_f(destroy_TypeName_10);
}
}   // namespace f4m_142a57ba0

// @f4 0x142bb9130
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName''
namespace f4m_142bb9140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void destroy_TypeName_12() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace f4m_142bb9140

// @f4 0x142bb9140
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void destroy_TypeName_13() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace f4m_142bb9150

// @f4 0x142bb9150
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void destroy_TypeName_14() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace f4m_142bb9160

// @f4 0x142bb9160
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void destroy_TypeName_15() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace f4m_142bb9170

// @f4 0x142bb9170
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb9180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void destroy_TypeName_16() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace f4m_142bb9180

// @f4 0x142bb9180
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb9190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_7;
void BSFixedString_dtor(void *object);

void destroy_TypeName_17() { BSFixedString_dtor(&BGSTypedItem_TypeName_7); }
}   // namespace f4m_142bb9190

// @f4 0x142bb9190
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName''
namespace f4m_142bb91a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_8;
void BSFixedString_dtor(void *object);

void destroy_TypeName_18() { BSFixedString_dtor(&BGSTypedItem_TypeName_8); }
}   // namespace f4m_142bb91a0

// @f4 0x142bb91a0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName''
namespace f4m_142bb91b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_9;
void BSFixedString_dtor(void *object);

void destroy_TypeName_19() { BSFixedString_dtor(&BGSTypedItem_TypeName_9); }
}   // namespace f4m_142bb91b0

// @f4 0x142bb91b0
// `dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName''
namespace f4m_142bb91c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_10;
void BSFixedString_dtor(void *object);

void destroy_TypeName_20() { BSFixedString_dtor(&BGSTypedItem_TypeName_10); }
}   // namespace f4m_142bb91c0

// @f4 0x142bb91c0
// `BGSProcedureDone::InitSDM'::`2'::`dynamic atexit destructor for 'autoRegBGSProcedureDone''
namespace f4m_142bb91d0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c49d38;
extern void* autoRegBGSProcedureDone_f;

void InitSDM_2_destroy_autoRegBGSProcedureDone_2()
{
    autoRegBGSProcedureDone_f = &DAT_142c49d38;
}
}   // namespace f4m_142bb91d0
