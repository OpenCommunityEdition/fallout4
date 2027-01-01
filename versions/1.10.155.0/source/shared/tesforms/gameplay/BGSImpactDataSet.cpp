#include "f4_common.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <atomic>
#include <stddef.h>

// @f4 0x1404ac6f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1404ac700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404ac700

// @f4 0x1404ac700
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ac710 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ac710

// @f4 0x1404ac750
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ac760 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ac760

// @f4 0x1404ac7a0
// BGSImpactDataSet::BGSImpactDataSet   bgsimpactdataset.cpp:44
namespace f4m_1404ac7b0 {
extern void* DAT_142c8f808;
extern void* DAT_142c8fa68;
extern unsigned char DAT_1436ef0d8;
void TESForm_ctor(void* form);
void TESForm_InitializeData(void* form);

// Material-to-impact hash map (scatter table) embedded at +0x28.
struct ImpactMap {
    void Init() { capacity = 0; free = 0; good = 0; sentinel = &DAT_1436ef0d8; entries = 0; }
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    uint64_t unk20;
    void* entries;
};

// src: RTTI BGSImpactDataSet (TESForm at +0, BGSPreloadable at +0x20)
struct BGSImpactDataSet {
    void* vtblForm;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    void* vtblPreloadable;
    ImpactMap impactMap;
};

BGSImpactDataSet* BGSImpactDataSet_ctor(BGSImpactDataSet* self)
{
    TESForm_ctor(self);
    self->vtblForm = &DAT_142c8f808;
    self->vtblPreloadable = &DAT_142c8fa68;
    self->impactMap.Init();
    self->formType = 0x68;
    TESForm_InitializeData(self);
    return self;
}
}   // namespace f4m_1404ac7b0

// @f4 0x1404ac800
// BGSImpactDataSet::~BGSImpactDataSet   bgsimpactdataset.cpp:52
namespace f4m_1404ac810 {
struct TESFileArray;
struct BGSImpactData;
struct BGSMaterialType;

struct TESForm {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct BGSPreloadable {
    const void* dispatch;
};

struct ImpactMapEntry {
    const BGSMaterialType* material;
    BGSImpactData* impact;
    ImpactMapEntry* next;
};

struct ImpactTableState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ImpactMapEntry* sentinel;
    uint64_t allocatorReserved;
    ImpactMapEntry* entries;
};

struct ImpactMap {
    uint64_t reserved;
    ImpactTableState table;
};

struct BGSImpactDataSet : TESForm, BGSPreloadable {
    ImpactMap impactMap;
};

extern const void* const DAT_142c8f808[];
extern const void* const DAT_142c8fa68[];
extern const void* const DAT_142c4bf38[];
void BSTScatterTableBase_dtor(ImpactTableState* table);
void TESForm_dtor(TESForm* form);

// RTTI: BGSImpactDataSet and BaseFormComponent.
extern "C" void BGSImpactDataSet_dtor(BGSImpactDataSet* data)
{
    data->TESForm::dispatch = DAT_142c8f808;
    data->BGSPreloadable::dispatch = DAT_142c8fa68;
    BSTScatterTableBase_dtor(&data->impactMap.table);
    data->BGSPreloadable::dispatch = DAT_142c4bf38;
    TESForm_dtor(data);
}
}   // namespace f4m_1404ac810

// @f4 0x1404aca20
// BGSImpactDataSet::Load   bgsimpactdataset.cpp:92
namespace f4m_1404aca30 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_PNAM = 0x4D414E50,
};

// The header of the record being read.  src: modding community (TES4 record header)
struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControl2;
};

// A file-ID hash map of TESFile (0x30 bytes); this function does not use it.
struct FileMap
{
    uint64_t m_header;      // 00
    uint32_t m_unused;      // 08
    uint32_t m_size;        // 0c
    uint32_t m_free;        // 10
    uint32_t m_lastFree;    // 14
    void* m_end;            // 18
    uint64_t m_allocator;   // 20
    void* m_entries;        // 28
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    int m_lastError;                    // 000
    TESFile* pThreadSafeParent;         // 008
    FileMap ThreadSafeFileMap;          // 010
    void* spPageCache;                  // 040
    void* m_pLockedFile;                // 048
    void* m_pFile;                      // 050
    void* pFormUserDataBitArray;        // 058
    void* pFormVersionBitArray;         // 060
    void* pFormIDBitArray;              // 068
    char m_Filename[260];               // 070
    char m_Path[260];                   // 174
    char* m_pBuffer;                    // 278
    uint32_t m_uiBufferAllocSize;       // 280
    uint32_t m_firstCellOffset;         // 284
    uint32_t m_currCellOffset;          // 288
    void* m_pCurrCell;                  // 290
    uint32_t m_currRefOffset;           // 298
    FORM m_currentform;                 // 29c
    uint32_t m_currentchunkID;          // 2b4
    uint32_t m_chunkSize;               // 2b8 (m_actualChunkSize)
};

class BGSObjectTemplate
{
public:
    void Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual void vf009();
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void TESForm_LoadForm(TESFile* file);                            // loads the record header
    void TESForm_LoadVMData(TESFile* file);                            // loads VMAD
    void TESForm_LoadSoundTagComponent(TESFile* file);                            // loads STCP
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* SourceFiles;          // 08
    uint32_t iFormFlags;        // 10
    uint32_t m_formID;          // 14
    uint16_t sInGameFormFlags;  // 18
    uint8_t m_formType;         // 1a
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class BGSMaterialType : public TESForm
{
};

class BGSImpactData : public TESForm
{
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

inline uint32_t CalcHash(const BGSMaterialType* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)key, 0);
    return hash;
}

