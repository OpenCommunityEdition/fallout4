#include "f4_common.h"


// @f4 0x141a216c0
// hkbInternal::hks::Parser::parseRecordField   compilerparser.cpp:704
namespace f4m_141a216d0 {
struct Interface_141a216d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void HandleMessage(void* message);
    virtual void unk308();
    virtual void unk318();
};

struct Message_141a216d0 {
    uint32_t type;
    void* data;
};

struct Context_141a216d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* other;
    Interface_141a216d0* interface;
    void* result;
};

void* hks_CompilerLexer_getCurrentToken(void* other);
void hks_CompilerLexer_readToken(void* other);
void hks_Parser_parseIndex(Context_141a216d0* context);
void hks_Parser_checkExpectedToken(void*,int);
void hks_Parser_parseExpression(Context_141a216d0* context);

void hks_Parser_parseRecordField(Context_141a216d0* context)
{
    context->interface->unk2f8();

    Message_141a216d0* message = (Message_141a216d0*)hks_CompilerLexer_getCurrentToken(context->other);
    if (message->type == 0x400022) {
        context->interface->HandleMessage(message->data);
        hks_CompilerLexer_readToken(context->other);
    } else {
        hks_Parser_parseIndex(context);
    }

    hks_Parser_checkExpectedToken((void*)context, 0x3d);
    context->interface->unk308();
    hks_Parser_parseExpression(context);
    context->interface->unk300();
}
}   // namespace f4m_141a216d0
