#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstdint>

// @f4 0x140776150
// PathingCell::PathingCell   pathingcell.cpp:38
namespace f4m_140776160 {
struct Position {
    uint32_t x;
    uint32_t y;
};

class CellBase {
public:
    CellBase()
    {
        zero = 0;
    }
    uint32_t zero;
    uint32_t spare;
};

class PathingCell : public CellBase {
public:
    PathingCell(const Position* pos);
    virtual ~PathingCell();
    uint32_t left;
    uint32_t top;
};

PathingCell::PathingCell(const Position* pos)
    : CellBase()
{
    left = pos->x;
    top = pos->y;
}
}   // namespace f4m_140776160

// @f4 0x140776180
// PathingCell::~PathingCell   pathingcell.cpp:44
namespace f4m_140776190 {
// The destructor of BSPathingCell: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSPathingCell {
public:
    virtual ~BSPathingCell();
};

BSPathingCell::~BSPathingCell()
{
}
}   // namespace f4m_140776190

// @f4 0x1407761a0
// PathingCell::GetClassType   pathingcell.cpp:50
namespace f4m_1407761b0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingCell_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingCell", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1407761b0

// @f4 0x1407761e0
// PathingCell::GetType   pathingcell.cpp:60
namespace f4m_1407761f0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingCell_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingCell", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1407761f0

// @f4 0x140776220
// PathingCell::Write   pathingcell.cpp:151
namespace f4m_140776230 {
// PathingCell stand-in: only the two fields this function reads.
struct PathingCell {
    void* vtable_0;
    uint64_t field_8;
    int field_10;
    int field_14;
};

// Stand-in for the visitor passed in: only the two virtual slots this function calls, in order.
struct CellVisitor {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int value);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11(int value);
};

void PathingCell_Write(PathingCell* cell, CellVisitor* visitor) {
    visitor->VirtualSlot11(cell->field_10);
    if (cell->field_10 != 0) {
        return visitor->VirtualSlot5(cell->field_14);
    }
    return visitor->VirtualSlot11(cell->field_14);
}
}   // namespace f4m_140776230

// @f4 0x140776270
// PathingCell::Read   pathingcell.cpp:164
namespace f4m_140776280 {
class PathingCell;
class PathingCellManager;

// A pathing stream as read here: slot 5 reads a form id, slot 11 a form id with a "none" flag, slot 12 a raw id,
// slot 17 gives the stream's type id.
class PathingCellStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void ReadFormID(uint32_t* id);                     // 5
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void ReadFormIDOrNone(uint32_t* id, bool* none);  // 11
    virtual void ReadRawID(uint32_t* id);                      // 12
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual uint32_t GetTypeID();                              // 17
};

// The ids a pathing cell is keyed by.
struct PathingCellIDs {
    char unk00[0x10];      // 00
    uint32_t worldID;      // 10
    uint32_t cellID;       // 14
};

extern uint32_t DAT_145a060e8;                  // the "PathingStreamMasterFileRead" type id, made on first use
extern PathingCellManager* DAT_1458cd038;       // the pathing cell manager

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* unk1, void* unk2);  // registers a stream type name
void* Pathing_GetFormByNumericID(PathingCellManager* manager, uint32_t id);                // a known pathing cell, or NULL

// The id of master-file pathing streams (registered on first use).
inline uint32_t PathingMasterFileReadType()
{
    if (!DAT_145a060e8) {
        BSCRC32_GenerateCRC(&DAT_145a060e8, "PathingStreamMasterFileRead", NULL, NULL);
    }
    return DAT_145a060e8;
}

