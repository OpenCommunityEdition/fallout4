#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x140372690
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1403726a0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1403726a0

// @f4 0x1403726b0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1403726c0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1403726c0

// @f4 0x1403726f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140372700 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140372700

// @f4 0x140372700
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140372710 {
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
}   // namespace f4m_140372710

// @f4 0x140372750
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140372760 {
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
}   // namespace f4m_140372760

// @f4 0x1403727c0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1403727d0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1403727d0

// @f4 0x140372820
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140372830 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140372830

// @f4 0x140372940
// BGSEncounterZone::BGSEncounterZone   bgsencounterzone.cpp:55
namespace f4m_140372950 {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned __int64 u30;
	volatile unsigned __int64 u38;
	volatile unsigned __int64 u40;
};
void TESForm_ctor(Object* apThis);
extern void* DAT_142c82968[];

Object* BGSEncounterZone_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->u1a = 0x6a;
	apThis->pVtable = DAT_142c82968;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_140372950

// @f4 0x1403729b0
// BGSEncounterZone::InitializeData   bgsencounterzone.cpp:72
namespace f4m_1403729c0 {
// Gives a new encounter zone its default data: its zone data and its game data zeroed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESForm;
class BGSLocation;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
    int8_t ownerRank;
    int8_t minLevel;
    uint8_t flags;
    int8_t maxLevel;
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone
{
public:
    virtual ~BGSEncounterZone();
    void BGSEncounterZone_InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x18];
    ENCOUNTER_ZONE_DATA data;
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::BGSEncounterZone_InitializeData()
{
    memset(&data, 0, sizeof(data));
    memset(&gameData, 0, sizeof(gameData));
}
}   // namespace f4m_1403729c0

// @f4 0x1403729d0
// BGSEncounterZone::Load   bgsencounterzone.cpp:83
namespace f4m_1403729e0 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned long long map00,map08,map10,map18,map20,map28;
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};


extern __declspec(thread) int etMemContextS;
struct AllocationContext{int previous;void Enter(int n){previous=etMemContextS;etMemContextS=n;}void Leave(){etMemContextS=previous;}};
struct ScratchChunk{void* data;};void MemoryManager_AutoScrapBuffer_ctor(ScratchChunk*,uint64_t,uint64_t);void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
struct ZoneData{void* owner;void* location;unsigned char rank,minimum,flags,maximum;};
struct Zone{void** dispatch;unsigned long long unk08,unk10,unk18;ZoneData data;bool BGSEncounterZone_Load(PluginFile*);};
unsigned char TESFile_GetTESForm(PluginFile*);void TESForm_LoadForm(Zone*,PluginFile*);void TESForm_SetInitialized(Zone*,bool);int TESFile_GetTESChunk(PluginFile*);bool TESFile_NextChunk(PluginFile*);bool TESFile_GetChunkData(PluginFile*,void*,unsigned);void TESForm_LoadVMData(Zone*,PluginFile*);void TESForm_LoadSoundTagComponent(Zone*,PluginFile*);void TESFile_GetChunkDataStructStream(PluginFile*,ZoneData*);void Template_Items_Load(void*,PluginFile*);
// src: PC_PDB_2019 0x1403729e0
bool Zone::BGSEncounterZone_Load(PluginFile* file){
 if(TESFile_GetTESForm(file)!=0x6a)return false;TESForm_LoadForm(this,file);TESForm_SetInitialized(this,false);int chunk=TESFile_GetTESChunk(file);
 typedef void(*Read)(Zone*,PluginFile*);typedef void(*Name)(Zone*,const char*);typedef void*(*Template)(Zone*);
 while(chunk){switch(chunk){
 case 0x44414d56:TESForm_LoadVMData(this,file);break;
 case 0x444e424f:reinterpret_cast<Read>(dispatch[43])(this,file);break;
 case 0x44494445:{AllocationContext context;context.Enter(98);ScratchChunk text;MemoryManager_AutoScrapBuffer_ctor(&text,file->chunkSize,8);char* name=(char*)text.data;TESFile_GetChunkData(file,name,file->chunkSize);reinterpret_cast<Name>(dispatch[59])(this,name);MemoryManager_AutoScrapBuffer_dtor(&text);context.Leave();break;}
 case 0x41544144:TESFile_GetChunkDataStructStream(file,&data);if(file->formVersion<39)data.maximum=0;break;
 case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void* t=reinterpret_cast<Template>(dispatch[68])(this);if(t)Template_Items_Load(t,file);break;}
 case 0x50435453:TESForm_LoadSoundTagComponent(this,file);break;
 case 0x4e525450:reinterpret_cast<Read>(dispatch[45])(this,file);break;
 }if(!TESFile_NextChunk(file))break;chunk=TESFile_GetTESChunk(file);}return true;
}
}   // namespace f4m_1403729e0

