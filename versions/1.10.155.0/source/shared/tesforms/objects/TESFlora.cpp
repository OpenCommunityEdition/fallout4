#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1403134e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1403134f0 {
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
}   // namespace f4m_1403134f0

// @f4 0x140313500
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140313510 {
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
}   // namespace f4m_140313510

// @f4 0x140313540
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140313550 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140313550

// @f4 0x140313550
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140313560 {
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
}   // namespace f4m_140313560

// @f4 0x1403135a0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403135b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403135b0

// @f4 0x1403135f0
// TESFlora::TESFlora   tesflora.cpp:59
namespace f4m_140313600 {
uint64_t TESObjectACTI_ctor();
uint64_t TESProduceForm_ctor(uint64_t);
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESObjectACTI_InitializeData(uint64_t);

extern unsigned char DAT_142c75ec8[];
extern unsigned char DAT_142c76208[];
extern unsigned char DAT_142c76258[];
extern unsigned char DAT_142c762b8[];
extern unsigned char DAT_142c762f8[];
extern unsigned char DAT_142c76328[];
extern unsigned char DAT_142c76370[];
extern unsigned char DAT_142c76398[];
extern unsigned char DAT_142c763d8[];
extern unsigned char DAT_142c76418[];
extern unsigned char DAT_142c76458[];

uint64_t TESFlora_ctor(uint64_t arg1)
{
    TESObjectACTI_ctor();
    TESProduceForm_ctor(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c75ec8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c76208);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x29;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c76258);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c762b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c762f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(DAT_142c76328);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c76370);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(DAT_142c76398);
    *reinterpret_cast<uint64_t*>(arg1 + 0x100) = reinterpret_cast<uintptr_t>(DAT_142c763d8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = reinterpret_cast<uintptr_t>(DAT_142c76418);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = reinterpret_cast<uintptr_t>(DAT_142c76458);
    TESForm_SetInitialized(arg1, 1);
    TESObjectACTI_InitializeData(arg1);
    return arg1;
}
}   // namespace f4m_140313600

// @f4 0x1403136d0
// TESFlora::~TESFlora   tesflora.cpp:67
namespace f4m_1403136e0 {
// Reference: FNV teskey.cpp lifecycle ordering; own target RTTI, vtables and disassembly determine this layout.
// TESFlora is an explicit ABI storage view, not a complete polymorphic header. Vtable addresses are named external data bindings.
extern const unsigned char DAT_142c75ec8[];
extern const unsigned char DAT_142c76208[];
extern const unsigned char DAT_142c76258[];
extern const unsigned char DAT_142c762b8[];
extern const unsigned char DAT_142c762f8[];
extern const unsigned char DAT_142c76328[];
extern const unsigned char DAT_142c76370[];
extern const unsigned char DAT_142c76398[];
extern const unsigned char DAT_142c763d8[];
extern const unsigned char DAT_142c76418[];
extern const unsigned char DAT_142c76458[];
extern const unsigned char DAT_142c4bf38[];
struct TESFlora;void TESObjectACTI_dtor(TESFlora*);
struct TESFlora {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
const void* vtabled0;
const void* vtabled8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
const void* vtablef0;
unsigned __int64 fieldf8;
const void* vtable100;
unsigned __int64 field108;
const void* vtable110;
unsigned __int64 field118;
unsigned __int64 field120;
unsigned __int64 field128;
unsigned __int64 field130;
unsigned __int64 field138;
unsigned __int64 field140;
const void* vtable148;
void TESObjectACTI_ClearData();~TESFlora();};
TESFlora::~TESFlora(){
vtable0=DAT_142c75ec8;
vtable68=DAT_142c76208;
vtable78=DAT_142c76258;
vtableb8=DAT_142c762b8;
vtablec8=DAT_142c762f8;
vtabled0=DAT_142c76328;
vtabled8=DAT_142c76370;
vtablef0=DAT_142c76398;
vtable100=DAT_142c763d8;
vtable110=DAT_142c76418;
vtable148=DAT_142c76458;
TESObjectACTI_ClearData();vtable148=DAT_142c4bf38;TESObjectACTI_dtor(this);}
}   // namespace f4m_1403136e0

// @f4 0x140313790
// TESFlora::Load   tesflora.cpp:86
namespace f4m_1403137a0 {
struct PluginFile;

struct TESFlora
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknowna0;
    uint64_t unknowna8;
    uint64_t unknownb0;
    uint64_t unknownb8;
    uint64_t unknownc0;
    uint64_t unknownc8;
    uint64_t unknownd0;
    uint64_t unknownd8;
    uint64_t unknowne0;
    uint64_t unknowne8;
    uint64_t unknownf0;
    uint64_t unknownf8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uintptr_t harvestSound;
    uintptr_t ingredient;
    uint32_t harvestChances;