// src: RTTI .?AVPathingCell@@, virtual function slot 3; the real name is not known yet.
// Loads the cell's ids: an exterior cell (no worldspace) reads a raw cell id, an interior one a form id; when the
// stream is not a master-file stream, an id the cell manager does not know is cleared.
void PathingCell_Read(PathingCellIDs* ids, PathingCellStream* stream)
{
    bool none = false;
    uint32_t worldID;
    stream->ReadFormIDOrNone(&worldID, &none);
    ids->worldID = worldID;
    uint32_t cellID;
    if (!worldID && !none) {
        stream->ReadRawID(&cellID);
        const uint32_t masterType = PathingMasterFileReadType();
        if (stream->GetTypeID() != masterType && !Pathing_GetFormByNumericID(DAT_1458cd038, cellID)) {
            ids->cellID = 0;
            return;
        }
        ids->cellID = cellID;
        return;
    }
    stream->ReadFormID(&cellID);
    ids->cellID = cellID;
    const uint32_t masterType = PathingMasterFileReadType();
    if (stream->GetTypeID() != masterType && !Pathing_GetFormByNumericID(DAT_1458cd038, worldID)) {
        ids->worldID = 0;
    }
}
}   // namespace f4m_140776280

// @f4 0x1407763a0
// PathingCell::FixupNumericID   pathingcell.cpp:198
namespace f4m_1407763b0 {
struct Cls_1407763b0 {
    uint8_t unk00[0x10];
    uint32_t field10;
    uint32_t field14;
};

extern "C" void PathingCell_FixupNumericID(Cls_1407763b0* self, void* obj)
{
    uint32_t value = self->field10;
    if (value != 0) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field10 = value;
    } else {
        value = self->field14;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field14 = value;
    }
}
}   // namespace f4m_1407763b0

// @f4 0x140776400
// PathingCell::GetParentSpace   pathingcell.cpp:219
namespace f4m_140776410 {
extern "C" void* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* DAT_1458cd038;

struct FUN_140776410_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* PathingCell_GetParentSpace(FUN_140776410_Struct* self)
{
    uint32_t id = self->unk10;
    if (id == 0) {
        id = self->unk14;
    }
    void* result = Pathing_GetFormByNumericID(DAT_1458cd038, id);
    if (result != nullptr) {
        uint8_t type = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (type != 0x3F && type != 0x4A) {
            result = nullptr;
        }
    }
    return result;
}
}   // namespace f4m_140776410

// @f4 0x140776440
// PathingCell::GetWorldSpace   pathingcell.cpp:238
namespace f4m_140776450 {
uint64_t Pathing_GetFormByNumericID(uint64_t, uint32_t);

extern uint64_t DAT_1458cd038;

uint64_t PathingCell_GetWorldSpace(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = DAT_1458cd038;
    const uint64_t callResult1 = Pathing_GetFormByNumericID(value2, value1);
    if (!(callResult1 == 0)) {
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
        return (value4 == 0x4a) ? callResult1 : static_cast<uint64_t>(0);
    }
    return callResult1;
}
}   // namespace f4m_140776450

// @f4 0x140776480
// PathingCell::GetInteriorCell   pathingcell.cpp:248
namespace f4m_140776490 {
extern "C" void* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* DAT_1458cd038;

struct FUN_140776490_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void* PathingCell_GetInteriorCell(FUN_140776490_Struct* self)
{
    void* result = nullptr;
    if (self->unk10 == 0) {
        void* obj = Pathing_GetFormByNumericID(DAT_1458cd038, self->unk14);
        if (obj != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1A) == 0x3F) {
            result = obj;
        }
    }
    return result;
}
}   // namespace f4m_140776490

// @f4 0x1407764c0
// PathingCell::GetExteriorCell   pathingcell.cpp:263
namespace f4m_1407764d0 {
struct Form_1407764d0
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

extern void* DAT_1458cd038;

Form_1407764d0* Pathing_GetFormByNumericID(void* manager, uint32_t id);
void*           TESWorldSpace_GetCellFromKey(Form_1407764d0* form, uint32_t index);

struct Object_1407764d0
{
    void* PathingCell_GetExteriorCell() const;

    uint8_t  unk00[0x10];
    uint32_t formID; // 0x10
    uint32_t index;  // 0x14
};

void* Object_1407764d0::PathingCell_GetExteriorCell() const
{
    if (formID)
    {
        Form_1407764d0* form = Pathing_GetFormByNumericID(DAT_1458cd038, formID);
        if (form)
        {
            Form_1407764d0* typed = form->formType == 0x4a ? form : NULL;
            if (typed)
            {
                return TESWorldSpace_GetCellFromKey(typed, index);
            }
        }
    }
    return NULL;
}
}   // namespace f4m_1407764d0

