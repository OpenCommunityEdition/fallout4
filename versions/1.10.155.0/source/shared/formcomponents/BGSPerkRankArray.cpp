#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1401463d0
// BGSPerkRankArray::BGSPerkRankArray   bgsperkrankarray.cpp:32
namespace f4m_1401463e0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* DAT_142c58738[];

Object* BGSPerkRankArray_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c58738;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1401463e0

// @f4 0x1401463f0
// BGSPerkRankArray::~BGSPerkRankArray   bgsperkrankarray.cpp:37
namespace f4m_140146400 {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* DAT_142c58738[];
extern void* DAT_142c4bf38[];
void BGSPerkRankArray_ClearPerks(Object*, unsigned int);

void BGSPerkRankArray_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c58738;
	BGSPerkRankArray_ClearPerks(apThis, 0);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140146400

// @f4 0x140146420
// BGSPerkRankArray::InitializeDataComponent   bgsperkrankarray.cpp:43
namespace f4m_140146430 {
// Does nothing (an empty override or callback).
void BGSPerkRankArray_InitializeDataComponent()
{
}
}   // namespace f4m_140146430

// @f4 0x140146430
// BGSPerkRankArray::ClearDataComponent   bgsperkrankarray.cpp:48
namespace f4m_140146440 {
// Forwards to BGSPerkRankArray_ClearPerks with a null second argument.

struct Object140146440
{
	void BGSPerkRankArray_ClearDataComponent();
	void BGSPerkRankArray_ClearPerks(void* a_arg);
};

void Object140146440::BGSPerkRankArray_ClearDataComponent()
{
	BGSPerkRankArray_ClearPerks(0);
}
}   // namespace f4m_140146440

// @f4 0x140146440
// BGSPerkRankArray::CopyComponent   bgsperkrankarray.cpp:173
namespace f4m_140146450 {
// src: PC_PDB_2019 0x140146450
// Shared/FormComponents/BGSPerkRankArray.cpp

class BGSPerk;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08
};

class BGSPerkRankArray : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

protected:
    void ClearPerks(bool abUnk);

private:
    void AllocatePerkRankArray(unsigned int auiCount);

public:
    PerkRankData* pPerksA;     // 0x08
    unsigned int uiPerkCount;  // 0x10
};

void BGSPerkRankArray::CopyComponent(BaseFormComponent* apCopyFC)
{
    ClearPerks(true);

    BGSPerkRankArray* pCopy = dynamic_cast<BGSPerkRankArray*>(apCopyFC);
    if (!pCopy)
        return;

    if (!pCopy->pPerksA)
        return;

    unsigned int uiCount = pCopy->uiPerkCount;
    if (uiCount != 0)
    {
        AllocatePerkRankArray(uiCount);

        for (unsigned int i = 0; i < uiCount; ++i)
        {
            pPerksA[i].pPerk = pCopy->pPerksA[i].pPerk;
            pPerksA[i].rank = pCopy->pPerksA[i].rank;
        }
    }
}
}   // namespace f4m_140146450

// @f4 0x1401464f0
// BGSPerkRankArray::Load   bgsperkrankarray.cpp:207
namespace f4m_140146500 {
extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiSize);
    bool NextChunk();

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void BSStreamer_ScrapAllocator_Allocate();                                     // Allocate
        void BSStreamer_ScrapAllocator_Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: PC_PDB_2019
struct PerkRankData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    void* pPerk;            // 00
    uint8_t cRank;          // 08
};

// src: PC_PDB_2019
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019
class BGSPerkRankArray : public BaseFormComponent
{
public:
    void Load(TESFile* apFile);

private:
    void AllocatePerkRankArray(uint32_t auiCount);

public:
    PerkRankData* pPerksA;  // 08
    uint32_t uiPerkCount;   // 10
};

// src: PC_PDB_2019 0x140146500
void BGSPerkRankArray::Load(TESFile* apFile)
{
    FormTypeScope scope(0x62);
    if (apFile) {
        uint32_t uicount = 0;
        apFile->GetChunkData(&uicount, sizeof(uicount));
        if (uicount) {
            AllocatePerkRankArray(uicount);
            for (uint32_t i = 0; i < uicount; ++i) {
                apFile->NextChunk();
                PerkRankData& rank = pPerksA[i];
                BSStreamer::ScrapStreamer stream;
                stream.m_size = apFile->m_chunkSize;
                stream.BSStreamer_ScrapAllocator_Allocate();
                stream.Start(apFile->m_formVersion);
                if (apFile->GetChunkData(stream.m_data, stream.m_size))
                    rank.LoadFrom(stream);
                stream.BSStreamer_ScrapAllocator_Free();
            }
        }
    }
    scope.Restore();
}
}   // namespace f4m_140146500