// @f4 0x140372bc0
// BGSEncounterZone::InitItemImpl   bgsencounterzone.cpp:120
namespace f4m_140372bd0 {
// Finishes initializing an encounter zone the first time: unless form flag bit 3 is already set, turns the form
// IDs stored in its owner and location slots into the forms they name, points the location back at this zone, then
// calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    TESFile* GetFile(int index);                                    // name from the shared symbol map
    static void AddCompileIndex(unsigned int& formID, TESFile* file);   // name from the shared symbol map
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
    void TESForm_SetInitialized(bool value);

    unsigned char unknown008[0x8];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};

class BGSEncounterZone;

// src: RTTI (BGSLocation); zone after CommonLibF4 TESForms.h.
class BGSLocation : public TESForm
{
public:
    unsigned char unknown020[0x48];
    BGSEncounterZone* zone;
};

// src: CommonLibF4 TESForms.h
struct ENCOUNTER_ZONE_DATA
{
    TESForm* zoneOwner;
    BGSLocation* location;
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    void BGSEncounterZone_InitItemImpl();

    ENCOUNTER_ZONE_DATA data;
};

void BGSEncounterZone::BGSEncounterZone_InitItemImpl()
{
    if (!TestFlag(3))
    {
        uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.zoneOwner));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            data.zoneOwner = TESForm::TESForm_GetFormByNumericID(formID);
        }
        formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(data.location));
        if (formID)
        {
            TESForm::AddCompileIndex(formID, GetFile(-1));
            data.location = dynamic_cast<BGSLocation*>(TESForm::TESForm_GetFormByNumericID(formID));
        }
        if (data.location)
            data.location->zone = this;
        TESForm_SetInitialized(true);
    }
}
}   // namespace f4m_140372bd0

// @f4 0x140372c80
// BGSEncounterZone::SetDetachTime   bgsencounterzone.cpp:160
namespace f4m_140372c90 {
class Object;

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
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x30];
	unsigned int u38;
};



void BGSEncounterZone_SetDetachTime(Object* apThis, unsigned int auiArg1)
{
	apThis->u38 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_140372c90

// @f4 0x140372ca0
// BGSEncounterZone::SetAttachTime   bgsencounterzone.cpp:165
namespace f4m_140372cb0 {
struct DisplayState;

struct DisplayStateVTable
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    void (*refresh)(DisplayState* display, uint32_t changes);
};

struct DisplaySource
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    uint64_t unidentified68;
    uint64_t unidentified70;
    uint64_t unidentified78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t unidentified98;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    uint64_t unidentifiedb8;
    uint64_t unidentifiedc0;
    uint64_t unidentifiedc8;
    uint64_t unidentifiedd0;
    uint64_t unidentifiedd8;
    uint64_t unidentifiede0;
    uint64_t unidentifiede8;
    uint64_t unidentifiedf0;
    uint64_t unidentifiedf8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    uint64_t unidentified110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    uint64_t unidentified128;
    uint32_t unidentified130;
    uint8_t mode;
};

struct DisplayState
{
    DisplayStateVTable* vtable;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    DisplaySource* source;
    uint64_t unidentified30;
    uint32_t previousValue;
    uint32_t requestedValue;
    uint32_t acceptedValue;
};


bool TESObjectCELL_CheckShouldReset(uint32_t requested, uint32_t previous, uint32_t mode);

