#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <cstdarg>
#include <memory>

// @f4 0x1426c5050
// ??$Convert@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CA@$00$00V?$StdAlloc
namespace f4m_1426c5060 {
extern "C" int bnet_ElementNode_GetString(void* self, void* a2, void* a3);
extern "C" void bnet_JsonSubString_CopyTo(const void* view, void* out);
extern "C" void detail_FixedString_format(void* a1, const char* fmt, uint64_t a3, void* a4);

struct FUN_1426c5060_Struct {
    uint64_t unk00;
    void* unk08;
    uint64_t* unk10;
    void* unk18;
};

extern "C" bool ConversionUtil_ConvertStringT_Convert(FUN_1426c5060_Struct* self, void* a2, void* a3)
{
    uint64_t view[2];
    view[0] = 0;
    view[1] = 0;

    if (bnet_ElementNode_GetString(self->unk08, a2, view) == 0) {
        bnet_JsonSubString_CopyTo(view, a3);
        return true;
    }

    detail_FixedString_format(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, a2);
    *self->unk10 = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426c5060

// @f4 0x1426c50e0
// ??$Convert@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CI@$00$00V?$StdAlloc
namespace f4m_1426c50f0 {
struct JsonDocument;
struct ErrorLog;

// A JSON value handle (two words, empty when zero).
struct JsonValue
{
    uint64_t node;
    uint64_t document;
};

int bnet_ElementNode_GetString(JsonDocument* document, const char* name, JsonValue* value);
void bnet_JsonSubString_CopyTo_2(JsonValue* value, void* out);
void detail_FixedString_format(ErrorLog* log, const char* format, const char* context, const char* name);

// Reads named members out of a JSON object, logging and recording an error for missing ones.
struct JsonObjectReader
{
    const char* context;   // 0x00
    JsonDocument* object;  // 0x08
    uint64_t* result;      // 0x10
    ErrorLog* log;         // 0x18

    bool ConversionUtil_ConvertStringT_Convert_2(const char* name, void* out);
};

// Reads member name into out; returns false (and records "not found") when the object lacks it.
bool JsonObjectReader::ConversionUtil_ConvertStringT_Convert_2(const char* name, void* out)
{
    JsonValue value = { 0, 0 };
    if (bnet_ElementNode_GetString(object, name, &value) == 0)
    {
        bnet_JsonSubString_CopyTo_2(&value, out);
        return true;
    }
    detail_FixedString_format(log, "%s: \"%s\" not found in JSON", context, name);
    *result = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c50f0

// @f4 0x1426c5170
// ??$Convert@V?$FixedString@$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0EA@$00$00V?$StdAlloc
namespace f4m_1426c5180 {
// ConversionUtil_ConvertStringT_Convert_3: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo_3. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo_3(const EscapedStringView* view, void* destination);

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
        bnet_JsonSubString_CopyTo_3(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c5180

// @f4 0x1426c5230
// ??$str@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426c5240 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor
{
public:
    impl_FixedString_dtor() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor();

    TextStorage storage;
    uint64_t length;
    char local[32];
};
typedef impl_FixedString_dtor FixedString32;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo(FixedString32& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5240
template <>
FixedString32 bnet::JsonSubString::str<FixedString32>() const
{
    FixedString32 result;
    bnet_JsonSubString_CopyTo(result);
    return result;
}
}   // namespace f4m_1426c5240

// @f4 0x1426c5280
// ??$str@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBA?AV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426c5290 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<40, 1, 1, StdAllocator<char>>, named after its destructor.
class impl_FixedString_dtor_2
{
public:
    impl_FixedString_dtor_2() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~impl_FixedString_dtor_2();

    TextStorage storage;
    uint64_t length;
    char local[40];
};
typedef impl_FixedString_dtor_2 FixedString40;

namespace bnet
{
class JsonSubString
{
public:
    void bnet_JsonSubString_CopyTo_2(FixedString40& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5290
template <>
FixedString40 bnet::JsonSubString::str<FixedString40>() const
{
    FixedString40 result;
    bnet_JsonSubString_CopyTo_2(result);
    return result;
}
}   // namespace f4m_1426c5290

// @f4 0x1426c5b30
// ?OnError@ConvertStringT@ConversionUtil@bnet@@AEBAXPEBDU?$integral_constant@_N$0A@@std@@@Z
namespace f4m_1426c5b40 {
struct Object;
struct Type1_10;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

extern char DAT_14306a278[];
void detail_FixedString_format(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void ConversionUtil_ConvertStringT_OnError(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u18;
	detail_FixedString_format(v0, DAT_14306a278, apThis->u0, auiArg1);
	Type1_10* v1 = apThis->p10;
	apThis->p10->u0 = 0x2000000000005;
}
}   // namespace f4m_1426c5b40

// @f4 0x1426c5b80
// ?format@?$FixedString@D$0EA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBDZZ
namespace f4m_1426c5b90 {
void detail_FixedString_vFormat(void* apThis, const char* apFormat, va_list aArgs);

void* detail_FixedString_format_2(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	detail_FixedString_vFormat(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426c5b90