// @f4 0x1401468e0
// BGSPerkRankArray::ForEachPerk   bgsperkrankarray.cpp:447
namespace f4m_1401468f0 {
struct VisitEntry
{
    const void* key;
    void* value;
};

struct EntryVisitor
{
    virtual int Visit(VisitEntry& entry);
};

struct EntryCollection
{
    uintptr_t collectionState;
    VisitEntry* entries;
    uint32_t count;

    void BGSPerkRankArray_ForEachPerk(EntryVisitor& visitor);
};

void EntryCollection::BGSPerkRankArray_ForEachPerk(EntryVisitor& visitor)
{
    if (entries)
    {
        int status = 1;
        uint32_t index = 0;
        while (index < count && status == 1)
        {
            status = visitor.Visit(entries[index]);
            ++index;
        }
    }
}
}   // namespace f4m_1401468f0

// @f4 0x140146a00
// BGSPerkRankArray::AllocatePerkRankArray   bgsperkrankarray.cpp:149
namespace f4m_140146a10 {
// src: PC_PDB_2019 0x140146a10
// Shared/FormComponents/BGSPerkRankArray.cpp

class BGSPerk;

class BaseFormComponent
{
public:
    virtual void v00();
    virtual void v02();
    virtual void v04();
    virtual void v06();
    virtual void v08();
};

struct PerkRankData
{
    BGSPerk* pPerk;   // 0x00
    uint8_t rank;     // 0x08

    PerkRankData() : pPerk(0), rank(1) {}
};

class BGSPerkRankArray : public BaseFormComponent
{
protected:
    void ClearPerks(bool abUnk);

private:
    void AllocatePerkRankArray(unsigned int auiCount);

public:
    PerkRankData* pPerksA;     // 0x08
    unsigned int uiPerkCount;  // 0x10
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(char* cbuffer, unsigned long long size, unsigned int align, bool unk);
    extern uint32_t DAT_1438cce00;
    extern char DAT_1438cc980[];
}

inline void* operator new[](size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

void BGSPerkRankArray::AllocatePerkRankArray(unsigned int auiCount)
{
    if (pPerksA)
        ClearPerks(false);

    pPerksA = new PerkRankData[auiCount];
    uiPerkCount = auiCount;
}
}   // namespace f4m_140146a10

// @f4 0x140146ad0
// <lambda_a4023ab028cb91dea703c05fdfa0cde9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140146ae0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a4023ab0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140146ae0

// @f4 0x140146b60
// <lambda_6666acb541ea698ec04d232acee98565>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140146b70 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_6666acb5_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140146b70

// @f4 0x140146b80
// <lambda_6666acb541ea698ec04d232acee98565>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140146b90 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6666acb5(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140146b90

// @f4 0x140146bb0
// BSTArray<unsigned int,BSScrapArrayAllocator>::Add<int>   bstarray.inl:629
namespace f4m_140146bc0 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};



unsigned int BSTArray_Add(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}
}   // namespace f4m_140146bc0

// @f4 0x140146d00
// `anonymous namespace'::InitItemPerkRankDataVisitor::operator()   bgsperkrankarray.cpp:62
namespace f4m_140146d10 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cfbb0[];
extern unsigned char DAT_1436cb140[];

uint32_t InitItemPerkRankDataVisitor_op_call(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    if (arg2 == 0) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    outputValue1 = value1;
    if (value1 == 0) {
        return 1;
    }
    if (value2 == 0) {
        return 1;
    }
    const uint64_t callResult1 = TESForm_GetFile(value2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value6);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfbb0), 0);
    *reinterpret_cast<uint64_t*>(arg2) = callResult4;
    return 1;
}
}   // namespace f4m_140146d10

// @f4 0x140146d70
// BGSPerkRankArray::`scalar deleting destructor'
namespace f4m_140146d80 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

// src: RTTI
class BGSPerkRankArray : public BaseFormComponent
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
    }

    virtual ~BGSPerkRankArray() throw()
    {
        BGSPerkRankArray_ClearPerks(0);
    }

    void BGSPerkRankArray_ClearPerks(uint32_t unused) throw();
    void* BGSPerkRankArray_scalar_deleting_destructor(uint32_t flags);
};

void* BGSPerkRankArray::BGSPerkRankArray_scalar_deleting_destructor(uint32_t flags)
{
    this->BGSPerkRankArray::~BGSPerkRankArray();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140146d80

// @f4 0x1429ab240
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ab250 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429ab250

// @f4 0x142b57570
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b57580 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b57580
