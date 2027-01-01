#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142403b30
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::Keyboard   as3_obj_ui_keyboard.cpp:280
namespace f4m_142403b40 {
struct KeyboardClass;
struct ClassTraits;
extern void AS3_Class_ctor(KeyboardClass*, ClassTraits*);
extern const void* const DAT_142f13b40[];

struct KeyboardClass {
    const void* dispatch;
    void* runtime;
    void* collectorLinks[2];
    unsigned referenceFlags;
    ClassTraits* traits;
    void* propertyStorage;
    void* scope;
    void* parentClass;
    void* prototype;
    enum { A, ALTERNATE, B, BACKQUOTE, BACKSLASH, BACKSPACE, C, CAPS_LOCK };
    unsigned firstKeyCodes[8];
    const void* characterCodeStrings;
    enum { COMMA, COMMAND, CONTROL, D, DELETE, DOWN, E, END, ENTER, EQUAL, ESCAPE, F, F1, F10, F11, F12, F13, F14, F15, F2, F3, F4, F5, F6, F7, F8, F9, G, H, HOME, I, INSERT, J, K };
    unsigned remainingKeyCodes[34];
    const char* keyNames[72];
    enum { L, LEFT, LEFTBRACKET, M, MINUS, N, NUMBER_0, NUMBER_1, NUMBER_2, NUMBER_3, NUMBER_4, NUMBER_5, NUMBER_6, NUMBER_7, NUMBER_8, NUMBER_9, NUMPAD, NUMPAD_0, NUMPAD_1, NUMPAD_2, NUMPAD_3, NUMPAD_4, NUMPAD_5, NUMPAD_6, NUMPAD_7, NUMPAD_8, NUMPAD_9, NUMPAD_ADD, NUMPAD_DECIMAL, NUMPAD_DIVIDE, NUMPAD_ENTER, NUMPAD_MULTIPLY, NUMPAD_SUBTRACT, O, P, PAGE_DOWN, PAGE_UP, PERIOD, Q, QUOTE, R, RIGHT, RIGHTBRACKET, S, SEMICOLON, SHIFT, SLASH, SPACE };
    unsigned middleKeyCodes[48];
    const char* keyCharacters[72];
    enum { T, TAB, U, UP, V, W, X, Y, Z };
    unsigned lastKeyCodes[9];
    KeyboardClass* fl_ui_Keyboard_ctor(ClassTraits* traits);
};

KeyboardClass* KeyboardClass::fl_ui_Keyboard_ctor(ClassTraits* traits) {
    AS3_Class_ctor(this, traits);
    dispatch = DAT_142f13b40;

    firstKeyCodes[A] = 0x41;
    firstKeyCodes[ALTERNATE] = 0x12;
    firstKeyCodes[B] = 0x42;
    firstKeyCodes[BACKQUOTE] = 0xc0;
    firstKeyCodes[BACKSLASH] = 0xdc;
    firstKeyCodes[BACKSPACE] = 8;
    firstKeyCodes[C] = 0x43;
    firstKeyCodes[CAPS_LOCK] = 0x14;
    characterCodeStrings = 0;
    remainingKeyCodes[COMMA] = 0xbc;
    remainingKeyCodes[COMMAND] = 0xf;
    remainingKeyCodes[CONTROL] = 0x11;
    remainingKeyCodes[D] = 0x44;
    remainingKeyCodes[DELETE] = 0x2e;
    remainingKeyCodes[DOWN] = 0x28;
    remainingKeyCodes[E] = 0x45;
    remainingKeyCodes[END] = 0x23;
    remainingKeyCodes[ENTER] = 0xd;
    remainingKeyCodes[EQUAL] = 0xbb;
    remainingKeyCodes[ESCAPE] = 0x1b;
    remainingKeyCodes[F] = 0x46;
    remainingKeyCodes[F1] = 0x70;
    remainingKeyCodes[F10] = 0x79;
    remainingKeyCodes[F11] = 0x7a;
    remainingKeyCodes[F12] = 0x7b;
    remainingKeyCodes[F13] = 0x7c;
    remainingKeyCodes[F14] = 0x7d;
    remainingKeyCodes[F15] = 0x7e;
    remainingKeyCodes[F2] = 0x71;
    remainingKeyCodes[F3] = 0x72;
    remainingKeyCodes[F4] = 0x73;
    remainingKeyCodes[F5] = 0x74;
    remainingKeyCodes[F6] = 0x75;
    remainingKeyCodes[F7] = 0x76;
    remainingKeyCodes[F8] = 0x77;
    remainingKeyCodes[F9] = 0x78;
    remainingKeyCodes[G] = 0x47;
    remainingKeyCodes[H] = 0x48;
    remainingKeyCodes[HOME] = 0x24;
    remainingKeyCodes[I] = 0x49;
    remainingKeyCodes[INSERT] = 0x2d;
    remainingKeyCodes[J] = 0x4a;
    remainingKeyCodes[K] = 0x4b;

    keyNames[0] = "Begin";
    keyNames[1] = "Break";
    keyNames[2] = "ClrDsp";
    keyNames[3] = "ClrLn";
    keyNames[4] = "Delete";
    keyNames[5] = "DelChr";
    keyNames[6] = "DelLn";
    keyNames[7] = "Down";
    keyNames[8] = "End";
    keyNames[9] = "Exec";
    keyNames[10] = "F1";
    keyNames[11] = "F10";
    keyNames[12] = "F11";
    keyNames[13] = "F12";
    keyNames[14] = "F13";
    keyNames[15] = "F14";
    keyNames[16] = "F15";
    keyNames[17] = "F16";
    keyNames[18] = "F17";
    keyNames[19] = "F18";
    keyNames[20] = "F19";
    keyNames[21] = "F2";
    keyNames[22] = "F20";
    keyNames[23] = "F21";
    keyNames[24] = "F22";
    keyNames[25] = "F23";
    keyNames[26] = "F24";
    keyNames[27] = "F25";
    keyNames[28] = "F26";
    keyNames[29] = "F27";
    keyNames[30] = "F28";
    keyNames[31] = "F29";
    keyNames[32] = "F3";
    keyNames[33] = "F30";
    keyNames[34] = "F31";
    keyNames[35] = "F32";
    keyNames[36] = "F33";
    keyNames[37] = "F34";
    keyNames[38] = "F35";
    keyNames[39] = "F4";
    keyNames[40] = "F5";
    keyNames[41] = "F6";
    keyNames[42] = "F7";
    keyNames[43] = "F8";
    keyNames[44] = "F9";
    keyNames[45] = "Find";
    keyNames[46] = "Help";
    keyNames[47] = "Home";
    keyNames[48] = "Insert";
    keyNames[49] = "InsChr";
    keyNames[50] = "InsLn";
    keyNames[51] = "Left";
    keyNames[52] = "Menu";
    keyNames[53] = "ModeSw";
    keyNames[54] = "Next";
    keyNames[55] = "PgDn";
    keyNames[56] = "PgUp";
    keyNames[57] = "Pause";
    keyNames[58] = "Prev";
    keyNames[59] = "Print";
    keyNames[60] = "PrntScrn";
    keyNames[61] = "Redo";
    keyNames[62] = "Reset";
    keyNames[63] = "Right";
    keyNames[64] = "ScrlLck";
    keyNames[65] = "Select";
    keyNames[66] = "Stop";
    keyNames[67] = "SysReq";
    keyNames[68] = "Sys";
    keyNames[69] = "Undo";
    keyNames[70] = "Up";
    keyNames[71] = "User";

    middleKeyCodes[L] = 0x4c;
    middleKeyCodes[LEFT] = 0x25;
    middleKeyCodes[LEFTBRACKET] = 0xdb;
    middleKeyCodes[M] = 0x4d;
    middleKeyCodes[MINUS] = 0xbd;
    middleKeyCodes[N] = 0x4e;
    middleKeyCodes[NUMBER_0] = 0x30;
    middleKeyCodes[NUMBER_1] = 0x31;
    middleKeyCodes[NUMBER_2] = 0x32;
    middleKeyCodes[NUMBER_3] = 0x33;
    middleKeyCodes[NUMBER_4] = 0x34;
    middleKeyCodes[NUMBER_5] = 0x35;
    middleKeyCodes[NUMBER_6] = 0x36;
    middleKeyCodes[NUMBER_7] = 0x37;
    middleKeyCodes[NUMBER_8] = 0x38;
    middleKeyCodes[NUMBER_9] = 0x39;
    middleKeyCodes[NUMPAD] = 0x15;
    middleKeyCodes[NUMPAD_0] = 0x60;
    middleKeyCodes[NUMPAD_1] = 0x61;
    middleKeyCodes[NUMPAD_2] = 0x62;
    middleKeyCodes[NUMPAD_3] = 0x63;
    middleKeyCodes[NUMPAD_4] = 0x64;
    middleKeyCodes[NUMPAD_5] = 0x65;
    middleKeyCodes[NUMPAD_6] = 0x66;
    middleKeyCodes[NUMPAD_7] = 0x67;
    middleKeyCodes[NUMPAD_8] = 0x68;
    middleKeyCodes[NUMPAD_9] = 0x69;
    middleKeyCodes[NUMPAD_ADD] = 0x6b;
    middleKeyCodes[NUMPAD_DECIMAL] = 0x6e;
    middleKeyCodes[NUMPAD_DIVIDE] = 0x6f;
    middleKeyCodes[NUMPAD_ENTER] = 0x6c;
    middleKeyCodes[NUMPAD_MULTIPLY] = 0x6a;
    middleKeyCodes[NUMPAD_SUBTRACT] = 0x6d;
    middleKeyCodes[O] = 0x4f;
    middleKeyCodes[P] = 0x50;
    middleKeyCodes[PAGE_DOWN] = 0x22;
    middleKeyCodes[PAGE_UP] = 0x21;
    middleKeyCodes[PERIOD] = 0xbe;
    middleKeyCodes[Q] = 0x51;
    middleKeyCodes[QUOTE] = 0xde;
    middleKeyCodes[R] = 0x52;
    middleKeyCodes[RIGHT] = 0x27;
    middleKeyCodes[RIGHTBRACKET] = 0xdd;
    middleKeyCodes[S] = 0x53;
    middleKeyCodes[SEMICOLON] = 0xba;
    middleKeyCodes[SHIFT] = 0x10;
    middleKeyCodes[SLASH] = 0xbf;
    middleKeyCodes[SPACE] = 0x20;

    keyCharacters[0] = "\xef\x9c\xaa";
    keyCharacters[1] = "\xef\x9c\xb2";
    keyCharacters[2] = "\xef\x9c\xba";
    keyCharacters[3] = "\xef\x9c\xb9";
    keyCharacters[4] = "\xef\x9c\xa8";
    keyCharacters[5] = "\xef\x9c\xbe";
    keyCharacters[6] = "\xef\x9c\xbc";
    keyCharacters[7] = "\xef\x9c\x81";
    keyCharacters[8] = "\xef\x9c\xab";
    keyCharacters[9] = "\xef\x9d\x82";
    keyCharacters[10] = "\xef\x9c\x84";
    keyCharacters[11] = "\xef\x9c\x8d";
    keyCharacters[12] = "\xef\x9c\x8e";
    keyCharacters[13] = "\xef\x9c\x8f";
    keyCharacters[14] = "\xef\x9c\x90";
    keyCharacters[15] = "\xef\x9c\x91";
    keyCharacters[16] = "\xef\x9c\x92";
    keyCharacters[17] = "\xef\x9c\x93";
    keyCharacters[18] = "\xef\x9c\x94";
    keyCharacters[19] = "\xef\x9c\x95";
    keyCharacters[20] = "\xef\x9c\x96";
    keyCharacters[21] = "\xef\x9c\x85";
    keyCharacters[22] = "\xef\x9c\x97";
    keyCharacters[23] = "\xef\x9c\x98";
    keyCharacters[24] = "\xef\x9c\x99";
    keyCharacters[25] = "\xef\x9c\x9a";
    keyCharacters[26] = "\xef\x9c\x9b";
    keyCharacters[27] = "\xef\x9c\x9c";
    keyCharacters[28] = "\xef\x9c\x9d";
    keyCharacters[29] = "\xef\x9c\x9e";
    keyCharacters[30] = "\xef\x9c\x9f";
    keyCharacters[31] = "\xef\x9c\xa0";
    keyCharacters[32] = "\xef\x9c\x86";
    keyCharacters[33] = "\xef\x9c\xa1";
    keyCharacters[34] = "\xef\x9c\xa2";
    keyCharacters[35] = "\xef\x9c\xa3";
    keyCharacters[36] = "\xef\x9c\xa4";
    keyCharacters[37] = "\xef\x9c\xa5";
    keyCharacters[38] = "\xef\x9c\xa6";
    keyCharacters[39] = "\xef\x9c\x87";
    keyCharacters[40] = "\xef\x9c\x88";
    keyCharacters[41] = "\xef\x9c\x89";
    keyCharacters[42] = "\xef\x9c\x8a";
    keyCharacters[43] = "\xef\x9c\x8b";
    keyCharacters[44] = "\xef\x9c\x8c";
    keyCharacters[45] = "\xef\x9d\x85";
    keyCharacters[46] = "\xef\x9d\x86";
    keyCharacters[47] = "\xef\x9c\xa9";
    keyCharacters[48] = "\xef\x9c\xa7";
    keyCharacters[49] = "\xef\x9c\xbd";
    keyCharacters[50] = "\xef\x9c\xbb";
    keyCharacters[51] = "\xef\x9c\x82";
    keyCharacters[52] = "\xef\x9c\xb5";
    keyCharacters[53] = "\xef\x9d\x87";
    keyCharacters[54] = "\xef\x9d\x80";
    keyCharacters[55] = "\xef\x9c\xad";
    keyCharacters[56] = "\xef\x9c\xac";
    keyCharacters[57] = "\xef\x9c\xb0";
    keyCharacters[58] = "\xef\x9c\xbf";
    keyCharacters[59] = "\xef\x9c\xb8";
    keyCharacters[60] = "\xef\x9c\xae";
    keyCharacters[61] = "\xef\x9d\x84";
    keyCharacters[62] = "\xef\x9c\xb3";
    keyCharacters[63] = "\xef\x9c\x83";
    keyCharacters[64] = "\xef\x9c\xaf";
    keyCharacters[65] = "\xef\x9d\x81";
    keyCharacters[66] = "\xef\x9c\xb4";
    keyCharacters[67] = "\xef\x9c\xb1";
    keyCharacters[68] = "\xef\x9c\xb7";
    keyCharacters[69] = "\xef\x9d\x83";
    keyCharacters[70] = "\xef\x9c\x80";
    keyCharacters[71] = "\xef\x9c\xb6";

    lastKeyCodes[T] = 0x54;
    lastKeyCodes[TAB] = 9;
    lastKeyCodes[U] = 0x55;
    lastKeyCodes[UP] = 0x26;
    lastKeyCodes[V] = 0x56;
    lastKeyCodes[W] = 0x57;
    lastKeyCodes[X] = 0x58;
    lastKeyCodes[Y] = 0x59;
    lastKeyCodes[Z] = 0x5a;
    return this;
}
}   // namespace f4m_142403b40