// stand-in: BSTHashMap<const BGSMaterialType*, BGSImpactData*>  src: modding community (BGSImpactDataSet::impactMap)
class ImpactDataMap
{
public:
    // One slot of the table: the key, the value and the next entry of its chain.
    struct Entry
    {
        BGSMaterialType* m_key;
        BGSImpactData* m_value;
        Entry* m_next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);       // takes a free entry, or 0 when the table is full
    void BSTScatterTableBase_Rehash();                       // grows the table

    // Stores the pair; false when the table has no free entry left.
    bool BSTScatterTableKernel_SetAt(Entry* entries, uint32_t hash, BGSMaterialType* const& key, BGSImpactData* const& value, bool& replaced)
    {
        if (!entries)
            return false;
        Entry* entry = &entries[hash & (m_size - 1)];
        if (!entry->m_next) {
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
            --m_free;
            return true;
        }
        for (Entry* it = entry; it != m_end; it = it->m_next) {
            if (it->m_key == key) {
                it->m_value = value;
                return true;
            }
        }
        Entry* freeEntry = BSTScatterTableKernel_GetNewEntry(entries);
        if (!freeEntry)
            return false;
        Entry* home = &entries[CalcHash(entry->m_key) & (m_size - 1)];
        if (home == entry) {
            freeEntry->m_key = key;
            freeEntry->m_next = entry->m_next;
            freeEntry->m_value = value;
            entry->m_next = freeEntry;
        } else {
            while (home->m_next != entry)
                home = home->m_next;
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            home->m_next = freeEntry;
            entry->m_key = key;
            entry->m_next = m_end;
            entry->m_value = value;
        }
        return true;
    }

    __forceinline void Insert(BGSMaterialType* const& key, BGSImpactData* const& value)
    {
        const uint32_t hash = CalcHash(key);
        bool replaced;
        while (!BSTScatterTableKernel_SetAt(m_entries, hash, key, value, replaced))
            BSTScatterTableBase_Rehash();
    }

    uint32_t m_unused;  // 00
    uint32_t m_size;    // 04
    uint32_t m_free;    // 08
    uint32_t m_lastFree;// 0c
    Entry* m_end;       // 10
    uint64_t m_allocator; // 18
    Entry* m_entries;   // 20
};

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    uint64_t m_impactMapHeader; // 28
    ImpactDataMap m_impactMap;  // 30
};

// One PNAM entry: a material and the impact used on it.  src: reasoned name
struct ImpactDataPair
{
    uint32_t m_material;
    uint32_t m_impact;
};

// src: PC_PDB_2019 0x1404aca30
bool BGSImpactDataSet::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->TESFile_GetTESForm() != 0x68) {
        outer.Restore();
        return false;
    }
    TESForm_LoadForm(file);
    ChunkID chunk = file->TESFile_GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->TESFile_GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            TESForm_LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->Template_Items_Load(file);
            break;
        }
        case CHUNK_PNAM: {
            ImpactDataPair pair;
            file->TESFile_GetChunkData(&pair, sizeof(pair));
            BGSMaterialType* material = 0;
            BGSImpactData* impact = 0;
            AddCompileIndex(pair.m_material, file);
            TESForm* form = TESForm_GetFormByNumericID(pair.m_material);
            if (form)
                material = form->m_formType == 0x66 ? (BGSMaterialType*)form : 0;
            AddCompileIndex(pair.m_impact, file);
            form = TESForm_GetFormByNumericID(pair.m_impact);
            if (form)
                impact = form->m_formType == 0x67 ? (BGSImpactData*)form : 0;
            if (material && impact)
                m_impactMap.Insert(material, impact);
            break;
        }
        case CHUNK_STCP:
            TESForm_LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->TESFile_GetTESChunk();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1404aca30

// @f4 0x1404acd10
// BGSImpactDataSet::InitItemImpl   bgsimpactdataset.cpp:211
namespace f4m_1404acd20 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    __forceinline void ForEach(F arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class BGSMaterialType;

// src: reasoned (the data handler: the material types at 0x9f8)
class TESDataHandler
{
public:
    char cData[0x9f8];
    BSTArray<BGSMaterialType*> kMaterialTypes;   // 0x9f8
};

extern TESDataHandler* DAT_1458cf080;   // the data handler

void SetDwordBitAt10Mask8(unsigned int* apFlags, bool abSet) throw();   // marks the form initialized

// The impacts of a set by material type.
class ImpactMap
{
};

// src: PC_PDB_2019 (BGSImpactDataSet: its impacts at 0x28)
class BGSImpactDataSet : public TESForm
{
public:
    virtual void InitItemImpl();

    enum
    {
        kInitialized = 8,
    };

    char cData20[0x28 - 0x20];
    ImpactMap kImpacts;   // 0x28
};

// Visits the material types for an impact set.
struct ImpactMaterialVisitor
{
    __forceinline BSContainer::ForEachResult operator()(BGSMaterialType* apMaterial) { return ImpactDataSetUtilFunctor_op_call(apMaterial); }

    BSContainer::ForEachResult ImpactDataSetUtilFunctor_op_call(BGSMaterialType* apMaterial) throw();   // checks the set's impact for one material

    ImpactMap* pImpacts;
};

// Checks the set's impacts against every material type once.
// src: PC_PDB_2019 0x1404acd20
void BGSImpactDataSet::InitItemImpl()
{
    ScopedMemoryContext kContext(0x62);
    const bool bInitialized = (iFormFlags >> 3) & 1;   // kInitialized
    if (bInitialized)
        return;
    TESDataHandler* pDataHandler = DAT_1458cf080;
    ImpactMaterialVisitor kVisitor = { &kImpacts };
    pDataHandler->kMaterialTypes.ForEach(kVisitor);
    SetDwordBitAt10Mask8(reinterpret_cast<unsigned int*>(this), true);
}
}   // namespace f4m_1404acd20