// @f4 0x140776510
// PathingCell::GetCell   pathingcell.cpp:278
namespace f4m_140776520 {
class TESForm
{
public:
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

class TESObjectCELL : public TESForm
{
};

class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* DAT_1458cd038;

template <typename T>
inline T* FormCast(TESForm* apForm, uint8_t acFormType)
{
    if (apForm)
    {
        return (apForm->cFormType == acFormType) ? static_cast<T*>(apForm) : 0;
    }
    return 0;
}

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;
    unsigned int uiCellID;
};

class BSPathingCell
{
public:
    uint8_t pad00[0x10];
};

class PathingCell : public BSPathingCell
{
public:
    PathingCellInfo Info;

    TESObjectCELL* GetCell() const;
};

// src: PC_PDB_2019 0x140776520
TESObjectCELL* PathingCell::GetCell() const
{
    if (Info.uiWorldSpaceID != 0)
    {
        TESWorldSpace* pWorldSpace = FormCast<TESWorldSpace>(DAT_1458cd038->GetFormByNumericID(Info.uiWorldSpaceID), 0x4a);
        return pWorldSpace ? pWorldSpace->GetCellFromKey(Info.uiCellID) : 0;
    }
    return FormCast<TESObjectCELL>(DAT_1458cd038->GetFormByNumericID(Info.uiCellID), 0x3f);
}
}   // namespace f4m_140776520

// @f4 0x140776590
// PathingCell::IsEqual   pathingcell.cpp:68
namespace f4m_1407765a0 {
extern uint32_t icrc;
void BSCRC32_GenerateCRC(uint32_t* typeId, const char* name, uint32_t a, uint32_t b);

struct PathingCellHandle;

class PathingCell {
public:
    virtual void cellSlot0() = 0;
    virtual uint32_t GetType() const = 0;

    int unk08;
    int unk0C;
    int gridX;
    int gridY;