void BGSEncounterZone_SetAttachTime(DisplayState* display, uint32_t value)
{
    DisplaySource* source = display->source;
    display->requestedValue = value;
    if (TESObjectCELL_CheckShouldReset(value, display->previousValue, source ? source->mode : 0))
    {
        display->acceptedValue = value;
    }
    return display->vtable->refresh(display, 0x80000000u);
}
}   // namespace f4m_140372cb0

// @f4 0x140372d00
// BGSEncounterZone::ShouldCellRecalc   bgsencounterzone.cpp:177
namespace f4m_140372d10 {
uint64_t TESObjectCELL_GetDetachTime(uint64_t);

bool BGSEncounterZone_ShouldCellRecalc(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    if (!(value1 != 0)) {
        return static_cast<bool>(0);
    }
    const uint64_t callResult1 = TESObjectCELL_GetDetachTime(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x40);
    return static_cast<uint32_t>(callResult1) < value3;
}
}   // namespace f4m_140372d10

// @f4 0x140372d40
// BGSEncounterZone::SetZoneLevel   bgsencounterzone.cpp:196
namespace f4m_140372d50 {
class Object;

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
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x3c];
	unsigned short u44;
};



void BGSEncounterZone_SetZoneLevel(Object* apThis, unsigned short auiArg1)
{
	apThis->u44 = (unsigned short)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace f4m_140372d50

// @f4 0x140372d60
// BGSEncounterZone::GetCalcedZoneLevel   bgsencounterzone.cpp:205
namespace f4m_140372d70 {
class Actor {
public:
    uint16_t GetLevel() const;
};

extern Actor* pPlayer;
extern float DAT_1436e89c0;

class TESForm {
public:
    virtual ~TESForm();
private:
    void* sourceFiles;
    uint32_t formFlags, formID;
    uint16_t changeFlags;
    uint8_t formType, pad1B;
};

struct ENCOUNTER_ZONE_DATA {
    TESForm* owner;
    TESForm* location;
    int8_t rank;
    uint8_t minLevel;
    int8_t flags;
    uint8_t maxLevel;

    bool MatchesPlayerBelowMinimum() const { return (flags & 2) != 0; }
};

struct ENCOUNTER_ZONE_GAME_DATA {
    uint32_t detachTime, attachTime, resetTime;
    uint16_t level;
};

class BGSEncounterZone : public TESForm {
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
public:
    uint16_t GetCalcedZoneLevel();
};

// src: PC_PDB_2019 0x140372d70
uint16_t BGSEncounterZone::GetCalcedZoneLevel() {
    uint16_t level = pPlayer->GetLevel();
    const uint16_t minimum = Data.minLevel;
    if (level < minimum) {
        if (!Data.MatchesPlayerBelowMinimum())
            level = minimum;
    } else {
        level = static_cast<uint16_t>(minimum + (level - minimum) * DAT_1436e89c0);
    }
    if (Data.maxLevel) {
        const uint16_t maximum = Data.maxLevel;
        level = maximum < level ? maximum : level;
    }
    return level;
}
}   // namespace f4m_140372d70

// @f4 0x140372de0
// BGSEncounterZone::DetermineLevel   bgsencounterzone.cpp:226
namespace f4m_140372df0 {
extern "C" uint16_t BGSEncounterZone_GetCalcedZoneLevel(void* self);

extern "C" void BGSEncounterZone_DetermineLevel(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint16_t*>(p + 0x44) == 0) {
        uint16_t value = BGSEncounterZone_GetCalcedZoneLevel(self);
        *reinterpret_cast<uint16_t*>(p + 0x44) = value;
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*Func)(void*, uint32_t);
        Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
        func(self, 0x80000000U);
    }
}
}   // namespace f4m_140372df0

