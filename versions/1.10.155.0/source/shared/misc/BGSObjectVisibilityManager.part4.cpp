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
