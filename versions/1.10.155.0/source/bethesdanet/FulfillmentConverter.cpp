#include "f4_common.h"
#include <stdlib.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1426e13f0
// ??$?RVEntitlement@Fulfillment@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVEntitlement@Fulfillment@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?
namespace f4m_1426e1400 {
extern "C" const char DAT_14306a278[];
extern int bnet_ElementNode_GetNode(void* object, const char* name, int** value);
extern void detail_FixedString_format(void* context, const char* format, const char* owner, const char* name);

typedef void (*MemberFn)(int* value, void* arg, void* error, void* context);

bool ConversionUtil_ConvertNodeT_operator(void** self, const char* name, MemberFn callback, void* arg)
{
    int* value;
    if (bnet_ElementNode_GetNode(self[1], name, &value) == 0) {
        if (*value != 6) {
            callback(value, arg, self[2], self[3]);
            return *(uint64_t*)self[2] ? false : true;
        }
    } else {
        detail_FixedString_format(self[3], DAT_14306a278, (const char*)self[0], name);
        *(uint64_t*)self[2] = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426e1400

// @f4 0x1426e1490
// ??$?RVEntitlement@Fulfillment@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVEntitlement@Fulfillment@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?
namespace f4m_1426e14a0 {
struct JsonValue
{
    uint32_t type;
};

struct JsonError
{
    uint64_t code;
};

struct ErrorText;

struct JsonFieldReader
{
    const char* objectName;
    const JsonValue* object;
    JsonError* error;
    ErrorText* errorText;
};

typedef void (*ReadJsonValue)(const JsonValue* value, void* destination,
                              JsonError* error, ErrorText* errorText);

int32_t bnet_ElementNode_GetNode(const JsonValue* object, const char* name, const JsonValue** field);
ErrorText* detail_FixedString_format(ErrorText* output, const char* format, ...);

bool ConversionUtil_ConvertNodeT_operator_2(JsonFieldReader* reader, const char* name, ReadJsonValue read,
                   void* destination, bool optional, bool skipNull)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, name, &value) == 0)
    {
        if (!skipNull || value->type != 6)
        {
            read(value, destination, reader->error, reader->errorText);
            return reader->error->code == 0;
        }
    }
    else if (!optional)
    {
        detail_FixedString_format(reader->errorText, "%s: \"%s\" not found in JSON", reader->objectName, name);
        reader->error->code = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426e14a0

// @f4 0x1426e1540
// ??$?RVInfo@Currency@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVInfo@Currency@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_imp
namespace f4m_1426e1550 {
struct JsonNode {
    int type;
};

struct Status {
    unsigned long long code;
    bool IsClear() const { return code == 0; }
};

struct ParseCtx {
    const char* name;
    void* root;
    Status* status;
    void* log;
};

typedef void (*ReadFn)(JsonNode* node, void* arg, Status* status, void* log);

int bnet_ElementNode_GetNode(void* root, const char* key, JsonNode** out);
void detail_FixedString_format(void* log, const char* fmt, const char* name, const char* key);

bool ConversionUtil_ConvertNodeT_operator_3(ParseCtx* self, const char* key, ReadFn read, void* arg)
{
    JsonNode* node;
    if (bnet_ElementNode_GetNode(self->root, key, &node) == 0) {
        if (node->type == 6) {
            return false;
        }
        read(node, arg, self->status, self->log);
        return self->status->code ? false : true;
    }
    detail_FixedString_format(self->log, "%s: \"%s\" not found in JSON", self->name, key);
    self->status->code = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426e1550

// @f4 0x1426e15e0
// ??$?RW4DetailsType@Fulfillment@VCCS@bnet@@@ConvertEnumT@ConversionUtil@bnet@@QEBA_NPEBDP6A?AV?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@$00@2@0@ZAEAW4DetailsType@Fulfillment@VCCS@2@@Z
namespace f4m_1426e15f0 {
struct Arg;
void ConversionUtil_ConvertEnumT_operator(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void ConversionUtil_ConvertEnumT_operator_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    ConversionUtil_ConvertEnumT_operator(a, b, c, d, false);
}
}   // namespace f4m_1426e15f0

// @f4 0x1426e1870
// ??$PlacementNew@VEntitlement@Fulfillment@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVEntitlement@Fulfillment@VCCS@2@PEAX@Z
namespace f4m_1426e1880 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    volatile uint8_t m88; // +0x88
    uint8_t pad89[0x57];
    void* me0; // +0xe0
    volatile unsigned char me8; // +0xe8
    bool pade9[0xff];
    void* volatile m1e8; // +0x1e8
    void* volatile m1f0; // +0x1f0
    void* m1f8; // +0x1f8
    void* volatile m200; // +0x200
    unsigned char m208; // +0x208
    __forceinline Object& operator=(const Object& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m18 = (&rhs_.m18)[0]; m20 = rhs_.m20; m28 = rhs_.m28; m68 = rhs_.m68; m70 = rhs_.m70; m78 = rhs_.m78; m80 = rhs_.m80; m88 = rhs_.m88; me0 = rhs_.me0; me8 = rhs_.me8; m1e8 = rhs_.m1e8; m1f0 = rhs_.m1f0; m1f8 = rhs_.m1f8; m200 = rhs_.m200; m208 = rhs_.m208; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, rhs_.pad89, sizeof(pad89)); memcpy(pade9, (&rhs_.pade9)[0], sizeof(pade9)); return *this; }
    __forceinline Object(const Object& rhs_) : m8(rhs_.m8), m10(rhs_.m10), m18(rhs_.m18), m20(rhs_.m20), m28(rhs_.m28), m70(rhs_.m70), m78(rhs_.m78), m80(rhs_.m80), m88(rhs_.m88), me0(rhs_.me0), me8(rhs_.me8), m1f8(rhs_.m1f8), m208(rhs_.m208) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, (&rhs_.pad89)[0], sizeof(pad89)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); }
    Object() {}
};


static __forceinline void Help_1(Object*& apArg1)
{
    apArg1->m10 = apArg1->m8;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
}

static __forceinline void Help_2(Object* apArg1)
{
    apArg1->m1f8 = 0;
    (&apArg1->m200)[0] = 0;
    apArg1->m208 = 0;
}

static inline void Help_3(Object*& apArg1)
{
    apArg1->m10 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m68 = 0;
}

void* impl_Memory_PlacementNew(Object* apArg1)
{
    void* ret_p2;
    if (apArg1)
    {
        apArg1->m8 = 0;
        apArg1->m18 = 0;
        Help_3(apArg1);
        Help_1(apArg1);
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        (&apArg1->me0)[0] = 0;
        apArg1->me8 = 0;
        apArg1->m1e8 = 0;
        (&apArg1->m1f0)[0] = 0;
        Help_2(apArg1);
        apArg1->m1f0 = (&apArg1->m1e8)[0];
        ret_p2 = apArg1; goto exit_p2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426e1880

// @f4 0x1426e1910
// ??$PlacementNew@VInfo@Currency@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVInfo@Currency@VCCS@2@PEAX@Z
namespace f4m_1426e1920 {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    void* volatile m8; // +0x8
    void* volatile m10; // +0x10
    void* volatile m18; // +0x18
    volatile unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* volatile m30; // +0x30
    void* volatile m38; // +0x38
    void* volatile m40; // +0x40
    void* volatile m48; // +0x48
    volatile unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* volatile m78; // +0x78
    void* volatile m80; // +0x80
    volatile unsigned char m88; // +0x88
};


void* impl_Memory_PlacementNew_2(Object* apArg1)
{
    void* ret_p2;
    if (apArg1 != 0)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        (&apArg1->m20)[0] = 0;
        apArg1->m8 = apArg1->m0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        apArg1->m40 = 0;
        apArg1->m48 = 0;
        apArg1->m50 = 0;
        apArg1->m38 = apArg1->m30;
        apArg1->m68 = 0;
        (&apArg1->m70)[0] = 0;
        apArg1->m78 = 0;
        apArg1->m80 = 0;
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        { ret_p2 = apArg1; goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426e1920

// @f4 0x1426e1980
// ??$PlacementNew@W4DetailsType@Fulfillment@VCCS@bnet@@W41234@@Memory@_impl@bnet@@SAPEAW4DetailsType@Fulfillment@VCCS@2@PEAX$$QEAW43452@@Z
namespace f4m_1426e1990 {
// A 32-bit value.
struct Value_1426e1990
{
	unsigned int m_value;  // 00

	Value_1426e1990(const Value_1426e1990& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1426e1990* impl_Memory_PlacementNew_3(void* a_where, const Value_1426e1990& a_value)
{
	return new (a_where) Value_1426e1990(a_value);
}
}   // namespace f4m_1426e1990

// @f4 0x1426e1990
// ??$PlacementNew@_KAEA_K@Memory@_impl@bnet@@SAPEA_KPEAXAEA_K@Z
namespace f4m_1426e19a0 {
void** impl_Memory_PlacementNew_4(void** target, void* const* source)
{
    void** result = target;
    if (result)
        *result = *source;
    else
        result = 0;
    return result;
}
}   // namespace f4m_1426e19a0

// @f4 0x1426e19b0
// ??$forward@W4DetailsType@Fulfillment@VCCS@bnet@@@std@@YA$$QEAW4DetailsType@Fulfillment@VCCS@bnet@@AEAW41234@@Z
namespace f4m_1426e19c0 {
// Returns the object it is handed unchanged.
void* std_forward(void* object)
{
    return object;
}
}   // namespace f4m_1426e19c0

// @f4 0x1426e19c0
// ??$move@AEAW4DetailsType@Fulfillment@VCCS@bnet@@@std@@YA$$QEAW4DetailsType@Fulfillment@VCCS@bnet@@AEAW41234@@Z
namespace f4m_1426e19d0 {
// Returns the object it is handed unchanged.
void* std_move(void* object)
{
    return object;
}
}   // namespace f4m_1426e19d0

// @f4 0x1426e19d0
// ??$move@V?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@@detail@bnet@@@std@@YA$$QEAV?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@@detail@bnet@@$$QEAV123@@Z
namespace f4m_1426e19e0 {
// Returns the object it is handed unchanged.
void* std_move_2(void* object)
{
    return object;
}
}   // namespace f4m_1426e19e0

// @f4 0x1426e19e0
// ??0?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@$00@bnet@@QEAA@$$QEAV01@@Z
namespace f4m_1426e19f0 {
struct FUN_1426e19f0_Optional {
    uint32_t value;
    uint8_t hasValue;
};

// Move-constructs an optional value: copies the flag, takes the value and clears the source.
FUN_1426e19f0_Optional* bnet_Optional_ctor(FUN_1426e19f0_Optional* self, FUN_1426e19f0_Optional* other)
{
    self->hasValue = other->hasValue;
    if (other->hasValue) {
        self->value = other->value;
        other->hasValue = 0;
    }
    return self;
}
}   // namespace f4m_1426e19f0

// @f4 0x1426e1a00
// ??0?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@$00@bnet@@QEAA@UNullOptT@1@@Z
namespace f4m_1426e1a10 {
struct Object_1426e1a10
{
    Object_1426e1a10* bnet_Optional_ctor_2();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1426e1a10* Object_1426e1a10::bnet_Optional_ctor_2()
{
    value = 0;
    return this;
}
}   // namespace f4m_1426e1a10

// @f4 0x1426e1a10
// ??0?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@@detail@bnet@@QEAA@$$QEAV012@@Z
namespace f4m_1426e1a20 {
struct FlagValue
{
    uint32_t unknown000;
    uint8_t unknown004;
};

FlagValue* detail_Optional_ctor(FlagValue* object, FlagValue* source)
{
    object->unknown004 = source->unknown004;
    if (source->unknown004)
    {
        object->unknown000 = source->unknown000;
        source->unknown004 = 0;
    }
    return object;
}
}   // namespace f4m_1426e1a20

// @f4 0x1426e1a30
// ??0?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@@detail@bnet@@QEAA@UNullOptT@2@@Z
namespace f4m_1426e1a40 {
struct Object_1426e1a40
{
    Object_1426e1a40* detail_Optional_ctor_2();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1426e1a40* Object_1426e1a40::detail_Optional_ctor_2()
{
    value = 0;
    return this;
}
}   // namespace f4m_1426e1a40

// @f4 0x1426e1a40
// ??0ConvertUnsignedInteger64T@ConversionUtil@bnet@@QEAA@PEBDAEBVElementNode@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426e1a50 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* ConversionUtil_ConvertUnsignedInteger64T_ctor(TargetStruct* self, void* arg1, void* arg2, uint64_t arg3, void* arg4)
{
    self->unk00 = reinterpret_cast<uint64_t>(arg1);
    self->unk08 = reinterpret_cast<uint64_t>(arg2);
    self->unk10 = arg3;
    self->unk18 = reinterpret_cast<uint64_t>(arg4);

    return self;
}
}   // namespace f4m_1426e1a50

// @f4 0x1426e1a60
// ??0Entitlement@Fulfillment@VCCS@bnet@@QEAA@XZ
namespace f4m_1426e1a70 {
struct Cursor_1426e1a70
{
    void* volatile head;    // 0x00
    void* volatile tail;    // 0x08
    void* a;                // 0x10
    void* b;                // 0x18
    volatile char flag;              // 0x20

    void Reset()
    {
        head = 0;
        tail = 0;
        a = 0;
        b = 0;
        flag = 0;
        tail = head;
    }
};

struct Big_1426e1a70
{
    char pad00[8];
    Cursor_1426e1a70 first;             // 0x08
    char pad30[0x68 - 0x30];
    Cursor_1426e1a70 second;            // 0x68
    char pad90[0xe0 - 0x90];
    void* extra;                        // 0xe0
    char extraFlag;                     // 0xe8
    char padE9[0x1e8 - 0xe9];
    Cursor_1426e1a70 third;             // 0x1e8
};

Big_1426e1a70* Fulfillment_Entitlement_ctor(Big_1426e1a70* self)
{
    self->first.Reset();
    self->second.Reset();
    self->extra = 0;
    self->extraFlag = 0;
    self->third.Reset();
    return self;
}
}   // namespace f4m_1426e1a70

// @f4 0x1426e1ae0
// ??1?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@$00@bnet@@QEAA@XZ
namespace f4m_1426e1af0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426e1af0

// @f4 0x1426e1af0
// ??1?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@@detail@bnet@@QEAA@XZ
namespace f4m_1426e1b00 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void detail_Optional_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426e1b00

// @f4 0x1426e1b00
// ??RConvertUnsignedInteger64T@ConversionUtil@bnet@@QEBA_NPEBDAEA_K@Z
namespace f4m_1426e1b10 {
void* ConversionUtil_ConvertUnsignedInteger64T_operator(void* a, void* b, void* c, void* d, bool flag);

// Calls ConversionUtil_ConvertUnsignedInteger64T_operator with a null fourth argument and the flag clear.
void* ConversionUtil_ConvertUnsignedInteger64T_operator_2(void* a, void* b, void* c)
{
    return ConversionUtil_ConvertUnsignedInteger64T_operator(a, b, c, 0, false);
}
}   // namespace f4m_1426e1b10

// @f4 0x1426e1b20
// ?ConvertDetails@Converter@Fulfillment@VCCS@bnet@@SAXAEBVElementNode@4@AEAVDetails@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426e1b30 {
// JSON-to-struct converter of the bnet layer: reads the "type" member of a
// details block, then fills the matching details record. Names are reasoned
// from the strings the function uses.

namespace bnet
{
    class ElementNode
    {
    public:
        enum Type { kNull = 6 };   // guess: a JSON null value

        int eType;
    };
}

struct ParseContext_1426e1b30
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Tagged union: one of two details records is built in place in the storage,
// eType says which one (0 or 1).
struct Details_1426e1b30
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

typedef void (*TypeFn_1426e1b30)();

void FUN_1426e2060();
bool ConversionUtil_ConvertEnumT_operator(ParseContext_1426e1b30* apCtx, const char* apName, TypeFn_1426e1b30 apFn, int* apType, bool abQuiet);
int bnet_ElementNode_GetNode(bnet::ElementNode* apNode, const char* apName, bnet::ElementNode** appResult);
void* impl_Memory_PlacementNew(void* apStorage);   // builds record 0 in place
void* impl_Memory_PlacementNew_2(void* apStorage);   // builds record 1 in place
void Fulfillment_Converter_ConvertEntitlement(const bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog);
void Currency_Converter_ConvertInfo(const bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog);
void detail_FixedString_format(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertDetails" (the name this function gives itself in its error log)
void ConvertDetails(bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog)
{
    ParseContext_1426e1b30 kCtx;
    kCtx.pName = "ConvertDetails";
    kCtx.pNode = apNode;
    kCtx.pErrorOut = apErrorOut;
    kCtx.pLog = apLog;

    {
        int eType;
        if (!ConversionUtil_ConvertEnumT_operator(&kCtx, "type", FUN_1426e2060, &eType, false))
            return;
        apDetails->eType = eType;
    }

    bool bOk;
    switch (apDetails->eType)
    {
    case 0:
        {
            impl_Memory_PlacementNew(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (bnet_ElementNode_GetNode(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                Fulfillment_Converter_ConvertEntitlement(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                detail_FixedString_format(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    case 1:
        {
            impl_Memory_PlacementNew_2(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (bnet_ElementNode_GetNode(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                Currency_Converter_ConvertInfo(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                detail_FixedString_format(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    default:
        bOk = true;
        break;
    }
    if (bOk)
        *apErrorOut = 0;
}
}   // namespace f4m_1426e1b30

// @f4 0x1426e1c60
// ?ConvertEntitlement@Converter@Fulfillment@VCCS@bnet@@SAXAEBVElementNode@4@AEAVEntitlement@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426e1c70 {
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template <size_t N> struct EntitlementString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[N];
};
struct EntitlementsType {
    enum Status { kUnknown };
    uint64_t id;
    EntitlementString<56> name;
    Status status;
    EntitlementString<80> businessId;
    EntitlementString<240> inGameId;
    EntitlementString<40> categoryName;
    bool consumable, stackable;
};
template <class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> VCCS_Fulfillment_StatusStringToEnum(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool ConversionUtil_ConvertEnumT_operator_3(const Conversion*, const char*, Optional<EntitlementsType::Status, 1> (*)(const char*), EntitlementsType::Status&, bool);
extern int bnet_ElementNode_GetString(const ElementNode*, const char*, JsonSubString*);
extern void bnet_JsonSubString_CopyTo(const JsonSubString*, EntitlementString<56>*);
extern void bnet_JsonSubString_CopyTo_2(const JsonSubString*, EntitlementString<80>*);
extern void bnet_JsonSubString_CopyTo_3(const JsonSubString*, EntitlementString<240>*);
extern void bnet_JsonSubString_CopyTo_4(const JsonSubString*, EntitlementString<40>*);
extern bool ConversionUtil_ConvertBoolT_operator(const Conversion*, const char*, bool&, bool);
extern bool ConversionUtil_ConvertUnsignedInteger64T_operator(const Conversion*, const char*, uint64_t&, unsigned, bool);
extern ErrorMessage* detail_FixedString_format(ErrorMessage*, const char*, ...);

static __forceinline void missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    detail_FixedString_format(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
}

// src: string "ConvertEntitlement"
void ConvertEntitlement(const ElementNode* node, EntitlementsType& entitlement, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertEntitlement";
    Conversion convertBool;
    Conversion convertId;
    {
        Conversion convertEnum = { name, node, &result, &errors };
        convertBool = convertEnum;
        convertId = convertEnum;
        if (!ConversionUtil_ConvertEnumT_operator_3(&convertEnum, "status", VCCS_Fulfillment_StatusStringToEnum, entitlement.status, false))
            return;
    }

    {
        JsonSubString value;
        if (bnet_ElementNode_GetString(node, "name", &value) == 0)
            bnet_JsonSubString_CopyTo(&value, &entitlement.name);
        else
            return missing(errors, result, name, "name");
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "business_id", &value))
            bnet_JsonSubString_CopyTo_2(&value, &entitlement.businessId);
    }
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "in_game_id", &value))
            bnet_JsonSubString_CopyTo_3(&value, &entitlement.inGameId);
    }
    if (!ConversionUtil_ConvertBoolT_operator(&convertBool, "stackable", entitlement.stackable, false) ||
        !ConversionUtil_ConvertBoolT_operator(&convertBool, "consumable", entitlement.consumable, false) ||
        !ConversionUtil_ConvertUnsignedInteger64T_operator(&convertId, "id", entitlement.id, 0, false))
        return;
    {
        JsonSubString value;
        if (!bnet_ElementNode_GetString(node, "category_name", &value)) {
            bnet_JsonSubString_CopyTo_4(&value, &entitlement.categoryName);
            result = kSuccess;
        } else {
            missing(errors, result, name, "category_name");
        }
    }
}
}
}   // namespace f4m_1426e1c70

// @f4 0x1426e1e70
// ?ConvertItem@Converter@Fulfillment@VCCS@bnet@@SAXAEBVElementNode@4@AEAVItem@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426e1e80 {
// JSON-to-struct converter of the bnet layer: fills an entitlement item record
// from its JSON node. Names are reasoned from the strings the function uses.

namespace bnet
{
    class ElementNode;
}

// What the field readers need to report errors: the converter name, the JSON
// node, the error code to set and the log.
struct ParseContext_1426e1e80
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// A string value inside the JSON text (not terminated).
struct StringView_1426e1e80
{
    const char* pText;
    uint64_t    uiLength;
};

struct OptionalUInt64_1426e1e80
{
    uint64_t uiValue;
    bool     bHasValue;

    void Set(uint64_t auiValue)
    {
        uiValue = auiValue;
        if (!bHasValue)
            bHasValue = true;
    }
};

// bnet fixed string with 16 bytes of inline storage.
struct FixedString16_1426e1e80
{
    char*       pFirst;
    char*       pLast;
    char*       pEnd;
    uint64_t    uiSize;
    char        aStorage[16];   // inline buffer used for short strings
};

// Tagged union (same layout as the one ConvertDetails fills): one of two
// details records is built in place in the storage, eType says which one.
struct ItemDetails_1426e1e80
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

struct Item_1426e1e80
{
    uint64_t                    uiFulfillmentId;    // 0x000
    FixedString16_1426e1e80     kDeliverableId;     // 0x008
    ItemDetails_1426e1e80       kDetails;           // 0x038
    int32_t                     iQuantity;          // 0x278
    uint32_t                    uiUnknown27C;       // 0x27C: meaning unknown
    bool                        bRepeatable;        // 0x280
    OptionalUInt64_1426e1e80    kDisplayPriority;   // 0x288
};

bool ConversionUtil_ConvertUnsignedInteger64T_operator(ParseContext_1426e1e80* apCtx, const char* apName, uint64_t* apValue, bool abOptional, bool abNullable);
bool ConversionUtil_ConvertIntegerT_operator(ParseContext_1426e1e80* apCtx, const char* apName, int32_t* apValue, bool abOptional);
bool ConversionUtil_ConvertInteger64T_operator(ParseContext_1426e1e80* apCtx, const char* apName, int32_t* apValue, bool abOptional);
int bnet_ElementNode_GetString(bnet::ElementNode* apNode, const char* apName, StringView_1426e1e80* apValue);
void bnet_JsonSubString_CopyTo_5(const StringView_1426e1e80* apValue, FixedString16_1426e1e80* apString);   // unescapes the JSON string
void Fulfillment_Converter_ConvertDetails(bnet::ElementNode* apNode, ItemDetails_1426e1e80* apDetails, uint64_t* apErrorOut, void* apLog);
void detail_FixedString_format(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertItem" (the name this function gives itself in its error log)
void ConvertItem(bnet::ElementNode* apNode, Item_1426e1e80* apItem, uint64_t* apErrorOut, void* apLog)
{
    // One reader context per value type read (bool, int, uint64).
    ParseContext_1426e1e80 kBoolCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext_1426e1e80 kIntCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext_1426e1e80 kCtx = { "ConvertItem", apNode, apErrorOut, apLog };

    if (!ConversionUtil_ConvertUnsignedInteger64T_operator(&kCtx, "fulfillment_id", &apItem->uiFulfillmentId, false, false))
        return;

    StringView_1426e1e80 kDeliverableId = { 0, 0 };
    if (bnet_ElementNode_GetString(apNode, "deliverable_id", &kDeliverableId) == 0)
    {
        bnet_JsonSubString_CopyTo_5(&kDeliverableId, &apItem->kDeliverableId);

        Fulfillment_Converter_ConvertDetails(apNode, &apItem->kDetails, apErrorOut, apLog);
        if (*apErrorOut != 0)
            return;

        int32_t iRepeatable;
        if (!ConversionUtil_ConvertIntegerT_operator(&kBoolCtx, "repeatable", &iRepeatable, false))
            return;
        apItem->bRepeatable = iRepeatable != 0;

        if (!ConversionUtil_ConvertInteger64T_operator(&kIntCtx, "quantity", &apItem->iQuantity, false))
            return;

        uint64_t uiDisplayPriority;
        if (ConversionUtil_ConvertUnsignedInteger64T_operator(&kCtx, "display_priority", &uiDisplayPriority, true, true))
            apItem->kDisplayPriority.Set(uiDisplayPriority);

        *apErrorOut = 0;
        return;
    }

    detail_FixedString_format(apLog, "%s: \"%s\" not found in JSON", "ConvertItem", "deliverable_id");
    *apErrorOut = 0x2000000000005ull;
}
}   // namespace f4m_1426e1e80

// @f4 0x1426e2060
// ?ItemDetailsTypeStringToEnum@?A0x123d16c9@Fulfillment@VCCS@bnet@@YA?AV?$Optional@W4DetailsType@Fulfillment@VCCS@bnet@@$00@4@PEBD@Z
namespace f4m_1426e2070 {
extern "C" int impl_StringUtil_AsciiCaseCompare(const char*, const char*);

struct Result {
    int value;
    uint8_t valid;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* FUN_1426e2060(Result* result, const char* ref)
{
    Scratch scratch;
    scratch.v = 0;

    int cmp = impl_StringUtil_AsciiCaseCompare(ref, "ENTITLEMENT_BY_BUSINESS");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = cmp;
        return result;
    }

    cmp = impl_StringUtil_AsciiCaseCompare(ref, "ENTITLEMENT_BY_ID");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 0;
        return result;
    }

    cmp = impl_StringUtil_AsciiCaseCompare(ref, "CURRENCY");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 1;
        return result;
    }

    result->valid = 0;
    return result;
}
}   // namespace f4m_1426e2070