    bool TESFlora_Load(PluginFile* file);
};

void TESForm_LoadForm(TESFlora* flora, PluginFile* file);
void TESForm_SetInitialized(TESFlora* flora, bool enabled);
uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_NextChunk(PluginFile* file);
void TESFile_GetChunkData(PluginFile* file, void* data, uint32_t size);
void TESObjectACTI_LoadActivatorData(TESFlora* flora, PluginFile* file);

enum FloraChunk
{
    HarvestChances = 0x43504650,
    Ingredient = 0x47494650,
    HarvestSound = 0x4d414e53
};

inline uintptr_t ReadFormId(PluginFile* file)
{
    uint32_t formId = 0;
    TESFile_GetChunkData(file, &formId, sizeof(formId));
    return formId;
}

bool TESFlora::TESFlora_Load(PluginFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);
    uint32_t chunk = TESFile_GetTESChunk(file);
    while (chunk)
    {
        switch (chunk)
        {
        default:
            TESObjectACTI_LoadActivatorData(this, file);
            break;
        case HarvestSound:
            harvestSound = ReadFormId(file);
            break;
        case Ingredient:
            ingredient = ReadFormId(file);
            break;
        case HarvestChances:
            uint32_t chances;
            TESFile_GetChunkData(file, &chances, sizeof(chances));
            harvestChances = chances;
            break;
        }
        if (!TESFile_NextChunk(file))
        {
            break;
        }
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace f4m_1403137a0

// @f4 0x140313890
// TESFlora::InitItemImpl   tesflora.cpp:73
namespace f4m_1403138a0 {
extern void TESObjectACTI_InitActivatorData(void *flora);
extern void TESForm_SetInitialized(void *form, bool initialized);
inline bool IsFloraInitialized(const void *flora) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(flora) + 0x10) >>
          3) &
         1;
}
// src: RTTI for TESFlora, reasoned one-time initialization hook.
void InitializeFloraOnce(void *flora) {
  if (!IsFloraInitialized(flora)) {
    TESObjectACTI_InitActivatorData(flora);
    TESForm_SetInitialized(flora, true);
  }
}
}   // namespace f4m_1403138a0

// @f4 0x1403138d0
// TESFlora::Activate   tesflora.cpp:186
namespace f4m_1403138e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x148];
    unsigned char m8; // +0x8
};

void TESProduceForm_HandleActivate(void*);

void TESFlora_Activate(Object* apArg1)
{
    TESProduceForm_HandleActivate(&apArg1->m8);
}
}   // namespace f4m_1403138e0

// @f4 0x1403138f0
// TESFlora::GetActivateText   tesflora.cpp:195
namespace f4m_140313900 {
// Engine string with a 16-bit length.
class BSString
{
public:
    char* data;
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

struct Ingredient;

int FormatBSString(BSString* text, const char* format, ...);

// Reference to a placed object; only the form flags are read here.
struct ObjectReference
{
    uint8_t headerData[0x10];
    uint32_t formFlags;  // 0x10

    bool IsHarvested() const { return (formFlags >> 13) & 1; }
};

// Harvestable flora.  src: RTTI (owner class TESFlora)
struct TESFlora
{
    uint8_t headerData[0x158];
    Ingredient* produce;  // 0x158