// @f4 0x142404c60
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::~Keyboard
namespace f4m_142404c70 {
extern "C" void AS3_Class_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);

struct Cls_142404c70 {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" void fl_ui_Keyboard_dtor_2(Cls_142404c70* self)
{
    void* p = self->ptr70;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr70 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
            AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
        if ((v & 0x3FFFFF) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v - 1;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    AS3_Class_dtor(self);
}
}   // namespace f4m_142404c70

// @f4 0x1424052d0
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::`scalar deleting destructor'
namespace f4m_1424052e0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject1424052e0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void AS3_RefCountBaseGC_ReleaseInternal(GcObject1424052e0* object);

// The allocator; slot 12 frees an object.
struct Allocator1424052e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator1424052e0* Scaleform_Memory_pGlobalHeap;

struct Object1424052e0 {
    char pad00[0x70];
    uintptr_t gcObject;  // 70 (bit 0 set: tagged, not owned)

    Object1424052e0* fl_ui_Keyboard_scalar_deleting_destructor_2(uint32_t flags);
};
// Base class destructor.
void AS3_Class_dtor(Object1424052e0* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object1424052e0* Object1424052e0::fl_ui_Keyboard_scalar_deleting_destructor_2(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject1424052e0* object = reinterpret_cast<GcObject1424052e0*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }
    AS3_Class_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1424052e0

// @f4 0x142405970
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::builtInItemsGet   as3_obj_ui_contextmenu.cpp:110
namespace f4m_142405980 {
extern char DAT_142f138f0[];

struct Dummy_142405980
{
    void* p;
};

class Target_142405980
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405980
{
    char pad0[0x20];
    Target_142405980* target;     // 0x20
};

struct Movie_142405980
{
    char pad0[0x80];
    Holder_142405980* holder;     // 0x80
};

struct Menu_142405980
{
    char pad0[0x28];
    Movie_142405980* movie;       // 0x28
};

void AS3_VM_constructBuiltinObject(Holder_142405980* holder, Dummy_142405980* result, void* out, const char* name, uint32_t a, void* b);

void* fl_ui_ContextMenu_builtInItemsGet(Menu_142405980* self, void* out)
{
    *(void**)out = 0;
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405980 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
    return out;
}
}   // namespace f4m_142405980

// @f4 0x1424059f0
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::builtInItemsGet   as3_obj_ui_contextmenu.cpp:64
namespace f4m_142405a00 {
extern char DAT_142f138f0[];

struct Dummy_142405a00
{
    void* p;
};

class Target_142405a00
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405a00
{
    char pad0[0x20];
    Target_142405a00* target;     // 0x20
};

struct Movie_142405a00
{
    char pad0[0x80];
    Holder_142405a00* holder;     // 0x80
};

struct Menu_142405a00
{
    char pad0[0x28];
    Movie_142405a00* movie;       // 0x28
};

void AS3_VM_constructBuiltinObject(Holder_142405a00* holder, Dummy_142405a00* result, void* out, const char* name, uint32_t a, void* b);

void fl_ui_ContextMenu_builtInItemsGet_2(Menu_142405a00* self, void* out)
{
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405a00 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
}
}   // namespace f4m_142405a00

// @f4 0x142405a90
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::capsLockGet   as3_obj_ui_keyboard.cpp:285
namespace f4m_142405aa0 {
extern "C" void GFx_KeyboardState_GetKeyModifiers(void* self, uint8_t* out);

extern "C" void fl_ui_Keyboard_capsLockGet(void* self, uint8_t* out)
{
    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x2D0);
    uint8_t* d = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x10)) + 0x2230;
    uint8_t result;
    GFx_KeyboardState_GetKeyModifiers(d, &result);
    *out = (result >> 3) & 1;
}
}   // namespace f4m_142405aa0

// @f4 0x142405b70
// Scaleform::GFx::AS3::Instances::fl_ui::ContextMenu::customItemsGet   as3_obj_ui_contextmenu.cpp:80
namespace f4m_142405b80 {
struct Object_142405b80;
struct Object2_142405b80;
struct Object3_142405b80;
struct Object4_142405b80;
struct Object5_142405b80;
struct Object6_142405b80;
struct Object7_142405b80;

struct Object_142405b80
{
    uint8_t pad0[0x28];
    Object2_142405b80* m28; 
};

struct Object2_142405b80
{
    uint8_t pad0[0x80];
    Object6_142405b80* m80; 
};

struct Object3_142405b80
{
    Object5_142405b80* m0; 
};

struct Object4_142405b80
{
    void* m0; 
};

struct Object5_142405b80
{
    uint8_t pad0[0x20];
    int m20; 
};

struct Object6_142405b80
{
    uint8_t pad0[0x20];
    Object7_142405b80* m20; 
};

struct Object7_142405b80
{
    virtual void unk0();
    virtual void unk8(int, const char*);
};

Object4_142405b80* AS3_VM_MakeArray(void*, void*);
void* AS3_RefCountBaseGC_ReleaseInternal(void*);

extern char DAT_142f139b0[];

void fl_ui_ContextMenu_customItemsGet(Object_142405b80* apArg1, Object3_142405b80* apArg2)
{
    Object2_142405b80* first28 = apArg1->m28;
    Object6_142405b80* first80 = first28->m80;
    Object4_142405b80* result;
    {
        __int64 tmp;
        result = (Object4_142405b80*)(AS3_VM_MakeArray(first80, &tmp));
    }
    void* value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                apArg2->m0 = (Object5_142405b80*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = result->m0;
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value4 = apArg2->m0;
                    void* value5 = result->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object5_142405b80*)value9;
        value10 = value9;
    }
    apArg1->m28->m80->m20->unk8(2, DAT_142f139b0);
}
}   // namespace f4m_142405b80

// @f4 0x142405c30
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::hide   as3_obj_ui_mouse.cpp:59
namespace f4m_142405c40 {
// src: reasoned names for the state entries whose purposes are not yet known.
struct Reference {
    void* object;
};

struct EventPayload {
    void* target;
};

struct Event {
    Event(uint32_t eventType) : handled(false), payload() { type = eventType; }
    uint32_t type;
    bool handled;
    EventPayload payload;
};

struct EventSink {
    virtual void Reserved() = 0;
    virtual void Dispatch(void* owner, Event* event) = 0;
};

struct FallbackObject {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t property;
};

struct Owner;
struct Owner {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    EventSink* sink;
};

struct OwnerLink {
    uint64_t state00;
    uint64_t state01;
    Owner* owner;
};

struct ViewState {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    uint64_t state69;
    uint64_t state70;
    uint64_t state71;
    uint64_t state72;
    uint64_t state73;
    uint64_t state74;
    uint64_t state75;
    uint64_t state76;
    uint64_t state77;
    uint64_t state78;
    uint64_t state79;
    uint64_t state80;
    uint64_t state81;
    uint64_t state82;
    uint64_t state83;
    uint64_t state84;
    uint64_t state85;
    uint64_t state86;
    uint64_t state87;
    uint64_t state88;
    uint64_t state89;
    OwnerLink* link;
};

struct View {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    ViewState* state;
};

struct Action {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    View* view;
};

extern Reference* GFx_StateBag_GetLogState(void* source, Reference* result);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void GFx_LogBase_LogScriptWarning(void* property, const void* value);
extern const uint64_t DAT_142f14090;

// src: reasoned name retained as an address placeholder pending identification.
void fl_ui_Mouse_hide(Action* action) {
    Owner* owner = action->view->state->link->owner;
    if (owner->sink) {
        Event event(22);
        owner->sink->Dispatch(owner, &event);
    } else {
        void* source = &owner->state02;
        void* objectToCheck;
        {
            Reference reference;
            objectToCheck = GFx_StateBag_GetLogState(source, &reference)->object;
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
        if (objectToCheck) {
            Reference reference;
            FallbackObject* object = static_cast<FallbackObject*>(GFx_StateBag_GetLogState(source, &reference)->object);
            GFx_LogBase_LogScriptWarning(&object->property, &DAT_142f14090);
            if (reference.object)
                Scaleform_RefCountImpl_Release(reference.object);
        }
    }
}
}   // namespace f4m_142405c40

// @f4 0x142405de0
// Scaleform::GFx::AS3::Classes::fl_ui::Multitouch::inputModeSet   as3_obj_ui_multitouch.cpp:64
namespace f4m_142405df0 {
struct Delegate_142405df0
{
    char pad00[0x2d0];
    struct Target_142405df0* target;    // 0x2d0
};

struct Target_142405df0
{
    char pad00[0x10];
    void* object;                       // 0x10
};

struct Owner_142405df0
{
    char pad00[0x80];
    Delegate_142405df0* delegate;       // 0x80
};

struct Holder_142405df0
{
    char pad00[0x28];
    Owner_142405df0* owner;             // 0x28
};

struct Value_142405df0
{
    const char* string;
};

void GFx_MovieImpl_SetMultitouchInputMode(void* object, int mode);

void fl_ui_Multitouch_inputModeSet(Holder_142405df0* self, void* unused, Value_142405df0** value)
{
    Delegate_142405df0* delegate = self->owner->delegate;
    int mode = 0;
    const char* name = (*value)->string;
    if (strcmp(name, "touchPoint") == 0)
        mode = 1;
    else if (strcmp(name, "gesture") == 0)
        mode = 2;
    else if (strcmp(name, "mixed") == 0)
        mode = 3;
    GFx_MovieImpl_SetMultitouchInputMode(delegate->target->object, mode);
}
}   // namespace f4m_142405df0

// @f4 0x142405ee0
// Scaleform::GFx::AS3::Classes::fl_ui::Keyboard::numLockGet   as3_obj_ui_keyboard.cpp:301
namespace f4m_142405ef0 {
extern "C" void GFx_KeyboardState_GetKeyModifiers(void* self, void* out);

extern "C" void fl_ui_Keyboard_numLockGet(void* self, uint8_t* out)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x2d0);
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x10);
    uint8_t buf;
    GFx_KeyboardState_GetKeyModifiers(reinterpret_cast<uint8_t*>(s) + 0x2230, &buf);
    *out = (buf >> 4) & 1;
}
}   // namespace f4m_142405ef0

// @f4 0x142405f30
// Scaleform::GFx::AS3::Classes::fl_ui::Mouse::show   as3_obj_ui_mouse.cpp:77
namespace f4m_142405f40 {
struct Watched;

// A report event delivered to the handler.  src: reasoned name
struct WatchedEvent {
    int32_t type;       // 0x00
    uint8_t flag;       // 0x04
    char pad05[3];      // 0x05
    uint32_t dataLo;    // 0x08
    uint32_t dataHi;    // 0x0c
};

// The handler installed on the watched object.  src: reasoned name
struct WatchedHandler {
    virtual void Unused();
    virtual void Report(Watched* watched, WatchedEvent* event);
};

// The source object whose chain of members leads to the watched object.  src: reasoned name
struct Root {
    char pad00[0x28];   // 0x000
    void* ownerA;       // 0x028
};

struct OwnerA {
    char pad00[0x80];   // 0x000
    void* ownerB;       // 0x080
};

struct OwnerB {
    char pad00[0x2d0];  // 0x000
    void* ownerC;       // 0x2d0
};

struct OwnerC {
    char pad00[0x10];   // 0x000
    Watched* watched;   // 0x010
};

// The watched object and the report handler installed on it.  src: reasoned name
struct Watched {
    char pad00[0x10];         // 0x000
    char registry[0x218];     // 0x010
    WatchedHandler* handler;  // 0x228
};

extern "C" void** GFx_StateBag_GetLogState(void* self, void** result);
extern "C" void Scaleform_RefCountImpl_Release(void* object);
extern "C" void GFx_LogBase_LogScriptWarning(void* object, const char* name);
extern "C" char DAT_142f14090[];

// Reports an unavailable watched object, or records the failure when no handler
// is installed.  src: reasoned name
void fl_ui_Mouse_show(Root* self)
{
    OwnerC* c = (OwnerC*)((OwnerB*)((OwnerA*)self->ownerA)->ownerB)->ownerC;
    Watched* watched = c->watched;

    if (watched->handler != NULL) {
        WatchedEvent event;
        event.flag = 0;
        event.type = 0x15;
        event.dataLo = 0;
        event.dataHi = 0;
        watched->handler->Report(watched, &event);
        return;
    }

    void* slot;
    void** ref = GFx_StateBag_GetLogState(watched->registry, &slot);
    void* found = *ref;
    if (slot != NULL)
        Scaleform_RefCountImpl_Release(slot);

    if (found != NULL) {
        void** ref2 = GFx_StateBag_GetLogState(watched->registry, &slot);
        GFx_LogBase_LogScriptWarning((char*)*ref2 + 0x18, DAT_142f14090);
        if (slot != NULL)
            Scaleform_RefCountImpl_Release(slot);
    }
}
}   // namespace f4m_142405f40

// @f4 0x142b368a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b368b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b368b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b368b0