// @f4 0x140372e20
// BGSEncounterZone::ShouldReset   bgsencounterzone.cpp:233
namespace f4m_140372e30 {
struct OwnerData
{
    uint8_t unk000[0x134];
    uint8_t unk134;
};

struct TrackedEntry
{
    uint8_t unk00[0x28];
    OwnerData* owner;
    uint8_t unk30[2];
    uint8_t flags;
    uint8_t unk33[5];
    uint32_t unk38;
    uint8_t unk3C[8];
    uint16_t unk44;
};

struct EntryContext;

extern TrackedEntry* BGSEncounterZone_pNoZone;
extern EntryContext* DAT_1458d0ac0;

uint32_t Calendar_GetHoursPassed(EntryContext* context);
bool TESObjectCELL_CheckShouldReset(uint32_t key, uint32_t value, uint8_t ownerValue);

bool BGSEncounterZone_ShouldReset(TrackedEntry* entry)
{
    if (entry != BGSEncounterZone_pNoZone)
    {
        if (entry->flags & 1)
            return false;
        if (entry->unk44 != 0)
        {
            uint32_t ownerValue = entry->owner ? entry->owner->unk134 : 0;
            uint32_t value = entry->unk38;
            return TESObjectCELL_CheckShouldReset(Calendar_GetHoursPassed(DAT_1458d0ac0), value, static_cast<uint8_t>(ownerValue));
        }
    }
    return true;
}
}   // namespace f4m_140372e30

// @f4 0x140372ec0
// BGSEncounterZone::SaveGame   bgsencounterzone.cpp:282
namespace f4m_140372ed0 {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    uint8_t* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;

    void SaveDataEndian(const void* apData, uint32_t auiBytes, uint32_t auiCount, uint32_t auiOffset);

    template <typename T>
    void SaveData(T aValue)
    {
        uint32_t uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiSize)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiBytes)
    {
        if (auiBytes == 1)
            SaveData(*reinterpret_cast<const uint8_t*>(apData));
        else
            SaveDataEndian(apData, auiBytes, 1, 0);
    }

protected:
    void ExpandBuffer(uint32_t auiMinSize);
};

class TESForm;

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t unk18[3];
    uint8_t changeFlagsBytes[4];
    uint8_t unk1F[9];
    TESForm* pForm;

    uint32_t GetChangeFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(changeFlagsBytes);
    }

    bool HasFlagBit1() const { return ((GetChangeFlags() >> 1) & 1) != 0; }
};

class TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t unk08[0x18];
};

struct ENCOUNTER_ZONE_DATA
{
    uint8_t unk00[0x12];
    uint8_t cFlags;
    uint8_t unk13[5];
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t uiDetachTime;
    uint32_t uiAttachTime;
    uint32_t uiResetTime;
    uint16_t usZoneLevel;
    uint16_t usPad0E;
};

class BGSEncounterZone : public TESForm
{
public:
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140372ed0
void BGSEncounterZone::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm::SaveGame(apSaveGameBuffer);

    uint8_t ctempFlags;
    if (apSaveGameBuffer->HasFlagBit1())
    {
        ctempFlags = Data.cFlags & 1;
        apSaveGameBuffer->SaveData(&ctempFlags, sizeof(ctempFlags));
    }

    if (apSaveGameBuffer->GetChangeFlags() & 0x80000000)
    {
        apSaveGameBuffer->SaveDataEndian(&GameData, sizeof(GameData), 1, 0);
    }
}
}   // namespace f4m_140372ed0

// @f4 0x140372f60
// BGSEncounterZone::LoadGame   bgsencounterzone.cpp:298
namespace f4m_140372f70 {
// Loads an encounter zone from a save game: the form's own data; then, when changed, the zone flags (read and
// dropped) and the zone's game data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change flags after CommonLibF4 TESForms.h (CHANGE_TYPE), the
// game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);   // reads data from the save game

    bool IsChangeBitSet(uint32_t bit) const { return ((changeFlags >> bit) & 1) != 0; }

    unsigned char unknown000[0x40];
    uint32_t changeFlags;   // the form's change flags in this save
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_LoadGame(BGSLoadFormBuffer* buffer);   // TESForm::LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneFlags = 1u << 1,
        kEncounterZoneGameData = 1u << 31
    };

    void BGSEncounterZone_LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame (src: CommonLibF4 TESForms.h, slot 0x12)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::BGSEncounterZone_LoadGame(BGSLoadFormBuffer* buffer)
{
    TESForm::TESForm_LoadGame(buffer);
    if (buffer->IsChangeBitSet(1))   // kEncounterZoneFlags
    {
        uint8_t zoneFlags = 0;
        buffer->BGSLoadGameBuffer_LoadDataEndian(&zoneFlags, sizeof(zoneFlags), 1);
    }
    if (buffer->changeFlags & kEncounterZoneGameData)
        buffer->BGSLoadGameBuffer_LoadDataEndian(&gameData, sizeof(gameData), 1);
}
}   // namespace f4m_140372f70

