#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x1401b8840
// BGSObjectVisibilityManager::BGSObjectVisibilityManager   bgsobjectvisibilitymanager.cpp:24
namespace f4m_1401b8850 {
struct VisibilityEntry;

struct VisibilityTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const VisibilityEntry* endMarker;
    void* allocator;
    VisibilityEntry* entries;
    void* storageContext;

    void Initialize(const VisibilityEntry* marker)
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
        entries = 0;
        endMarker = marker;
    }
};

struct BGSObjectVisibilityManager
{
    const void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
    uint64_t singletonState;
    VisibilityTable hiddenObjects;
    VisibilityTable visibleObjects;
};

extern const void* const DAT_142c5d028[];
extern const VisibilityEntry DAT_1436d9614;
extern const VisibilityEntry DAT_1436d9618;

void TESForm_ctor(BGSObjectVisibilityManager* form);
void TESForm_SetFormID(BGSObjectVisibilityManager* form, uint32_t formId, bool releaseOldId);

BGSObjectVisibilityManager* BGSObjectVisibilityManager_ctor(BGSObjectVisibilityManager* manager)
{
    TESForm_ctor(manager);
    manager->vtable = DAT_142c5d028;
    manager->hiddenObjects.Initialize(&DAT_1436d9614);
    manager->visibleObjects.Initialize(&DAT_1436d9618);
    manager->formType = 0x9e;
    TESForm_SetFormID(manager, 0x27, true);
    return manager;
}
}   // namespace f4m_1401b8850

// @f4 0x1401b88b0
// BGSObjectVisibilityManager::~BGSObjectVisibilityManager   bgsobjectvisibilitymanager.cpp:32
namespace f4m_1401b88c0 {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c5d028[];
void BGSObjectVisibilityManager_ClearData(Object* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSObjectVisibilityManager_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c5d028;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor(&apThis->k58);
	BSTScatterTableBase_dtor_2(&apThis->k28);
	TESForm_dtor(apThis);
}
}   // namespace f4m_1401b88c0

// @f4 0x1401b88f0
// BGSObjectVisibilityManager::Load   bgsobjectvisibilitymanager.cpp:40
namespace f4m_1401b8900 {
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K, class V, template<class, class> class S, class Hash, class Alloc, int InitialSize>
struct BSTScatterTableTraits {
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned, const typename Traits::Key&,
                                 const typename Traits::Value&, F&);
    unsigned uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
    friend class BGSObjectVisibilityManager;
    void Rehash();
public:
    typename Traits::Entry* pTable;
};

template<class K, class V> struct BSTDefaultScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    BSTHashMapTraits<K, V, Table<K, V> > traits;
    Table<K, V> table;
};

struct FORM {
    unsigned form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};

class TESObjectCELL;
class TESFile {
public:
    unsigned m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void *spPageCache, *m_pLockedFile, *m_pFile, *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
    char m_Filename[260], m_Path[260];
    char* m_pBuffer;
    unsigned m_uiBufferAllocSize, m_firstCellOffset, m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned m_actualChunkSize;

    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool NextChunk();
};

namespace BSStreamer {
    class ScrapAllocator {
    public:
        unsigned char* BufferA;
        unsigned uiSize;
    protected:
        void Allocate();
        void Free();
    };
    template<class Allocator> class BaseT : public Allocator {
    public:
        unsigned char* pLoc;
        unsigned short usVersion;
    };
    class ScrapStreamer : public BaseT<ScrapAllocator> {
    public:
        using ScrapAllocator::Allocate;
        using ScrapAllocator::Free;
    };
}

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
extern float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;
extern void TESForm_LoadForm(TESForm*, TESFile*);
extern void TESForm_SetInitialized(TESForm*, bool);
extern void TESForm_AddCompileIndex(unsigned&, TESFile*);

class BGSObjectVisibilityManager : public TESForm {
public:
    struct ObjectVisibilityData {
        NiPoint3 Min, Max;
    };
    BSTHashMap<unsigned, ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;
    virtual bool Load(TESFile*);
};

// src: PC_PDB_2019 0x1401b8900
bool BGSObjectVisibilityManager::Load(TESFile* apFile)
{
    bool loaded = true;
    if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x9e) {
        loaded = false;
    } else {
        TESForm_LoadForm(this, apFile);
        TESForm_SetInitialized(this, false);
        unsigned uicurrentObjectID = 0;
        CHUNK_ID chunk;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case 'XDNI':
                apFile->GetChunkData(&uicurrentObjectID, sizeof(uicurrentObjectID));
                TESForm_AddCompileIndex(uicurrentObjectID, apFile);
                break;
            case 'ATAD': {
                ObjectVisibilityData data = {
                    {NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8},
                    {NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8}
                };
                BSStreamer::ScrapStreamer reader;
                reader.uiSize = apFile->m_actualChunkSize;
                reader.Allocate();
                reader.pLoc = reader.BufferA;
                reader.usVersion = apFile->m_currentform.sFormVersion;
                if (apFile->GetChunkData(reader.BufferA, reader.uiSize)) {
                    unsigned char* dest = reinterpret_cast<unsigned char*>(&data.Min);
                    for (size_t n = sizeof(data.Min); n; --n)
                        *dest++ = *reader.pLoc++;
                    dest = reinterpret_cast<unsigned char*>(&data.Max);
                    for (size_t n = sizeof(data.Max); n; --n)
                        *dest++ = *reader.pLoc++;
                }
                reader.Free();
                unsigned crc;
                BSCRC32::GenerateCRC(crc, uicurrentObjectID, 0);
                const unsigned hash = crc;
                auto& table = ObjectVisibilityMap.table;
                BSTDefaultScatterTable<unsigned, ObjectVisibilityData>::NoOpPreviousValueFunctor functor;
                while (!table.SetAt(table.pTable, hash, uicurrentObjectID, data, functor))
                    table.Rehash();
                break;
            }
            }
            if (!apFile->NextChunk())
                break;
        }
    }
    return loaded;
}
}   // namespace f4m_1401b8900

