#include "f4_common.h"
#include <stdexcept>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <algorithm>

// @f4 0x1426d7a90
// ??$?4VInfo@Currency@VCCS@bnet@@@?$Optional@VInfo@Currency@VCCS@bnet@@$00@bnet@@QEAAAEAV01@$$QEAVInfo@Currency@VCCS@1@@Z
namespace f4m_1426d7aa0 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional_1426d7aa0::assign); StringRecord_142611f30's copy constructor is from the shared map.

struct StringRecord_142611f30 {
    char data[0xd8];
    StringRecord_142611f30(const StringRecord_142611f30& other);
    ~StringRecord_142611f30();
};

void Currency_Info_op_assign(StringRecord_142611f30* self, const StringRecord_142611f30& other);

inline void construct(StringRecord_142611f30* where, const StringRecord_142611f30& value)
{
    ::new ((void*)where) StringRecord_142611f30(value);
}

struct Optional_1426d7aa0 {
    StringRecord_142611f30 value;
    bool set;
    Optional_1426d7aa0& assign(const StringRecord_142611f30& other);
};

Optional_1426d7aa0& Optional_1426d7aa0::assign(const StringRecord_142611f30& other)
{
    if (set) {
        Currency_Info_op_assign(&value, other);
    } else {
        construct(&value, other);
        set = true;
    }
    return *this;
}
}   // namespace f4m_1426d7aa0

// @f4 0x1426d7ae0
// ??$?4VInfo@Currency@VCCS@bnet@@@?$Optional@VInfo@Currency@VCCS@bnet@@@detail@bnet@@QEAAAEAV012@$$QEAVInfo@Currency@VCCS@2@@Z
namespace f4m_1426d7af0 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional_1426d7af0::assign; the same code as 1426d7aa0); StringRecord_142611f30's copy constructor is from the shared map.

struct StringRecord_142611f30 {
    char data[0xd8];
    StringRecord_142611f30(const StringRecord_142611f30& other);
    ~StringRecord_142611f30();
};

void Currency_Info_op_assign(StringRecord_142611f30* self, const StringRecord_142611f30& other);

inline void construct(StringRecord_142611f30* where, const StringRecord_142611f30& value)
{
    ::new ((void*)where) StringRecord_142611f30(value);
}

struct Optional_1426d7af0 {
    StringRecord_142611f30 value;
    bool set;
    Optional_1426d7af0& assign(const StringRecord_142611f30& other);
};

Optional_1426d7af0& Optional_1426d7af0::assign(const StringRecord_142611f30& other)
{
    if (set) {
        Currency_Info_op_assign(&value, other);
    } else {
        construct(&value, other);
        set = true;
    }
    return *this;
}
}   // namespace f4m_1426d7af0

// @f4 0x1426d7b50
// ??$?RVInfo@Currency@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVInfo@Currency@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_imp
namespace f4m_1426d7b60 {
int32_t bnet_ElementNode_GetNode(void* table, void* key, void** found); // 0 when found

// src: reasoned (a lookup context: the table and two out values)
struct Lookup_1426d7b60
{
    bool ConversionUtil_ConvertNodeT_operator(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument);

    uint64_t unk00;
    void*    table;  // 0x08
    void**   result; // 0x10
    void*    extra;  // 0x18
};

// Finds the key and runs the visitor on it; true when the visitor left the result empty.
bool Lookup_1426d7b60::ConversionUtil_ConvertNodeT_operator(void* key, void (*visit)(void* found, void* argument, void** a, void* b), void* argument)
{
    void* found;
    if (bnet_ElementNode_GetNode(table, key, &found) == 0)
    {
        visit(found, argument, result, extra);
        return *result ? false : true;
    }
    return false;
}
}   // namespace f4m_1426d7b60