// @f4 0x140372fd0
// BGSEncounterZone::Revert   bgsencounterzone.cpp:316
namespace f4m_140372fe0 {
// Reverts the form: the base form's revert; when the game-data change is among the changes reverted, the game
// data goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the change type and the game data after CommonLibF4 TESForms.h.
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x44];
    uint32_t revertedChangeFlags;   // the change flags this revert undoes
};

struct ENCOUNTER_ZONE_GAME_DATA
{
    uint32_t detachTime;
    uint32_t attachTime;
    uint32_t resetTime;
    uint16_t zoneLevel;
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_Revert(BGSLoadFormBuffer* buffer);   // TESForm::Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSEncounterZone)
class BGSEncounterZone : public TESForm
{
public:
    enum
    {
        kEncounterZoneGameData = 1u << 31   // CHANGE_TYPE
    };

    void BGSEncounterZone_Revert(BGSLoadFormBuffer* buffer);   // Revert (src: CommonLibF4 TESForms.h, slot 0x15)

    unsigned char unknown020[0x18];
    ENCOUNTER_ZONE_GAME_DATA gameData;
};

void BGSEncounterZone::BGSEncounterZone_Revert(BGSLoadFormBuffer* buffer)
{
    TESForm::TESForm_Revert(buffer);
    if (buffer->revertedChangeFlags & kEncounterZoneGameData)
        memset(&gameData, 0, sizeof(gameData));
}
}   // namespace f4m_140372fe0

// @f4 0x140373120
// <lambda_3daa95ec3463e27b88465ec947ba9ac8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140373130 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3daa95ec_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140373130

// @f4 0x1403731a0
// <lambda_7a72c3aa8b6945749fb151f0f1f4ff0f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403731b0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7a72c3aa_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403731b0

// @f4 0x140373270
// <lambda_1ba518138b83821d15a5d32d9c2c6853>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140373280 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1ba51813_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140373280

// @f4 0x140373290
// <lambda_1ba518138b83821d15a5d32d9c2c6853>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403732a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1ba51813(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403732a0

// @f4 0x1403732e0
// <lambda_a3d59ce8f500dad8712050e528ffca8d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403732f0 {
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

bool lambda_a3d59ce8_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1403732f0

// @f4 0x140373330
// <lambda_a3d59ce8f500dad8712050e528ffca8d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140373340 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3d59ce8(ManagedObject* const& object)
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
}   // namespace f4m_140373340

// @f4 0x140373510
// TESForm::InitItemTT<BGSLocation,TESForm::DefaultFormIDResolver<BGSLocation> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")
namespace f4m_140373520 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLocation_DEFINED
#define F4_FORM_REFERENCE_BGSLocation_DEFINED
class BGSLocation : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSLocation>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSLocation*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140373520
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLocation_DEFINED")

// @f4 0x140373590
// ConcreteFormFactory<BGSEncounterZone,106>::ConcreteFormFactory<BGSEncounterZone,106>   tesform.h:206
namespace f4m_1403735a0 {
class TESForm;
class BGSEncounterZone;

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
ConcreteFormFactory<BGSEncounterZone, 106>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(106, this);
}
}   // namespace f4m_1403735a0

// @f4 0x140373670
// TESForm::DefaultFormIDResolver<BGSLocation>::operator()   tesform.h:1147
namespace f4m_140373680 {
// src: RTTI
class BGSLocation : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLocation.
BGSLocation* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSLocation*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140373680

// @f4 0x1403736a0
// ConcreteFormFactory<BGSEncounterZone,106>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403736b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSEncounterZone;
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

ConcreteFormFactory<BGSEncounterZone, 106>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403736b0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373710
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140373720 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSEncounterZone;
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

ConcreteFormFactory<BGSEncounterZone, 106>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSEncounterZone, 106>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSEncounterZone, 106>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140373720
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140373780
// BGSEncounterZone::`scalar deleting destructor'
namespace f4m_140373790 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSEncounterZone, vtable slot 0 is its scalar deleting destructor)
class BGSEncounterZone
{
public:
	virtual ~BGSEncounterZone() { TESForm_dtor(this); }