    bool operator==(const PathingCellHandle& other) const;
};

struct PathingCellHandle {
    PathingCell* cell;
};

// src: RTTI (slot 5 of ??_7PathingCell@@6B@); equality of two pathing cells.
bool PathingCell::operator==(const PathingCellHandle& other) const {
    PathingCell* p = other.cell;
    if (p != this) {
        if (p) {
            uint32_t type = icrc;
            if (!type) {
                BSCRC32_GenerateCRC(&icrc, "PathingCell", 0, 0);
                type = icrc;
            }
            if (p->GetType() != type || other.cell->gridX != gridX || other.cell->gridY != gridY)
                return false;
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1407765a0

// @f4 0x1407766d0
// PathingCell::GetBhkWorld   pathingcell.cpp:88
namespace f4m_1407766e0 {
void* PathingCell_GetCell(void);
void TESObjectCELL_GetbhkWorld(void*);

void PathingCell_GetBhkWorld(void)
{
    void* result = PathingCell_GetCell();
    if (result != 0)
    {
        TESObjectCELL_GetbhkWorld(result);
    }
}
}   // namespace f4m_1407766e0

// @f4 0x140776700
// PathingCell::QValid   pathingcell.cpp:100
namespace f4m_140776710 {
// src: reasoned name
struct Object {
    char unknown000[0x10];
    uint32_t first;
    uint32_t second;

    bool PathingCell_QValid() const;
};

// True when either count is non-zero.
bool Object::PathingCell_QValid() const
{
    return first != 0 || second != 0;
}
}   // namespace f4m_140776710

// @f4 0x140776720
// PathingCell::QAttached   pathingcell.cpp:111
namespace f4m_140776730 {
struct Result0;

struct Result0
{
	char pad00[0x44];
	unsigned char u44;
};

Result0* PathingCell_GetCell();

unsigned char PathingCell_QAttached()
{
	Result0* r0 = PathingCell_GetCell();
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u44 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140776730

// @f4 0x140776750
// PathingCell::QLoaded   pathingcell.cpp:122
namespace f4m_140776760 {
// Returns the current object.  src: reasoned name
extern "C" void* PathingCell_GetCell();

// The object being tested.  src: reasoned name
struct Object
{
    char pad000[0x44];
    unsigned char m_uc44;  // 0x44
};

// Reports whether the object's type is one of the accepted kinds.
// src: reasoned name
bool PathingCell_QLoaded()
{
    Object* obj = (Object*)PathingCell_GetCell();
    if (obj != NULL)
    {
        unsigned char type = obj->m_uc44;
        if (type == 4 || (unsigned char)(type - 7) <= 1)
            return true;
    }
    return false;
}
}   // namespace f4m_140776760

// @f4 0x140776780
// PathingCell::IsInSameSpace   pathingcell.cpp:132
namespace f4m_140776790 {
// src: PC_PDB_2019 0x140776790

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern "C" unsigned int icrc;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int QType() const;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const = 0;
    volatile long uiRefCount;
};

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;   // +0x10
    unsigned int uiCellID;         // +0x14
};

class PathingCell : public BSPathingCell
{
public:
    static unsigned int QClassType()
    {
        if (!icrc) {
            BSCRC32::GenerateCRC(icrc, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        return icrc;
    }

    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const;

    PathingCellInfo Info;   // +0x10
};

template <class T>
__forceinline const T* PathingCellCast(const BSTSmartPointer<BSPathingCell>& arspCell)
{
    if (arspCell.get() && arspCell.get()->QType() == T::QClassType()) {
        return static_cast<const T*>(arspCell.get());
    }
    return 0;
}

bool PathingCell::IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const
{
    const PathingCell* pOther = PathingCellCast<PathingCell>(aspOtherCell);
    bool bResult = pOther != 0;
    if (bResult) {
        if (!Info.uiWorldSpaceID) {
            bResult = Info.uiCellID == pOther->Info.uiCellID;
        } else {
            bResult = Info.uiWorldSpaceID == pOther->Info.uiWorldSpaceID;
        }
    }
    return bResult;
}
}   // namespace f4m_140776790

// @f4 0x140776840
// <lambda_c8697ea45a7a00ebdc951024df84091c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140776850 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c8697ea4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140776850

// @f4 0x1407768d0
// <lambda_8f4dbfb695ca641bc20fd0806e43a0e9>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1407768e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8f4dbfb6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407768e0

// @f4 0x1407768f0
// <lambda_8f4dbfb695ca641bc20fd0806e43a0e9>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140776900 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_8f4dbfb6(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140776900

// @f4 0x140776a50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingCell> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:438
namespace f4m_140776a60 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140776a60

// @f4 0x140776bc0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingCell> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1058
namespace f4m_140776bd0 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140776bd0

// @f4 0x140776c70
// AutoRegisterCreator<PathingCell,BSTSmartPointerPathingFactoryManager<BSPathingCell,64> >::AutoRegisterCreator<PathingCell,BSTSmartPointerPathingFactoryManager<BSPathingCell,64> >   bstcreatefactory.h:124
namespace f4m_140776c80 {
class BSPathingCell;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public BSTDerivedCreator<PathingCell, BSPathingCell > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingCell>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >(key)
{
}
}   // namespace f4m_140776c80

// @f4 0x140776cc0
// AutoRegisterFactory<BSTDerivedCreator<PathingCell,BSPathingCell>,BSTSmartPointerPathingFactoryManager<BSPathingCell,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingCell,BSPathingCell>,BSTSmartPoin   bstfactory.h:205
namespace f4m_140776cd0 {
class BSPathingCell;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingCell>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140776cd0

// @f4 0x140777040
// AutoRegisterCreator<PathingCell,BSTSmartPointerPathingFactoryManager<BSPathingCell,64> >::`scalar deleting destructor'
namespace f4m_140777050 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140777050

// @f4 0x140777090
// AutoRegisterFactory<BSTDerivedCreator<PathingCell,BSPathingCell>,BSTSmartPointerPathingFactoryManager<BSPathingCell,64> >::`scalar deleting destructor'
namespace f4m_1407770a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407770a0

// @f4 0x1407770e0
// BSTDerivedCreator<PathingCell,BSPathingCell>::`scalar deleting destructor'
namespace f4m_1407770f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff8d0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff8d0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407770f0

// @f4 0x1407771d0
// BSPathingCell::`scalar deleting destructor'
namespace f4m_1407771e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff7d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingCell_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff7d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407771e0

// @f4 0x140777220
// PathingCell::`scalar deleting destructor'
namespace f4m_140777230 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff7d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* PathingCell_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff7d8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140777230

// @f4 0x1407772a0
// BSTDerivedCreator<PathingCell,BSPathingCell>::Create   bstcreatefactory.h:110
namespace f4m_1407772b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingCell {
public:
    BSPathingCell() : refCount(0) {}
    virtual ~BSPathingCell();
    long refCount;
};

struct PathingCellInfo {
    PathingCellInfo() : cellID(0), worldspaceID(0) {}
    unsigned cellID;
    unsigned worldspaceID;
};

class PathingCell : public BSPathingCell {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    PathingCell() {}
    virtual ~PathingCell();
    PathingCellInfo Info;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1407772b0
BSPathingCell* BSTDerivedCreator<PathingCell, BSPathingCell>::Create() const
{
    return new PathingCell;
}
}   // namespace f4m_1407772b0

// @f4 0x140777340
// PathingStreamMasterFileRead::GetClassType   pathingstreammasterfile.h:50
namespace f4m_140777350 {
extern int DAT_145a060e8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetClassType()
{
    if (DAT_145a060e8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145a060e8, "PathingStreamMasterFileRead", 0, 0);
    }
    return DAT_145a060e8;
}
}   // namespace f4m_140777350

// @f4 0x142a65480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a65490 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a65490

// @f4 0x142a65490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a654a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a654a0

// @f4 0x142a654a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a654b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a654b0

// @f4 0x142a654b0
// `dynamic initializer for 'registerPathingCell''   pathingcell.cpp:26
namespace f4m_142a654c0 {
// src: PC_PDB_2019 0x142a654c0

struct BSTScatterTable_142a654c0 {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager_142a654c0 {
    uint64_t pad;
    BSTScatterTable_142a654c0 table;
};

struct NoOpPreviousValueFunctor_142a654c0 {};

extern "C" {
    extern uint32_t icrc;
    extern void* registerPathingCell_f;
    extern const void* DAT_142cff910[];
    extern const void* DAT_142cff930[];
    extern const void* destroy_registerPathingCell;
    int atexit_f(const void* func);
    void BSCRC32_GenerateCRC(uint32_t* outId, const char* name, int a, int b);
    BSTFactoryManager_142a654c0& BSTSingletonImplicit_QInstance();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt(BSTScatterTable_142a654c0* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_142a654c0& functor);
    void BSTScatterTableBase_Rehash(BSTScatterTable_142a654c0* tbl);
}

static inline void InsertEntry_142a654c0(BSTScatterTable_142a654c0* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a654c0 functor;
    if (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash(table);
        } while (!BSTScatterTableKernel_SetAt(table, table->entries, hh, key, value, functor));
    }
}

int init_registerPathingCell() {
    {
        if (icrc == 0) {
            BSCRC32_GenerateCRC(&icrc, "PathingCell", 0, 0);
        }
        uint32_t key = icrc;
        registerPathingCell_f = const_cast<void*>(static_cast<const void*>(DAT_142cff910));
        void* creator = &registerPathingCell_f;
        BSTFactoryManager_142a654c0& mgr = BSTSingletonImplicit_QInstance();
        InsertEntry_142a654c0(&mgr.table, key, creator);
        registerPathingCell_f = const_cast<void*>(static_cast<const void*>(DAT_142cff930));
    }
    return atexit_f(&destroy_registerPathingCell);
}
}   // namespace f4m_142a654c0

// @f4 0x142bbe010
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbe020 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbe020

// @f4 0x142bbe020
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbe030 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbe030

// @f4 0x142bbe030
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbe040 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbe040

// @f4 0x142bbe050
// `dynamic atexit destructor for 'registerPathingCell''
namespace f4m_142bbe060 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cff8d0;
extern void* registerPathingCell_f;

void destroy_registerPathingCell_2()
{
    registerPathingCell_f = &DAT_142cff8d0;
}
}   // namespace f4m_142bbe060
