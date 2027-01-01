#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include <new>

// @f4 0x1426c5cd0
// ??$?RV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@_N@Z
namespace f4m_1426c5ce0 {
struct ConvertStringT
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct FlagBits
{
    bool value; // +0x0
};

void bnet_JsonSubString_CopyTo(void*, void*);
int bnet_ElementNode_GetString(void*, void*, void*, unsigned char);
bool ConversionUtil_ConvertStringT_Convert(ConvertStringT*, void*, void*, bool);

bool ConversionUtil_ConvertStringT_operator(ConvertStringT* apArg1, void* apArg2, void* apArg3, unsigned char apArg4)
{
    FlagBits flags = {};
    if (apArg4 != 0)
    {
        StackObj20 tmp;
        tmp.m0 = 0;
        tmp.m8 = 0;
        if (bnet_ElementNode_GetString(apArg1->m8, apArg2, &tmp, apArg4) == 0)
        {
            bnet_JsonSubString_CopyTo(&tmp, apArg3);
            return true;
        }
        return false;
    }
    return ConversionUtil_ConvertStringT_Convert(apArg1, apArg2, apArg3, flags.value);
}
}   // namespace f4m_1426c5ce0

// @f4 0x1426c5d30
// ??$?RV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@_N@Z
namespace f4m_1426c5d40 {
// 16-byte value filled by the JSON lookup (zero-initialized before the call).
struct Pair_1426c5d40 { uint64_t a; uint64_t b; };

int bnet_ElementNode_GetString(void* inner, void* a, Pair_1426c5d40* out);
void bnet_JsonSubString_CopyTo_2(Pair_1426c5d40* p, void* b);

// Empty tag passed by value: ConversionUtil_ConvertStringT_Convert_2 (the "required field" reader that logs
// "%s: \"%s\" not found in JSON") never reads its 4th argument, and the caller passes an
// arbitrary register byte for it, as MSVC does for an empty class argument.
struct Tag_1426c5180 {};

struct Owner_1426c5d40
{
    char pad00[8];
    void* inner;        // 0x08
    bool ConversionUtil_ConvertStringT_Convert_2(void* a, void* b, Tag_1426c5180 tag);
    bool ConversionUtil_ConvertStringT_operator_2(void* a, void* b, bool optional);
};

bool Owner_1426c5d40::ConversionUtil_ConvertStringT_operator_2(void* a, void* b, bool optional)
{
    if (optional)
    {
        Pair_1426c5d40 tmp = { 0, 0 };
        if (bnet_ElementNode_GetString(inner, a, &tmp) == 0)
        {
            bnet_JsonSubString_CopyTo_2(&tmp, b);
            return true;
        }
        return false;
    }
    return ConversionUtil_ConvertStringT_Convert_2(a, b, Tag_1426c5180());
}
}   // namespace f4m_1426c5d40