	void* BGSEncounterZone_scalar_deleting_destructor(unsigned int flags);
};

void* BGSEncounterZone::BGSEncounterZone_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSEncounterZone::~BGSEncounterZone();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140373790

// @f4 0x1403737f0
// ConcreteFormFactory<BGSEncounterZone,106>::Create   tesform.h:210
namespace f4m_140373800 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
class TESForm;
extern void TESForm_ctor(TESForm*) throw();
class TESFileArray;
struct TESFileContainer { const TESFileArray* array; };
class __declspec(novtable) TESForm {
public:
    virtual ~TESForm() throw();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    TESForm() { TESForm_ctor(this); }
};

class BGSLocation;
struct ENCOUNTER_ZONE_DATA {
    TESForm* zoneOwner;
    BGSLocation* location;
    signed char ownerRank, minLevel;
    unsigned char flags;
    signed char maxLevel;
    ENCOUNTER_ZONE_DATA() : zoneOwner(0), location(0), ownerRank(0), minLevel(0), flags(0), maxLevel(0) {}
};
struct ENCOUNTER_ZONE_GAME_DATA {
    unsigned detachTime, attachTime, resetTime;
    unsigned short zoneLevel;
};
class BGSEncounterZone : public TESForm {
public:
    virtual ~BGSEncounterZone() throw();
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
    BGSEncounterZone() {
        cFormType = 106;
        memset(&Data, 0, sizeof(Data));
        memset(&GameData, 0, sizeof(GameData));
    }
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};
template<>
// src: PC_PDB_2019 0x140373800
TESForm* ConcreteFormFactory<BGSEncounterZone, 106>::Create() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(BGSEncounterZone), 0, false);
    return new (storage) BGSEncounterZone;
}
}   // namespace f4m_140373800

// @f4 0x140373890
// ConcreteFormFactory<BGSEncounterZone,106>::GetFormID   tesform.h:219
namespace f4m_1403738a0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSEncounterZoneFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x6a);
}
}   // namespace f4m_1403738a0

// @f4 0x1403738a0
// ConcreteFormFactory<BGSEncounterZone,106>::GetFormName   tesform.h:215
namespace f4m_1403738b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403738b0

// @f4 0x1403738b0
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::GetObjectCategory   tesform.h:235
namespace f4m_1403738c0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSEncounterZone factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSEncounterZoneFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403738c0

// @f4 0x1403738c0
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::GetObjectName   tesform.h:233
namespace f4m_1403738d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403738d0

// @f4 0x1403738d0
// ConcreteObjectFormFactory<BGSEncounterZone,106,61,7>::GetObjectType   tesform.h:234
namespace f4m_1403738e0 {
class EncounterZoneFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for BGSEncounterZone.
unsigned int EncounterZoneFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 61;
}
}   // namespace f4m_1403738e0

// @f4 0x1403738e0
// BGSEncounterZone::QDetachTime   bgsencounterzone.h:121
namespace f4m_1403738f0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1403738f0 {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BGSEncounterZone_QDetachTime(Owner_1403738f0* p) { return p->value; }
}   // namespace f4m_1403738f0

// @f4 0x1403738f0
// BGSLocation::QLocationCleared   bgslocation.h:282
namespace f4m_140373900 {
// movzx eax, byte ptr [rcx + 0x134]. // src: reasoned name

unsigned char BGSLocation_QLocationCleared(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x134);
}
}   // namespace f4m_140373900

// @f4 0x140373900
// BGSEncounterZone::QMatchPCBelowMin   bgsencounterzone.h:115
namespace f4m_140373910 {
struct Record_140373910
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    unsigned short field30;
    signed char flags;
};

// src: reasoned - extracts the second bit of the signed flag byte.
unsigned char GetSecondFlagBit(const Record_140373910* record)
{
    unsigned char bits = static_cast<unsigned char>(static_cast<unsigned int>(record->flags) >> 1);
    return static_cast<unsigned char>(bits & 1ULL);
}
}   // namespace f4m_140373910

