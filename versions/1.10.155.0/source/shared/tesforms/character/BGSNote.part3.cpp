#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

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

// @f4 0x142b6d540
// `dynamic atexit destructor for 'FutureRetroHolotapes_DO''
namespace f4m_142b6d550 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FutureRetroHolotapes_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_FutureRetroHolotapes_DO() { BGSDefaultObject_dtor(&FutureRetroHolotapes_DO_f); }
}   // namespace f4m_142b6d550
