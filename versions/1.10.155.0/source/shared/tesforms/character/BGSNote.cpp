#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14056e280
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14056e290 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14056e290

// @f4 0x14056e2d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14056e2e0 {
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
}   // namespace f4m_14056e2e0

// @f4 0x14056e430
// BGSNote::~BGSNote   bgsnote.cpp:76
namespace f4m_14056e440 {
extern "C" void TESForm_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BGSPickupPutdownSounds_dtor(void* self);
extern "C" void TESTexture_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESModel_dtor(void* self);
extern "C" void TESValueForm_dtor(void* self);
extern "C" void TESWeightForm_dtor(void* self);
extern "C" void TESBoundObject_dtor(void* self);

extern "C" uint8_t DAT_142cb59a8[];
extern "C" uint8_t DAT_142cb5ce8[];
extern "C" uint8_t DAT_142cb5d28[];
extern "C" uint8_t DAT_142cb5d68[];
extern "C" uint8_t DAT_142cb5dc8[];
extern "C" uint8_t DAT_142cb5e18[];
extern "C" uint8_t DAT_142cb5e78[];
extern "C" uint8_t DAT_142c4bf38[];

struct Cls_14056e440 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x10];
    uint8_t unk78[0x10];
    uint8_t unk88[0x30];
    uint8_t unk_b8[0x8];
    uint8_t unk_c0[0x8];
    uint8_t unk_c8[0x10];
    uint8_t unk_d8[0x18];
    uint8_t unk_f0[0x8];
};

extern "C" void BGSNote_dtor(Cls_14056e440* self)
{
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x00) = DAT_142cb59a8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x68) = DAT_142cb5ce8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x78) = DAT_142cb5d28;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x88) = DAT_142cb5d68;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = DAT_142cb5dc8;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xc8) = DAT_142cb5e18;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8) = DAT_142cb5e78;
    TESForm_ClearData(self);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xf0);
    BGSPickupPutdownSounds_dtor(reinterpret_cast<uint8_t*>(self) + 0xd8);
    TESTexture_dtor(reinterpret_cast<uint8_t*>(self) + 0xc8);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0xc0);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xb8) = DAT_142c4bf38;
    TESModel_dtor(reinterpret_cast<uint8_t*>(self) + 0x88);
    TESValueForm_dtor(reinterpret_cast<uint8_t*>(self) + 0x78);
    TESWeightForm_dtor(reinterpret_cast<uint8_t*>(self) + 0x68);
    TESBoundObject_dtor(self);
}
}   // namespace f4m_14056e440

// @f4 0x14056e530
// BGSNote::InitializeData   bgsnote.cpp:83
namespace f4m_14056e540 {
// Sets a note form's data to its defaults: no sound, type 1, not read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (BGSNote)
class BGSNote
{
public:
    void BGSNote_InitializeData();

    unsigned char unknown000[0xF8];
    union
    {
        BGSSoundDescriptorForm* noteSound;
        size_t noteFormID;
    };
    int8_t type;
    bool hasBeenRead;
};

void BGSNote::BGSNote_InitializeData()
{
    type = 1;
    hasBeenRead = false;
    noteSound = 0;
}
}   // namespace f4m_14056e540

// @f4 0x14056e9a0
// BGSNote::InitItemImpl   bgsnote.cpp:198
namespace f4m_14056e9b0 {
// src: RTTI .?AVBGSNote@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSNote {
public:
    virtual void BGSNote_InitItemImpl();  // vtable slot 22
};

// Does nothing in this class.
void BGSNote::BGSNote_InitItemImpl()
{
}
}   // namespace f4m_14056e9b0

// @f4 0x14056e9b0
// BGSNote::SetNoteType   bgsnote.cpp:231
namespace f4m_14056e9c0 {
// src: PC_PDB_2019 0x14056e9c0

enum NOTE_TYPE
{
    kNoteTypeSound = 0,
    kNoteTypeVoice = 1,
    kNoteTypeProgram = 2,
    kNoteTypeScene = 3
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    const char* m_pData;
};

extern const char DAT_142c4bb83;
extern __declspec(thread) unsigned int etMemContextS;

// Keeps the note-array state that the type change temporarily overwrites.
struct NoteArrayState
{
    unsigned int m_uiSaved;
};

class BGSNote
{
public:
    void SetNoteType(NOTE_TYPE aeVal);

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    BSFixedString ProgramFile;
    uint64_t uiNoteFormID;
    char cType;
    bool bHasBeenRead;
};

void BGSNote::SetNoteType(NOTE_TYPE aeVal)
{
    NoteArrayState kState;
    kState.m_uiSaved = etMemContextS;
    etMemContextS = 0x62;

    if (aeVal != cType)
        cType = (char)aeVal;

    if (cType != kNoteTypeProgram)
        ProgramFile = &DAT_142c4bb83;

    etMemContextS = kState.m_uiSaved;
}
}   // namespace f4m_14056e9c0