    bool TESFlora_GetActivateText(ObjectReference* reference, BSString& text);
};

extern const char* DAT_14372fb78;
extern const char* DAT_14372f590;
extern const char DAT_142c72c24[];

bool TESObjectREFR_IsCrimeToActivate(ObjectReference* reference);
const char* TESObjectREFR_GetDisplayFullName(ObjectReference* reference);
bool TESObjectACTI_GetActivateText(TESFlora* flora, ObjectReference* reference, BSString& text);

// Builds the activation prompt for flora that still has something to harvest.
bool TESFlora::TESFlora_GetActivateText(ObjectReference* reference, BSString& text)
{
    if (produce && !reference->IsHarvested())
    {
        if (TESObjectREFR_IsCrimeToActivate(reference))
        {
            FormatBSString(&text, DAT_142c72c24, TESObjectREFR_GetDisplayFullName(reference), DAT_14372f590);
            return true;
        }
        if (TESObjectACTI_GetActivateText(this, reference, text) && text.length != 0)
            return true;
        const char* verb = TESObjectREFR_IsCrimeToActivate(reference) ? DAT_14372f590 : DAT_14372fb78;
        FormatBSString(&text, DAT_142c72c24, TESObjectREFR_GetDisplayFullName(reference), verb);
        return true;
    }
    return false;
}
}   // namespace f4m_140313900

// @f4 0x1403139c0
// TESFlora::CalculateDoFavor   tesflora.cpp:170
namespace f4m_1403139d0 {
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float DAT_142c49180;
extern void* pPlayer;

void AIProcess_ProcessGreet(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t TESFlora_CalculateDoFavor(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > DAT_142c49180)
        {
            AIProcess_ProcessGreet(source->unknown300, source, 4, 0x16, pPlayer, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_1403139d0

// @f4 0x140313a50
// <lambda_69724dd4df279db49d1a86c50e390769>::operator()   aiprocess.h:1380
namespace f4m_140313a60 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_69724dd4_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140313a60

// @f4 0x140313a80
// <lambda_e5be1ad4d10121e57a822b681f321ad5>::operator()   aiprocess.h:1395
namespace f4m_140313a90 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e5be1ad4_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140313a90

// @f4 0x140313aa0
// `anonymous namespace'::GetComponentsFLOR   tesflora.cpp:41
namespace f4m_140313ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140313ab0;

struct Object_140313ab0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

void* GetComponentsTESObjectACTI(Object_140313ab0*, int);

void* GetComponentsFLOR_f(Object_140313ab0* apArg1, int apArg2)
{
    if (apArg2 == 0x44525043)
    {
        if (apArg1 != 0)
        {
            return &apArg1->m148;
        }
        return 0;
    }
    return GetComponentsTESObjectACTI(apArg1, apArg2);
}
}   // namespace f4m_140313ab0

// @f4 0x140313ae0
// <lambda_7e22c62bc0454f13c249d92f8c0064c4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140313af0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7e22c62b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140313af0

// @f4 0x140313b60
// <lambda_f90c4816dddfdaee9119ffe960a67aa6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140313b70 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_f90c4816_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140313b70

// @f4 0x140313bf0
// <lambda_2c39b7c30c962f189a2823370de1351a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140313c00 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_2c39b7c3_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140313c00

// @f4 0x140313c10
// <lambda_2c39b7c30c962f189a2823370de1351a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140313c20 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2c39b7c3(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140313c20

// @f4 0x140313c60
// <lambda_1f134bb20c81fee1be3df315541a7a6c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140313c70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1f134bb2_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140313c70

// @f4 0x140313cb0
// <lambda_1f134bb20c81fee1be3df315541a7a6c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140313cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1f134bb2(ManagedObject* const& object)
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
}   // namespace f4m_140313cc0

// @f4 0x140313d50
// <lambda_209c9c3be97a643319c22054340fbf67>::operator()   aiprocess.h:1441
namespace f4m_140313d60 {
class TESForm;
class FormEntryArray;

struct FormEntry140313d60 {
    TESForm* form;
};

struct FormTypeCollector140313d60 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140313d60* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140313d60(FormTypeCollector140313d60* collector, const FormEntry140313d60& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140313d60

// @f4 0x140313d90
// <lambda_2f03bcbb030c321d4310da03e2749d7e>::operator()   aiprocess.h:1453
namespace f4m_140313da0 {
void BSTArray_Add_2(void* apArg1);

int lambda_2f03bcbb_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140313da0

// @f4 0x140313dd0
// <lambda_8bacbaaf4833640cf259df2e7148fa7c>::operator()   aiprocess.h:1441
namespace f4m_140313de0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_8bacbaaf_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140313de0

// @f4 0x140313e00
// ConcreteFormFactory<TESFlora,41>::ConcreteFormFactory<TESFlora,41>   tesform.h:206
namespace f4m_140313e10 {
class TESForm;
class TESFlora;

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
ConcreteFormFactory<TESFlora, 41>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(41, this);
}
}   // namespace f4m_140313e10

// @f4 0x140313e70
// ConcreteFormFactory<TESFlora,41>::~ConcreteFormFactory<TESFlora,41>   tesform.h:207
namespace f4m_140313e80 {
class TESForm;
class TESFlora;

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
ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(41);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140313e80

// @f4 0x140313f40
// ConcreteFormFactory<TESFlora,41>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140313f50 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFlora;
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

ConcreteFormFactory<TESFlora, 41>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140313f50
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140313fb0
// ConcreteObjectFormFactory<TESFlora,41,21,3>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140313fc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFlora;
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

ConcreteFormFactory<TESFlora, 41>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESFlora, 41>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFlora, 41>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140313fc0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140314020
// TESFlora::`scalar deleting destructor'
namespace f4m_140314030 {
struct MemoryManager;
struct TESFlora;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void TESFlora_dtor(TESFlora* flora);

TESFlora* TESFlora_scalar_deleting_destructor(TESFlora* flora, uint32_t flags)
{
    TESFlora_dtor(flora);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, flora, false);
    }
    return flora;
}
}   // namespace f4m_140314030

// @f4 0x140314080
// ConcreteFormFactory<TESFlora,41>::Create   tesform.h:210
namespace f4m_140314090 {
class MemoryManager;
class TESFlora;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFlora* TESFlora_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFlora* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFlora* ConcreteFormFactory<TESFlora, static_cast<ENUM_FORM_ID>(41)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESFlora_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_140314090

// @f4 0x1403140d0
// ConcreteFormFactory<TESFlora,41>::GetFormID   tesform.h:219
namespace f4m_1403140e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFloraFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x29);
}
}   // namespace f4m_1403140e0

// @f4 0x1403140e0
// ConcreteFormFactory<TESFlora,41>::GetFormName   tesform.h:215
namespace f4m_1403140f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403140f0

// @f4 0x1403140f0
// ConcreteObjectFormFactory<TESFlora,41,21,3>::GetObjectCategory   tesform.h:235
namespace f4m_140314100 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFlora factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFloraFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace f4m_140314100

// @f4 0x140314100
// ConcreteObjectFormFactory<TESFlora,41,21,3>::GetObjectName   tesform.h:233
namespace f4m_140314110 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140314110

// @f4 0x140314110
// ConcreteObjectFormFactory<TESFlora,41,21,3>::GetObjectType   tesform.h:234
namespace f4m_140314120 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, TESFlora factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(21);
}
}   // namespace f4m_140314120

