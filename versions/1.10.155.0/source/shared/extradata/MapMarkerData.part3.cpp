#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1400de7f0
// MapMarkerData::MapMarkerData   mapmarkerdata.cpp:122
namespace f4m_1400de7f0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned int u10;
};
extern void* DAT_142c4c1b8[];
void BGSLocalizedString_ctor(void* apThis);

Object* MapMarkerData_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142c4c1b8;
	BGSLocalizedString_ctor(&apThis->k8);
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1400de7f0

// @f4 0x1400de830
// MapMarkerData::~MapMarkerData   mapmarkerdata.cpp:130
namespace f4m_1400de830 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* DAT_142c4bf38[];

void MapMarkerData_dtor(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_1400de830

// @f4 0x1400de860
// MapMarkerData::Load   mapmarkerdata.cpp:148
namespace f4m_1400de860 {
struct RecordReader;

struct MarkerData
{
    void* vtable;
    void* name;
    uint8_t flags;
    uint8_t savedFlags;
    uint16_t markerType;
};

inline uint32_t RecordTag(char first, char second, char third, char fourth)
{
    return uint32_t(first) | (uint32_t(second) << 8) |
           (uint32_t(third) << 16) | (uint32_t(fourth) << 24);
}

uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_NextChunk(RecordReader* reader);
bool TESFile_GetChunkData(RecordReader* reader, void* output, uint32_t size);
void TESFullName_LoadFullNameChunk(MarkerData* marker, RecordReader* reader);

bool MapMarkerData_Load(MarkerData* marker, RecordReader* reader)
{
    if (!reader || TESFile_GetTESChunk(reader) != RecordTag('X', 'M', 'R', 'K') || !TESFile_NextChunk(reader))
        return false;

    if (TESFile_GetTESChunk(reader) == RecordTag('F', 'N', 'A', 'M'))
    {
        TESFile_GetChunkData(reader, &marker->flags, sizeof(marker->flags));
        marker->savedFlags = marker->flags;
        if (!TESFile_NextChunk(reader))
            return false;
    }

    if (TESFile_GetTESChunk(reader) != RecordTag('F', 'U', 'L', 'L'))
        return false;
    TESFullName_LoadFullNameChunk(marker, reader);
    if (!TESFile_NextChunk(reader) || TESFile_GetTESChunk(reader) != RecordTag('T', 'N', 'A', 'M'))
        return false;
    TESFile_GetChunkData(reader, &marker->markerType, sizeof(marker->markerType));
    return true;
}
}   // namespace f4m_1400de860

// @f4 0x1400de950
// MapMarkerData::Copy   mapmarkerdata.cpp:199
namespace f4m_1400de950 {
class Object;
struct Arg1;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};



void MapMarkerData_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->V6();
	apThis->u10 = (unsigned char)apArg1->u10;
	unsigned short v0 = apArg1->u12;
	apThis->u12 = (unsigned short)v0;
}
}   // namespace f4m_1400de950

// @f4 0x1400de990
// MapMarkerData::Compare   mapmarkerdata.cpp:210
namespace f4m_1400de990 {
bool TESFullName_CompareComponent(void*, void*);

bool MapMarkerData_Compare(void* apArg1, void* apArg2)
{
    bool result = TESFullName_CompareComponent(apArg1, apArg2);
    if (result)
    {
        return true;
    }

    uint8_t flag1 = *(uint8_t*)((uint8_t*)apArg1 + 0x10);
    uint8_t flag2 = *(uint8_t*)((uint8_t*)apArg2 + 0x10);
    if (flag1 != flag2)
    {
        return true;
    }

    uint16_t type1 = *(uint16_t*)((uint8_t*)apArg1 + 0x12);
    uint16_t type2 = *(uint16_t*)((uint8_t*)apArg2 + 0x12);
    if (type1 != type2)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1400de990

// @f4 0x1400de9e0
// MapMarkerData::GetLocationName   mapmarkerdata.cpp:226
namespace f4m_1400de9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void MapMarkerData_GetLocationName(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_1400de9e0

// @f4 0x1400dea40
// MapMarkerData::GetVisible   mapmarkerdata.cpp:240
namespace f4m_1400dea40 {
struct Self1400dea40 {
    void* f000; void* f008;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x10
bool MapMarkerData_GetVisible(Self1400dea40* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace f4m_1400dea40

// @f4 0x1400dea50
// MapMarkerData::SetVisible   mapmarkerdata.cpp:250
namespace f4m_1400dea50 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetVisible(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x1.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetVisible(bool set)
{
    if (set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace f4m_1400dea50

// @f4 0x1400dea70
// MapMarkerData::GetTravelLoc   mapmarkerdata.cpp:260
namespace f4m_1400dea70 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool MapMarkerData_GetTravelLoc(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400dea70

// @f4 0x1400dea80
// MapMarkerData::SetTravelLoc   mapmarkerdata.cpp:270
namespace f4m_1400dea80 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetTravelLoc(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x2.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetTravelLoc(bool set)
{
    if (set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace f4m_1400dea80

// @f4 0x1400deaa0
// MapMarkerData::GetHidden   mapmarkerdata.cpp:280
namespace f4m_1400deaa0 {
struct Flags
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool MapMarkerData_GetHidden(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_1400deaa0

// @f4 0x1400deab0
// MapMarkerData::SetHidden   mapmarkerdata.cpp:290
namespace f4m_1400deab0 {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetHidden(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x4.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetHidden(bool set)
{
    if (set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_1400deab0

// @f4 0x1400dead0
// MapMarkerData::GetMarkerType   mapmarkerdata.cpp:300
namespace f4m_1400dead0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int MapMarkerData_GetMarkerType(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1400dead0

// @f4 0x1400deae0
// MapMarkerData::SetMarkerType   mapmarkerdata.cpp:307
namespace f4m_1400deae0 {
struct Record_1400deae0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned short unk10;
    unsigned short value;
};

void MapMarkerData_SetMarkerType(Record_1400deae0* record, unsigned char value)
{
    record->value = value;
}
}   // namespace f4m_1400deae0

// @f4 0x1400deaf0
// <lambda_566d21368514db953fbe4de03458c704>::<lambda_566d21368514db953fbe4de03458c704>   bsqueuedresourcecollection.h:216
namespace f4m_1400deaf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_566d2136_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1400deaf0

// @f4 0x1400deb00
// <lambda_566d21368514db953fbe4de03458c704>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400deb00 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_566d2136_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400deb00

// @f4 0x1400deb80
// <lambda_ff77bec2958d9e79d3693d6fd2211422>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400deb80 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ff77bec2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400deb80

// @f4 0x1400dec10
// <lambda_2f484340a3b2e20c846f4165225c130c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400dec10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2f484340_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1400dec10

// @f4 0x1400dec60
// <lambda_2f484340a3b2e20c846f4165225c130c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400dec60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2f484340(ManagedObject* const& object)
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
}   // namespace f4m_1400dec60

// @f4 0x1400dece0
// <lambda_1ccec8d08d831974c7ab37f640440b7a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400dece0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1ccec8d0_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1400dece0

// @f4 0x1400ded00
// <lambda_1ccec8d08d831974c7ab37f640440b7a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400ded00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1ccec8d0(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1400ded00

// @f4 0x1429a76d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a76e0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a76e0

// @f4 0x1429a76e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a76f0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a76f0

// @f4 0x1429a76f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a7700 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a7700

// @f4 0x142b55180
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b55190 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b55190

// @f4 0x142b55190
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b551a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b551a0