// @f4 0x14056ea60
// BGSNote::GetNoteScene   bgsnote.cpp:262
namespace f4m_14056ea70 {
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 1, else NULL.
struct FUN_14056ea70_Object
{
    void* BGSNote_GetNoteScene() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  mode; // 0x100
};

void* FUN_14056ea70_Object::BGSNote_GetNoteScene() const
{
    if (mode == 1)
        return TESForm_GetFormByNumericID(id);
    return NULL;
}
}   // namespace f4m_14056ea70

// @f4 0x14056ea80
// BGSNote::GetNoteProgram   bgsnote.cpp:279
namespace f4m_14056ea90 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0xf];
    unsigned char m100; // +0x100
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void QEmptyString_2_destroy_empty();

void* BGSNote_GetNoteProgram(Object* apArg1)
{
    if (apArg1->m100 == 2)
    {
        return &apArg1->mf0;
    }
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        BSFixedString_ctor(DAT_1458d4170, DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    return DAT_1458d4170;
}
}   // namespace f4m_14056ea90

// @f4 0x14056eb00
// BGSNote::GetNoteTerminal   bgsnote.cpp:297
namespace f4m_14056eb10 {
void* TESForm_GetFormByNumericID(uint32_t id); // looks an object up by id

// Reasoned: the object for the id at 0xf8 while the mode (0x100) is 3, else NULL.
struct FUN_14056eb10_Object
{
    void* BGSNote_GetNoteTerminal() const;

    uint8_t  unk000[0xf8];
    uint32_t id;   // 0xf8
    uint32_t unkFC;
    uint8_t  mode; // 0x100
};

void* FUN_14056eb10_Object::BGSNote_GetNoteTerminal() const
{
    if (mode == 3)
        return TESForm_GetFormByNumericID(id);
    return NULL;
}
}   // namespace f4m_14056eb10

// @f4 0x14056eb20
// BGSNote::SetHasBeenRead   bgsnote.cpp:314
namespace f4m_14056eb30 {
class DispatchInterface14056eb30_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface14056eb30_1a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void BGSNote_SetHasBeenRead(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x101);
    if (!(value1 == static_cast<uint8_t>(arg2))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint8_t*>(arg1 + 0x101) = static_cast<uint8_t>(arg2);
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            reinterpret_cast<DispatchInterface14056eb30_1a*>(arg1)->Invoke(0x80000000u);
            return;
        }
        reinterpret_cast<DispatchInterface14056eb30_1e*>(arg1)->Invoke(0x80000000u);
        return;
    }
    return;
}
}   // namespace f4m_14056eb30

// @f4 0x14056eb50
// BGSNote::Activate   bgsnote.cpp:331
namespace f4m_14056eb60 {
extern void* pPlayer;

void PlayerCharacter_AddNote(void*);

bool BGSNote_Activate(void*, void*, void* value3)
{
    if (value3 == pPlayer) {
        PlayerCharacter_AddNote(pPlayer);
        return true;
    }
    return false;
}
}   // namespace f4m_14056eb60

// @f4 0x14056eb80
// BGSNote::LoadGame   bgsnote.cpp:345
namespace f4m_14056eb90 {
// Loads the note as any form; when the read change was saved, the note has been read.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadFormBuffer); the two change-flag fields are named in our own words
class BGSLoadFormBuffer
{
public:
    unsigned char unknown000[0x40];
    uint32_t changeFlags;           // 040: the changes this load restores
    uint32_t revertedChangeFlags;   // 044: the changes a revert undoes
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    void TESForm_LoadGame(BGSLoadFormBuffer* buffer);   // TESForm's LoadGame (src: CommonLibF4 TESForms.h)

    unsigned char unknown008[0x18];
};

// src: RTTI (BGSNote; bases TESBoundObject ... BGSPickupPutdownSounds); hasBeenRead and the change type after
// CommonLibF4 TESBoundObjects.h and TESForms.h
class BGSNote : public TESForm
{
public:
    enum
    {
        kNoteRead = 1u << 31   // CHANGE_TYPE
    };