// @f4 0x1401b8b00
// BGSObjectVisibilityManager::InitItemImpl   bgsobjectvisibilitymanager.cpp:81
namespace f4m_1401b8b10 {
// src: PC_PDB_2019 0x1401b8b10

void SetDwordBitAt10Mask8(uint32_t* apFlagsOwner, bool abSet);

// Result of walking the visibility table (returned through a hidden pointer, unused here).
struct VisibilityWalkResult
{
    VisibilityWalkResult();
    uint32_t uiVisited;
};

struct ObjectVisibilityTable
{
    VisibilityWalkResult BSTScatterTableBase_ForEachImpl();
};

class BGSObjectVisibilityManager
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    void* pTESFormPadding08;
    uint32_t uiFormFlags;                         // 0x10
    uint32_t uiFormID;                            // 0x14
    uint64_t uiFormData18;                        // 0x18
    uint64_t uiSingleton20;                       // 0x20
    ObjectVisibilityTable ObjectVisibilityMap;    // 0x28
};

void BGSObjectVisibilityManager::InitItemImpl()
{
    if (!IsInitialized())
    {
        ObjectVisibilityMap.BSTScatterTableBase_ForEachImpl();
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
    }
}
}   // namespace f4m_1401b8b10

// @f4 0x1401b8b40
// BGSObjectVisibilityManager::ClearData   bgsobjectvisibilitymanager.cpp:110
namespace f4m_1401b8b50 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct EntryValue;

// One slot of the table; an unused slot has no next pointer.
struct TableEntry
{
    uint32_t key;
    uint32_t value[7];
    TableEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor(TableEntry* entry, uint32_t* value);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct TableOwner
{
    uint8_t reserved00[0x28];
    uint32_t reserved28;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    TableEntry* sentinel;
    uint64_t allocator;
    TableEntry* entries;

    void BGSObjectVisibilityManager_ClearData();
};

// Destroys every used entry, releases the entry storage and leaves the table empty.
void TableOwner::BGSObjectVisibilityManager_ClearData()
{
    if (entries)
    {
        TableEntry* entry = entries;
        for (uint32_t remaining = capacity; remaining;)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
    }
    growth = 0;
}
}   // namespace f4m_1401b8b50

// @f4 0x1401b9070
// BGSObjectVisibilityManager::RemoveReference   bgsobjectvisibilitymanager.cpp:136
namespace f4m_1401b9080 {
struct Def_1401b9080 {
	char pad[0x18];
	uint16_t flag0 : 1;
	uint16_t enabled : 1;
	bool IsEnabled() const { return enabled; }
};
struct Source_1401b9080 {
	char pad[0xe0];
	Def_1401b9080* def;
};

struct Table_1401b9080 {
	int x;
};

uint32_t* TESObjectREFR_GetHandle(Source_1401b9080* src, uint32_t* out);
void BSCRC32_GenerateCRC(uint32_t* out, uint32_t id, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt(Table_1401b9080* table, void* a, uint32_t b, uint32_t* c, uint8_t* out);

struct Owner_1401b9080 {
	char pad0[0x58];
	Table_1401b9080 table;
	char pad1[0x78 - 0x58 - sizeof(Table_1401b9080)];
	void* member78;

	void BGSObjectVisibilityManager_RemoveReference(Source_1401b9080* src);
};

void Owner_1401b9080::BGSObjectVisibilityManager_RemoveReference(Source_1401b9080* src)
{
	if (src->def->IsEnabled()) {
		uint32_t tmp1;
		uint32_t* id = TESObjectREFR_GetHandle(src, &tmp1);
		uint32_t converted;
		BSCRC32_GenerateCRC(&converted, *id, 0);
		uint8_t tmp2;
		BSTScatterTableKernel_ConditionalRemoveAt(&table, member78, converted, id, &tmp2);
	}
}
}   // namespace f4m_1401b9080

// @f4 0x1401b90f0
// BGSObjectVisibilityManager::CalculateVisibilityCount   bgsobjectvisibilitymanager.cpp:152
namespace f4m_1401b9100 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& source) : x(source.x), y(source.y), z(source.z) {}
};

struct SegmentQuery
{
    Point3 origin;
    Point3 direction;
    float lengthSquared;

    SegmentQuery(const Point3& start, const Point3& end)
        : origin(start)
    {
        direction.x = end.x - origin.x;
        direction.y = end.y - origin.y;
        direction.z = end.z - origin.z;
        lengthSquared = (direction.y * direction.y + direction.x * direction.x)
                      + direction.z * direction.z;
    }
};

struct SegmentVisitor
{
    const SegmentQuery* query;
    uint32_t* result;
    const uint32_t* filter;
};

struct SegmentTable;
struct SegmentIndex
{
    uint32_t BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& start, const Point3& end, uint32_t filter);
};

void BSTScatterTableBase_ForEachImpl_2(SegmentTable* table, const SegmentVisitor& visitor);

uint32_t SegmentIndex::BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& start, const Point3& end, uint32_t filter)
{
    const SegmentQuery query(start, end);
    uint32_t result = 0;
    const SegmentVisitor visitor = { &query, &result, &filter };
    const size_t segmentTableOffset = 0x58;
    SegmentTable* table = reinterpret_cast<SegmentTable*>(reinterpret_cast<uint8_t*>(this)
                                                         + segmentTableOffset);
    BSTScatterTableBase_ForEachImpl_2(table, visitor);
    return result;
}
}   // namespace f4m_1401b9100

// @f4 0x1401b91a0
// BGSObjectVisibilityManager::ObjectVisibilityData::LoadFrom   bgsobjectvisibilitymanager.cpp:104
namespace f4m_1401b91b0 {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it does its work through, so it keeps
// its address.
//
// It fills two consecutive blocks of the object it is given, twelve bytes apart,
// by handing each position to the routine that does the reading.  That routine
// keeps its own place - it steps over the bytes it has taken one at a time - and
// hands the reader back for the next block, so the second read picks up where the
// first one stopped and the pair reads as one chain.  Nothing the routine reports
// about the object is looked at here: only the reader is passed along, and what
// the second read ends with is what this function hands back.
//
// The reader is only ever handed along and never inspected, so it is an
// incomplete type rather than a modelled layout.  The object is only ever pointed
// into: nothing is read from it or written to it here, twelve bytes is all the
// spacing of the two positions says about each block, and which fields of the
// object those positions belong to is not visible from here.
struct Stream;

extern Stream* BSStreamer_BaseT_op_shift_right(Stream* stream, void* position);

Stream* BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom(char* object, Stream* stream)
{
    return BSStreamer_BaseT_op_shift_right(BSStreamer_BaseT_op_shift_right(stream, object), object + 0xc);
}
}   // namespace f4m_1401b91b0