// @f4 0x140373910
// BGSEncounterZone::QMaxLevel   bgsencounterzone.h:109
namespace f4m_140373920 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t unk32;
    uint8_t unk33;
};

unsigned int BGSEncounterZone_QMaxLevel(UnkObject* self) {
    return self->unk33;
}
}   // namespace f4m_140373920

// @f4 0x140373920
// BGSEncounterZone::QMinLevel   bgsencounterzone.h:107
namespace f4m_140373930 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

unsigned int BGSEncounterZone_QMinLevel(UnkObject* self) {
    return self->unk31;
}
}   // namespace f4m_140373930

// @f4 0x140373930
// BGSEncounterZone::QNeverReset   bgsencounterzone.h:113
namespace f4m_140373940 {
struct Record_140373940
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    bool flag : 1;
};
bool BGSEncounterZone_QNeverReset(const Record_140373940* record)
{
    return record->flag;
}
}   // namespace f4m_140373940

// @f4 0x140373940
// BGSLocation::SetEncounterZone   bgslocation.h:278
namespace f4m_140373950 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void BGSLocation_SetEncounterZone(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace f4m_140373950

// @f4 0x1429ca8a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429ca8b0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429ca8b0

// @f4 0x1429ca8d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429ca8e0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429ca8e0

// @f4 0x1429ca8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429ca8f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429ca8f0

// @f4 0x1429ca8f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429ca900 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429ca900

// @f4 0x1429ca900
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429ca910 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429ca910

// @f4 0x1429ca910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429ca920 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429ca920

// @f4 0x1429ca920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429ca930 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429ca930

// @f4 0x1429ca930
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429ca940 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429ca940

// @f4 0x1429ca950
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429ca960 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429ca960

// @f4 0x1429ca970
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429ca980 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429ca980

// @f4 0x1429ca980
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429ca990 {
extern float DAT_142c48d60;
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Splits the stored amount by the divisor constant.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = DAT_142c48d60 / fHk2BSScaleSC;
}
}   // namespace f4m_1429ca990

// @f4 0x1429caa10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429caa20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429caa20

// @f4 0x1429caa30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429caa40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429caa40

// @f4 0x1429caa50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429caa60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429caa60

// @f4 0x1429caa70
// `anonymous namespace'::`dynamic initializer for 'sEncounterZoneFactory''   bgsencounterzone.cpp:30
namespace f4m_1429caa80 {
extern void* sEncounterZoneFactory_f;
extern void* DAT_142c82c18[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sEncounterZoneFactory();
int atexit_f(void (*apFunc)());

void init_sEncounterZoneFactory()
{
	IFormFactory_RegisterFormFactory(0x6a, &sEncounterZoneFactory_f);
	sEncounterZoneFactory_f = DAT_142c82c18;
	atexit_f(destroy_sEncounterZoneFactory);
}
}   // namespace f4m_1429caa80

// @f4 0x1429caaa0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429caab0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1459d64b4;
extern "C" float DAT_1459d64b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1459d64b4 = v;
    DAT_1459d64b8 = v;
}
}   // namespace f4m_1429caab0

// @f4 0x1429caad0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429caae0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1459d64a4;
extern "C" float DAT_1459d64a8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1459d64a4 = v;
    DAT_1459d64a8 = v;
}
}   // namespace f4m_1429caae0

// @f4 0x142b67ed0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b67ee0 {
// destroy_HandleEntries: exit-time teardown of the global handle table. Walks the 0x200000 entries from
// last to first and drops each entry's reference.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

struct HandleEntry
{
    ~HandleEntry()
    {
        HandleRefCounted* counted = object;
        if (counted && (_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }

    HandleRefCounted* object;
    unsigned __int64 unk08;
};

extern HandleEntry DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int remaining = 0x1fffff;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace f4m_142b67ee0

// @f4 0x142b67f30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b67f40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b67f40

// @f4 0x142b67f40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b67f50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b67f50

// @f4 0x142b67f50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b67f60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b67f60

// @f4 0x142b67f60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b67f70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b67f70

// @f4 0x142b67f70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b67f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b67f80
