#include "f4_common.h"


// @f4 0x1414529f0
// GameScript::`anonymous namespace'::st_Utility_GetCurrentBudget   bgsutilitybindings.cpp:755
namespace f4m_141452a00 {
// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase_141452a00;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_141452a00* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_141452a00* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* DAT_142d8dce0[];
extern const char DAT_142db3180[];

struct CachedErrorMessageBase_141452a00
{
    CachedErrorMessageBase_141452a00() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_141452a00() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_141452a00 : CachedErrorMessageBase_141452a00
{
    CachedErrorMessageString_141452a00(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_141452a00
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_141452a00* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString GameScript_st_Utility_GetCurrentBudget(VirtualMachine_141452a00* vm, uint32_t stackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString_141452a00 message(DAT_142db3180);
    vm->ReportError(&message, stackID, 2);
    return result;
}
}   // namespace f4m_141452a00

// @f4 0x141452b90
// GameScript::`anonymous namespace'::st_Utility_GetBudgetName   bgsutilitybindings.cpp:842
namespace f4m_141452ba0 {

// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase_141452a00_141452ba0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_141452a00_141452ba0* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_141452a00_141452ba0* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* DAT_142d8dce0[];
extern const char DAT_142db3248[];

struct CachedErrorMessageBase_141452a00_141452ba0
{
    CachedErrorMessageBase_141452a00_141452ba0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_141452a00_141452ba0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_141452a00_141452ba0 : CachedErrorMessageBase_141452a00_141452ba0
{
    CachedErrorMessageString_141452a00_141452ba0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_141452a00_141452ba0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_141452a00_141452ba0* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString GameScript_st_Utility_GetBudgetName(VirtualMachine_141452a00_141452ba0* vm, uint32_t stackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString_141452a00_141452ba0 message(DAT_142db3248);
    vm->ReportError(&message, stackID, 2);
    return result;
}
}   // namespace f4m_141452ba0

// @f4 0x1414546f0
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >   bsscriptivirtualmachine.h:548
namespace f4m_141454700 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142db3dd0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142db3dd0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141454700