// @f4 0x1401b9200
// <lambda_731d867443d161b363ea3898e189f531>::operator()   bgsobjectvisibilitymanager.cpp:87
namespace f4m_1401b9210 {
// Stand-in for the form class used here: the check is the virtual at table offset 0x170,
// the forty-seventh slot.
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(FormObject* form, int16_t kind, bool flag);

// Resolves the form, asks it whether it may be handled, and passes it on with mode 2.
int32_t lambda_731d8674_op_call(void* context, uint32_t formID)
{
    FormObject* form = TESForm_GetFormByNumericID(formID);
    if (form && form->Unk170())
        TESForm_SetInGameFormFlags(form, 2, true);
    return 1;
}
}   // namespace f4m_1401b9210

// @f4 0x1401b9250
// <lambda_731d867443d161b363ea3898e189f531>::<helper_func_cdecl>   bgsobjectvisibilitymanager.cpp:93
namespace f4m_1401b9260 {
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(FormObject* form, int16_t kind, bool flag);

int32_t lambda_731d8674(uint32_t formID)
{
    FormObject* form = TESForm_GetFormByNumericID(formID);
    if (form && form->Unk170())
        TESForm_SetInGameFormFlags(form, 2, true);
    return 1;
}
}   // namespace f4m_1401b9260

// @f4 0x1401b92d0
// <lambda_66bfe804fe6ad94aaf6eb9165926edb7>::operator()   bgsobjectvisibilitymanager.cpp:158
namespace f4m_1401b92e0 {
struct SphereQuery1401b92e0 {
    uint16_t flags;
    uint8_t layer;
    uint8_t mode;
    float x;
    float y;
    float z;
    float radius;
};

struct QueryTarget1401b92e0 {
    char pad[0x40];
    float x;
    float y;
    float z;
    char pad4c[0x14];
    float radius;
};

struct CountingVisitor1401b92e0 {
    void* context;
    uint32_t* found;
    uint32_t* limit;

    int Visit(void* unused, QueryTarget1401b92e0& target);
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;
bool CombatMathUtilities_CheckIntersection(void* context, SphereQuery1401b92e0* query);
bool CombatMathUtilities_CheckIntersection_2(void* context, QueryTarget1401b92e0* target);

// src: reasoned name (counts targets that pass both tests; keeps going while under the limit)
int CountingVisitor1401b92e0::Visit(void* unused, QueryTarget1401b92e0& target)
{
    SphereQuery1401b92e0 query;
    query.flags = 0;
    query.layer = CombatMathUtilities_ShapeT_uiShapeType;
    query.mode = 0;
    query.x = target.x;
    query.y = target.y;
    query.z = target.z;
    query.radius = target.radius;
    if (CombatMathUtilities_CheckIntersection(context, &query) && CombatMathUtilities_CheckIntersection_2(context, &target))
        ++*found;
    return *found < *limit;
}
}   // namespace f4m_1401b92e0

// @f4 0x1401b9390
// <lambda_7e33fe444b0bb64475b42f2fbe7e05cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401b93a0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7e33fe44_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401b93a0

// @f4 0x1401b9410
// <lambda_1b74511ee536d10fde8ff40198875800>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1401b9420 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1b74511e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401b9420

// @f4 0x1401b94a0
// <lambda_e1b13c7c7b95a36b446f7f2d121f2260>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401b94b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1b13c7c_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401b94b0

// @f4 0x1401b94f0
// <lambda_e1b13c7c7b95a36b446f7f2d121f2260>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401b9500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1b13c7c(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401b9500

// @f4 0x1401b9570
// <lambda_786b970ca12a2216229102ce5a5eae9d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1401b9580 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_786b970c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401b9580

// @f4 0x1401b9590
// <lambda_786b970ca12a2216229102ce5a5eae9d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1401b95a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_786b970c(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401b95a0

// @f4 0x1401b95c0
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><NiPoint3>   bsbasicstreamer.h:157
namespace f4m_1401b95d0 {
struct Stream_1401b95d0
{
    char pad00[0x10];
    const uint8_t* cursor;              // 0x10

