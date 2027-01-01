#include "f4_common.h"


// @f4 0x141ffffe0
// hkImageDecoderUtil::loadFromFile   hkimagedecoderutil.cpp:17
namespace f4m_141fffff0 {
struct Inner_141fffff0 {
    void* item;        
    uint32_t unk08;    
    int32_t index;     
};

struct Context_141fffff0 {
    uint64_t unk00;            
    uint64_t unk08;            
    uint64_t unk10;            
    uint64_t unk18;            
    Inner_141fffff0 inner;     
    uint64_t unk30;            
    uint64_t unk38;            
    uint64_t unk40;            
    uint64_t unk48;            
    uint64_t unk50;            
    uint64_t unk58;            
    uint64_t unk60;            
    uint64_t unk68;            
    uint64_t unk70;            
    uint64_t unk78;            
    uint64_t unk80;            
    uint64_t unk88;            
    uint64_t unk90;            
    uint64_t unk98;            
    uint64_t unka0;            
    uint64_t unka8;            
};

struct Token_141fffff0 {
    uint8_t present;    
};

struct Output_141fffff0 {
    uint64_t unk00;     
};

struct DispatchTable_141fffff0 {
    void* unk00;                                             
    void* unk08;                                             
    void* unk10;                                             
    void* unk18;                                             
    void (*unk20)(void* self, void* item, int32_t index); 
};

struct Global_141fffff0 {
    DispatchTable_141fffff0* table;    
};

extern uint8_t DAT_142eac390;
extern Global_141fffff0 hkContainerTempAllocator_s_alloc;

extern "C" void hkIstream_ctor(Context_141fffff0* context, void* input);
extern "C" Token_141fffff0* hkIstream_isOk(Context_141fffff0* context, Output_141fffff0* output);
extern "C" void hkStringBuf_ctor(Inner_141fffff0* inner, void* input);
extern "C" void hkStringBuf_lowerCase(Inner_141fffff0* inner);
extern "C" int hkStringBuf_endsWith(Inner_141fffff0* inner, void* data);
extern "C" void* hkTgaImageDecoder_load(Context_141fffff0* context);
extern "C" void hkIstream_dtor(Context_141fffff0* context);

void* hkImageDecoderUtil_loadFromFile(void* input)
{
    Context_141fffff0 context;
    Output_141fffff0 output;
    void* result;

    hkIstream_ctor(&context, input);
    Token_141fffff0* token = hkIstream_isOk(&context, &output);
    result = 0;
    if (token->present != 0) {
        hkStringBuf_ctor(&context.inner, input);
        hkStringBuf_lowerCase(&context.inner);
        if (hkStringBuf_endsWith(&context.inner, &DAT_142eac390))
            result = hkTgaImageDecoder_load(&context);

        int32_t index = context.inner.index;
        context.inner.unk08 = 0;
        if (index >= 0)
            hkContainerTempAllocator_s_alloc.table->unk20(&hkContainerTempAllocator_s_alloc, context.inner.item, index & 0x3fffffff);
        context.inner.item = 0;
        context.inner.index = 0x80000000;
    }
    hkIstream_dtor(&context);
    return result;
}
}   // namespace f4m_141fffff0