// @f4 0x1404acdd0
// BGSImpactDataSet::GetImpactData   bgsimpactdataset.cpp:251
namespace f4m_1404acde0 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1404acde0 { uint64_t key; void* value; Entry_1404acde0* next; };

struct Table_1404acde0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1404acde0* sentinel;
    uint8_t pad18[0x8];
    Entry_1404acde0* entries;

    __forceinline Entry_1404acde0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_1404acde0* result = 0;
        if (entries) {
            Entry_1404acde0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1404acde0 {
    uint8_t pad0[0x30];
    Table_1404acde0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1404acde0(Owner_1404acde0* table, uint64_t key)
{
    void* value = 0;
    Entry_1404acde0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1404acde0

// @f4 0x1404ace60
// BGSImpactDataSet::GetImpactData   bgsimpactdataset.cpp:263
namespace f4m_1404ace70 {
extern "C" {
    void* BGSMaterialType_GetMaterialFromID(int32_t param_ecx, int32_t param_edx);
    void BGSImpactDataSet_GetImpactData(void* param_rcx, void* param_rdx);
}

void BGSImpactDataSet_GetImpactData_2(void* param_rcx, int32_t param_edx) {
    void* result = BGSMaterialType_GetMaterialFromID(param_edx, param_edx);
    BGSImpactDataSet_GetImpactData(param_rcx, result);
}
}   // namespace f4m_1404ace70

// @f4 0x1404ace90
// BGSImpactDataSet::TestHavokLayer   bgsimpactdataset.cpp:273
namespace f4m_1404acea0 {
// src: PC_PDB_2019 0x1404acea0

class TESModel
{
public:
	virtual void VFunc00();
	virtual void VFunc01();
	virtual void VFunc02();
	virtual void VFunc03();
	virtual void VFunc04();
	virtual void VFunc05();
	virtual void VFunc06();
	virtual const char* GetModel();   // 38

	BSFixedString cModel;             // 08
};

class BGSImpactData
{
public:
	unsigned char pad00[0x20];
	TESModel Model;                   // 20
};

class BGSDebris
{
public:
	static void TestHavokLayer(const char* apModel);
};

struct ImpactEntry
{
	void* pMaterial;                  // 00
	BGSImpactData* pImpactData;       // 08
	ImpactEntry* pNext;               // 10
};

struct ImpactTable
{
	unsigned long long uiPad00;
	unsigned int uiFree;              // 08
	unsigned int uiCapacity;          // 0C
	unsigned long long uiPad10;
	ImpactEntry* pSentinel;           // 18
	unsigned long long uiPad20;
	ImpactEntry* pEntries;            // 28

	struct Iterator
	{
		ImpactEntry* pCurrent;
		ImpactEntry* pEnd;
		Iterator() : pCurrent(0), pEnd(0) {}
		void Start(ImpactEntry* apFirst, ImpactEntry* apLast)
		{
			pCurrent = apFirst;
			pEnd = apLast;
			bool bFound = false;
			while (!bFound && pCurrent < pEnd)
			{
				if (pCurrent->pNext)
					bFound = true;
				else
					++pCurrent;
			}
		}
		void Advance()
		{
			do
				++pCurrent;
			while (pCurrent < pEnd && !pCurrent->pNext);
		}
	};
};

class BGSImpactDataSet
{
public:
	unsigned char pad00[0x28];
	ImpactTable ImpactMap;            // 28

	void BGSImpactDataSet_TestHavokLayer();
};

void BGSImpactDataSet::BGSImpactDataSet_TestHavokLayer()
{
	ImpactTable::Iterator it;
	if (ImpactMap.pEntries)
		it.Start(ImpactMap.pEntries, ImpactMap.pEntries + ImpactMap.uiCapacity);
	ImpactEntry* pStop = ImpactMap.pEntries ? ImpactMap.pEntries + ImpactMap.uiCapacity : 0;
	while (it.pCurrent != pStop)
	{
		BGSImpactData* pData = 0;
		if (it.pCurrent)
			pData = it.pCurrent->pImpactData;
		it.Advance();
		if (pData && pData->Model.cModel.QLength())
			BGSDebris::TestHavokLayer(pData->Model.GetModel());
	}
}
}   // namespace f4m_1404acea0

// @f4 0x1404ad1b0
// <lambda_4d49f3868825e4eb4046fdb8d3272fa3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ad1c0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4d49f386_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ad1c0

// @f4 0x1404ad230
// <lambda_9f77fee019f4f2a35c0210738ca7c7b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404ad240 {
struct HandleOwner1404ad240 {
    char header[0x200];
    char handleTable[8];
};

extern HandleOwner1404ad240* DAT_1438ccfd8;
extern void BSResource_Streamer_RescheduleEntry_3(void* table, void* object, uint32_t handle);

// src: reasoned name (visitor: adds each non-null object to the owner's table under its handle, keeps iterating)
bool RegisterHandleVisitor1404ad240(const uint32_t* handle, void** object)
{
    if (*object) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8->handleTable, *object, *handle);
    }
    return false;
}
}   // namespace f4m_1404ad240

// @f4 0x1404ad2c0
// <lambda_430c314f88a57a37e6b6ac2c194b3d81>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ad2d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_430c314f_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ad2d0

