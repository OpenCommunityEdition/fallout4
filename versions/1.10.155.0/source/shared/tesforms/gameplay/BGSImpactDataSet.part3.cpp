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