    Stream_1401b95d0* BSStreamer_BaseT_op_shift_right(uint8_t* dst);
};

Stream_1401b95d0* Stream_1401b95d0::BSStreamer_BaseT_op_shift_right(uint8_t* dst)
{
    for (int i = 0; i < 2; ++i)
    {
        dst[0] = *cursor;
        ++cursor;
        dst[1] = *cursor;
        ++cursor;
        dst[2] = *cursor;
        ++cursor;
        dst[3] = *cursor;
        ++cursor;
        dst[4] = *cursor;
        ++cursor;
        dst[5] = *cursor;
        ++cursor;
        dst += 6;
    }
    return this;
}
}   // namespace f4m_1401b95d0

// @f4 0x1401b9640
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:606
namespace f4m_1401b9650 {
struct VisibilityEntry {
    uint32_t handle;
    uint8_t visibilityData[0x7c];
    VisibilityEntry* next;
    uint64_t storage;
};

struct VisibilityTable {
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    VisibilityEntry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt(VisibilityEntry* entries, uint32_t hash,
                       const uint32_t& handle, const void* predicate);
};

bool VisibilityTable::BSTScatterTableKernel_ConditionalRemoveAt(VisibilityEntry* entries, uint32_t hash,
                                    const uint32_t& handle, const void*) {
    bool removed = false;
    if (entries) {
        VisibilityEntry* entry = entries + ((capacity - 1) & hash);
        if (entry->next) {
            const uint32_t key = handle;
            VisibilityEntry* previous = 0;
            do {
                if (entry->handle == key) {
                    VisibilityEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd) {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1401b9650

// @f4 0x1401b9740
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1505
namespace f4m_1401b9750 {
// src: PC_PDB_2019 0x1401b9750

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QueryTarget1401b92e0
{
    float fData[28];
};

struct CountingVisitor1401b92e0
{
    int Visit(void* apUnused, QueryTarget1401b92e0& arTarget);
};

// src: PC_PDB_2019 (BSTScatterTableEntry of a handle/box pair)
struct VisibilityBoxEntry
{
    unsigned int uiHandle;
    __declspec(align(16)) float fBoxData[28];
    VisibilityBoxEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableBase), the fields ForEachImpl reads
class VisibilityBoxTable
{
public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    char pad08[0x20 - 0x08];
    VisibilityBoxEntry* pTable;
};

static bool IsEmpty(const VisibilityBoxEntry* cur, const VisibilityBoxEntry* end)
{
    return cur < end && cur->pNext == 0;
}

void BSTScatterTableBase_ForEachImpl_2(const VisibilityBoxTable* t, CountingVisitor1401b92e0& aFunctor)
{
    VisibilityBoxEntry* end = 0;
    VisibilityBoxEntry* it = 0;
    VisibilityBoxEntry* pEnd = 0;
    if (t->pTable) {
        it = t->pTable;
        pEnd = t->pTable + t->uiCapacity;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (t->pTable)
        end = t->pTable + t->uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end) {
        if (eResult != BSContainer::kContinue)
            break;
        char cUnused;
        eResult = static_cast<BSContainer::ForEachResult>(
            aFunctor.Visit(&cUnused, *reinterpret_cast<QueryTarget1401b92e0*>(&it->fBoxData)));
        do {
            ++it;
        } while (it < pEnd && !it->pNext);
    }
}
}   // namespace f4m_1401b9750

// @f4 0x1401b9800
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1505
namespace f4m_1401b9810 {
struct Form
{
    typedef bool (*Predicate)(Form*);
    static const size_t EligibilitySlot = 0x170 / sizeof(Predicate);
    const Predicate* vtable;

    bool IsEligible()
    {
        return vtable[EligibilitySlot](this);
    }
};

Form* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(Form* form, uint16_t flags, bool enabled);

struct Entry
{
    uint32_t formID;
    uint32_t changeFlags;
    void* data;
    void* previousData;
    void* auxiliaryData;
    Entry* next;
};

struct EntryIterator
{
    Entry* current;
    Entry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct ChangeTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const
    {
        EntryIterator iterator = { 0, 0 };
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl();
};

void ChangeTable::BSTScatterTableBase_ForEachImpl()
{
    EntryIterator iterator = Begin();
    Entry* end = End();
    for (; iterator.current != end; iterator.Advance())
    {
        Form* form = TESForm_GetFormByNumericID(iterator.current->formID);
        if (form && form->IsEligible())
            TESForm_SetInGameFormFlags(form, 2, true);
    }
}
}   // namespace f4m_1401b9810

// @f4 0x1401b98d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:342
namespace f4m_1401b98e0 {
class BGSObjectVisibilityManager
{
public:
    struct ObjectVisibilityData
    {
        NiPoint3 Min;
        NiPoint3 Max;
        ObjectVisibilityData& operator=(const ObjectVisibilityData& r) { Min.x = r.Min.x; Min.y = r.Min.y; Min.z = r.Min.z; Max.x = r.Max.x; Max.y = r.Max.y; Max.z = r.Max.z; return *this; }
    };
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
};

template <class Traits>
class BSTScatterTableKernel : Traits, BSTScatterTableDefaultHashPolicy<typename Traits::KeyType>
{
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;
};

typedef BGSObjectVisibilityManager::ObjectVisibilityData ObjectVisibilityData;
typedef BSTScatterTableEntry<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage> ObjectVisibilityEntry;
typedef BSTScatterTableTraits<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ObjectVisibilityEntry>, 8>
    ObjectVisibilityTableTraits;

// src: PC_PDB_2019 0x1401b98e0
template <>
template <>
bool BSTScatterTableKernel<ObjectVisibilityTableTraits>::GetAt<ObjectVisibilityData>(
    const ObjectVisibilityEntry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
    ObjectVisibilityData& aValue) const
{
    const Entry* found = 0;
    if (apTable)
    {
        const Entry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            const Key key = aKey;
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    const bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace f4m_1401b98e0

// @f4 0x1401b9960
// TESFile::GetChunkDataStructStream<BGSObjectVisibilityManager::ObjectVisibilityData>   tesfile.h:638
namespace f4m_1401b9970 {
namespace BGSObjectVisibilityManager {
struct ObjectVisibilityData {
    NiPoint3 Min;
    NiPoint3 Max;
};
}

class BSStreamer {
public:
    class ScrapAllocator {
    protected:
        void Allocate();
        void Free();

        char* pBuffer;
        uint32_t uiSize;
    };

    class ScrapStream : public ScrapAllocator {
    public:
        ScrapStream(uint32_t auiSize, const uint16_t& arVersion)
        {
            uiSize = auiSize;
            Allocate();
            pCurrent = pBuffer;
            usVersion = arVersion;
        }
        void Release() { Free(); }

        char* GetBuffer() const { return pBuffer; }
        uint32_t GetSize() const { return uiSize; }

        void Read(void* apDest, size_t auiBytes)
        {
            char* pDest = static_cast<char*>(apDest);
            for (size_t i = 0; i < auiBytes; ++i) {
                *pDest++ = *pCurrent++;
            }
        }

        char* pCurrent;
        uint16_t usVersion;
    };
};

inline BSStreamer::ScrapStream& operator>>(BSStreamer::ScrapStream& arStream, NiPoint3& arPoint)
{
    arStream.Read(&arPoint, sizeof(NiPoint3));
    return arStream;
}

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t kHeaderData[0x29c];
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x1401b9970
template <>
bool TESFile::GetChunkDataStructStream<BGSObjectVisibilityManager::ObjectVisibilityData>(BGSObjectVisibilityManager::ObjectVisibilityData& aStruct)
{
    BSStreamer::ScrapStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool bResult = GetChunkData(buffer.GetBuffer(), buffer.GetSize());
    if (bResult) {
        buffer >> aStruct.Min >> aStruct.Max;
    }
    buffer.Release();
    return bResult;
}
}   // namespace f4m_1401b9970

// @f4 0x1401b9a10
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b9a20 {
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
        for (uint32_t remaining = counts.capacity; remaining--; entry += 40) {
            void*& next = *reinterpret_cast<void**>(entry + 32);
            if (next) {
                destroy(entry, entry + 4);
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
}   // namespace f4m_1401b9a20
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b9ad0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:962
namespace f4m_1401b9ae0 {
struct OwnedObject;

struct HashEntry_1401b9ae0
{
    uint32_t key;                
    uint32_t unk04;              
    uint64_t unk08;              
    uint8_t value[0x70];         
    void* unk80;                 
    uint64_t unk88;              
};

struct HashTable_1401b9ae0
{
    int unk00;
    uint32_t count;      
    uint32_t limit;      
    uint32_t unk0C;      
    void* end;           
    int unk18;
    HashEntry_1401b9ae0* buckets;   
};

typedef void (*ReleaseEntryFn_1401b9ae0)(uint32_t* key, uint8_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_KillTable_2(HashTable_1401b9ae0* table, ReleaseEntryFn_1401b9ae0 release, bool freeBuckets)
{
    HashEntry_1401b9ae0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk80 != 0)
            {
                uint32_t key = entry->key;
                release(&key, entry->value);
                entry->unk80 = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1401b9ae0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (void*)((OwnedObject*)block), 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1401b9ae0

// @f4 0x1401b9ee0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1058
namespace f4m_1401b9ef0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_1401b9ef0

// @f4 0x1401b9f70
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1058
namespace f4m_1401b9f80 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1401b9f80

// @f4 0x1401ba6b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1024
namespace f4m_1401ba6c0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1401ba6c0

// @f4 0x1401ba770
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1024
namespace f4m_1401ba780 {
extern "C" void BSTScatterTableKernel_NoOpFunctor_2(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Elem_1401ba780 {
    uint32_t unk00;
    uint8_t unk04[0xc];
    uint8_t unk10[0x70];
    void* unk80;
};

struct Cls_1401ba780 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    Elem_1401ba780* unk20;
};

extern "C" void BSTScatterTableBase_dtor(Cls_1401ba780* self)
{
    Elem_1401ba780* elem = self->unk20;
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk80 != nullptr) {
                    uint32_t v = elem->unk00;
                    uint32_t tmp = v;
                    BSTScatterTableKernel_NoOpFunctor_2(&tmp, elem->unk10);
                    elem->unk80 = nullptr;
                }
                elem = reinterpret_cast<Elem_1401ba780*>(reinterpret_cast<uint8_t*>(elem) + 0x90);
            } while (count != 0);
        }
        Elem_1401ba780* block = self->unk20;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace f4m_1401ba780

// @f4 0x1401ba8e0
// BSTTuple<CombatMathUtilities::Box,float>::operator=   bsttuple.h:46
namespace f4m_1401ba8f0 {
uint64_t BSTTuple_op_assign(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == arg1) {
        return arg1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    const float value4 = *reinterpret_cast<const float*>(arg2 + 0x1c);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x18);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    *reinterpret_cast<float*>(arg1 + 0x14) = value6;
    *reinterpret_cast<float*>(arg1 + 0x18) = value5;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value4;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    const float value12 = *reinterpret_cast<const float*>(arg2 + 0x24);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x28);
    const float value14 = *reinterpret_cast<const float*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value11;
    *reinterpret_cast<float*>(arg1 + 0x24) = value12;
    *reinterpret_cast<float*>(arg1 + 0x28) = value13;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value14;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    const float value20 = *reinterpret_cast<const float*>(arg2 + 0x34);
    const float value21 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value22 = *reinterpret_cast<const float*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value19;
    *reinterpret_cast<float*>(arg1 + 0x34) = value20;
    *reinterpret_cast<float*>(arg1 + 0x38) = value21;
    *reinterpret_cast<float*>(arg1 + 0x3c) = value22;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value37;
    const uint32_t value39 = *reinterpret_cast<const uint32_t*>(arg2 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value39;
    return arg1;
}
}   // namespace f4m_1401ba8f0

// @f4 0x1401ba990
// CombatMathUtilities::Box::operator=
namespace f4m_1401ba9a0 {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

struct Entry
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

Object* CombatMathUtilities_Box_op_assign(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    amount = entry->unknown01c;
    scale = entry->unknown018;
    factor = entry->unknown014;
    object->unknown010 = entry->unknown010;
    object->unknown014 = factor;
    object->unknown018 = scale;
    object->unknown01c = amount;
    amount = entry->unknown024;
    scale = entry->unknown028;
    factor = entry->unknown02c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = amount;
    object->unknown028 = scale;
    object->unknown02c = factor;
    amount = entry->unknown034;
    scale = entry->unknown038;
    factor = entry->unknown03c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = amount;
    object->unknown038 = scale;
    object->unknown03c = factor;
    object->unknown040 = entry->unknown040;
    object->unknown044 = entry->unknown044;
    object->unknown048 = entry->unknown048;
    object->unknown04c = entry->unknown04c;
    object->unknown050 = entry->unknown050;
    object->unknown054 = entry->unknown054;
    return object;
}
}   // namespace f4m_1401ba9a0

// @f4 0x1401baa30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:122
namespace f4m_1401baa40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_op_assign()
{
}
}   // namespace f4m_1401baa40

// @f4 0x1401baa40
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:122
namespace f4m_1401baa50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_op_assign_2()
{
}
}   // namespace f4m_1401baa50

// @f4 0x1401baa50
// BGSObjectVisibilityManager::ObjectVisibilityData::operator=
namespace f4m_1401baa60 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSObjectVisibilityManager_ObjectVisibilityData_op_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_1401baa60

// @f4 0x1401baa80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:825
namespace f4m_1401baa90 {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_op_differs(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_op_differs(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1401baa90

// @f4 0x1401baa90
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:825
namespace f4m_1401baaa0 {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_op_differs_2(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_op_differs_2(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1401baaa0

// @f4 0x1401baaa0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:829
namespace f4m_1401baab0 {
struct Entry {
    char payload[0x20];
    void* marker;
};

struct Iterator {
    Entry* current;
    Entry* end;
};

Iterator* BSTScatterTableBase_ConstIterator_op_increment(Iterator* iterator)
{
    do {
        ++iterator->current;
    } while (iterator->current < iterator->end && !iterator->current->marker);
    return iterator;
}
}   // namespace f4m_1401baab0

// @f4 0x1401baac0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:829
namespace f4m_1401baad0 {
struct Element
{
    uint8_t unknown000[0x80];
    uint64_t unknown080;
    uint8_t unknown088[8];
};

struct Container
{
    Element* current;
    Element* end;
};

Container* BSTScatterTableBase_ConstIterator_op_increment_2(Container* object)
{
    Element* end = object->end;
    do
    {
        object->current += 1;
    } while (object->current < end && object->current->unknown080 == 0);
    return object;
}
}   // namespace f4m_1401baad0

// @f4 0x1401baaf0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:128
namespace f4m_1401bab00 {
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_op_call()
{
    return true;
}
}   // namespace f4m_1401bab00

// @f4 0x1401bab00
// BSTScatterTableEntry<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401bab10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1401bab10

// @f4 0x1401bab50
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1401bab60 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1401bab60 {
    uint8_t unk00[0x80];
    void* ptr80;
};

extern "C" Cls_1401bab60* BSTScatterTableEntry_scalar_deleting_destructor_2(Cls_1401bab60* self, uint32_t flags)
{
    self->ptr80 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bab60

// @f4 0x1401baba0
// BGSObjectVisibilityManager::`scalar deleting destructor'
namespace f4m_1401babb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c5d028[];
void BGSObjectVisibilityManager_ClearData(Object* apThis);
void BSTScatterTableBase_dtor(void* apThis);
void BSTScatterTableBase_dtor_2(void* apThis);
void TESForm_dtor(Object* apThis);

Object* BGSObjectVisibilityManager_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c5d028;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor(&apThis->k58);
	BSTScatterTableBase_dtor_2(&apThis->k28);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1401babb0

// @f4 0x1401bac20
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401bac30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 40-byte element stride.
void* Allocate40ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 40, 0, false);
}
}   // namespace f4m_1401bac30

// @f4 0x1401bac70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1401bac80 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 144-byte element stride.
void* Allocate144ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(count) * 144, 0, false);
}
}   // namespace f4m_1401bac80

// @f4 0x1401bad80
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:209
namespace f4m_1401bad90 {
void BSTScatterTableKernel_ConstructEntry(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[1] = *argument4;

    argument1[2] = argument4[1];

    argument1[3] = argument4[2];

    argument1[4] = argument4[3];

    argument1[5] = argument4[4];

    argument1[6] = argument4[5];

    *(uint64_t *)(argument1 + 8) = argument2;

  }

  return;

}
}   // namespace f4m_1401bad90

// @f4 0x1401badc0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:209
namespace f4m_1401badd0 {
void BSTScatterTableKernel_ConstructEntry_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x40), value9);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg4 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg4 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg4 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg4 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg4 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg4 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value24;
    return;
}
}   // namespace f4m_1401badd0

// @f4 0x1401bae30
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401bae40 {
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
}   // namespace f4m_1401bae40

// @f4 0x1401bae70
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1401bae80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401bae80

// @f4 0x1401baf30
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTDefaultScatterTable<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData> > >::GetAt   bsthashmap.h:211
namespace f4m_1401baf40 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1401baf40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1401baf40
{
	void*           vtbl;   // 00
	Table_1401baf40 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_1401baf40::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_1401baf40* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1401baf40

// @f4 0x1401baf90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:301
namespace f4m_1401bafa0 {
// One entry of the bucket chain.  src: reasoned name
struct HashEntry {
    uint32_t key;       // +0
    char pad004[0x1c];
    HashEntry* next;    // +0x20
};

// Table that keeps the bucket chains.  src: reasoned name
struct HashTable {
    char pad000[4];
    uint32_t mask;      // +4
    char pad008[8];
    HashEntry* sentinel;    // +0x10
};

// Finds the entry with the given key, walking the bucket chain.  src: reasoned name
HashEntry* BSTScatterTableKernel_GetAt_2(HashTable* self, char* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry* result = 0;
    if (buckets) {
        uint32_t mask = self->mask - 1;
        HashEntry* entry = (HashEntry*)(buckets + (uint64_t)(mask & hash) * 0x28);
        if (entry && entry->next) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != self->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1401bafa0

// @f4 0x1401baff0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1133
namespace f4m_1401bb000 {
// BSTScatterTableBase_GetAtImpl: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1401bb000
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value);
};

void Table_1401bb000::BSTScatterTableBase_GetAtImpl(const uint32_t& a_key, void* a_value)
{
	Table_1401bb000* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1401bb000

// @f4 0x1401bb040
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:236
namespace f4m_1401bb050 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1401bb050

// @f4 0x1401bb0a0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:236
namespace f4m_1401bb0b0 {
// One hash-table slot.
struct Slot
{
    unsigned char pad80[0x80];
    void* field80;            // 0x80
    unsigned char pad88[8];   // 0x88
};

// The table state.
struct Self
{
    uint32_t field0;          // 0x00
    uint32_t mask;            // 0x04
    uint32_t count;           // 0x08
    uint32_t cursor;          // 0x0c
};

// Takes the next free slot from the table.
extern "C" void* BSTScatterTableKernel_GetNewEntry_2(Self* self, void* base)
{
    uint32_t count = self->count;
    void* result = 0;

    if (count != 0)
    {
        uint32_t limit = self->mask - 1;
        size_t cursor = self->cursor;
        do
        {
            uint32_t index = (uint32_t)((cursor - 1) & limit);
            cursor = index;
            self->cursor = (uint32_t)cursor;

            Slot* slot = (Slot*)((char*)base + (size_t)index * 0x90);
            if (slot->field80 == 0)
                result = slot;
        }
        while (result == 0);

        self->count = count - 1;
    }

    return result;
}
}   // namespace f4m_1401bb0b0

// @f4 0x1401bb100
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:171
namespace f4m_1401bb110 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1401bb110 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1401bb110(const Entry_1401bb110* a_it, const Entry_1401bb110* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1401bb110* BSTScatterTableKernel_GetOccupied(Entry_1401bb110* a_begin, Entry_1401bb110* a_end)
{
    while (IsEmpty_1401bb110(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1401bb110

// @f4 0x1401bb120
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:171
namespace f4m_1401bb130 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x80 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1401bb130 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    void*    value;  // 80
    uint64_t unk88;  // 88
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1401bb130(const Entry_1401bb130* a_it, const Entry_1401bb130* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1401bb130* BSTScatterTableKernel_GetOccupied_2(Entry_1401bb130* a_begin, Entry_1401bb130* a_end)
{
    while (IsEmpty_1401bb130(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1401bb130

// @f4 0x1401bb140
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:217
namespace f4m_1401bb150 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1401bb150

// @f4 0x1401bb160
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:215
namespace f4m_1401bb170 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_2(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace f4m_1401bb170

// @f4 0x1401bb180
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:217
namespace f4m_1401bb190 {
// One 0x90-byte bucket.  src: reasoned name
struct Bucket {
    char unknown000[0x90];
};

// A hash table with its capacity at +0x04.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t capacity;

    Bucket* BSTScatterTableKernel_HashToEntry_3(Bucket* buckets, uint32_t hash) const;
};

// The bucket a hash falls in.
Bucket* Table::BSTScatterTableKernel_HashToEntry_3(Bucket* buckets, uint32_t hash) const
{
    return &buckets[(capacity - 1) & hash];
}
}   // namespace f4m_1401bb190

// @f4 0x1401bb1a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:213
namespace f4m_1401bb1b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1401bb1b0

// @f4 0x1401bb1b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:213
namespace f4m_1401bb1c0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1401bb1c0

// @f4 0x1401bb1c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:701
namespace f4m_1401bb1d0 {
struct Object_1401bb1d0;
struct Object2_1401bb1d0;
struct Object3_1401bb1d0;

struct Object_1401bb1d0
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2_1401bb1d0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3_1401bb1d0
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable(Object_1401bb1d0* apArg1, Object2_1401bb1d0* apArg2)
{
    if (apArg2 != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3_1401bb1d0* cur2 = (Object3_1401bb1d0*)&apArg2->m20;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3_1401bb1d0*)((uint8_t*)cur2 + 0x28);
        } while ((cur) != 0);
    }
}
}   // namespace f4m_1401bb1d0

// @f4 0x1401bb1e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:701
namespace f4m_1401bb1f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESObjectREFR;
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle;
template <class T, class Handle>
class BSPointerHandle;
namespace CombatMathUtilities {
class Box;
}
template <class A, class B>
struct BSTTuple;
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
    uint8_t pad0[0x80];
    BSTScatterTableEntry* pNext;
    uint8_t pad88[0x8];
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType EntryType;
    void InitializeTable(EntryType* apTable);
    uint8_t pad0[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSTTuple<CombatMathUtilities::Box, float> BoxTuple;
typedef BSTScatterTableTraits<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage> >, 8> RefrBoxTraits;

// src: PC_PDB_2019 0x1401bb1f0
template <>
void BSTScatterTableKernel<RefrBoxTraits>::InitializeTable(EntryType* apTable)
{
    if (apTable != 0 && uiSize != 0)
    {
        unsigned int count = uiSize;
        EntryType* entry = apTable;
        do
        {
            entry->pNext = 0;
            --count;
            ++entry;
        } while (count != 0);
    }
}
}   // namespace f4m_1401bb1f0

// @f4 0x1401bb210
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:148
namespace f4m_1401bb220 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1401bb220

// @f4 0x1401bb220
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:148
namespace f4m_1401bb230 {
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_1401bb230

// @f4 0x1401bb230
// CombatMathUtilities::Box::QCenter   combatmathutilities.h:280
namespace f4m_1401bb240 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* CombatMathUtilities_Box_QCenter(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_1401bb240

// @f4 0x1401bb240
// CombatMathUtilities::Shape::QID   combatmathutilities.h:117
namespace f4m_1401bb250 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401bb250 {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t CombatMathUtilities_Shape_QID(Owner_1401bb250* p) { return p->value; }
}   // namespace f4m_1401bb250

// @f4 0x1401bb250
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float> >::QKey   handletypes.h:117
namespace f4m_1401bb260 {
// src: REASONED copies one 32-bit value and returns the destination.
uint32_t* CopyDwordAndReturnDestination(const uint32_t* source, uint32_t* destination) {
    *destination = *source;
    return destination;
}
}   // namespace f4m_1401bb260

// @f4 0x1401bb260
// BSTScatterTableDefaultKVStorage<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData>::QKey   bstscattertable.h:1615
namespace f4m_1401bb270 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey(void* self) { return self; }
}   // namespace f4m_1401bb270

// @f4 0x1401bb270
// BSTScatterTableEntry<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1401bb280 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_1401bb280

// @f4 0x1401bb280
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_1401bb290 {
// Copies a 32-bit value from src to dst and returns dst.
int* BSTScatterTableEntry_QKey_2(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}
}   // namespace f4m_1401bb290

// @f4 0x1401bb290
// CombatMathUtilities::GenericShape::QShape   combatmathutilities.h:327
namespace f4m_1401bb2a0 {
// Returns the object itself.
void* CombatMathUtilities_GenericShape_QShape(void* self) { return self; }
}   // namespace f4m_1401bb2a0

// @f4 0x1401bb2a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:163
namespace f4m_1401bb2b0 {
// src: reasoned name

extern unsigned char DAT_1436d9614[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_1436d9614;
}
}   // namespace f4m_1401bb2b0

// @f4 0x1401bb2b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:163
namespace f4m_1401bb2c0 {
// src: reasoned name

extern unsigned char DAT_1436d9618[];

void* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return DAT_1436d9618;
}
}   // namespace f4m_1401bb2c0

// @f4 0x1401bb2c0
// HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float> >::QValue   handletypes.h:118
namespace f4m_1401bb2d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* HandleDetail_AsKeyStorage_QValue(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1401bb2d0

// @f4 0x1401bb2d0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData>::QValue   bstscattertable.h:1616
namespace f4m_1401bb2e0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1401bb2e0

// @f4 0x1401bb2e0
// BSTScatterTableEntry<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1401bb2f0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_1401bb2f0

// @f4 0x1401bb2f0
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_1401bb300 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1401bb300

// @f4 0x1401bb300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401bb310 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_3(unsigned char* table, void* entries, uint32_t hash, const void* item);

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
    typedef ScatterGrowSlot<uint32_t, 32> Slot;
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
                BSTScatterTableKernel_SetAt_3(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1401bb310
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401bb410
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:916
namespace f4m_1401bb420 {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct MemoryManager {
    static MemoryManager* GetSingleton();
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;

MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct ScatterEntry {
    uint32_t key;
    uint8_t valueData[0x7C];
    ScatterEntry* next;
    uint64_t trailingData;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_4(BSTScatterTable* table,
                              ScatterEntry* entries,
                              uint32_t hash,
                              ScatterEntry* sourceEntry);

// BSTScatterTable<uint32_t, ...>::Grow  // src: reasoned
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    void BSTScatterTableBase_Rehash_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(MemoryManager::GetSingleton(),
                      static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
                      0,
                      false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1401bb420

// @f4 0x1401bb530
// BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR,BSUntypedPoin   bsthashmap.h:238
namespace f4m_1401bb540 {
struct UnkMap_1401bb540
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1401bb540
{
    uint64_t unk00;
    UnkMap_1401bb540 map;  // 08
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(UnkMap_1401bb540* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1401bb540* a_this, const uint32_t* a_key)
{
    UnkMap_1401bb540* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1401bb540

// @f4 0x1401bb580
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:691
namespace f4m_1401bb590 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_1401bb590

// @f4 0x1401bb5a0
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1159
namespace f4m_1401bb5b0 {
// Turns the packed key into a 64-bit id, then reports it together with its entry slot in the owner's list.
void BSCRC32_GenerateCRC(unsigned long long* id, unsigned int raw, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Owner {
    char unk00[0x20];
    void* list;                // 0x20

    void BSTScatterTableBase_RemoveImpl(const unsigned int* key);
};

void Owner::BSTScatterTableBase_RemoveImpl(const unsigned int* key)
{
    unsigned int entry;
    unsigned long long id;
    BSCRC32_GenerateCRC(&id, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(this, this->list, (unsigned int)id, key, &entry);
}
}   // namespace f4m_1401bb5b0

// @f4 0x1401bb6b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTable   bstscattertable.h:370
namespace f4m_1401bb6c0 {
struct ScatterEntry_1401bb6c0 {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry_1401bb6c0* next;
};

struct ScatterTable_1401bb6c0;
extern ScatterEntry_1401bb6c0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1401bb6c0* table, ScatterEntry_1401bb6c0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401bb6c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401bb6c0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1401bb6c0* entries, uint32_t hash, const ScatterEntry_1401bb6c0* entry);
};

bool ScatterTable_1401bb6c0::InsertEntry(ScatterEntry_1401bb6c0* entries, uint32_t hash, const ScatterEntry_1401bb6c0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401bb6c0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1401bb6c0* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            ScatterEntry_1401bb6c0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1401bb6c0), bucket, sizeof(ScatterEntry_1401bb6c0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1401bb6c0), entry, sizeof(ScatterEntry_1401bb6c0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1401bb6c0

// @f4 0x1401bb800
// BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefault   bstscattertable.h:370
namespace f4m_1401bb810 {
struct ScatterEntry_1401bb810 {
    uint32_t key;
    uint8_t data[0x7c];
    ScatterEntry_1401bb810* next;
    uint64_t pad88;
};

extern "C" {
    ScatterEntry_1401bb810* BSTScatterTableKernel_GetNewEntry_2(void* table, ScatterEntry_1401bb810* entries);
    void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable_1401bb810 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_1401bb810* sentinel;

    // Inserts a pre-built entry into the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x1401bb810
    bool SetAt(ScatterEntry_1401bb810* entries, uint32_t hash, const ScatterEntry_1401bb810& entry);
};

bool ScatterTable_1401bb810::SetAt(ScatterEntry_1401bb810* entries, uint32_t hash, const ScatterEntry_1401bb810& entry) {
    bool inserted = false;
    if (entries) {
        ScatterEntry_1401bb810* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_1401bb810* spare = BSTScatterTableKernel_GetNewEntry_2(this, entries);
            uint32_t homeHash;
            BSCRC32_GenerateCRC(&homeHash, slot->key, 0);
            ScatterEntry_1401bb810* home = &entries[(capacity - 1) & homeHash];
            if (slot == home) {
                memcpy_s(spare, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                ScatterEntry_1401bb810* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(ScatterEntry_1401bb810), slot, sizeof(ScatterEntry_1401bb810));
                prev->next = spare;
                memcpy_s(slot, sizeof(ScatterEntry_1401bb810), &entry, sizeof(ScatterEntry_1401bb810));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1401bb810

// @f4 0x1401bb990
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSObjectVisibilityManager::ObjectVisibilityData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHe   bstscattertable.h:1077
namespace f4m_1401bb9a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401bb9a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_1401bb9a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_1401bb9a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_3(HashMap_1401bb9a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_1401bb9a0

// @f4 0x1401bba20
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTTuple<CombatMathUtilities::Box,float>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHa   bstscattertable.h:1077
namespace f4m_1401bba30 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1401bba30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1401bba30* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1401bba30* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_4(HashMap_1401bba30* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1401bba30

// @f4 0x1429af430
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429af440 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429af440