// @f4 0x1426c5db0
// ??$Convert@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CA@$00$00V?$StdAlloca
namespace f4m_1426c5dc0 {
struct EscapedStringView {
    uint64_t a;
    uint64_t b;
};
extern "C" int bnet_ElementNode_GetString(void* p, void* key, EscapedStringView* out);
void UnescapeString(const EscapedStringView* view, void* out);
bool ConversionUtil_ConvertStringT_Convert_3(void** self, void* key, void* out) {
    EscapedStringView view = {0, 0};
    if (bnet_ElementNode_GetString(self[1], key, &view) == 0) {
        UnescapeString(&view, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c5dc0

// @f4 0x1426c5e00
// ??$Convert@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0EA@$00$00V?$StdAlloca
namespace f4m_1426c5e10 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_2(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_Convert_4(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_2(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c5e10

// @f4 0x1426c5e50
// ??$Convert@V?$FixedString@$0GA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0GA@$00$00V?$StdAlloc
namespace f4m_1426c5e60 {
struct JsonObject;
struct JsonReaderLog;
struct DecodedText;

struct TextView
{
    const char* data;
    size_t size;
};

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    JsonObject* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, TextView* text);
void bnet_JsonSubString_CopyTo_3(const TextView* text, DecodedText* destination);
void detail_FixedString_format(JsonReaderLog* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_5(JsonReader* reader, const char* key, DecodedText* destination)
{
    TextView text = { 0, 0 };
    if (bnet_ElementNode_GetString(reader->object, key, &text) == 0)
    {
        bnet_JsonSubString_CopyTo_3(&text, destination);
        return true;
    }

    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426c5e60

// @f4 0x1426c5ee0
// ??$Create@VBeamUserData@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VBeamUserData@bnet@@@2@PEAVBeamUserData@2@@Z
namespace f4m_1426c5ef0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_1426c5ef0

// @f4 0x1426c5f20
// ??$Delete@VBeamUserData@bnet@@@Memory@_impl@bnet@@SAXPEAVBeamUserData@2@@Z
namespace f4m_1426c5f30 {
extern void* DAT_1465a34c0;

void bnet_BeamUserData_dtor(void* apArg1);

void impl_Memory_Delete(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_BeamUserData_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c5f30

// @f4 0x1426c5f50
// ??$Deleter@VBeamUserData@bnet@@@Memory@_impl@bnet@@SAXPEAVBeamUserData@2@@Z
namespace f4m_1426c5f60 {
extern void* DAT_1465a34c0;

void bnet_BeamUserData_dtor(void* apArg1);

void impl_Memory_Deleter(void* apArg1)
{
    if (apArg1 != 0)
    {
        bnet_BeamUserData_dtor(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c5f60

// @f4 0x1426c5f80
// ??$New@VBeamUserData@bnet@@@Memory@_impl@bnet@@SAPEAVBeamUserData@2@XZ
namespace f4m_1426c5f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x44f];
    unsigned int m470; // +0x470
    uint8_t pad474[0x4];
    void* __restrict m478; // +0x478
    void* m480; // +0x480
    void* m488; // +0x488
    void* m490; // +0x490
    unsigned char m498; // +0x498
    uint8_t pad499[0x27];
    void* m4c0; // +0x4c0
    void* m4c8; // +0x4c8
    void* m4d0; // +0x4d0
    void* m4d8; // +0x4d8
    unsigned char m4e0; // +0x4e0
};

extern Object* (*impl_Memory_s_allocator)(int);

static inline void Help_1(Object*& ret_p2, Object*& result)
{
    ret_p2 = result;
}

Object* impl_Memory_New()
{
    Object* ret_p2;
    Object* result = (Object*)impl_Memory_s_allocator(0x520);
    if (result != 0)
    {
        result->m0 = 0;
        (&result->m8)[0] = 0;
        result->m10 = 0;
        (&result->m18)[0] = 0;
        (&result->m20)[0] = 0;
        result->m8 = result->m0;
        result->m470 = 6;
        result->m478 = 0;
        result->m480 = 0;
        (&result->m488)[0] = 0;
        result->m490 = 0;
        result->m498 = 0;
        (&result->m480)[0] = result->m478;
        result->m4c0 = 0;
        (&result->m4c8)[0] = 0;
        result->m4d0 = 0;
        result->m4d8 = 0;
        result->m4e0 = 0;
        (&result->m4c8)[0] = result->m4c0;
        { {
            Object*& ret_p2_in1 = ret_p2;
            Object*& result_in1 = result;
            ret_p2_in1 = result_in1;
        } goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426c5f90

// @f4 0x1426c6110
// ??1BeamUserData@bnet@@QEAA@XZ
namespace f4m_1426c6120 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void bnet_BeamUserData_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x4c0);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4c8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x4d0) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x478);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x478) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x480) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x488) = static_cast<uint64_t>(0);
    }
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value931 == 0)) {
        DAT_1465a34c0(value931);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1426c6120

// @f4 0x1426c61b0
// ??_GBeamUserData@bnet@@QEAAPEAXI@Z
namespace f4m_1426c61c0 {
void bnet_BeamUserData_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426c61b0(void* apArg1, int apArg2)
{
    bnet_BeamUserData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426c61c0

// @f4 0x1426c61e0
// ?ConvertAccountInfoResult@UserConverter@bnet@@SAXAEBVElementNode@2@AEAVAccountInfoResult@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426c61f0 {
// src: reasoned (a JSON value handle: document node and allocator, empty until a lookup fills it)
struct JsonValue
{
    JsonValue() : pNode(0), pDocument(0) {}

    void* pNode;
    void* pDocument;
};

struct JsonObject;
struct ErrorString;

// src: reasoned (the request result code: 0 is success)
typedef unsigned __int64 ResultCode;
const ResultCode RESULT_JSON_FIELD_MISSING = 0x2000000000005ULL;

// src: reasoned (account fields filled from the JSON; their string types are not known yet)
struct AccountInfo
{
    unsigned char id[0x48];             // 00
    unsigned char username[0x60];       // 48
    unsigned char emailAddress[0x80];   // a8
    bool verified;                      // 128
};

// src: reasoned (what the optional-field readers need to report an error)
struct ConvertContext
{
    const char* pFunction;
    const JsonObject* pJson;
    ResultCode* pResult;
    ErrorString* pError;
};

int bnet_ElementNode_GetString(const JsonObject* json, const char* key, JsonValue* value);   // finds a member
void bnet_JsonSubString_CopyTo_4(const JsonValue* value, void* id);
void bnet_JsonSubString_CopyTo_2(const JsonValue* value, void* username);
void bnet_JsonSubString_CopyTo_3(const JsonValue* value, void* emailAddress);
void ConversionUtil_ConvertBoolT_operator(const ConvertContext* context, const char* key, bool* value, bool required);
void detail_FixedString_format(ErrorString* error, const char* format, ...);

// src: string in the executable ("ConvertAccountInfoResult", the function name its error messages carry)
// Converts the JSON answer of an account-info request into AccountInfo; a missing required field sets the error.
void ConvertAccountInfoResult(const JsonObject* json, AccountInfo* info, ResultCode* result, ErrorString* error)
{
    *result = 0;
    const char* function = "ConvertAccountInfoResult";
    ConvertContext context = { function, json, result, error };
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "id", &value) == 0)
            bnet_JsonSubString_CopyTo_4(&value, info->id);
        else
        {
            detail_FixedString_format(error, "%s: \"%s\" not found in JSON", function, "id");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "username", &value) == 0)
            bnet_JsonSubString_CopyTo_2(&value, info->username);
        else
        {
            detail_FixedString_format(error, "%s: \"%s\" not found in JSON", function, "username");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    {
        JsonValue value;
        if (bnet_ElementNode_GetString(json, "email_address", &value) == 0)
            bnet_JsonSubString_CopyTo_3(&value, info->emailAddress);
        else
        {
            detail_FixedString_format(error, "%s: \"%s\" not found in JSON", function, "email_address");
            *result = RESULT_JSON_FIELD_MISSING;
            return;
        }
    }
    ConversionUtil_ConvertBoolT_operator(&context, "verified", &info->verified, false);
}
}   // namespace f4m_1426c61f0