// @f4 0x140314120
// TESProduceForm::SetHarvestSound   tesproduceform.h:85
namespace f4m_140314130 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void TESProduceForm_SetHarvestSound(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace f4m_140314130

// @f4 0x1429c34a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c34b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c34b0

// @f4 0x1429c34c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c34d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c34d0

// @f4 0x1429c34e0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c34f0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c34f0

// @f4 0x1429c34f0
// `anonymous namespace'::`dynamic initializer for 'FLORregister''   tesflora.cpp:53
namespace f4m_1429c3500 {
extern unsigned char DAT_1458e3364[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsFLOR_f();

void init_FLORregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3364, 0x29, GetComponentsFLOR_f);
}
}   // namespace f4m_1429c3500

// @f4 0x1429c3510
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c3520 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c3520

// @f4 0x1429c3530
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c3540 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c3540

// @f4 0x1429c3550
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c3560 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c3560

// @f4 0x1429c3570
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c3580 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c3580

// @f4 0x1429c3590
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c35a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c35a0

// @f4 0x1429c35b0
// `anonymous namespace'::`dynamic initializer for 'sFloraFactory''   tesflora.cpp:34
namespace f4m_1429c35c0 {
extern void* sFloraFactory_f;
extern void* DAT_142c764e8[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sFloraFactory();
int atexit_f(void (*apFunc)());

void init_sFloraFactory()
{
	IFormFactory_RegisterFormFactory(0x29, &sFloraFactory_f);
	sFloraFactory_f = DAT_142c764e8;
	atexit_f(destroy_sFloraFactory);
}
}   // namespace f4m_1429c35c0

// @f4 0x1429c35e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c35f0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3384;
extern "C" float DAT_1458e3388;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3384 = v;
    DAT_1458e3388 = v;
}
}   // namespace f4m_1429c35f0

// @f4 0x1429c3610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c3620 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3374;
extern "C" float DAT_1458e3378;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3374 = v;
    DAT_1458e3378 = v;
}
}   // namespace f4m_1429c3620

// @f4 0x142b63d00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b63d10 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142b63d10

// @f4 0x142b63da0
// `anonymous namespace'::`dynamic atexit destructor for 'sFloraFactory''
namespace f4m_142b63db0 {
struct FloraFormFactory
{
    const void* const* dispatch;
};

extern FloraFormFactory sFloraFactory_f;
extern const void* const DAT_142c76498[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(FloraFormFactory* factory);

void destroy_sFloraFactory()
{
    const uint8_t floraFormType = 0x29;
    sFloraFactory_f.dispatch = DAT_142c76498;
    IFormFactory_UnregisterFormFactory(floraFormType);
    IFormFactory_dtor(&sFloraFactory_f);
}
}   // namespace f4m_142b63db0