    void BGSNote_LoadGame(BGSLoadFormBuffer* buffer);   // LoadGame

    unsigned char unknown020[0xE1];
    bool hasBeenRead;   // 101
};

void BGSNote::BGSNote_LoadGame(BGSLoadFormBuffer* buffer)
{
    TESForm::TESForm_LoadGame(buffer);
    if (buffer->changeFlags & kNoteRead)
        hasBeenRead = true;
}
}   // namespace f4m_14056eb90

// @f4 0x14056ebc0
// BGSNote::Revert   bgsnote.cpp:355
namespace f4m_14056ebd0 {
struct UpdateContext
{
    unsigned char state[0x44];
    uint32_t flags;
};

struct UpdateHandler
{
    unsigned char state[0x101];
    bool active;
};

void TESForm_Revert(UpdateHandler* handler, const UpdateContext& update);

void BGSNote_Revert(UpdateHandler* handler, const UpdateContext& update)
{
    TESForm_Revert(handler, update);
    if ((update.flags & 0x80000000u) != 0)
        handler->active = false;
}
}   // namespace f4m_14056ebd0

// @f4 0x14056ec00
// <lambda_dd51502d441191bc6c7ec2b3741223de>::operator()   bgsbasealias.h:166
namespace f4m_14056ec10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_dd51502d_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14056ec10

// @f4 0x14056ec30
// <lambda_dd51502d441191bc6c7ec2b3741223de>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14056ec40 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_dd51502d(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14056ec40

// @f4 0x14056ec70
// <lambda_934dd06eb25287d35226e5c65cccb0a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14056ec80 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_934dd06e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14056ec80

// @f4 0x14056ecf0
// <lambda_de2156b0faaefd77e0ff4625b8d965ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14056ed00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_de2156b0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14056ed00

// @f4 0x14056ed80
// <lambda_e230392e987d23cbaa8630b88a30b6fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14056ed90 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e230392e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14056ed90

// @f4 0x14056eda0
// <lambda_e230392e987d23cbaa8630b88a30b6fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14056edb0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_e230392e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14056edb0

// @f4 0x14056edf0
// <lambda_77649cd6c1ed7f860b9397f482a150b4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14056ee00 {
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

bool lambda_77649cd6_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14056ee00

// @f4 0x14056ee40
// <lambda_77649cd6c1ed7f860b9397f482a150b4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14056ee50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_77649cd6(ManagedObject* const& object)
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
}   // namespace f4m_14056ee50

// @f4 0x14056eec0
// ConcreteFormFactory<BGSNote,50>::ConcreteFormFactory<BGSNote,50>   tesform.h:206
namespace f4m_14056eed0 {
class TESForm;
class BGSNote;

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
ConcreteFormFactory<BGSNote, 50>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(50, this);
}
}   // namespace f4m_14056eed0

// @f4 0x14056ef30
// ConcreteFormFactory<BGSNote,50>::~ConcreteFormFactory<BGSNote,50>   tesform.h:207
namespace f4m_14056ef40 {
class TESForm;
class BGSNote;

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
ConcreteFormFactory<BGSNote, 50>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(50);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14056ef40

// @f4 0x14056f040
// ConcreteObjectFormFactory<BGSNote,50,54,1>::`scalar deleting destructor'
namespace f4m_14056f050 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSNote (form type 0x32).
struct BGSNoteFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb5f18; // ConcreteFormFactory<BGSNote, 50> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSNoteFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSNote, 50, 54, 1> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSNoteFormFactory* ConcreteObjectFormFactory_BGSNote_ScalarDeletingDestructor(BGSNoteFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb5f18;
    IFormFactory_UnregisterFormFactory(0x32);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14056f050

// @f4 0x14056f0b0
// BGSNote::`scalar deleting destructor'
namespace f4m_14056f0c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSNote_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSNote_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSNote_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056f0c0

// @f4 0x14056f110
// ConcreteFormFactory<BGSNote,50>::Create   tesform.h:210
namespace f4m_14056f120 {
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

class TESForm;

// BGSNote: a form class (0x108 bytes).
class BGSNote {
public:
    // BGSNote::BGSNote  // src: modding community (Buffout 4 PDB)
    TESForm* BGSNote_ctor();
};

// ConcreteFormFactory<BGSNote, 50>: makes the forms of type 50.
class BGSNoteFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSNote.
TESForm* BGSNoteFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x108, 0, false);  // sizeof(BGSNote)
    if (memory) {
        return static_cast<BGSNote*>(memory)->BGSNote_ctor();
    }
    return nullptr;
}
}   // namespace f4m_14056f120