// @f4 0x1404ad310
// <lambda_430c314f88a57a37e6b6ac2c194b3d81>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404ad320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_430c314f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1404ad320

// @f4 0x1404ad390
// <lambda_29158408d844d424f005ad32564a66ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404ad3a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_29158408_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404ad3a0

// @f4 0x1404ad3b0
// <lambda_29158408d844d424f005ad32564a66ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404ad3c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_29158408(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404ad3c0

// @f4 0x1404ad3e0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactDa   bstbtree.h:359
namespace f4m_1404ad3f0 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404ad3f0

// @f4 0x1404ad440
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureS   bstbtree.h:359
namespace f4m_1404ad450 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_2(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404ad450

// @f4 0x1404ad4a0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *   bstbtree.h:1145
namespace f4m_1404ad4b0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1404ad4b0

// @f4 0x1404ad580
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *   bstbtree.h:1145
namespace f4m_1404ad590 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_2(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_2(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_2(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1404ad590

// @f4 0x1404ad660
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::ImpactDataSetUtilFunctor>   tesdatahandler.h:384
namespace f4m_1404ad670 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int ImpactDataSetUtilFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && ImpactDataSetUtilFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1404ad670

// @f4 0x1404ad6d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_1404ad6e0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1404ad6e0

// @f4 0x1404ad740
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData   bstbtree.h:531
namespace f4m_1404ad750 {
struct BGSImpactData;
namespace ImpactDataSet {
typedef BGSImpactData *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace ImpactDataSet
}   // namespace f4m_1404ad750

// @f4 0x1404ada20
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet   bstbtree.h:531
namespace f4m_1404ada30 {
struct BGSTextureSet;
namespace TextureScrapSet {
typedef BGSTextureSet *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_2(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_2(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_2();
  bool BSTBTreePolicy_InsertEntry_2(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_2(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_2(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight_2(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_2();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_2(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_2(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace TextureScrapSet
}   // namespace f4m_1404ada30

// @f4 0x1404add00
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData   bstbtree.h:461
namespace f4m_1404add10 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1404add10 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1404add10* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1404add10 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1404add10* f18;   // +0x18
};

struct A1404add10 {
    void* f0;
    void* f8;
};

struct S1404add10 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls1404add10*, Node1404add10*, int*, A1404add10*, void*, void*, S1404add10*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls1404add10*, int);

bool BSTBTreePolicy_InsertEntry_3(Cls1404add10* self, Node1404add10** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1404add10* cur = *pp;
    A1404add10 a;
    a.f8 = 0;
    int status = 0;
    S1404add10 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1404add10* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1404add10*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1404add10

// @f4 0x1404adde0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet   bstbtree.h:461
namespace f4m_1404addf0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1404addf0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1404addf0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1404addf0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1404addf0* f18;   // +0x18
};

struct A1404addf0 {
    void* f0;
    void* f8;
};

struct S1404addf0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_2(Cls1404addf0*, Node1404addf0*, int*, A1404addf0*, void*, void*, S1404addf0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls1404addf0*, int);

bool BSTBTreePolicy_InsertEntry_4(Cls1404addf0* self, Node1404addf0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1404addf0* cur = *pp;
    A1404addf0 a;
    a.f8 = 0;
    int status = 0;
    S1404addf0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_2(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1404addf0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1404addf0*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1404addf0

// @f4 0x1404adec0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpa   bstbtree.h:507
namespace f4m_1404aded0 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_3(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_3(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1404aded0

// @f4 0x1404adf60
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSText   bstbtree.h:507
namespace f4m_1404adf70 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_4(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_2(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_4(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1404adf70

// @f4 0x1404ae000
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404ae010 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1404ae010
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404ae0c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:438
namespace f4m_1404ae0d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1404ae0d0

// @f4 0x1404ae230
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGS   bstbtree.h:280
namespace f4m_1404ae240 {
void BSTBTreePolicy_InsertEntryAtRoot(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot(first, second, third, fourth, 1);
}
}   // namespace f4m_1404ae240

// @f4 0x1404ae250
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl<BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGS   bstbtree.h:280
namespace f4m_1404ae260 {
void BSTBTreePolicy_InsertEntryAtRoot_2(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_2(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_2(first, second, third, fourth, 1);
}
}   // namespace f4m_1404ae260

// @f4 0x1404ae270
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1058
namespace f4m_1404ae280 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1404ae280

// @f4 0x1404ae300
// BSTBTree<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectAren   bstbtree.h:1212
namespace f4m_1404ae310 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae310

// @f4 0x1404ae350
// BSTBTree<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectAren   bstbtree.h:1212
namespace f4m_1404ae360 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae360

// @f4 0x1404ae3a0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,B   bstbtree.h:212
namespace f4m_1404ae3b0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae3b0

// @f4 0x1404ae3f0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,B   bstbtree.h:212
namespace f4m_1404ae400 {
struct ScratchHeap;

struct PoolBlock
{
    typedef std::aligned_storage<48, 8>::type LeadingSlots;
    typedef std::aligned_storage<48, 8>::type TrailingSlots;

    LeadingSlots leadingSlots;
    PoolBlock* next;
    TrailingSlots trailingSlots;
    uint32_t used;
};

struct ScratchPool
{
    ScratchHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void BSTObjectArenaScrapAllocBase_ctor(ScratchPool* pool);
PoolBlock* BSTObjectArenaScrapAlloc_Allocate(ScratchPool* pool, uint32_t bytes);

ScratchPool* BSTBTreePolicy_ctor_2(ScratchPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 6;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;

    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, 128);
    block->used = 0;
    block->next = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace f4m_1404ae400

// @f4 0x1404ae480
// BSTHashMapBase<BSTHashMapTraits<BGSImpactData *,BGSImpactData *,BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<B   bsthashmap.h:151
namespace f4m_1404ae490 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae490

// @f4 0x1404ae4d0
// BSTHashMapBase<BSTHashMapTraits<BGSTextureSet *,BGSTextureSet *,BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<B   bsthashmap.h:151
namespace f4m_1404ae4e0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae4e0

// @f4 0x1404ae5f0
// BSTScrapSet<BGSImpactData *>::BSTScrapSet<BGSImpactData *>   bstscrapset.h:48
namespace f4m_1404ae600 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae600

// @f4 0x1404ae640
// BSTScrapSet<BGSTextureSet *>::BSTScrapSet<BGSTextureSet *>   bstscrapset.h:48
namespace f4m_1404ae650 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor_2(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1404ae650

// @f4 0x1404ae690
// ConcreteFormFactory<BGSImpactDataSet,104>::ConcreteFormFactory<BGSImpactDataSet,104>   tesform.h:206
namespace f4m_1404ae6a0 {
class TESForm;
class BGSImpactDataSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSImpactDataSet, 104>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(104, this);
}
}   // namespace f4m_1404ae6a0

// @f4 0x1404ae7d0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,   bstbtree.h:237
namespace f4m_1404ae7e0 {
struct Node_1404ae7e0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1404ae7e0* next;
    };
    uint32_t count;
};

struct Tree_1404ae7e0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1404ae7e0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1404ae7e0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1404ae7e0* self);

struct Tree_1404ae7e0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1404ae7e0* root;
    Node_1404ae7e0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1404ae7e0::BSTBTreePolicy_dtor() {
    Node_1404ae7e0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1404ae7e0* cur = freeList; cur != nullptr; ) {
        Node_1404ae7e0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1404ae7e0

// @f4 0x1404ae890
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,   bstbtree.h:237
namespace f4m_1404ae8a0 {
struct Node_1404ae8a0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1404ae8a0* next;
    };
    uint32_t count;
};

struct Tree_1404ae8a0;
extern "C" void BSTBTreePolicy_ClearNode_2(Tree_1404ae8a0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1404ae8a0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1404ae8a0* self);

struct Tree_1404ae8a0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1404ae8a0* root;
    Node_1404ae8a0* freeList;

    void BSTBTreePolicy_dtor_2();
};

void Tree_1404ae8a0::BSTBTreePolicy_dtor_2() {
    Node_1404ae8a0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_2(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_2(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1404ae8a0* cur = freeList; cur != nullptr; ) {
        Node_1404ae8a0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1404ae8a0

// @f4 0x1404ae9b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1024
namespace f4m_1404ae9c0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1404ae9c0

// @f4 0x1404aeac0
// ConcreteFormFactory<BGSImpactDataSet,104>::~ConcreteFormFactory<BGSImpactDataSet,104>   tesform.h:207
namespace f4m_1404aead0 {
class TESForm;
class BGSImpactDataSet;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(104);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404aead0

// @f4 0x1404aec60
// `anonymous namespace'::ImpactDataSetUtilFunctor::operator()   bgsimpactdataset.cpp:169
namespace f4m_1404aec70 {
struct BGSImpactData;

struct BGSMaterialType {
  char formAndModel[0x50];
  BGSMaterialType *parent;
};
struct ImpactEntry {
  const BGSMaterialType *key;
  BGSImpactData *value;
  ImpactEntry *next;
};
struct ImpactMap;
struct OverwriteExisting {};
extern void BSCRC32_GenerateCRC(unsigned *, const BGSMaterialType *, unsigned);
extern bool BSTScatterTableKernel_SetAt(ImpactMap *, ImpactEntry *, unsigned,
                          const BGSMaterialType *const *,
                          BGSImpactData *const *, const OverwriteExisting &);
extern void BSTScatterTableBase_Rehash(ImpactMap *);

struct ImpactMap {
  unsigned flags, capacity, freeCount, nextFree;
  ImpactEntry *sentinel;
  void *allocator;
  ImpactEntry *entries;
  bool lookup(BGSMaterialType *key, BGSImpactData *&value) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    ImpactEntry *found = 0;
    if (entries) {
      ImpactEntry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
  unsigned hashMaterial(const BGSMaterialType *material) const {
    unsigned hash;
    BSCRC32_GenerateCRC(&hash, material, 0);
    return hash;
  }
  void insert(unsigned hash, const BGSMaterialType *const &key,
              BGSImpactData *const &value) {
    OverwriteExisting policy;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, &key, &value, policy))
      BSTScatterTableBase_Rehash(this);
  }
};
struct ImpactVisitor {
  void *methods;
  ImpactMap map;
};
static inline BGSMaterialType *findAndCache(ImpactVisitor **cache, BGSMaterialType *input, BGSImpactData *&value) {
  const BGSMaterialType *key = input;
  BGSMaterialType *ancestor = input->parent;
  if (ancestor && !(*cache)->map.lookup(input, value)) {
    while (ancestor && !(*cache)->map.lookup(ancestor, value))
      ancestor = ancestor->parent;
    if (ancestor && value) {
      {
        ImpactMap &map = (*cache)->map;
        unsigned hash = map.hashMaterial(input);
        map.insert(hash, key, value);
      }
      return ancestor;
    }
  }
  return 0;
}
int ImpactDataSetUtilFunctor_op_call(ImpactVisitor **cache, BGSMaterialType *input) {
  BGSImpactData *value;
  BGSMaterialType *ancestor = findAndCache(cache, input, value);
  if (ancestor) {
      BGSMaterialType *current = input->parent;
      const BGSMaterialType *nextKey = current;
      while (current && current != ancestor) {
        {
          ImpactMap &map = (*cache)->map;
          unsigned hash = map.hashMaterial(current);
          map.insert(hash, nextKey, value);
        }
        current = current->parent;
        nextKey = current;
      }
  }
  return 1;
}
}   // namespace f4m_1404aec70

// @f4 0x1404aef00
// BSTScatterTableEntry<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1404aef10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntry::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_1404aef10

// @f4 0x1404aef50
// ConcreteFormFactory<BGSImpactDataSet,104>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404aef60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSImpactDataSet;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSImpactDataSet, 104>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSImpactDataSet, 104>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404aef60
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404aefc0
// ConcreteObjectFormFactory<BGSImpactDataSet,104,45,6>::`scalar deleting destructor'
namespace f4m_1404aefd0 {
struct MemoryManager;
struct ImpactDataSetFactory
{
    const void** vtable;
};

extern const void* DAT_142c8fab8[]; // impact data set factory vtable
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ImpactDataSetFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ImpactDataSetFactory* ConcreteObjectFormFactory_scalar_deleting_destructor(ImpactDataSetFactory* factory, uint32_t deleteFlags)
{
    factory->vtable = DAT_142c8fab8;
    IFormFactory_UnregisterFormFactory(0x68);
    IFormFactory_dtor(factory);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1404aefd0

// @f4 0x1404af030
// BGSImpactDataSet::`scalar deleting destructor'
namespace f4m_1404af040 {
struct ImpactEntryTable;
struct ImpactDataSet;
struct MemoryManager;

extern const void* const DAT_142c8f808[];
extern const void* const DAT_142c8fa68[];
extern const void* const DAT_142c4bf38[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSTScatterTableBase_dtor(ImpactEntryTable* table);
void TESForm_dtor(ImpactDataSet* form);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ImpactEntryTable
{
    uint32_t policy;
};

struct ImpactDataSet
{
    const void* const* formDispatch;
    uint64_t formState[3];
    const void* const* componentDispatch;
    uint64_t componentState;
    ImpactEntryTable entries;

    void Destroy()
    {
        formDispatch = DAT_142c8f808;
        componentDispatch = DAT_142c8fa68;
        BSTScatterTableBase_dtor(&entries);
        componentDispatch = DAT_142c4bf38;
        TESForm_dtor(this);
    }
};

ImpactDataSet* BGSImpactDataSet_scalar_deleting_destructor(ImpactDataSet* form, unsigned int flags)
{
    form->Destroy();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, form, false);
    }
    return form;
}
}   // namespace f4m_1404af040

// @f4 0x1404af0c0
// BSTScrapSet<BGSImpactData *>::Entry::`scalar deleting destructor'
namespace f4m_1404af0d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1404af0d0

// @f4 0x1404af110
// BSTScrapSet<BGSTextureSet *>::Entry::`scalar deleting destructor'
namespace f4m_1404af120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor_2(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1404af120

// @f4 0x1404af180
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1404af190 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1404af190

// @f4 0x1404af1d0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1404af1e0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_2(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1404af1e0

// @f4 0x1404af220
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1404af230 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>>
struct BGSMaterialTypeBGSImpactDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMaterialTypeBGSImpactDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(BGSMaterialTypeBGSImpactDataEntry), 0, false);
}
}   // namespace f4m_1404af230

// @f4 0x1404af310
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1404af320 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404af320

// @f4 0x1404af370
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1404af380 {
extern void BSTBTreePolicy_ClearNode_2(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_2(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_2(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404af380

// @f4 0x1404af490
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1404af4a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404af4a0

// @f4 0x1404af4d0
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1404af4e0 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1404af4e0

// @f4 0x1404af510
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1404af520 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_2(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1404af520

// @f4 0x1404af5d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_1404af5e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1404af5e0

// @f4 0x1404af630
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_1404af640 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1404af640
{
    uint64_t key;
    uint64_t value;
    HashEntry_1404af640* next;
};

struct HashMap_1404af640
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1404af640* sentinel;
    uint64_t unk18;
    HashEntry_1404af640* entries;
};

bool BSTScatterTableBase_GetAtImpl(HashMap_1404af640* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1404af640* found = nullptr;
    if (map->entries) {
        HashEntry_1404af640* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1404af640

// @f4 0x1404af6d0
// ConcreteFormFactory<BGSImpactDataSet,104>::GetFormID   tesform.h:219
namespace f4m_1404af6e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSImpactDataSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x68);
}
}   // namespace f4m_1404af6e0

// @f4 0x1404af6e0
// ConcreteFormFactory<BGSImpactDataSet,104>::GetFormName   tesform.h:215
namespace f4m_1404af6f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404af6f0

// @f4 0x1404af6f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:236
namespace f4m_1404af700 {
// BSTScatterTableEntry<BGSMaterialType*, BGSImpactData*>: one slot of the hash table.
struct BGSMaterialTypeBGSImpactDataEntry {
    void* key;
    void* value;
    BGSMaterialTypeBGSImpactDataEntry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BGSImpactData*: the counts of a hash table.
struct BGSMaterialTypeBGSImpactDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBGSImpactDataEntry* BSTScatterTableKernel_GetNewEntry(BGSMaterialTypeBGSImpactDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBGSImpactDataEntry* BGSMaterialTypeBGSImpactDataEntryKernel::BSTScatterTableKernel_GetNewEntry(BGSMaterialTypeBGSImpactDataEntry* entries)
{
    BGSMaterialTypeBGSImpactDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1404af700

// @f4 0x1404af750
// ConcreteObjectFormFactory<BGSImpactDataSet,104,45,6>::GetObjectCategory   tesform.h:235
namespace f4m_1404af760 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSImpactDataSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSImpactDataSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404af760

// @f4 0x1404af760
// ConcreteObjectFormFactory<BGSImpactDataSet,104,45,6>::GetObjectName   tesform.h:233
namespace f4m_1404af770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404af770

// @f4 0x1404af770
// ConcreteObjectFormFactory<BGSImpactDataSet,104,45,6>::GetObjectType   tesform.h:234
namespace f4m_1404af780 {
class BGSImpactDataSet;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 45;
}
}   // namespace f4m_1404af780

// @f4 0x1404af780
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:171
namespace f4m_1404af790 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* BSTScatterTableKernel_GetOccupied(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1404af790

// @f4 0x1404af7a0
// BSTHashMapBase<BSTHashMapTraits<BGSMaterialType const *,BGSImpactData *,BSTDefaultScatterTable<BGSMaterialType const *,BGSImpactData *> > >::GetValue   bsthashmap.h:394
namespace f4m_1404af7b0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTHashMapBase_GetValue(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7b0

// @f4 0x1404af7c0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1369
namespace f4m_1404af7d0 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void BSTScatterTableBase_GetValueImpl(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_1404af7d0

// @f4 0x1404af7e0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:217
namespace f4m_1404af7f0 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404af7f0

// @f4 0x1404af800
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:215
namespace f4m_1404af810 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404af810

// @f4 0x1404af820
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:213
namespace f4m_1404af830 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404af830

// @f4 0x1404af830
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:701
namespace f4m_1404af840 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void BSTScatterTableKernel_InitializeTable(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1404af840

// @f4 0x1404af850
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1404af860 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1404af860

// @f4 0x1404af8d0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1404af8e0 {
void BSTBTreePolicy_MoveToNode_2(uint64_t* destination, uint32_t destinationIndex,
                   const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        const size_t bytes = static_cast<size_t>(count) * sizeof(*source);
        memcpy_s(destination + to, bytes, source + from, bytes);

        const size_t channelStride = 7;
        from += channelStride;
        to += channelStride;
        memcpy_s(destination + to, bytes, source + from, bytes);
    }
}
}   // namespace f4m_1404af8e0

// @f4 0x1404af950
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1404af960 {
// A free-list node.  Its link pointer lives at +0x30 and its use flag at +0x68.
struct PoolNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    PoolNode* next;   // +0x30
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;   // +0x68
};

struct NodePool
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;   // +0x0c
    uint32_t unk10;
    uint32_t unk14;
    PoolNode* head;   // +0x18

    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);  // src: modding community
};

// src: reasoned name -- reclaims the head free-list node, or allocates a fresh one.
PoolNode* BSTBTreePolicy_NewNode(NodePool* self)
{
    PoolNode* node = self->head;
    PoolNode* result;
    if (node)
    {
        result = node;
        self->head = node->next;
    }
    else
    {
        result = (PoolNode*)self->BSTObjectArenaScrapAlloc_Allocate(0x80);
        self->count += 6;
    }
    result->next = nullptr;
    result->unk68 = 0;
    return result;
}
}   // namespace f4m_1404af960

// @f4 0x1404af9a0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1404af9b0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_2(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1404af9b0

// @f4 0x1404af9f0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:148
namespace f4m_1404afa00 {
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1404afa00

// @f4 0x1404afa00
// BSTScatterTableDefaultKVStorage<BGSMaterialType const *,BGSImpactData *>::QKey   bstscattertable.h:1615
namespace f4m_1404afa10 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1404afa10

// @f4 0x1404afa10
// BSTScatterTableEntry<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1404afa20 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1404afa20

// @f4 0x1404afa20
// BSTScrapSet<BGSImpactData *>::Entry::QKey   bstscrapset.h:41
namespace f4m_1404afa30 {
// Returns the object itself.
void* BSTScrapSet_Entry_QKey(void* self) { return self; }
}   // namespace f4m_1404afa30

// @f4 0x1404afa30
// BSTScrapSet<BGSTextureSet *>::Entry::QKey   bstscrapset.h:41
namespace f4m_1404afa40 {
// Returns the object itself.
void* BSTScrapSet_Entry_QKey_2(void* self) { return self; }
}   // namespace f4m_1404afa40

// @f4 0x1404afa40
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QLeftEntryNode   bstbtree.h:180
namespace f4m_1404afa50 {
unsigned __int64 BSTBTreePolicy_Node_QLeftEntryNode(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}
}   // namespace f4m_1404afa50

// @f4 0x1404afa50
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QLeftEntryNode   bstbtree.h:180
namespace f4m_1404afa60 {
unsigned __int64 BSTBTreePolicy_Node_QLeftEntryNode_2(const unsigned __int64* values, unsigned int index)
{
    return values[static_cast<unsigned __int64>(index) + 6];
}
}   // namespace f4m_1404afa60

// @f4 0x1404afa60
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QRightEntryNode   bstbtree.h:184
namespace f4m_1404afa70 {
struct Object_1404afa70
{
    void* BSTBTreePolicy_Node_QRightEntryNode(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1404afa70::BSTBTreePolicy_Node_QRightEntryNode(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1404afa70

// @f4 0x1404afa70
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::QRightEntryNode   bstbtree.h:184
namespace f4m_1404afa80 {
struct Object_1404afa80
{
    void* BSTBTreePolicy_Node_QRightEntryNode_2(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object_1404afa80::BSTBTreePolicy_Node_QRightEntryNode_2(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_1404afa80

// @f4 0x1404afa80
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:163
namespace f4m_1404afa90 {
// src: reasoned name

extern unsigned char DAT_1436ef0d8[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436ef0d8;
}
}   // namespace f4m_1404afa90

// @f4 0x1404afa90
// BSTScatterTableDefaultKVStorage<BGSMaterialType const *,BGSImpactData *>::QValue   bstscattertable.h:1616
namespace f4m_1404afaa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404afaa0

// @f4 0x1404afaa0
// BSTScatterTableEntry<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1404afab0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404afab0

// @f4 0x1404afab0
// BSTScrapSet<BGSImpactData *>::Entry::QValue   bstscrapset.h:43
namespace f4m_1404afac0 {
// Returns the object itself.
void* BSTScrapSet_Entry_QValue(void* self) { return self; }
}   // namespace f4m_1404afac0

// @f4 0x1404afac0
// BSTScrapSet<BGSTextureSet *>::Entry::QValue   bstscrapset.h:43
namespace f4m_1404afad0 {
// Returns the object itself.
void* BSTScrapSet_Entry_QValue_2(void* self) { return self; }
}   // namespace f4m_1404afad0

// @f4 0x1404afad0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404afae0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_2(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1404afae0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404afc10
// BSTScatterTableKernel<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocat   bstscattertable.h:370
namespace f4m_1404afc20 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1404afc20

// @f4 0x1404afd80
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_1404afd90 {
struct TreeNode_1404afd90 {
    uint64_t keys[6];
    TreeNode_1404afd90* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1404afd90 {
    uint64_t key;
    TreeNode_1404afd90* right;
    TreeSplit_1404afd90() : right(0) {}
};

struct TreePosition_1404afd90 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1404afd90(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1404afd90;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_1404afd90* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry(Tree_1404afd90* tree, TreeNode_1404afd90* node, uint32_t& splitNeeded,
                   TreeSplit_1404afd90& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1404afd90& position, bool replace);

struct Tree_1404afd90 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1404afd90* root;
    TreeNode_1404afd90* freeList;

    TreeNode_1404afd90* AllocNode() {
        TreeNode_1404afd90* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1404afd90*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_3(Tree_1404afd90* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1404afd90* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1404afd90* oldRoot = tree->root;
    TreeSplit_1404afd90 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1404afd90 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1404afd90* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1404afd90

// @f4 0x1404afea0
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtIfNotPresentImpl   bstbtree.h:291
namespace f4m_1404afeb0 {
struct Tree_1404afd90;

struct TreeNode_1404afeb0 {
    uint64_t keys[6];
    TreeNode_1404afeb0* children[7];
    uint32_t keyCount;
};

struct TreeSplit_1404afeb0 {
    uint64_t key;
    TreeNode_1404afeb0* right;
    TreeSplit_1404afeb0() : right(0) {}
};

struct TreePosition_1404afeb0 {
    uint8_t* slot;
    uint32_t added;
    TreePosition_1404afeb0(uint8_t* where) : slot(where), added(1) {}
};

struct Tree_1404afeb0;
void* BSTObjectArenaScrapAlloc_Allocate(Tree_1404afd90*,uint32_t);
bool BSTBTreePolicy_InsertEntry_2(Tree_1404afeb0* tree, TreeNode_1404afeb0* node, uint32_t& splitNeeded,
                   TreeSplit_1404afeb0& split, const uint64_t& key, const uint64_t& value,
                   TreePosition_1404afeb0& position, bool replace);

struct Tree_1404afeb0 {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode_1404afeb0* root;
    TreeNode_1404afeb0* freeList;

    TreeNode_1404afeb0* AllocNode() {
        TreeNode_1404afeb0* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode_1404afeb0*)BSTObjectArenaScrapAlloc_Allocate((Tree_1404afd90*)this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_4(Tree_1404afeb0* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode_1404afeb0* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode_1404afeb0* oldRoot = tree->root;
    TreeSplit_1404afeb0 split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition_1404afeb0 position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_2(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode_1404afeb0* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace f4m_1404afeb0

// @f4 0x1404affc0
// BSTScatterTableBase<BSTScatterTableTraits<BGSMaterialType const *,BGSImpactData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSMaterialType const *>,BSTScatterTableHeapAllocator   bstscattertable.h:1077
namespace f4m_1404affd0 {
struct HashMap_1404affd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1404affd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_1404affd0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_1404affd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_1404affd0

// @f4 0x1404b0120
// BSTBTreePolicy<BGSImpactData *,BGSImpactData *,BSTScrapSet<BGSImpactData *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1404b0130 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1404b0130

// @f4 0x1404b0190
// BSTBTreePolicy<BGSTextureSet *,BGSTextureSet *,BSTScrapSet<BGSTextureSet *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1404b01a0 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_2(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1404b01a0

// @f4 0x1429cfdc0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cfdd0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cfdd0

// @f4 0x1429cfdd0
// `anonymous namespace'::`dynamic initializer for 'sImpactDataSetFactory''   bgsimpactdataset.cpp:36
namespace f4m_1429cfde0 {
extern void* sImpactDataSetFactory_f;
extern void* DAT_142c8fb08[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sImpactDataSetFactory();
int atexit_f(void (*apFunc)());

void init_sImpactDataSetFactory()
{
	IFormFactory_RegisterFormFactory(0x68, &sImpactDataSetFactory_f);
	sImpactDataSetFactory_f = DAT_142c8fb08;
	atexit_f(destroy_sImpactDataSetFactory);
}
}   // namespace f4m_1429cfde0