// @f4 0x1426d7bc0
// ??$?RVInfo@Currency@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVInfo@Currency@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_imp
namespace f4m_1426d7bd0 {
// ConversionUtil_ConvertNodeT_operator_2: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_2(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426d7bd0

// @f4 0x1426d7c70
// ??$Convert@V?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0BA@$00$0A@V?$StdAll
namespace f4m_1426d7c80 {
// ConversionUtil_ConvertStringT_Convert: reads field a_key from a JSON object into a_out. When the field is missing,
// logs "<reader>: "<key>" not found in JSON" and records error 0x2000000000005.

struct JsonValue
{
    void* type;
    void* data;
};

struct JsonObject;
struct JsonLog;

int bnet_ElementNode_GetString(JsonObject* a_object, const char* a_key, JsonValue* a_value);
void bnet_JsonSubString_CopyTo(JsonValue* a_value, void* a_out);
void detail_FixedString_format(JsonLog* a_log, const char* a_format, ...);

struct JsonFieldReader
{
    bool ConversionUtil_ConvertStringT_Convert(const char* a_key, void* a_out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    JsonLog* log;
};

bool JsonFieldReader::ConversionUtil_ConvertStringT_Convert(const char* a_key, void* a_out)
{
    JsonValue value;
    value.type = 0;
    value.data = 0;
    if (bnet_ElementNode_GetString(object, a_key, &value) == 0) {
        bnet_JsonSubString_CopyTo(&value, a_out);
        return true;
    }
    detail_FixedString_format(log, "%s: \"%s\" not found in JSON", name, a_key);
    *error = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426d7c80

// @f4 0x1426d7d00
// ??$Convert@V?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0DOI@$00$0A@V?$StdA
namespace f4m_1426d7d10 {
struct JsonObject;
struct JsonReaderLog;
struct JsonValue
{
    void* data;
    void* owner;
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

int bnet_ElementNode_GetString(JsonObject* object, const char* key, JsonValue* value);
void bnet_JsonSubString_CopyTo_2(JsonValue* value, void* destination);
void detail_FixedString_format(JsonReaderLog* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_2(JsonReader* reader, const char* key, void* destination)
{
    JsonValue value = { 0, 0 };
    if (!bnet_ElementNode_GetString(reader->object, key, &value))
    {
        bnet_JsonSubString_CopyTo_2(&value, destination);
        return true;
    }

    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426d7d10

// @f4 0x1426d7d90
// ??$CopyTo@V?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426d7da0 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_1426d7da0

// @f4 0x1426d7e40
// ??$CopyTo@V?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426d7e50 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_2(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_2(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_2(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_2(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = bnet_JsonSubString_GetSpecialChar(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        detail_FixedString_Append_2(output, &value, 1);
    }
}
}   // namespace f4m_1426d7e50

// @f4 0x1426d8280
// ?ConvertAssociatedMedia@Converter@VCCS@bnet@@SAXAEBVElementNode@3@AEAVAssociatedMedia@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426d8290 {
struct CallContext_1426d8290 {
    const char* name;         
    void* object;             
    uint64_t* errorCode;      
    void* errorContext;       
};

struct JsonValue_1426d8290 {
    uint64_t unk00;           
    uint64_t unk08;           
};

struct MediaResult_1426d8290 {
    int32_t mediaId;          
    uint8_t unk04[4];         
    uint64_t unk08;           
    uint8_t unk10[0xe0];      
    uint64_t unkF0;           
};

extern const char DAT_1430782b0[];
extern const char DAT_143053828[];
extern const char DAT_1430782c8[];
extern const char DAT_143078304[];
extern const char DAT_14306a278[];
extern const char DAT_142ec6cc8[];

bool ConversionUtil_ConvertInteger64T_operator(CallContext_1426d8290* context, const char* key, int64_t* value, int flags);
void detail_FixedString_format(void* errorContext, const char* format, ...);
int bnet_ElementNode_GetString(void* object, const char* key, JsonValue_1426d8290* value);
void bnet_JsonSubString_CopyTo_3(JsonValue_1426d8290* value, uint64_t* out);
void bnet_JsonSubString_CopyTo_2(JsonValue_1426d8290* value, uint64_t* out);

void VCCS_Converter_ConvertAssociatedMedia(void* object, MediaResult_1426d8290* result, uint64_t* errorCode, void* errorContext)
{
    CallContext_1426d8290 context = { DAT_1430782b0, object, errorCode, errorContext };
    *errorCode = 0;

    int64_t value = 0;
    if (!ConversionUtil_ConvertInteger64T_operator(&context, DAT_143053828, &value, 0))
        return;

    if (value < 0) {
        *errorCode = 0x2000000000006ULL;
        detail_FixedString_format(errorContext, DAT_1430782c8, value);
        return;
    }

    result->mediaId = (int32_t)value;

    JsonValue_1426d8290 parsed = { 0, 0 };
    if (bnet_ElementNode_GetString(object, DAT_143078304, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_3(&parsed, &result->unk08);
    } else {
        detail_FixedString_format(errorContext, DAT_14306a278, DAT_1430782b0, DAT_143078304);
        *errorCode = 0x2000000000005ULL;
        return;
    }

    parsed.unk00 = 0;
    parsed.unk08 = 0;
    if (bnet_ElementNode_GetString(object, DAT_142ec6cc8, &parsed) == 0) {
        bnet_JsonSubString_CopyTo_2(&parsed, &result->unkF0);
    } else {
        detail_FixedString_format(errorContext, DAT_14306a278, DAT_1430782b0, DAT_142ec6cc8);
        *errorCode = 0x2000000000005ULL;
        return;
    }
}
}   // namespace f4m_1426d8290

// @f4 0x1426d83d0
// ?ConvertInfo@Converter@Currency@VCCS@bnet@@SAXAEBVElementNode@4@AEAVInfo@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426d83e0 {
struct Result_1426d83e0
{
    uint64_t status;
};

struct ConvertInfo_1426d83e0
{
    uint8_t name[0x30];
    uint8_t type[0x30];
    uint32_t currencyId;
    uint8_t pad64[4];
    uint8_t externalId[0x30];
};

struct JsonContext_1426d83e0
{
    const char* objectName;
    void* json;
    Result_1426d83e0* result;
    void* reporter;
};

struct JsonValue_1426d83e0
{
    uint64_t data0;
    uint64_t data1;
    JsonContext_1426d83e0 context;
};

extern const char DAT_143078388[1];
extern const char DAT_1430783a0[1];
extern const char DAT_1430783b0[1];
extern const char DAT_143067f18[1];
extern const char DAT_1430783c0[1];
extern const char DAT_143067f28[1];
extern const char DAT_14306a278[1];

extern "C" void detail_FixedString_format(void* reporter, const char* format, ...);
extern "C" int bnet_ElementNode_GetString(void* json, const char* key, JsonValue_1426d83e0* value);
extern "C" void bnet_JsonSubString_CopyTo(JsonValue_1426d83e0* value, void* target);
extern "C" bool ConversionUtil_ConvertInteger64T_operator(JsonContext_1426d83e0* context, const char* key, uint64_t* out, int defaultValue);
extern "C" void bnet_JsonSubString_CopyTo_4(JsonValue_1426d83e0* value, void* target);

void Currency_Converter_ConvertInfo(void* json, ConvertInfo_1426d83e0* info, Result_1426d83e0* result, void* reporter)
{
    JsonValue_1426d83e0 value;
    value.context.objectName = DAT_143078388;
    value.context.json = json;
    value.context.result = result;
    value.context.reporter = reporter;
    value.data0 = 0;
    value.data1 = 0;

    if (bnet_ElementNode_GetString(json, DAT_1430783a0, &value) == 0)
    {
        bnet_JsonSubString_CopyTo(&value, info->name);

        value.data0 = 0;
        value.data1 = 0;
        if (bnet_ElementNode_GetString(json, DAT_1430783b0, &value) == 0)
        {
            bnet_JsonSubString_CopyTo(&value, (uint8_t*)info + 0x30);

            uint64_t currencyId = 0;
            if (ConversionUtil_ConvertInteger64T_operator(&value.context, DAT_143067f18, &currencyId, 0))
            {
                if ((int64_t)currencyId < 0)
                {
                    result->status = 0x2000000000006ULL;
                    detail_FixedString_format(reporter, DAT_1430783c0, (int64_t)currencyId);
                }
                else
                {
                    info->currencyId = (uint32_t)currencyId;

                    value.data0 = 0;
                    value.data1 = 0;
                    if (bnet_ElementNode_GetString(json, DAT_143067f28, &value) == 0)
                    {
                        bnet_JsonSubString_CopyTo_4(&value, (uint8_t*)info + 0x68);
                        result->status = 0;
                        return;
                    }
                    detail_FixedString_format(reporter, DAT_14306a278, DAT_143078388, DAT_143067f28);
                    result->status = 0x2000000000005ULL;
                    return;
                }
                return;
            }
            return;
        }
        detail_FixedString_format(reporter, DAT_14306a278, DAT_143078388, DAT_1430783b0);
        result->status = 0x2000000000005ULL;
        return;
    }
    detail_FixedString_format(reporter, DAT_14306a278, DAT_143078388, DAT_1430783a0);
    result->status = 0x2000000000005ULL;
}
}   // namespace f4m_1426d83e0

// @f4 0x1426d8820
// ?append@?$FixedString@D$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426d8830 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426d8830

// @f4 0x1426d8840
// ?append@?$FixedString@D$0DOI@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426d8850 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append_2(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426d8850