// @f4 0x14056f160
// ConcreteFormFactory<BGSNote,50>::GetFormID   tesform.h:219
namespace f4m_14056f170 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSNote;

const ENUM_FORM_ID kNOTE = static_cast<ENUM_FORM_ID>(0x32);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSNote, kNOTE>*)
{
    return kNOTE;
}
}   // namespace f4m_14056f170

// @f4 0x14056f170
// ConcreteFormFactory<BGSNote,50>::GetFormName   tesform.h:215
namespace f4m_14056f180 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056f180

// @f4 0x14056f180
// ConcreteObjectFormFactory<BGSNote,50,54,1>::GetObjectCategory   tesform.h:235
namespace f4m_14056f190 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_CATEGORY_TYPE kBGSNoteObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    static_cast<OBJECT_TYPE>(54), kBGSNoteObjectCategory> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectCategory;
}
}   // namespace f4m_14056f190

// @f4 0x14056f190
// ConcreteObjectFormFactory<BGSNote,50,54,1>::GetObjectName   tesform.h:233
namespace f4m_14056f1a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056f1a0

// @f4 0x14056f1a0
// ConcreteObjectFormFactory<BGSNote,50,54,1>::GetObjectType   tesform.h:234
namespace f4m_14056f1b0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSNote;

const OBJECT_TYPE kBGSNoteObjectType = static_cast<OBJECT_TYPE>(54);
typedef ConcreteObjectFormFactory<
    BGSNote, static_cast<ENUM_FORM_ID>(0x32),
    kBGSNoteObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> BGSNoteObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSNoteObjectFactory*)
{
    return kBGSNoteObjectType;
}
}   // namespace f4m_14056f1b0

// @f4 0x1429d3e40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d3e50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d3e50

// @f4 0x1429d3e60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d3e70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d3e70

// @f4 0x1429d3e80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d3e90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d3e90

// @f4 0x1429d3e90
// `dynamic initializer for 'FutureRetroHolotapes_DO''   bgsnote.cpp:59
namespace f4m_1429d3ea0 {
extern unsigned char FutureRetroHolotapes_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FutureRetroHolotapes_DO();

void init_FutureRetroHolotapes_DO()
{
    BGSDefaultObject_ctor(FutureRetroHolotapes_DO_f, "FutureRetroHolotapes_DO", 0x5e, "A list of holotapes that satisfy the future retro achievement.");
    atexit_f(destroy_FutureRetroHolotapes_DO);
}
}   // namespace f4m_1429d3ea0

// @f4 0x1429d3ed0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d3ee0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d3ee0

// @f4 0x1429d3ef0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d3f00 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d3f00

// @f4 0x1429d3f10
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d3f20 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d3f20

// @f4 0x1429d3f30
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d3f40 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d3f40

// @f4 0x1429d3f50
// `anonymous namespace'::`dynamic initializer for 'sNoteFactory''   bgsnote.cpp:63
namespace f4m_1429d3f60 {
extern void* sNoteFactory_f;
extern void* DAT_142cb5f68[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sNoteFactory();
int atexit_f(void (*apFunc)());

void init_sNoteFactory()
{
	IFormFactory_RegisterFormFactory(0x32, &sNoteFactory_f);
	sNoteFactory_f = DAT_142cb5f68;
	atexit_f(destroy_sNoteFactory);
}
}   // namespace f4m_1429d3f60

// @f4 0x1429d3f80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d3f90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da624;
extern float DAT_1459da628;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da624 = fBS2HkScaleSC_f;
	DAT_1459da628 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d3f90

// @f4 0x1429d3fb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d3fc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da614;
extern float DAT_1459da618;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da614 = fHk2BSScaleSC;
	DAT_1459da618 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d3fc0

// @f4 0x142b6d4a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6d4b0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b6d4b0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b6d4b0

// @f4 0x142b6d540
// `dynamic atexit destructor for 'FutureRetroHolotapes_DO''
namespace f4m_142b6d550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FutureRetroHolotapes_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FutureRetroHolotapes_DO() { BGSDefaultObject_dtor(&FutureRetroHolotapes_DO_f); }
}   // namespace f4m_142b6d550
