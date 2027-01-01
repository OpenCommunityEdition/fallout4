#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>
#include <new>
#include <windows.h>
#include <vector>

// @f4 0x1426c8680
// ??$?RV?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOption
namespace f4m_1426c8690 {
struct JsonParser;
struct TextBuffer;
struct JsonReader
{
    const void* readerState;
    JsonParser* parser;
};
struct TextView
{
    const char* data;
    size_t size;
};

int32_t bnet_ElementNode_GetString(JsonParser* parser, const char* key, TextView* text);
void bnet_JsonSubString_CopyTo(const TextView* text, TextBuffer* decoded);

bool ConversionUtil_ConvertStringT_operator(const JsonReader* reader, const char* key, TextBuffer* decoded)
{
    TextView text = {};
    if (bnet_ElementNode_GetString(reader->parser, key, &text) == 0)
    {
        bnet_JsonSubString_CopyTo(&text, decoded);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c8690

// @f4 0x1426c86e0
// ??$?RV?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOptionalT@
namespace f4m_1426c86f0 {
struct Reader;
struct Record
{
    void* data;
    size_t size;
};

struct RecordReader
{
    void* dispatch;
    Reader* reader;
};

int bnet_ElementNode_GetString(Reader* reader, uint32_t recordIndex, Record* record);
void bnet_JsonSubString_CopyTo_2(Record* record, void* output);

bool ConversionUtil_ConvertStringT_operator_2(RecordReader* source, uint32_t recordIndex, void* output)
{
    Record record = {};
    if (bnet_ElementNode_GetString(source->reader, recordIndex, &record) == 0)
    {
        bnet_JsonSubString_CopyTo_2(&record, output);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c86f0

// @f4 0x1426c8750
// ??$?RV?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOptionalT@
namespace f4m_1426c8760 {
// A borrowed byte range: not owned, just a pointer and a count.
struct StringRange {
    const char* data;
    uintptr_t length;
};

class LookupTable {
public:
    void* unk00;
    void* unk08;

    bool ConversionUtil_ConvertStringT_operator_3(const char* key, void* dest);
};

int bnet_ElementNode_GetString(void* table, const char* key, StringRange* out);
void bnet_JsonSubString_CopyTo_3(const StringRange* src, void* dest);

bool LookupTable::ConversionUtil_ConvertStringT_operator_3(const char* key, void* dest)
{
    StringRange range = {};
    if (bnet_ElementNode_GetString(unk08, key, &range) == 0)
    {
        bnet_JsonSubString_CopyTo_3(&range, dest);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c8760

// @f4 0x1426c87b0
// ??$?RV?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAHAEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAll
namespace f4m_1426c87c0 {
void ConversionUtil_ConvertArrayT_operator(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void ConversionUtil_ConvertArrayT_operator_2(void* first, void* second, void* third, void* fourth)
{
    ConversionUtil_ConvertArrayT_operator(first, second, third, fourth, 1);
}
}   // namespace f4m_1426c87c0

// @f4 0x1426c8960
// ??$?RVCategory@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVCategory@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAl
namespace f4m_1426c8970 {
// ConversionUtil_ConvertNodeT_operator: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8970

// @f4 0x1426c89f0
// ??$?RVCategory@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVCategory@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAl
namespace f4m_1426c8a00 {
struct JsonValue
{
    int32_t type;
};

struct ReadStatus
{
    uint64_t code;
};

struct JsonReader
{
    const char* path;
    const JsonValue* object;
    ReadStatus* status;
    void* diagnostics;
};

typedef bool (*ReadProperty)(const JsonValue*, void*, ReadStatus*, void*);

int bnet_ElementNode_GetNode(const JsonValue* object, const char* key, const JsonValue** value);
void detail_FixedString_format(void* diagnostics, const char* format, ...);

bool ConversionUtil_ConvertNodeT_operator_2(JsonReader* reader, const char* key, ReadProperty read,
                   void* destination, bool optional, bool ignoreNull)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, key, &value) == 0)
    {
        if (!ignoreNull || value->type != 6)
            return read(value, destination, reader->status, reader->diagnostics);
    }
    else if (!optional)
    {
        detail_FixedString_format(reader->diagnostics, "%s: \"%s\" not found in JSON", reader->path, key);
        reader->status->code = 0x0002000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426c8a00

// @f4 0x1426c8a90
// ??$?RVEntitlement@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVEntitlement@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$
namespace f4m_1426c8aa0 {
// Converts a named entitlement node by handing it to a caller-supplied
// conversion callback; reports a descriptive parse failure when the node
// cannot be found in the owning JSON document.

struct ElementNode;
struct FixedStringBuffer;

extern "C" {
// src: reasoned
int bnet_ElementNode_GetNode(ElementNode* node, const char* name, ElementNode*& out);
void detail_FixedString_format(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);
extern const char DAT_14306a278[];
}

// src: reasoned
struct BNetError
{
    unsigned __int64 code;
};

// src: reasoned
struct ConversionContext
{
    const char* readerName;
    ElementNode* node;
    BNetError* status;
    FixedStringBuffer* message;
};

bool ConversionUtil_ConvertNodeT_operator_3(ConversionContext* self, const char* fieldName,
                   void (*convert)(void*, void*, BNetError*, FixedStringBuffer*),
                   void* value)
{
    ElementNode* node;

    if (bnet_ElementNode_GetNode(self->node, fieldName, node) == 0)
    {
        convert(node, value, self->status, self->message);
        return self->status->code != 0 ? false : true;
    }

    detail_FixedString_format(self->message, DAT_14306a278, self->readerName, fieldName);
    self->status->code = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426c8aa0

// @f4 0x1426c8b20
// ??$?RVEntitlement@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVEntitlement@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$
namespace f4m_1426c8b30 {
// ConversionUtil_ConvertNodeT_operator_4: reads one named member of a JSON object through a reader function. When the member is found it is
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
    bool ConversionUtil_ConvertNodeT_operator_4(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_4(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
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
}   // namespace f4m_1426c8b30

// @f4 0x1426c8bd0
// ??$?RVFranchise@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVFranchise@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$Std
namespace f4m_1426c8be0 {
// ConversionUtil_ConvertNodeT_operator_5: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_5(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_5(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8be0

// @f4 0x1426c8c60
// ??$?RVFranchise@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVFranchise@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$Std
namespace f4m_1426c8c70 {
// ConversionUtil_ConvertNodeT_operator_6: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_6(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_6(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8c70

// @f4 0x1426c8d00
// ??$?RVProduct@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVProduct@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllo
namespace f4m_1426c8d10 {
// ConversionUtil_ConvertNodeT_operator_7: reads one required member of a JSON object through a reader function. When the member is found it is
// handed to the reader and the reader's answer is returned; when it is missing, a "not found" message is reported and
// the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_7(const char* key, ReadFunction read, void* out);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_7(const char* key, ReadFunction read, void* out)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
        return read(value, out, error, messages);
    detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
    *error = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c8d10

// @f4 0x1426c8d90
// ??$?RVProduct@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVProduct@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllo
namespace f4m_1426c8da0 {
// ConversionUtil_ConvertNodeT_operator_8: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_8(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_8(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8da0

// @f4 0x1426c8e30
// ??$?RVPublisher@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVPublisher@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$Std
namespace f4m_1426c8e40 {
struct JsonValue;
struct JsonReaderLog;

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    const JsonValue* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

typedef bool (*ReadProperty)(const JsonValue* value, void* destination,
                             JsonReadError* error, JsonReaderLog* log);

int bnet_ElementNode_GetNode(const JsonValue* object, const char* key, const JsonValue** value);
void detail_FixedString_format(JsonReaderLog* log, const char* format, ...);

bool ConversionUtil_ConvertNodeT_operator_9(JsonReader* reader, const char* key, ReadProperty read, void* destination)
{
    const JsonValue* value;
    if (bnet_ElementNode_GetNode(reader->object, key, &value) == 0)
    {
        return read(value, destination, reader->error, reader->log);
    }

    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426c8e40

// @f4 0x1426c8ec0
// ??$?RVPublisher@EntitlementsType@bnet@@V012@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6A_NAEBVElementNode@2@AEAVPublisher@EntitlementsType@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$Std
namespace f4m_1426c8ed0 {
// ConversionUtil_ConvertNodeT_operator_10: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the reader's answer is returned;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef bool (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int bnet_ElementNode_GetNode(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void detail_FixedString_format(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool ConversionUtil_ConvertNodeT_operator_10(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::ConversionUtil_ConvertNodeT_operator_10(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (bnet_ElementNode_GetNode(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        return read(value, out, error, messages);
    }
    if (!optional)
    {
        detail_FixedString_format(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426c8ed0

// @f4 0x1426c8f60
// ??$?RW4Status@EntitlementsType@bnet@@@ConvertEnumT@ConversionUtil@bnet@@QEBA_NPEBDP6A?AV?$Optional@W4Status@EntitlementsType@bnet@@$00@2@0@ZAEAW4Status@EntitlementsType@2@@Z
namespace f4m_1426c8f70 {
struct Arg;
void ConversionUtil_ConvertEnumT_operator(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void ConversionUtil_ConvertEnumT_operator_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    ConversionUtil_ConvertEnumT_operator(a, b, c, d, false);
}
}   // namespace f4m_1426c8f70

// @f4 0x1426c91f0
// ??$Convert@V?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0BAA@$0A@$00V?$StdAl
namespace f4m_1426c9200 {
uint64_t bnet_ElementNode_GetString(uint64_t, uint64_t, uint64_t);
uint64_t bnet_JsonSubString_CopyTo(uint64_t, uint64_t);

uint8_t ConversionUtil_ConvertStringT_Convert(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = static_cast<uint64_t>(0);
    const uint64_t callResult1 = bnet_ElementNode_GetString(value1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult1) != 0)) {
        bnet_JsonSubString_CopyTo(reinterpret_cast<uintptr_t>(&localState1), arg3);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1426c9200

// @f4 0x1426c9240
// ??$Convert@V?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CB@$00$00V?$StdAlloca
namespace f4m_1426c9250 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_2(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_Convert_2(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_2(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c9250

// @f4 0x1426c9290
// ??$Convert@V?$FixedString@$0CB@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CB@$00$00V?$StdAlloc
namespace f4m_1426c92a0 {
// ConversionUtil_ConvertStringT_Convert_3: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_2. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_2(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_3(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_2(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c92a0

// @f4 0x1426c9320
// ??$Convert@V?$FixedString@$0DC@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0DC@$00$00V?$StdAlloc
namespace f4m_1426c9330 {
// ConversionUtil_ConvertStringT_Convert_4: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_4. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_4(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_4(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_4(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c9330

// @f4 0x1426c93b0
// ??$Convert@V?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0DC@$00$0A@V?$StdAll
namespace f4m_1426c93c0 {
// ConversionUtil_ConvertStringT_Convert_5: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_5. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_5(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_5(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_5(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c93c0

// @f4 0x1426c9440
// ??$Convert@V?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0FA@$00$00V?$StdAlloca
namespace f4m_1426c9450 {
struct HuntContext {
    uint64_t node;
    uint64_t key;
};

struct LockOwner {
    uint64_t reserved;
    void* mutex;
};

int bnet_ElementNode_GetString(void* owner, void* value, HuntContext* out);
void bnet_JsonSubString_CopyTo_3(HuntContext* context, void* value);

bool ConversionUtil_ConvertStringT_Convert_6(LockOwner* owner, void* value, void* callback)
{
    HuntContext context = {};
    if (!bnet_ElementNode_GetString(owner->mutex, value, &context)) {
        bnet_JsonSubString_CopyTo_3(&context, callback);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c9450

// @f4 0x1426c9490
// ??$Convert@V?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0MI@$00$00V?$StdAlloc
namespace f4m_1426c94a0 {
// ConversionUtil_ConvertStringT_Convert_7: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_6. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_6(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int bnet_ElementNode_GetString(JsonObject* object, const char* key, EscapedStringView* view);
void detail_FixedString_format(Log* log, const char* format, ...);

bool ConversionUtil_ConvertStringT_Convert_7(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo_6(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c94a0

// @f4 0x1426c9520
// ??$CopyTo@V?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426c9530 {
// src: string in the executable ("Source is bigger than available space on buffer")

struct SourceText_1426c9530
{
    const char* text;
    uint64_t length;
};

struct OutputBuffer_1426c9530
{
    uint64_t unk00;
    uint64_t length;
    char data[256];
};

namespace bnet
{
enum LoggerSeverity
{
    LOG_SEV_NONE = 0,
    LOG_SEV_ERROR = 4
};

class BdkMemoryLogT;

class Logger
{
public:
    template <class T>
    static void Log(LoggerSeverity severity, const char* format, ...);
};
}

extern uint64_t bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern "C" char DAT_1430383c0[];

extern "C" uint64_t impl_StringUtil_UTF16toUTF8(const char* text, int count, OutputBuffer_1426c9530* output);
extern "C" uint8_t bnet_JsonSubString_GetSpecialChar(uint8_t ch);

void bnet_JsonSubString_CopyTo(const SourceText_1426c9530* source, OutputBuffer_1426c9530* output)
{
    const char* current = source->text;
    const char* end = source->text + source->length;
    bool escaped = false;

    for (; current != end; ++current)
    {
        uint8_t ch;

        if (escaped)
        {
            ch = *current;
            if (ch == 'u')
            {
                uint64_t consumed = impl_StringUtil_UTF16toUTF8(current - 1, 6, output);
                current -= 2;
                current += consumed;
                escaped = false;
                continue;
            }
            escaped = false;
            ch = bnet_JsonSubString_GetSpecialChar(ch);
        }
        else
        {
            if (*current == '\\')
            {
                escaped = true;
                continue;
            }
            ch = *current;
        }

        uint64_t one = 1;

        if (output->length + 1 > 255)
        {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::LOG_SEV_ERROR, DAT_1430383c0,
                    "Source is bigger than available space on buffer");
        }

        uint64_t available = 255 - output->length;
        uint64_t& count = (available > 1) ? one : available;
        memcpy(output->data + output->length, &ch, count);
        output->length += count;
        output->data[output->length] = 0;
    }
}
}   // namespace f4m_1426c9530

// @f4 0x1426c9650
// ??$CopyTo@V?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426c9660 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_2(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_5(TextSpan* text, void* output)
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
        detail_FixedString_Append(output, &value, 1);
    }
}
}   // namespace f4m_1426c9660

// @f4 0x1426c9700
// ??$CopyTo@V?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426c9710 {
struct TextSpan {
    char* data;
    size_t size;
};

char bnet_JsonSubString_GetSpecialChar(char value);
void detail_FixedString_Append_2(void* output, const char* bytes, unsigned int count);
size_t impl_StringUtil_UTF16toUTF8_3(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void bnet_JsonSubString_CopyTo_3(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + impl_StringUtil_UTF16toUTF8_3(current - 1, 6, output);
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
}   // namespace f4m_1426c9710

// @f4 0x1426c97b0
// ??$CopyTo@V?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426c97c0 {
struct TextView
{
    const char* data;
    size_t length;
};

struct TextBuffer;

char bnet_JsonSubString_GetSpecialChar(char escape);
void detail_FixedString_Append_3(TextBuffer* output, const char* text, size_t length);
ptrdiff_t impl_StringUtil_UTF16toUTF8_4(const char* text, size_t length, TextBuffer* output);

void bnet_JsonSubString_CopyTo_6(const TextView& input, TextBuffer& output)
{
    const char* cursor = input.data;
    const char* end = cursor + input.length;
    bool escaping = false;
    for (; cursor != end; ++cursor)
    {
        char character;
        if (escaping)
        {
            character = *cursor;
            if (character == 'u')
            {
                cursor += impl_StringUtil_UTF16toUTF8_4(cursor - 1, 6, &output) - 2;
                escaping = false;
                continue;
            }
            escaping = false;
            character = bnet_JsonSubString_GetSpecialChar(character);
        }
        else
        {
            character = *cursor;
            if (character == '\\')
            {
                escaping = true;
                continue;
            }
        }
        const char appended = character;
        detail_FixedString_Append_3(&output, &appended, 1);
    }
}
}   // namespace f4m_1426c97c0

// @f4 0x1426cafb0
// ??RConvertBoolT@ConversionUtil@bnet@@QEBA_NPEBDAEA_NUOptionalT@12@@Z
namespace f4m_1426cafc0 {
struct Reference { void *value; };
void ConversionUtil_ConvertBoolT_operator(void *a, void *b, void *c, bool flag);

void ConversionUtil_ConvertBoolT_operator_2(void *a, Reference unused, void *c)
{
    ConversionUtil_ConvertBoolT_operator(a, unused.value, c, true);
}
}   // namespace f4m_1426cafc0

// @f4 0x1426cafe0
// ??RConvertInteger64T@ConversionUtil@bnet@@QEBA_NPEBDAEA_JUOptionalT@12@@Z
namespace f4m_1426caff0 {
struct Reference { void *value; };
void ConversionUtil_ConvertInteger64T_operator(void *a, void *b, void *c, bool flag);

void ConversionUtil_ConvertInteger64T_operator_2(void *a, Reference unused, void *c)
{
    ConversionUtil_ConvertInteger64T_operator(a, unused.value, c, true);
}
}   // namespace f4m_1426caff0

// @f4 0x1426cb2d0
// ?ConvertCategory@Converter@Entitlements@bnet@@CA_NAEBVElementNode@3@AEAVCategory@EntitlementsType@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cb2e0 {
// Reads the "categoryID" field from a JSON object into the caller's output.
// src: string "categoryID" in the executable; generic reader at 0x1426cb430.
extern "C" bool Entitlements_Converter_ConvertData(void* context, void* record, const char* key, void* outValue, void* error);

bool ReadCategoryID(void* context, void* record, void* outValue, void* error) {
    return Entitlements_Converter_ConvertData(context, record, "categoryID", outValue, error);
}
}   // namespace f4m_1426cb2e0

// @f4 0x1426cb2f0
// ?ConvertConsumeResponse@Converter@Entitlements@bnet@@SAXAEBVElementNode@3@AEAVConsumeResponse@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@_N@Z
namespace f4m_1426cb300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x728];
    unsigned char m728;
    uint8_t pad729[0x7];
    unsigned char m730;
    uint8_t pad731[0x47];
    unsigned char m778;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct StackObj30
{
    const char* m0;
    void* m8;
    void* m10;
    void* m18;
};

void bnet_JsonSubString_CopyTo_7(void*, void*);
void detail_FixedString_format(void*, const char*, const char*, const char*);
int bnet_ElementNode_GetString(void*, const char*, void*);
void bnet_JsonSubString_CopyTo_2(void*, void*);
unsigned char Entitlements_Converter_ConvertBaseMapping(void*, void*, void*, void*);
unsigned char ConversionUtil_ConvertBoolT_operator(void*, const char*, void*, int);

void Entitlements_Converter_ConvertConsumeResponse(void* apArg1, Object* apArg2, Object2* apArg3, void* apArg4, unsigned char apArg5)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg1;
    tmp.m0 = "ConvertConsumeResponse";
    tmp.m10 = apArg3;
    tmp.m18 = apArg4;
    if ((Entitlements_Converter_ConvertBaseMapping(apArg1, apArg2, apArg3, apArg4)) != 0)
    {
        if (apArg5 == 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((bnet_ElementNode_GetString(apArg1, "consumptionDate", &tmp2)) == 0)
            {
                bnet_JsonSubString_CopyTo_2(&tmp2, &apArg2->m730);
            }
            else
            {
                detail_FixedString_format(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionDate");
                apArg3->m0 = (void*)0x2000000000005;
                return;
            }
        }
        if ((ConversionUtil_ConvertBoolT_operator(&tmp, "consumed", &apArg2->m728, 0)) != 0)
        {
            tmp2.m0 = 0;
            tmp2.m8 = 0;
            if ((bnet_ElementNode_GetString(apArg1, "consumptionSource", &tmp2)) == 0)
            {
                bnet_JsonSubString_CopyTo_7(&tmp2, &apArg2->m778);
                apArg3->m0 = 0;
            }
            else
            {
                detail_FixedString_format(apArg4, "%s: \"%s\" not found in JSON", "ConvertConsumeResponse", "consumptionSource");
                apArg3->m0 = (void*)0x2000000000005;
            }
        }
    }
}
}   // namespace f4m_1426cb300

// @f4 0x1426cb420
// ?ConvertData@Converter@Entitlements@bnet@@CA_NAEBVElementNode@3@AEAVData@EntitlementsType@3@PEBDAEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cb430 {
struct InputData_1426cb430 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
};

struct ConvertPair_1426cb430 {
    uint64_t unk00; 
    uint64_t unk08; 
    void* unk10;    
    void* unk18;    
};

struct ConvertContext_1426cb430 {
    ConvertPair_1426cb430 first;  
    ConvertPair_1426cb430 second; 
};

typedef void (*ConvertCallback_1426cb430)();

extern const char DAT_1430725e0[];
extern const char DAT_142df56c0[];
extern const char DAT_142d1edac[];
extern const char DAT_14306a278[];
extern "C" char bnet_EntitlementsType_StatusStringToEnum;

extern "C" bool ConversionUtil_ConvertEnumT_operator(ConvertPair_1426cb430* context, const char* key, ConvertCallback_1426cb430 callback, InputData_1426cb430* input, bool flag);
extern "C" bool ConversionUtil_ConvertIntegerT_operator(ConvertPair_1426cb430* context, void* value, InputData_1426cb430* input, int flag);
extern "C" int bnet_ElementNode_GetString(void* object, const char* key, ConvertPair_1426cb430* context);
extern "C" void bnet_JsonSubString_CopyTo_5(ConvertPair_1426cb430* context, InputData_1426cb430* input);
extern "C" void detail_FixedString_format(void* reporter, const char* format, const char* first, const char* second);

bool Entitlements_Converter_ConvertData(void* object, InputData_1426cb430* input, void* value, uint64_t* result, void* reporter)
{
    ConvertContext_1426cb430 context;
    const char* convertData = DAT_1430725e0;

    context.second.unk00 = (uint64_t)convertData;
    context.first.unk00 = (uint64_t)convertData;
    context.second.unk10 = result;
    context.first.unk10 = result;
    context.second.unk08 = (uint64_t)object;
    context.first.unk08 = (uint64_t)object;
    context.second.unk18 = reporter;
    context.first.unk18 = reporter;

    if (!ConversionUtil_ConvertEnumT_operator(&context.first, DAT_142df56c0, (ConvertCallback_1426cb430)&bnet_EntitlementsType_StatusStringToEnum, input, false))
        return false;

    if (!ConversionUtil_ConvertIntegerT_operator(&context.second, value, (InputData_1426cb430 *)(&input->unk04), 0))
        return false;

    memset(&context.first, 0, 16);
    if (bnet_ElementNode_GetString(object, DAT_142d1edac, &context.first) == 0) {
        bnet_JsonSubString_CopyTo_5(&context.first, (InputData_1426cb430 *)(&input->unk08));
        return true;
    }

    detail_FixedString_format(reporter, DAT_14306a278, convertData, DAT_142d1edac);
    *result = 0x2000000000005ull;
    return false;
}
}   // namespace f4m_1426cb430

// @f4 0x1426cb530
// ?ConvertEntitlement@Converter@Entitlements@bnet@@SAXAEBVElementNode@3@AEAVEntitlement@EntitlementsType@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cb540 {
// src: Reasoned names from the text fields and their spacing.
template <size_t InlineCapacity>
struct EntitlementText
{
    char* data;
    size_t length;
    size_t capacity;
    void* allocator;
    char inlineText[InlineCapacity];
};

// src: Reasoned layout for the platform collection.
struct EntitlementPlatformIDs
{
    uint64_t* data;
    size_t count;
    size_t capacity;
    void* allocator;
    uint64_t inlineIDs[4];
};

struct EntitlementPlatforms
{
    void* data;
    size_t count;
    size_t capacity;
};

// src: JSON keys identify the members of the entitlement record.
struct Entitlement
{
    EntitlementText<64> entitlementID;
    EntitlementText<200> description;
    EntitlementText<64> categoryID;
    EntitlementText<64> publisherID;
    EntitlementText<64> productID;
    EntitlementText<64> franchiseID;
    EntitlementText<80> businessID;
    EntitlementText<240> inGameID;
    uint32_t consolidatedStatus;
    bool stackable;
    bool consumable;
    bool expired;
    EntitlementPlatformIDs platformIDs;
    EntitlementPlatforms platforms;
};

struct JsonNode;
struct ConversionLogger;

// src: Reasoned name for the parsed text passed to the string converters.
struct JsonText
{
    const char* data;
    size_t length;
};

// src: Reasoned names for the two forms of a parsed field.
union JsonField
{
    const JsonNode* node;
    JsonText text;
};

struct ConversionSource
{
    const char* name;
    const JsonNode* json;
};

// src: Reasoned name for the shared context passed to field converters.
struct EntitlementConversion
{
    union
    {
        ConversionSource source;
        JsonText text;
    };
    uint64_t* error;
    ConversionLogger* logger;

    bool ConversionUtil_ConvertEnumT_operator(const char* key, void (*converter)(), uint32_t& status, bool required) const;
    bool ConversionUtil_ConvertBoolT_operator(const char* key, bool* value, bool required) const;
    bool ConversionUtil_ConvertArrayT_operator(const char* key, void (*converter)(), EntitlementPlatformIDs* ids, bool required) const;
};

void bnet_EntitlementsType_StatusStringToEnum_2();
void FUN_1426cbe10();

void detail_FixedString_format(ConversionLogger* logger, const char* format, const char* functionName, const char* key);
bool Entitlements_Converter_ConvertData(const JsonNode* json, EntitlementText<64>* id, const char* key, uint64_t* error,
                   ConversionLogger* logger);
int bnet_ElementNode_GetNode(const JsonNode* json, const char* key, const JsonNode** child);
int bnet_ElementNode_GetString(const JsonNode* json, const char* key, JsonText* text);
void bnet_JsonSubString_CopyTo_6(const JsonText* text, EntitlementText<200>* description);
void bnet_JsonSubString_CopyTo_3(const JsonText* text, EntitlementText<80>* id);
void bnet_JsonSubString_CopyTo(const JsonText* text, EntitlementText<240>* id);
void FUN_1426c9b50(const JsonText* text, EntitlementPlatforms* platforms);

// src: Reasoned name from the diagnostic and error assignment.
static inline void ReportMissingEntitlementField(ConversionLogger* logger, const char* functionName,
                                                  const char* key, uint64_t* error)
{
    detail_FixedString_format(logger, "%s: \"%s\" not found in JSON", functionName, key);
    *error = 0x2000000000005ULL;
}

// src: String "ConvertEntitlement".
void Entitlements_Converter_ConvertEntitlement(const JsonNode* json, Entitlement* result, uint64_t* error, ConversionLogger* logger)
{
    if (!Entitlements_Converter_ConvertData(json, &result->entitlementID, "entitlementID", error, logger))
        return;

    JsonField field;
    const char* functionName = "ConvertEntitlement";
    EntitlementConversion statusConversion;
    EntitlementConversion boolConversion;
    EntitlementConversion platformIDConversion;

    statusConversion.source.json = json;
    statusConversion.source.name = functionName;
    boolConversion.source.name = functionName;
    platformIDConversion.source.name = functionName;
    statusConversion.error = error;
    statusConversion.logger = logger;
    boolConversion.source.json = json;
    boolConversion.error = error;
    boolConversion.logger = logger;
    platformIDConversion.source.json = json;
    platformIDConversion.error = error;
    platformIDConversion.logger = logger;

    if (bnet_ElementNode_GetNode(json, "category", &field.node) == 0) {
        if (!Entitlements_Converter_ConvertData(field.node, &result->categoryID, "categoryID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "category", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "publisher", &field.node) == 0) {
        if (!Entitlements_Converter_ConvertData(field.node, &result->publisherID, "publisherID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "publisher", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "product", &field.node) == 0) {
        if (!Entitlements_Converter_ConvertData(field.node, &result->productID, "productID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "product", error);
        return;
    }

    if (bnet_ElementNode_GetNode(json, "franchise", &field.node) == 0) {
        if (!Entitlements_Converter_ConvertData(field.node, &result->franchiseID, "franchiseID", error, logger))
            return;
    } else {
        ReportMissingEntitlementField(logger, functionName, "franchise", error);
        return;
    }

    const uint64_t success = 0;

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "description", &field.text) == 0) {
        bnet_JsonSubString_CopyTo_6(&field.text, &result->description);
    } else {
        ReportMissingEntitlementField(logger, functionName, "description", error);
        return;
    }

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "businessID", &field.text) == 0)
        bnet_JsonSubString_CopyTo_3(&field.text, &result->businessID);

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "inGameID", &field.text) == 0)
        bnet_JsonSubString_CopyTo(&field.text, &result->inGameID);

    if (!statusConversion.ConversionUtil_ConvertEnumT_operator("consolidatedStatus", &bnet_EntitlementsType_StatusStringToEnum_2, result->consolidatedStatus, false))
        return;
    if (!boolConversion.ConversionUtil_ConvertBoolT_operator("stackable", &result->stackable, false))
        return;
    if (!boolConversion.ConversionUtil_ConvertBoolT_operator("consumable", &result->consumable, false))
        return;
    if (!boolConversion.ConversionUtil_ConvertBoolT_operator("expired", &result->expired, false))
        return;

    platformIDConversion.ConversionUtil_ConvertArrayT_operator("platformIDs", &FUN_1426cbe10, &result->platformIDs, true);

    field.text.data = nullptr;
    field.text.length = success;
    if (bnet_ElementNode_GetString(json, "platforms", &field.text) == 0) {
        statusConversion.text.data = field.text.data;
        statusConversion.text.length = field.text.length;
        FUN_1426c9b50(&statusConversion.text, &result->platforms);
    }

    *error = success;
}
}   // namespace f4m_1426cb540

// @f4 0x1426cb8e0
// ?ConvertFranchise@Converter@Entitlements@bnet@@CA_NAEBVElementNode@3@AEAVFranchise@EntitlementsType@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cb8f0 {
void Entitlements_Converter_ConvertData(void* object, void* data, const char* fieldName, void* source, void* context);

void Entitlements_Converter_ConvertFranchise(void* object, void* data, void* source, void* context)
{
    Entitlements_Converter_ConvertData(object, data, "franchiseID", source, context);
}
}   // namespace f4m_1426cb8f0

// @f4 0x1426cbdc0
// ?ConvertMapping@Converter@Entitlements@bnet@@SAXAEBVElementNode@3@AEAVMapping@23@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cbdd0 {
uint64_t Entitlements_Converter_ConvertBaseMapping();
uint64_t ConversionUtil_ConvertInteger64T_operator(uint64_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1430723f8[];
extern unsigned char DAT_1430724d8[];

uint64_t Entitlements_Converter_ConvertMapping(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg1;
    localState1.value3 = arg3;
    localState1.value4 = arg4;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_1430723f8);
    const uint64_t callResult1 = Entitlements_Converter_ConvertBaseMapping();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = ConversionUtil_ConvertInteger64T_operator(reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_1430724d8), arg2 + 0x728, 0);
    return callResult2;
}
}   // namespace f4m_1426cbdd0

// @f4 0x1426cbe10
// ?ConvertPlatformId@?A0x72deacae@Entitlements@bnet@@YAXAEBVElementNode@3@AEAHAEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cbe20 {
extern const char DAT_142c4bb83[]; // ""

// The request: its name and arguments.
struct Request_1426cbe20
{
    const char* name;
    void*       a;
    void**      out;
    void*       d;
};

void ConversionUtil_ConvertIntegerT_operator(Request_1426cbe20* request, const char* text, void* b, void* extra);

void FUN_1426cbe10(void* a, void* b, void** out, void* d)
{
    Request_1426cbe20 request;
    request.out = out;
    *out = NULL;
    request.name = "ConvertEntitlement-PlatformId";
    request.a = a;
    request.d = d;
    ConversionUtil_ConvertIntegerT_operator(&request, DAT_142c4bb83, b, NULL);
}
}   // namespace f4m_1426cbe20

// @f4 0x1426cbe60
// ?ConvertProduct@Converter@Entitlements@bnet@@CA_NAEBVElementNode@3@AEAVProduct@EntitlementsType@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cbe70 {
extern char DAT_1430723b8[];
void Entitlements_Converter_ConvertData(unsigned __int64, unsigned __int64, void*, unsigned __int64, unsigned __int64);

void Entitlements_Converter_ConvertProduct(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Entitlements_Converter_ConvertData(auiArg0, auiArg1, DAT_1430723b8, auiArg2, auiArg3);
}
}   // namespace f4m_1426cbe70

// @f4 0x1426cbe80
// ?ConvertPublisher@Converter@Entitlements@bnet@@CA_NAEBVElementNode@3@AEAVPublisher@EntitlementsType@3@AEAW4BNetError@3@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@3@@Z
namespace f4m_1426cbe90 {
void* Entitlements_Converter_ConvertData(void* a, void* b, const char* name, void* c, void* d);

// Calls Entitlements_Converter_ConvertData for the "publisherID" field.
void* Entitlements_Converter_ConvertPublisher(void* a, void* b, void* c, void* d)
{
    return Entitlements_Converter_ConvertData(a, b, "publisherID", c, d);
}
}   // namespace f4m_1426cbe90

// @f4 0x1426cc230
// ?ItemStatusStringToEnum@Entitlements@bnet@@YA?AV?$Optional@W4Status@EntitlementsType@bnet@@$00@2@PEBD@Z
namespace f4m_1426cc240 {
void bnet_EntitlementsType_StatusStringToEnum_2(void* result, void* a, void* b, void* c, uint32_t d);

// Calls bnet_EntitlementsType_StatusStringToEnum_2 with a zero last argument and returns the result.
void* bnet_Entitlements_ItemStatusStringToEnum(void* result, void* a, void* b, void* c)
{
    bnet_EntitlementsType_StatusStringToEnum_2(result, a, b, c, 0);
    return result;
}
}   // namespace f4m_1426cc240

// @f4 0x1426cc270
// ?append@?$FixedString@D$0BAA@$0A@$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426cc280 {
void detail_FixedString_Append_4(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_4(apThis);
	return apThis;
}
}   // namespace f4m_1426cc280

// @f4 0x1426cc290
// ?append@?$FixedString@D$0DC@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426cc2a0 {
struct FUN_1426cc2a0_Object;

void detail_FixedString_Append(FUN_1426cc2a0_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
FUN_1426cc2a0_Object* detail_FixedString_append_2(FUN_1426cc2a0_Object* object)
{
    detail_FixedString_Append(object);
    return object;
}
}   // namespace f4m_1426cc2a0

// @f4 0x1426cc2b0
// ?append@?$FixedString@D$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426cc2c0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append_3(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426cc2c0

// @f4 0x1426cc2d0
// ?append@?$FixedString@D$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426cc2e0 {
void detail_FixedString_Append_3(void* apThis);

void* detail_FixedString_append_4(void* apThis)
{
	detail_FixedString_Append_3(apThis);
	return apThis;
}
}   // namespace f4m_1426cc2e0

// @f4 0x1426cc2f0
// ?back@?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAAEAHXZ
namespace f4m_1426cc300 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t impl_FixedVector_back(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + (rax - 1) * 4);
    }

    return (uintptr_t)self + (rax + 7) * 4;
}
}   // namespace f4m_1426cc300

// @f4 0x1426cc310
// ?back@?$vector@HV?$StdAllocator@H@_impl@bnet@@@std@@QEAAAEAHXZ
namespace f4m_1426cc320 {
struct WordRange
{
    uint32_t* begin;
    uint32_t* end;

    uint32_t* std_vector_back() const;
};

uint32_t* WordRange::std_vector_back() const
{
    return end - 1;
}
}   // namespace f4m_1426cc320

// @f4 0x1426cc320
// ?capacity@?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426cc330 {
// A contiguous buffer described by its live range and its allocation.
typedef struct {
    char* begin;
    char* end;
    char* allocationEnd;
} ArrayBuffer;

// impl_FixedVector_capacity
// Returns the element capacity of the buffer; an empty buffer reports a minimum of eight.
ptrdiff_t impl_FixedVector_capacity(ArrayBuffer* buffer)
{
    if (buffer->begin != buffer->end)
        return (buffer->allocationEnd - buffer->begin) >> 2;
    return 8;
}
}   // namespace f4m_1426cc330

// @f4 0x1426cc340
// ?capacity@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426cc350 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t impl_FixedVector_capacity_2() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::impl_FixedVector_capacity_2() const
{
    return first != second ? third - first : 8;
}
}   // namespace f4m_1426cc350

// @f4 0x1426cc360
// ?capacity@?$FixedVector@W4Platform@bnet@@$07$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426cc370 {
// Three positions in an array of uint32_t.  src: reasoned name
struct Span {
    uint32_t* first;
    uint32_t* second;
    uint32_t* third;

    int64_t impl_FixedVector_capacity_3() const;
};

// The count from first to third, or 8 when the span is empty.
int64_t Span::impl_FixedVector_capacity_3() const
{
    return first != second ? third - first : 8;
}
}   // namespace f4m_1426cc370

// @f4 0x1426cc380
// ?cbegin@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEBAPEBQEBVElementNode@3@XZ
namespace f4m_1426cc390 {
struct StandInStruct {
    void* first;
    void* second;

};

void* impl_FixedVector_cbegin(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426cc390

// @f4 0x1426cc390
// ?cend@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEBAPEBQEBVElementNode@3@XZ
namespace f4m_1426cc3a0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t impl_FixedVector_cend(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426cc3a0

// @f4 0x1426cc3b0
// ?clear@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAXXZ
namespace f4m_1426cc3c0 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void impl_FixedVector_clear(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426cc3c0

// @f4 0x1426cc3d0
// ?construct@?$_Wrap_alloc@V?$StdAllocator@H@_impl@bnet@@@std@@QEAAXPEAH@Z
namespace f4m_1426cc3e0 {
// Clears the output value when one is given.
void std_Wrap_alloc_construct(void* object, uint32_t* result)
{
    if (result) {
        *result = 0;
    }
}
}   // namespace f4m_1426cc3e0

// @f4 0x1426cc3e0
// ?data@?$vector@HV?$StdAllocator@H@_impl@bnet@@@std@@QEAAPEAHXZ
namespace f4m_1426cc3f0 {
// Returns the record's leading word.
void* std_vector_data(void** record)
{
    return *record;
}
}   // namespace f4m_1426cc3f0

// @f4 0x1426cc3f0
// ?emplace_back@?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAAEAHXZ
namespace f4m_1426cc400 {
// A uint32 vector with room for eight values inline.
struct SmallIndexVector;
void std_vector_Reserve(SmallIndexVector* vector, uint64_t extra);

struct SmallIndexVector {
    uint32_t* impl_FixedVector_emplace_back();

    uint32_t* PushHeap() {
        if (end == capacityEnd) {
            std_vector_Reserve(this, 1);
        }
        new (end) uint32_t(0);
        ++end;
        count = end - begin;
        return end - 1;
    }

    uint32_t* begin;
    uint32_t* end;
    uint32_t* capacityEnd;
    uint64_t count;
    uint32_t inlineData[8];
};

void std_vector_Reserve(SmallIndexVector* vector, uint64_t extra);
void impl_FixedVector_CopyStaticToDynamic(SmallIndexVector* vector, uint64_t needed);

// Appends a zero and returns it.
uint32_t* SmallIndexVector::impl_FixedVector_emplace_back() {
    if (begin != end) {
        return PushHeap();
    }
    uint64_t needed = count + 1;
    if (needed > 8) {
        impl_FixedVector_CopyStaticToDynamic(this, needed);
        return PushHeap();
    }
    uint32_t* value = new (&inlineData[needed - 1]) uint32_t(0);
    ++count;
    return value;
}
}   // namespace f4m_1426cc400

// @f4 0x1426cc490
// ?emplace_back@?$vector@HV?$StdAllocator@H@_impl@bnet@@@std@@QEAAXXZ
namespace f4m_1426cc4a0 {
struct Vector_1426cc4a0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;
};
void std_vector_Reserve(Vector_1426cc4a0* vector, size_t count);

// Appends a zero, growing the vector by one when it is full.
void std_vector_emplace_back(Vector_1426cc4a0* vector)
{
    if (vector->last == vector->end) {
        std_vector_Reserve(vector, 1);
    }
    uint32_t* slot = vector->last;
    if (slot) {
        *slot = 0;
    }
    ++vector->last;
}
}   // namespace f4m_1426cc4a0

// @f4 0x1426cc4e0
// ?push_back@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAPEBVElementNode@3@@Z
namespace f4m_1426cc4f0 {
extern void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t newCap);
extern void std_vector_push_back(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x8) {
            impl_FixedVector_CopyStaticToDynamic_2(self, nextCount);
            std_vector_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1426cc4f0

// @f4 0x1426cc560
// ?push_back@?$FixedVector@W4Platform@bnet@@$07$00V?$StdAllocator@W4Platform@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBW4Platform@3@@Z
namespace f4m_1426cc570 {
extern "C" void impl_FixedVector_CopyStaticToDynamic_3(void* self, uint64_t count);
extern "C" void std_vector_push_back_2(void* self, void* value);

struct Cls_1426cc570 {
    uint32_t* begin;
    uint32_t* end;
    uint8_t unk10[8];
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" void impl_FixedVector_push_back_2(Cls_1426cc570* self, uint32_t* value)
{
    uint32_t* rax = self->end;
    if (self->begin != rax) {
        std_vector_push_back_2(self, value);
    } else {
        uint64_t count = self->unk18 + 1;
        if (count > 8U) {
            impl_FixedVector_CopyStaticToDynamic_3(self, count);
            std_vector_push_back_2(self, value);
        } else {
            uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c) + count;
            if (slot != nullptr) {
                *slot = *value;
            }
            ++self->unk18;
            return;
        }
    }
    int64_t diff = reinterpret_cast<int64_t>(self->end) - reinterpret_cast<int64_t>(self->begin);
    self->unk18 = static_cast<uint64_t>(diff >> 2);
}
}   // namespace f4m_1426cc570

// @f4 0x1426cc5e0
// ?reserve@?$FixedVector@H$07$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426cc5f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426cc5f0 {
    char data[0x4];
};
struct Vector_1426cc5f0 {
    Element_1426cc5f0* first;
    Element_1426cc5f0* last;
    Element_1426cc5f0* end;
};
void std_vector_Reallocate(Vector_1426cc5f0* vector, size_t count);

// Reserves room for count 0x4-byte elements.
inline void Reserve_1426cc5f0(Vector_1426cc5f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}

// Grows the vector when count exceeds its capacity (8 when empty).
void impl_FixedVector_reserve(Vector_1426cc5f0* vector, size_t count)
{
    size_t capacity = vector->first != vector->last ? vector->end - vector->first : 8;
    if (count > capacity) {
        Reserve_1426cc5f0(vector, count);
    }
}
}   // namespace f4m_1426cc5f0

// @f4 0x1426cc640
// ?reserve@?$FixedVector@PEBVElementNode@bnet@@$07$00V?$StdAllocator@PEBVElementNode@bnet@@@_impl@2@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426cc650 {
struct _1426cc650_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_2(void* v, size_t n);

struct _1426cc650_Vec {
    _1426cc650_Item* first;
    _1426cc650_Item* last;
    _1426cc650_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_2(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 8;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426cc650_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426cc650(_1426cc650_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426cc650_Helper::EnsureVecCap_1426cc650(_1426cc650_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426cc650
