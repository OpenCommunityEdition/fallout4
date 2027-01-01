#include "f4_common.h"
#include <new>
#include <memory>
#include <stdint.h>
#include <utility>
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <vector>

// @f4 0x1426d0620
// ??$?RV?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOptional
namespace f4m_1426d0630 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_operator(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0630

// @f4 0x1426d0670
// ??$?RV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOptionalT@
namespace f4m_1426d0680 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_2(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_operator_2(const void* self, void* arg, void* out)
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
}   // namespace f4m_1426d0680

// @f4 0x1426d06c0
// ??$?RV?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@ConvertStringT@ConversionUtil@bnet@@QEBA_NPEBDAEAV?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@UOptionalT@
namespace f4m_1426d06d0 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_3(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_operator_3(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_3(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d06d0

// @f4 0x1426d0710
// ??$?RV?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVAssociat
namespace f4m_1426d0720 {
void ConversionUtil_ConvertArrayT_operator(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void ConversionUtil_ConvertArrayT_operator_2(void* first, void* second, void* third, void* fourth)
{
    ConversionUtil_ConvertArrayT_operator(first, second, third, fourth, 1);
}
}   // namespace f4m_1426d0720

// @f4 0x1426d08a0
// ??$?RV?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVItem@F
namespace f4m_1426d08b0 {
void ConversionUtil_ConvertArrayT_operator_3(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void ConversionUtil_ConvertArrayT_operator_4(void* first, void* second, void* third, void* fourth)
{
    ConversionUtil_ConvertArrayT_operator_3(first, second, third, fourth, 1);
}
}   // namespace f4m_1426d08b0

// @f4 0x1426d0a30
// ??$?RV?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@@ConvertArrayT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVPrice@VCCS@2@AEAW4BNetError@
namespace f4m_1426d0a40 {
struct Arg;
void ConversionUtil_ConvertArrayT_operator_5(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void ConversionUtil_ConvertArrayT_operator_6(Arg* a, Arg* b, Arg* c, Arg* d)
{
    ConversionUtil_ConvertArrayT_operator_5(a, b, c, d, false);
}
}   // namespace f4m_1426d0a40

// @f4 0x1426d0bc0
// ??$?RVLocalizationData@Catalog@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVLocalizationData@Catalog@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@
namespace f4m_1426d0bd0 {
// src: reasoned
// Looks up an entry through the owning object's table, passes it to the
// callback along with the caller's value and two of the owner's members, then
// reports whether the owner's entry list ended up empty.

typedef bool (*LookupCallback)(void* entry, void* value, void** entries, void* extra);

int bnet_ElementNode_GetNode(void* table, void* key, void** out);

struct LookupOwner
{
    int pad_00;
    void* table;      // +0x08
    void** entries;   // +0x10
    void* extra;      // +0x18
};

bool ConversionUtil_ConvertNodeT_operator(LookupOwner* owner, void* key, LookupCallback callback, void* value)
{
    void* entry;
    bool empty = false;

    if (bnet_ElementNode_GetNode(owner->table, key, &entry) == 0)
    {
        callback(entry, value, owner->entries, owner->extra);
        empty = *owner->entries == 0;
    }

    return empty;
}
}   // namespace f4m_1426d0bd0

// @f4 0x1426d0c30
// ??$?RVLocalizationData@Catalog@VCCS@bnet@@V0123@@ConvertNodeT@ConversionUtil@bnet@@QEBA_NPEBDP6AXAEBVElementNode@2@AEAVLocalizationData@Catalog@VCCS@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@
namespace f4m_1426d0c40 {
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
}   // namespace f4m_1426d0c40

// @f4 0x1426d0ce0
// ??$Convert@V?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0BCM@$00$00V?$StdAllo
namespace f4m_1426d0cf0 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_Convert(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0cf0

// @f4 0x1426d0d30
// ??$Convert@V?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$0A@@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0BCM@$00$00V?$StdAll
namespace f4m_1426d0d40 {
// ConversionUtil_ConvertStringT_Convert_2: reads the value of a key from a JSON object into the destination through bnet_JsonSubString_CopyTo. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void bnet_JsonSubString_CopyTo(const EscapedStringView* view, void* destination);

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

bool ConversionUtil_ConvertStringT_Convert_2(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (bnet_ElementNode_GetString(reader->object, key, &view) == 0)
    {
        bnet_JsonSubString_CopyTo(&view, destination);
        return true;
    }
    detail_FixedString_format(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d0d40

// @f4 0x1426d0dc0
// ??$Convert@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0CI@$00$00V?$StdAlloca
namespace f4m_1426d0dd0 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_2(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_Convert_3(const void* self, void* arg, void* out)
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
}   // namespace f4m_1426d0dd0

// @f4 0x1426d0e10
// ??$Convert@V?$FixedString@$0MI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@U?$integral_constant@_N$00@std@@@ConvertStringT@ConversionUtil@bnet@@AEBA_NPEBDAEAV?$FixedString@$0MI@$00$00V?$StdAlloca
namespace f4m_1426d0e20 {
extern int bnet_ElementNode_GetString(void* obj, void* arg, uint64_t* out);
extern void bnet_JsonSubString_CopyTo_3(uint64_t* in, void* out);

bool ConversionUtil_ConvertStringT_Convert_4(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (bnet_ElementNode_GetString(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        bnet_JsonSubString_CopyTo_3(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0e20

// @f4 0x1426d0e60
// ??$CopyTo@V?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@JsonSubString@bnet@@QEBAXAEAV?$FixedString@$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@@Z
namespace f4m_1426d0e70 {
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
}   // namespace f4m_1426d0e70

// @f4 0x1426d0f10
// ??$PlacementNew@VAssociatedMedia@VCCS@bnet@@@Memory@_impl@bnet@@SAPEAVAssociatedMedia@VCCS@2@PEAX@Z
namespace f4m_1426d0f20 {
// reasoned: a position inside the string buffer
struct Iterator_1426d0f20
{
	Iterator_1426d0f20() : m_pos(0)
	{
	}

	char* m_pos;
};

// reasoned: a string with an inline buffer of N characters (begin/end/capacity over m_local)
template <unsigned N> class FixedString_1426d0f20
{
public:
	FixedString_1426d0f20() : m_capacity(0), m_allocated(0)
	{
		m_local[0] = 0;
		m_end = m_begin;
	}

	Iterator_1426d0f20 m_begin;   // 00
	Iterator_1426d0f20 m_end;     // 08
	char* m_capacity;    // 10
	char* m_allocated;   // 18
	char m_local[N];     // 20
};

// reasoned: an error code followed by two inline strings
struct ErrorStrings_1426d0f20
{
	ErrorStrings_1426d0f20() : m_error(0)
	{
	}

	int m_error;                             // 000
	FixedString_1426d0f20<200> m_first;      // 008
	FixedString_1426d0f20<200> m_second;     // 0f0
};

// reasoned: placement construct helper; no name or signature is known
ErrorStrings_1426d0f20* impl_Memory_PlacementNew(ErrorStrings_1426d0f20* apObject)
{
	return new (apObject) ErrorStrings_1426d0f20();
}
}   // namespace f4m_1426d0f20

// @f4 0x1426d0f70
// ??$PlacementNew@VAssociatedMedia@VCCS@bnet@@V123@@Memory@_impl@bnet@@SAPEAVAssociatedMedia@VCCS@2@PEAX$$QEAV342@@Z
namespace f4m_1426d0f80 {
struct _FUN_14268ec60 { int unk00; _FUN_14268ec60(const _FUN_14268ec60& src); };

_FUN_14268ec60* impl_Memory_PlacementNew_2(_FUN_14268ec60* dest, const _FUN_14268ec60* src)
{ return new (dest) _FUN_14268ec60(*src); }
}   // namespace f4m_1426d0f80

// @f4 0x1426d0fa0
// ??$PlacementNew@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V12345@@Memory@_impl@bnet@@SAPEAVFieldData@LocalizationData@Catalog@VCCS@2@PEAX$$QEAV34562@@Z
namespace f4m_1426d0fb0 {
// impl_Memory_PlacementNew_3: copy-constructs one element of the block's element type into
// storage the caller provides, and hands the storage back.
// The element type's copy constructor is out of line at 0x14268ed30, so the
// stand-in class carries that address; only its copy constructor matters here.
struct _FUN_14268ed30
{
    int unk00;

    _FUN_14268ed30(const _FUN_14268ed30& src);
};

_FUN_14268ed30* impl_Memory_PlacementNew_3(_FUN_14268ed30* dest, const _FUN_14268ed30* src)
{
    return new (dest) _FUN_14268ed30(*src);
}
}   // namespace f4m_1426d0fb0

// @f4 0x1426d1010
// ??$PlacementNew@VItem@Fulfillment@VCCS@bnet@@V1234@@Memory@_impl@bnet@@SAPEAVItem@Fulfillment@VCCS@2@PEAX$$QEAV3452@@Z
namespace f4m_1426d1020 {
namespace Fulfillment_Item_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Fulfillment_Item_ctor::Entitlement* impl_Memory_PlacementNew_4(void* ptr, const Fulfillment_Item_ctor::Entitlement& value)
{
    return ::new (ptr) Fulfillment_Item_ctor::Entitlement(value);
}
}   // namespace f4m_1426d1020

// @f4 0x1426d1290
// ??$_Fn@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@VAssociatedMedia@VCCS@3@V453@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@PEAVAssociatedMedia@
namespace f4m_1426d12a0 {
// src: placeholder name std_Alloc_construct_Fn (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void VCCS_AssociatedMedia_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { VCCS_AssociatedMedia_ctor(this, &other); }
};

void std_Alloc_construct_Fn(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426d12a0

// @f4 0x1426d12c0
// ??$_Fn@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@VFieldData@LocalizationData@Catalog@VCCS@3@V45673@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VFieldData@Localizati
namespace f4m_1426d12d0 {
// The element type; its constructor from another element is LocalizationData_FieldData_ctor.
struct Element_1426d12d0;

Element_1426d12d0* LocalizationData_FieldData_ctor(Element_1426d12d0* a_this, Element_1426d12d0& a_source);

struct Element_1426d12d0
{
    void* m_unk00;

    Element_1426d12d0(Element_1426d12d0&& a_source) { LocalizationData_FieldData_ctor(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426d12d0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_2(std::_Wrap_int, ElementAllocator_1426d12d0&, Element_1426d12d0* a_where, Element_1426d12d0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426d12d0(std::forward<Element_1426d12d0>(a_value));
}
}   // namespace f4m_1426d12d0

// @f4 0x1426d1330
// ??$_Fn@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@VItem@Fulfillment@VCCS@3@V4563@@_Alloc_construct@std@@SAXHAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@PEAVItem@Fulfill
namespace f4m_1426d1340 {
// std_Alloc_construct_Fn_3: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f020.
struct _FUN_14268f020
{
    int unk00;

    _FUN_14268f020(const _FUN_14268f020& src);
};

void std_Alloc_construct_Fn_3(void* unused, void* unused2, _FUN_14268f020* dest, const _FUN_14268f020* src)
{
    new (dest) _FUN_14268f020(*src);
}
}   // namespace f4m_1426d1340

// @f4 0x1426d13d0
// ??$_Umove@PEAVAssociatedMedia@VCCS@bnet@@@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAAPEAVAssociatedMedia@VCCS@bnet@@PEAV234@00@Z
namespace f4m_1426d13e0 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d13e0

// @f4 0x1426d1410
// ??$_Umove@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAP
namespace f4m_1426d1420 {
struct Tag
{
};
void std_Uninit_move_2(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_2(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_2(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d1420

// @f4 0x1426d1450
// ??$_Umove@PEAVItem@Fulfillment@VCCS@bnet@@@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAPEAVItem@Fulfillment@VCCS@bnet@@PEAV2345@00@Z
namespace f4m_1426d1460 {
struct Tag
{
};
void std_Uninit_move_3(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_3(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_3(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426d1460

// @f4 0x1426d1490
// ??$_Uninit_move@PEAVAssociatedMedia@VCCS@bnet@@PEAV123@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@V123@@std@@YAPEAVAssociatedMedia@VCCS@bnet@@PEAV123@00AEAU?$_Wrap_alloc@V?$StdAllocator@VAss
namespace f4m_1426d14a0 {
// src: PDB 1.10.155

namespace bnet {
class VCCS {
public:
    struct AssociatedMedia {
        std::aligned_storage<0x4f8, 8>::type storage;

        AssociatedMedia(AssociatedMedia&);
        ~AssociatedMedia();
    };
};

namespace _impl {
template <class T>
class StdAllocator;
}
}

using bnet::VCCS;
typedef VCCS::AssociatedMedia Media;
typedef bnet::_impl::StdAllocator<Media> MediaAllocator;

void FUN_142621780(MediaAllocator* allocator, Media* item);

// src: PDB 1.10.155
Media* UninitMove_1426d14a0(Media* _First, Media* _Last, Media* _Dest,
                           MediaAllocator& _Al) {
    Media* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Media(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            FUN_142621780(&_Al, _Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426d14a0

// @f4 0x1426d1500
// ??$_Uninit_move@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@PEAV12345@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@V12345@@std@@YAPEAVFieldData@LocalizationData@Catalo
namespace f4m_1426d1510 {
// Copy-constructs a range of 0x198-byte string pairs into uninitialized storage,
// destroying the already built elements if a constructor throws. Returns the end of the destination.
// src: StringPair_14268ed30 copy ctor in shared symbol map; reasoned: std_Uninit_move_2

struct StringPair_14268ed30 {
    __int64 data[51];
    StringPair_14268ed30(const StringPair_14268ed30& o);
    ~StringPair_14268ed30();
};

typedef StringPair_14268ed30 Pair;

void FUN_14268b180(void* al, Pair* p);

inline void construct(Pair* where, const Pair& v) { ::new ((void*)where) Pair(v); }

Pair* std_Uninit_move_2(Pair* first, Pair* last, Pair* dest, void* al)
{
    Pair* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, *first);
    } catch (...) {
        for (; next != dest; ++next)
            FUN_14268b180(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426d1510

// @f4 0x1426d1570
// ??$_Uninit_move@PEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@V1234@@std@@YAPEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@00AEAU?$_Wrap_alloc@V?$StdAllocato
namespace f4m_1426d1580 {
// src: PDB 1.10.155

struct Elem_1426d1580 {
    uint8_t unk00[0x298];
    __forceinline Elem_1426d1580(Elem_1426d1580& o);
    ~Elem_1426d1580();
};
void Fulfillment_Item_ctor(Elem_1426d1580* dst, Elem_1426d1580* src);
extern "C" void std_Wrap_alloc_destroy(void* alloc, void* elem);
inline Elem_1426d1580::Elem_1426d1580(Elem_1426d1580& o) { Fulfillment_Item_ctor(this, &o); }

struct Alloc_1426d1580 {
    void destroy(Elem_1426d1580* p) { std_Wrap_alloc_destroy(this, p); }
};

Elem_1426d1580* UninitMove_1426d1580(Elem_1426d1580* _First, Elem_1426d1580* _Last, Elem_1426d1580* _Dest, Alloc_1426d1580& _Al) {
    Elem_1426d1580* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426d1580(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426d1580

// @f4 0x1426d15e0
// ??$_Uninitialized_move@PEAVAssociatedMedia@VCCS@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVAssociatedMedia@VCCS@bnet@@PEAV123@00AEAU?$_Wrap
namespace f4m_1426d15f0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d15f0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d15f0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d15f0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d15f0

// @f4 0x1426d1600
// ??$_Uninitialized_move@PEAVFieldData@LocalizationData@Catalog@VCCS@bnet@@PEAV12345@U?$_Wrap_alloc@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVFieldDat
namespace f4m_1426d1610 {
// std_Uninitialized_move_2: passes its four arguments on to std_Uninit_move_2 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d1610 {
};

void std_Uninit_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d1610 a_tag);

void std_Uninitialized_move_2(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d1610 tag;
    std_Uninit_move_2(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d1610

// @f4 0x1426d1620
// ??$_Uninitialized_move@PEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@U?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@@std@@YAPEAVItem@Fulfillment@VCCS@bnet@@PEAV1234@00AEAU?$
namespace f4m_1426d1630 {
// std_Uninitialized_move_3: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426d1630 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426d1630 a_tag);

void std_Uninitialized_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426d1630 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426d1630

// @f4 0x1426d1700
// ??$construct@VAssociatedMedia@VCCS@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVAssociatedMedia@VCCS@bnet@@$$QEAV234@@Z
namespace f4m_1426d1710 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void std_Wrap_alloc_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d1710

// @f4 0x1426d1730
// ??$construct@VAssociatedMedia@VCCS@bnet@@V123@@?$allocator_traits@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@PEAVAsso
namespace f4m_1426d1740 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void std_allocator_traits_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d1740

// @f4 0x1426d1760
// ??$construct@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V12345@@?$_Wrap_alloc@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVFieldData@LocalizationData@
namespace f4m_1426d1770 {
void LocalizationData_FieldData_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            LocalizationData_FieldData_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1770
void std_Wrap_alloc_construct_2(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426d1770

// @f4 0x1426d1790
// ??$construct@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V12345@@?$allocator_traits@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VFieldDat
namespace f4m_1426d17a0 {
// src: placeholder name std_allocator_traits_construct_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void LocalizationData_FieldData_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { LocalizationData_FieldData_ctor(this, &other); }
};

void std_allocator_traits_construct_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d17a0

// @f4 0x1426d1800
// ??$construct@VItem@Fulfillment@VCCS@bnet@@V1234@@?$_Wrap_alloc@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@QEAAXPEAVItem@Fulfillment@VCCS@bnet@@$$QEAV2345@@Z
namespace f4m_1426d1810 {
void Fulfillment_Item_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            Fulfillment_Item_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426d1810
void std_Wrap_alloc_construct_3(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426d1810

// @f4 0x1426d1830
// ??$construct@VItem@Fulfillment@VCCS@bnet@@V1234@@?$allocator_traits@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@@std@@SAXAEAV?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@PEAV
namespace f4m_1426d1840 {
// src: placeholder name std_allocator_traits_construct_3 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { Fulfillment_Item_ctor(this, &other); }
};

void std_allocator_traits_construct_3(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d1840

// @f4 0x1426d1930
// ??$str@V?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$BasicSubString@D@bnet@@QEBA?AV?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_1426d1940 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_1426d1940
{
    void* first;
    void* last;
    void* end;
    Buffer_1426d1940() : first(0), last(0), end(0) {}
    ~Buffer_1426d1940();
};

struct String_1426d1940
{
    Buffer_1426d1940 buffer;
    void* extra;
    char flags;
    String_1426d1940(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        detail_FixedString_Append_2(text, length);
    }
    void detail_FixedString_Append_2(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_1426d1940
{
    const char* text;
    unsigned __int64 length;
    String_1426d1940 bnet_BasicSubString_str() const;
};

String_1426d1940 View_1426d1940::bnet_BasicSubString_str() const
{
    return String_1426d1940(text, length);
}
}   // namespace f4m_1426d1940

// @f4 0x1426d19a0
// ??0?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426d19b0 {
// src: PC_PDB_2019 0x1426d19b0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426d19b0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426d19b0();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_1426d19b0::FixedVectorImpl2_1426d19b0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_1426d19b0

// @f4 0x1426d1a20
// ??0?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_1426d1a30 {
// src: PC_PDB_2019 0x1426d1a30
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426d1a30 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426d1a30();
};

void detail_FixedString_Append_2(void* apThis);

FixedVectorImpl2_1426d1a30::FixedVectorImpl2_1426d1a30()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append_2(this);
}
}   // namespace f4m_1426d1a30

// @f4 0x1426d1ce0
// ?ConvertItem@Converter@Catalog@VCCS@bnet@@SAXAEBVElementNode@4@AEAVItem@234@AEAW4BNetError@4@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@4@@Z
namespace f4m_1426d1cf0 {
namespace bnet {

class ElementNode;
struct ErrorMessage;

struct JsonStringSlice {
    const char* data;
    uint64_t length;
};

struct JsonParseContext {
    JsonParseContext(
        const char* inFunctionName,
        ElementNode* inObject,
        uint64_t* inErrorCode,
        ErrorMessage* inErrorText)
        : functionName(inFunctionName),
          object(inObject),
          errorCode(inErrorCode),
          errorText(inErrorText) {}

    const char* functionName;
    ElementNode* object;
    uint64_t* errorCode;
    ErrorMessage* errorText;
};

namespace VCCS {

struct FixedString112 {
    uint64_t length;
    char text[0x70 - sizeof(uint64_t)];
};

struct FixedString88 {
    uint64_t length;
    char text[0x58 - sizeof(uint64_t)];
};

struct FixedString336 {
    uint64_t length;
    char text[0x150 - sizeof(uint64_t)];
};

struct FixedString72 {
    uint64_t length;
    char text[0x48 - sizeof(uint64_t)];
};

struct FixedString232 {
    uint64_t length;
    char text[0xE8 - sizeof(uint64_t)];
};

struct PriceList {
    uint64_t entries[0x38A0 / sizeof(uint64_t)];
};

struct FulfillmentList {
    uint64_t entries[0x2B8 / sizeof(uint64_t)];
};

struct AssociatedMediaList {
    uint64_t entries[0x518 / sizeof(uint64_t)];
};

struct LocalizedData {
    uint64_t head;
};

struct CatalogItem {
    uint32_t catalogItemId;
    FixedString112 externalId;
    FixedString88 name;
    FixedString336 description;
    FixedString72 sku;
    PriceList prices;
    FixedString232 image;
    FulfillmentList fulfillments;
    AssociatedMediaList associatedMedia;
    LocalizedData localizedData;
};

}  // namespace VCCS

}  // namespace bnet

typedef void (*JsonElementConverter)();

extern "C" {
bool ConversionUtil_ConvertInteger64T_operator(
    bnet::JsonParseContext* context,
    const char* field,
    int64_t* value,
    uint32_t flags);
uint32_t bnet_ElementNode_GetString(
    bnet::ElementNode* object,
    const char* field,
    bnet::JsonStringSlice* value);
void detail_FixedString_format(bnet::ErrorMessage* buffer, const char* format, ...);
void bnet_JsonSubString_CopyTo_4(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_5(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_2(bnet::JsonStringSlice* value, void* dest);
void bnet_JsonSubString_CopyTo_3(bnet::JsonStringSlice* value, void* dest);
bool ConversionUtil_ConvertArrayT_operator_5(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool ConversionUtil_ConvertArrayT_operator_3(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
bool ConversionUtil_ConvertArrayT_operator(
    bnet::JsonParseContext* context,
    const char* field,
    JsonElementConverter converter,
    void* dest,
    bool optional);
uint32_t bnet_ElementNode_GetNode(
    bnet::ElementNode* object,
    const char* field,
    int64_t* value);
void Catalog_Converter_ConvertLocalizationData(
    int64_t node,
    void* dest,
    uint64_t* errorCode,
    bnet::ErrorMessage* errorText);
void VCCS_Converter_ConvertPrice();
void Fulfillment_Converter_ConvertItem();
void VCCS_Converter_ConvertAssociatedMedia();
}

namespace bnet {
namespace VCCS {

static const uint64_t kErrorMissingField = 0x2000000000005ULL;
static const uint64_t kErrorInvalidValue = 0x2000000000006ULL;

// src: string "ConvertItem"
void ConvertCatalogItem(
    ElementNode* object,
    CatalogItem* item,
    uint64_t* errorCode,
    ErrorMessage* errorText) {
    JsonParseContext idContext("ConvertItem", object, errorCode, errorText);
    JsonParseContext arrayContext("ConvertItem", object, errorCode, errorText);
    JsonStringSlice slice;
    int64_t value;

    *errorCode = 0;

    if (!ConversionUtil_ConvertInteger64T_operator(&idContext, "catalog_item_id", &value, 0)) {
        return;
    }

    if (value < 0) {
        *errorCode = kErrorInvalidValue;
        detail_FixedString_format(
            errorText,
            "ConvertItem: \"catalog_item_id\" had invalid value %lld",
            value);
        return;
    }
    item->catalogItemId = static_cast<uint32_t>(value);

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "catalog_item_external_id", &slice)) {
        bnet_JsonSubString_CopyTo_4(&slice, &item->externalId);
    } else {
        detail_FixedString_format(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "catalog_item_external_id");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "name", &slice)) {
        bnet_JsonSubString_CopyTo_5(&slice, &item->name);
    } else {
        detail_FixedString_format(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "name");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "description", &slice)) {
        bnet_JsonSubString_CopyTo(&slice, &item->description);
    } else {
        detail_FixedString_format(
            errorText,
            "%s: \"%s\" not found in JSON",
            "ConvertItem",
            "description");
        *errorCode = kErrorMissingField;
        return;
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "sku", &slice)) {
        bnet_JsonSubString_CopyTo_2(&slice, &item->sku);
    }

    slice.data = 0;
    slice.length = 0;
    if (!bnet_ElementNode_GetString(object, "image", &slice)) {
        bnet_JsonSubString_CopyTo_3(&slice, &item->image);
    }

    if (!ConversionUtil_ConvertArrayT_operator_5(&arrayContext, "prices", VCCS_Converter_ConvertPrice, &item->prices, false)) {
        return;
    }

    ConversionUtil_ConvertArrayT_operator_3(&arrayContext, "fulfillments", Fulfillment_Converter_ConvertItem, &item->fulfillments, true);
    ConversionUtil_ConvertArrayT_operator(&arrayContext, "associated_media", VCCS_Converter_ConvertAssociatedMedia, &item->associatedMedia, true);

    if (bnet_ElementNode_GetNode(object, "localized_data", &value)) {
        return;
    }

    Catalog_Converter_ConvertLocalizationData(value, &item->localizedData, errorCode, errorText);
}

}  // namespace VCCS
}  // namespace bnet
}   // namespace f4m_1426d1cf0

// @f4 0x1426d22c0
// ?CopyStaticToDynamic@?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426d22d0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct VectorItem {
    char storage[0x4f8];
};

struct VectorHost {
    char* first;         // 0x00
    char* last;          // 0x08
    char* storageEnd;    // 0x10
    size_t count;        // 0x18
    VectorItem items[1]; // 0x20
};

void std_vector_Reallocate(VectorHost* self, size_t requested);
void std_vector_push_back(VectorHost* self, void* item);
void impl_FixedVector_ClearStaticBuffer(VectorHost* self);

void impl_FixedVector_CopyStaticToDynamic(VectorHost* self, size_t requested)
{
    size_t capacity = (size_t)((self->storageEnd - self->first) / (ptrdiff_t)sizeof(VectorItem));
    if (capacity < requested) {
        if (requested > (size_t)-1 / sizeof(VectorItem)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(self, requested);
    }
    for (size_t i = 0; i < self->count; ++i) {
        std_vector_push_back(self, &self->items[i]);
    }
    impl_FixedVector_ClearStaticBuffer(self);
}
}   // namespace f4m_1426d22d0

// @f4 0x1426d2370
// ?CopyStaticToDynamic@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426d2380 {
extern void (*DAT_1465a34c0)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 408-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0x198 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void std_vector_Reallocate_2(RecordSet* set, uint64_t count);
void std_vector_push_back_2(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0xa0a0a0a0a0a0a0ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate_2(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void impl_FixedVector_CopyStaticToDynamic_2(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        std_vector_push_back_2(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace f4m_1426d2380

// @f4 0x1426d2710
// ?_Reallocate@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426d2720 {
// std::vector<bnet element (0x4f8 bytes), bnet allocator>::_Reallocate
struct Elem_1426d14a0
{
    char data[0x4f8];
};
typedef Elem_1426d14a0 StatusEntry; // element name from the symbol map

extern void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426d2720
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426d2720 {};
inline NonscalarTag_1426d2720 _Ptr_cat_1426d2720(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426d2720 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d2720& _Al, StatusEntry* _Pval, NonscalarTag_1426d2720 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d2720(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d2720& _Al)
{
    return std_Uninit_move(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d2720(_First, _Dest));
}
void std_vector_Destroy(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_1426d2720 _Getal() const { return Alloc_1426d2720(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d2720(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate(unsigned __int64 _Count)
{
    Alloc_1426d2720 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d2720

// @f4 0x1426d27e0
// ?_Reallocate@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAX_K@Z
namespace f4m_1426d27f0 {
// std::vector<bnet element (0x198 bytes), bnet allocator>::_Reallocate
struct Elem_1426d1510
{
    char data[0x198];
};
typedef Elem_1426d1510 StatusEntry; // element name from the symbol map

extern void* (*impl_Memory_s_allocator)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426d27f0
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)impl_Memory_s_allocator(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426d27f0 {};
inline NonscalarTag_1426d27f0 _Ptr_cat_1426d27f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426d27f0 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* std_Uninit_move_2(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d27f0& _Al, StatusEntry* _Pval, NonscalarTag_1426d27f0 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d27f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d27f0& _Al)
{
    return std_Uninit_move_2(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d27f0(_First, _Dest));
}
void std_vector_Destroy_2(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_1426d27f0 _Getal() const { return Alloc_1426d27f0(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d27f0(_First, _Last, _Ptr, _Getal());
    }
    void std_vector_Reallocate_2(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::std_vector_Reallocate_2(unsigned __int64 _Count)
{
    Alloc_1426d27f0 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        std_vector_Destroy_2(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d27f0

// @f4 0x1426d28b0
// ?_Reallocate@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_1426d28c0 {
extern void* (*impl_Memory_s_allocator)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

struct Elem_1426d28c0
{
    char bytes[0x298];
};

struct Alloc_1426d28c0
{
};

struct Vec_1426d28c0
{
    void Reallocate(size_t count);

    Elem_1426d28c0* first;      // 0x00
    Elem_1426d28c0* last;       // 0x08
    Elem_1426d28c0* end;        // 0x10
};

Elem_1426d28c0* std_Uninit_move_3(Elem_1426d28c0* first, Elem_1426d28c0* last, Elem_1426d28c0* dest, Alloc_1426d28c0& al, void* zero, Alloc_1426d28c0 alCopy);
void std_vector_Destroy_3(Vec_1426d28c0* self, Elem_1426d28c0* first, Elem_1426d28c0* last);

void Vec_1426d28c0::Reallocate(size_t count)
{
    Alloc_1426d28c0 al;
    Elem_1426d28c0* mem = (Elem_1426d28c0*)impl_Memory_s_allocator(count * sizeof(Elem_1426d28c0));
    try
    {
        std_Uninit_move_3(first, last, mem, al, 0, al);
    }
    catch (...)
    {
        DAT_1465a34c0(mem);
        throw;
    }
    size_t size = last - first;
    if (first)
    {
        std_vector_Destroy_3(this, first, last);
        DAT_1465a34c0(first);
    }
    end = mem + count;
    last = mem + size;
    first = mem;
}
}   // namespace f4m_1426d28c0

// @f4 0x1426d2980
// ?_Reserve@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@IEAAX_K@Z
namespace f4m_1426d2990 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3750 {
    char data[0x4f8];
};
struct Vector_1426d3750 {
    Element_1426d3750* first;
    Element_1426d3750* last;
    Element_1426d3750* end;
};
size_t std_vector_Grow_to(Vector_1426d3750* vector, size_t count);
void std_vector_Reallocate(Vector_1426d3750* vector, size_t capacity);

// Makes room for count more 0x4f8-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_1426d3750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3385A29DC94203 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_1426d2990

// @f4 0x1426d2a20
// ?_Reserve@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@IEAAX_K@Z
namespace f4m_1426d2a30 {
struct EntryVectorStorage
{
    char* begin;
    char* end;
    char* storageEnd;
};

size_t std_vector_Grow_to_2(const EntryVectorStorage* storage, size_t requestedCapacity);
void std_vector_Reallocate_2(EntryVectorStorage* storage, size_t newCapacity);

void std_vector_Reserve_2(EntryVectorStorage* storage, size_t additionalEntries)
{
    const ptrdiff_t entrySize = 408;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    const size_t available = (storage->storageEnd - storage->end) / entrySize;
    if (available < additionalEntries)
    {
        const size_t size = (storage->end - storage->begin) / entrySize;
        if (maxCapacity - size < additionalEntries)
            std::_Xlength_error("vector<T> too long");
        const size_t capacity = std_vector_Grow_to_2(storage, size + additionalEntries);
        std_vector_Reallocate_2(storage, capacity);
    }
}
}   // namespace f4m_1426d2a30

// @f4 0x1426d2ac0
// ?_Reserve@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@IEAAX_K@Z
namespace f4m_1426d2ad0 {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage.
struct ElementVector {
    char* first;    // +0x00
    char* last;     // +0x08
    char* storageEnd;  // +0x10
};

void* std_vector_Grow_to_3(ElementVector* self, size_t capacity);
void std_vector_Reallocate_3(ElementVector* self, void* fresh);

// src: reasoned name - MSVC std::vector<T>::_Reallocate shape (0x298-byte elements,
// the "vector<T> too long" length check and a two-step grow helper pair).
void std_vector_Reserve_3(ElementVector* self, size_t count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)664);
    if (available >= count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)664);
    if (0x62b2e43dafcea6ULL - used < count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = std_vector_Grow_to_3(self, used + count);
    std_vector_Reallocate_3(self, fresh);
}
}   // namespace f4m_1426d2ad0

// @f4 0x1426d2bf0
// ?append@?$FixedString@D$0BCM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426d2c00 {
void detail_FixedString_Append(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append(apThis);
	return apThis;
}
}   // namespace f4m_1426d2c00

// @f4 0x1426d2c10
// ?back@?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAVAssociatedMedia@VCCS@3@XZ
namespace f4m_1426d2c20 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F8(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f8;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f8 + base;
    }
    return offset - 0x4d8 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d2c20

// @f4 0x1426d2c40
// ?back@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAAAEAVItem@Fulfillment@VCCS@3@XZ
namespace f4m_1426d2c50 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride298(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x298;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x298 + base;
    }
    return offset - 0x278 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d2c50

// @f4 0x1426d2c70
// ?back@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAAEAVAssociatedMedia@VCCS@bnet@@XZ
namespace f4m_1426d2c80 {
struct Object_1426d2c80 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x4f8 bytes into it).
void* std_vector_back(Object_1426d2c80* object)
{
    return object->member - 0x4F8;
}
}   // namespace f4m_1426d2c80

// @f4 0x1426d2c80
// ?back@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAAEAVItem@Fulfillment@VCCS@bnet@@XZ
namespace f4m_1426d2c90 {
struct Object_1426d2c90 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x298 bytes into it).
void* std_vector_back_2(Object_1426d2c90* object)
{
    return object->member - 0x298;
}
}   // namespace f4m_1426d2c90

// @f4 0x1426d2c90
// ?back@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAAEAVPrice@VCCS@bnet@@XZ
namespace f4m_1426d2ca0 {
struct Object_1426d2ca0 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x710 bytes into it).
void* std_vector_back_3(Object_1426d2ca0* object)
{
    return object->member - 0x710;
}
}   // namespace f4m_1426d2ca0

// @f4 0x1426d2ca0
// ?capacity@?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d2cb0 {
struct Range
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* current;
};

uint64_t impl_FixedVector_capacity(Range* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end)
        return (object->current - begin) / 1272;
    return 1;
}
}   // namespace f4m_1426d2cb0

// @f4 0x1426d2ce0
// ?capacity@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d2cf0 {
struct Entry_1426d2cf0 {
    char data[0x198];
};
struct Object_1426d2cf0 {
    Entry_1426d2cf0* begin;     // 00
    Entry_1426d2cf0* end;       // 08
    Entry_1426d2cf0* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t impl_FixedVector_capacity_2(Object_1426d2cf0* object)
{
    Entry_1426d2cf0* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace f4m_1426d2cf0

// @f4 0x1426d2d20
// ?capacity@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d2d30 {
struct Entry_1426d2d30 {
    char data[0x298];
};
struct Object_1426d2d30 {
    Entry_1426d2d30* begin;     // 00
    Entry_1426d2d30* end;       // 08
    Entry_1426d2d30* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t impl_FixedVector_capacity_3(Object_1426d2d30* object)
{
    Entry_1426d2d30* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace f4m_1426d2d30

// @f4 0x1426d2d60
// ?construct@?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVAssociatedMedia@VCCS@3@$$QEAV453@@Z
namespace f4m_1426d2d70 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void impl_StdAllocator_construct(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d2d70

// @f4 0x1426d2d90
// ?construct@?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVFieldData@LocalizationData@Catalog@VCCS@3@$$QEAV45673@@Z
namespace f4m_1426d2da0 {
// src: placeholder name impl_StdAllocator_construct_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void LocalizationData_FieldData_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { LocalizationData_FieldData_ctor(this, &other); }
};

void impl_StdAllocator_construct_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d2da0

// @f4 0x1426d2dc0
// ?construct@?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@bnet@@QEAAXPEAVItem@Fulfillment@VCCS@3@$$QEAV4563@@Z
namespace f4m_1426d2dd0 {
// src: placeholder name impl_StdAllocator_construct_3 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { Fulfillment_Item_ctor(this, &other); }
};

void impl_StdAllocator_construct_3(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d2dd0

// @f4 0x1426d2f20
// ?emplace_back@?$FixedVector@VAssociatedMedia@VCCS@bnet@@$00$00V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAVAssociatedMedia@VCCS@3@XZ
namespace f4m_1426d2f30 {
struct Object_1426d2f30
{
    uint8_t* begin;         
    uint8_t* end;           
    uint64_t unk10;         
    uint64_t count;         
};

void std_vector_emplace_back(Object_1426d2f30* buffer);
void impl_FixedVector_CopyStaticToDynamic(Object_1426d2f30* buffer, uint64_t value);
uint8_t* impl_Memory_PlacementNew(uint8_t* slot);

uint8_t* impl_FixedVector_emplace_back(Object_1426d2f30* buffer)
{
    if (buffer->begin != buffer->end)
    {
        std_vector_emplace_back(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    const uint64_t next = buffer->count + 1;
    if (next > 1)
    {
        impl_FixedVector_CopyStaticToDynamic(buffer, next);
        std_vector_emplace_back(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    uint8_t* slot = impl_Memory_PlacementNew(reinterpret_cast<uint8_t*>(buffer) - 0x4d8 + next * 0x4f8);
    ++buffer->count;
    return slot;
}
}   // namespace f4m_1426d2f30

// @f4 0x1426d2fd0
// ?emplace_back@?$FixedVector@VItem@Fulfillment@VCCS@bnet@@$00$00V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@_impl@bnet@@QEAAAEAVItem@Fulfillment@VCCS@3@XZ
namespace f4m_1426d2fe0 {
struct Cursor {
    Cursor() : data(), field_18(0), flag(0) {}

    std::vector<uint8_t> data;
    void* field_18;
    uint8_t flag;
};

struct Element {
    Element()
    {
        cursor.data.clear();
        limit = 0x7fffffff;
        active = 0;
    }

    void* field_00;
    Cursor cursor;
    uint8_t field_30[0x240];
    int32_t limit;
    uint8_t field_274[0x1c];
    uint8_t active;
    uint8_t field_291[7];
};

struct ElementList {
    Element* begin;
    Element* end;
    void* field_10;
    size_t count;
    Element inlineElements[1];
};

void impl_FixedVector_CopyStaticToDynamic_3(ElementList* list, size_t capacity);
void std_vector_emplace_back_2(ElementList* list);

// Appends a default-constructed element, using the inline storage while the list is empty and holds nothing yet.
Element* impl_FixedVector_emplace_back_2(ElementList* list)
{
    if (list->begin != list->end) {
        std_vector_emplace_back_2(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    size_t newCount = list->count + 1;
    if (newCount > 1) {
        impl_FixedVector_CopyStaticToDynamic_3(list, newCount);
        std_vector_emplace_back_2(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    Element* element = new (&list->inlineElements[newCount - 1]) Element;
    ++list->count;
    return element;
}
}   // namespace f4m_1426d2fe0

// @f4 0x1426d30b0
// ?emplace_back@?$FixedVector@VPrice@VCCS@bnet@@$07$00V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@_impl@bnet@@QEAAAEAVPrice@VCCS@3@XZ
namespace f4m_1426d30c0 {
struct Element_1426d30c0 {
    uint8_t data[0x710];                  
};

struct Container_1426d30c0 {
    uint8_t* begin;                       
    uint8_t* current;                     
    uint64_t unk10;                       
    uint64_t count;                       
    Element_1426d30c0 elements[8];        
};

void std_vector_emplace_back_3(Container_1426d30c0* container);
void impl_FixedVector_CopyStaticToDynamic_4(Container_1426d30c0* container, uint64_t count);
Element_1426d30c0* impl_Memory_PlacementNew_5(Element_1426d30c0* element);

Element_1426d30c0* impl_FixedVector_emplace_back_3(Container_1426d30c0* container)
{
    Container_1426d30c0* self = container;

    if (self->begin != self->current)
    {
        std_vector_emplace_back_3(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element_1426d30c0);
        return reinterpret_cast<Element_1426d30c0*>(end) - 1;
    }

    uint64_t next = self->count + 1;
    if (next > 8)
    {
        impl_FixedVector_CopyStaticToDynamic_4(self, next);
        std_vector_emplace_back_3(self);
        uint8_t* end = self->current;
        self->count = (int64_t)(end - self->begin) / (int64_t)sizeof(Element_1426d30c0);
        return reinterpret_cast<Element_1426d30c0*>(end) - 1;
    }

    Element_1426d30c0* element = impl_Memory_PlacementNew_5(&self->elements[next - 1]);
    ++self->count;
    return element;
}
}   // namespace f4m_1426d30c0

// @f4 0x1426d3160
// ?emplace_back@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_1426d3170 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + N-char inline buffer.
template <size_t N>
struct FixedString_1426d3170
{
    FixedString_1426d3170() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[N];               // 0x20
};

// 0x4f8-byte element: kind + two fixed strings
struct Element_1426d3170
{
    Element_1426d3170() : m_kind(0) {}

    int m_kind;                                 // 0x000
    FixedString_1426d3170<200> m_first;         // 0x008
    FixedString_1426d3170<1000> m_second;       // 0x0f0
};

template <class T>
struct Alloc_1426d3170
{
    void construct(T* ptr) { ::new ((void*)ptr) T(); }
};

// Stand-in for the std::vector<Element> instantiation: its _Reserve (std_vector_Reserve) is not in the
// symbol map, so the real <vector> emplace_back cannot bind it.
class Vec_1426d3170 : public Alloc_1426d3170<Element_1426d3170>
{
public:
    void std_vector_emplace_back();                       // emplace_back()
    void std_vector_Reserve(size_t count);           // _Reserve

    Element_1426d3170* _Myfirst;                // 0x00
    Element_1426d3170* _Mylast;                 // 0x08
    Element_1426d3170* _Myend;                  // 0x10
};

void Vec_1426d3170::std_vector_emplace_back()
{
    if (_Mylast == _Myend)
        std_vector_Reserve(1);
    construct(_Mylast);
    ++_Mylast;
}
}   // namespace f4m_1426d3170

// @f4 0x1426d31f0
// ?emplace_back@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAXXZ
namespace f4m_1426d3200 {
struct Object_6d3200;

struct Object2_6d3200
{
    uint8_t pad0[0x8];
    uint64_t m8;
    volatile uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    unsigned char m28;
    uint8_t pad29[0x247];
    volatile int m270;
    uint8_t pad274[0x1c];
    volatile unsigned char m290;
};

struct Object_6d3200
{
    uint8_t pad0[0x8];
    Object2_6d3200* m8;
    void* m10;
};

extern "C" void* std_vector_Reserve_3(Object_6d3200*, int);

void std_vector_emplace_back_2(Object_6d3200* apArg1)
{
    if ((void*)apArg1->m8 == (void*)apArg1->m10)
    {
        std_vector_Reserve_3(apArg1, 1);
    }
    if (apArg1->m8 != 0)
    {
        Object2_6d3200* value2 = apArg1->m8;
        value2->m8 = 0;
        value2->m10 = 0;
        value2->m18 = 0;
        value2->m20 = 0;
        value2->m28 = 0;
        value2->m10 = value2->m8;
        value2->m270 = 0x7fffffff;
        value2->m290 = 0;
    }
    (*(__int64*)&apArg1->m8) += 0x298;
}
}   // namespace f4m_1426d3200

// @f4 0x1426d3260
// ?emplace_back@?$vector@VPrice@VCCS@bnet@@V?$StdAllocator@VPrice@VCCS@bnet@@@_impl@3@@std@@QEAAXXZ
namespace f4m_1426d3270 {
// src: reasoned name (VS2012 vector emplace_back shape, element bnet::VCCS::Price as the bound _Reserve says): appends a
// default-constructed 0x710-byte price record, growing the storage by one first when it is full.

// bnet fixed string with a heap fallback: heap vector, length, then the inline characters
struct CharVector
{
    CharVector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    void clear() { _Mylast = _Myfirst; }

    char* _Myfirst;
    char* _Mylast;
    char* _Myend;
};

struct PriceString
{
    PriceString() : length(0) { inlineChars[0] = 0; heap.clear(); }

    CharVector heap;          // 20
    size_t length;            // 38
    char inlineChars[0xc8];   // 40
};

struct PriceList
{
    PriceList() : first(0), last(0), end(0) {}

    void* first;
    void* last;
    void* end;
};

struct VCCS_Price
{
    VCCS_Price() : type(0), unk08(0), unk10(0), isSet(false), hasOverflow(false) {}

    int32_t type;             // 000
    void* unk08;              // 008
    void* unk10;              // 010
    bool isSet;               // 018
    PriceString currency;     // 020
    PriceList listA;          // 108
    PriceList listB;          // 120
    char unk138[0x708 - 0x138];
    bool hasOverflow;         // 708
};

class bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector
{
public:
    void _Reserve(size_t count);
    void emplace_back();

    VCCS_Price* _Myfirst;     // 00
    VCCS_Price* _Mylast;      // 08
    VCCS_Price* _Myend;       // 10
};

void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::emplace_back()
{
    if (_Mylast == _Myend)
        _Reserve(1);
    ::new ((void*)_Mylast) VCCS_Price();
    ++_Mylast;
}
}   // namespace f4m_1426d3270

// @f4 0x1426d3310
// ?push_back@?$FixedVector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@$04$00V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@_impl@bnet@@QEAAX$$QEAVFieldData@LocalizationData
namespace f4m_1426d3320 {
struct StringPair_14268ed30 {
    unsigned __int64 storage[51];
    StringPair_14268ed30(const StringPair_14268ed30& source);
};
struct Item_1426d34b0 : StringPair_14268ed30 {};
typedef Item_1426d34b0 Element;

template<class T> static void ConstructAt(T* destination, const Element& item) {
    new (destination) T(item);
}
class Vec_1426d34b0 {
public:
    void push_back(const Element& item);
    Element* first;
    Element* last;
    Element* limit;
};
class StringPairVector {
public:
    void impl_FixedVector_CopyStaticToDynamic_2(size_t capacity);
    void push_back(const Element& item);
private:
    Vec_1426d34b0 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[5];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void StringPairVector::push_back(const Element& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            impl_FixedVector_CopyStaticToDynamic_2(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426d3320

// @f4 0x1426d33d0
// ?push_back@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAX$$QEAVAssociatedMedia@VCCS@bnet@@@Z
namespace f4m_1426d33e0 {
// src: PDB 1.10.155

struct Item_1426d33e0;
void VCCS_AssociatedMedia_ctor(Item_1426d33e0* dst, const Item_1426d33e0* src);
void std_vector_Reserve(void* self, size_t count);

struct Item_1426d33e0 {
    uint8_t unk00[0x4f8];
    Item_1426d33e0(const Item_1426d33e0& o) { VCCS_AssociatedMedia_ctor(this, &o); }
};

struct Vec_1426d33e0 {
    Item_1426d33e0* _Myfirst;
    Item_1426d33e0* _Mylast;
    Item_1426d33e0* _Myend;

    void construct(Item_1426d33e0* _Ptr, const Item_1426d33e0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d33e0(_Val);
    }
    void push_back(const Item_1426d33e0& _Val);
};

void Vec_1426d33e0::push_back(const Item_1426d33e0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        const Item_1426d33e0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d33e0

// @f4 0x1426d34a0
// ?push_back@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@QEAAX$$QEAVFieldData@LocalizationData@Catalog@VCCS@bnet
namespace f4m_1426d34b0 {
// src: PDB 1.10.155

struct Item_1426d34b0;
void LocalizationData_FieldData_ctor(Item_1426d34b0* dst, const Item_1426d34b0* src);
void std_vector_Reserve_2(void* self, size_t count);

struct Item_1426d34b0 {
    uint8_t unk00[0x198];
    Item_1426d34b0(const Item_1426d34b0& o) { LocalizationData_FieldData_ctor(this, &o); }
};

struct Vec_1426d34b0 {
    Item_1426d34b0* _Myfirst;
    Item_1426d34b0* _Mylast;
    Item_1426d34b0* _Myend;

    void construct(Item_1426d34b0* _Ptr, const Item_1426d34b0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d34b0(_Val);
    }
    void push_back(const Item_1426d34b0& _Val);
};

void Vec_1426d34b0::push_back(const Item_1426d34b0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        const Item_1426d34b0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d34b0

// @f4 0x1426d3580
// ?push_back@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAX$$QEAVItem@Fulfillment@VCCS@bnet@@@Z
namespace f4m_1426d3590 {
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x298];
};

template <class T>
struct Alloc_1426d3590
{
    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
};

class Vec_1426d3590;
void std_vector_Reserve_3(Vec_1426d3590* v, size_t count);

class Vec_1426d3590 : public Alloc_1426d3590<Element_FUN_14268f020>
{
public:
    void std_vector_push_back_3(const Element_FUN_14268f020& value);

    Element_FUN_14268f020* first;
    Element_FUN_14268f020* last;
    Element_FUN_14268f020* end;
};

void Vec_1426d3590::std_vector_push_back_3(const Element_FUN_14268f020& value)
{
    if (&value < last && first <= &value)
    {
        size_t index = &value - first;
        if (last == end)
            std_vector_Reserve_3(this, 1);
        construct(last, first[index]);
    }
    else
    {
        if (last == end)
            std_vector_Reserve_3(this, 1);
        construct(last, value);
    }
    ++last;
}
}   // namespace f4m_1426d3590

// @f4 0x1426d3740
// ?reserve@?$vector@VAssociatedMedia@VCCS@bnet@@V?$StdAllocator@VAssociatedMedia@VCCS@bnet@@@_impl@3@@std@@QEAAX_K@Z
namespace f4m_1426d3750 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3750 {
    char data[0x4f8];
};
struct Vector_1426d3750 {
    Element_1426d3750* first;
    Element_1426d3750* last;
    Element_1426d3750* end;
};
void std_vector_Reallocate(Vector_1426d3750* vector, size_t count);

// Reserves room for count 0x4f8-byte elements.
void std_vector_reserve(Vector_1426d3750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x3385A29DC94203) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426d3750

// @f4 0x1426d37a0
// ?reserve@?$vector@VFieldData@LocalizationData@Catalog@VCCS@bnet@@V?$StdAllocator@VFieldData@LocalizationData@Catalog@VCCS@bnet@@@_impl@5@@std@@QEAAX_K@Z
namespace f4m_1426d37b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d37b0 {
    char data[0x198];
};
struct Vector_1426d37b0 {
    Element_1426d37b0* first;
    Element_1426d37b0* last;
    Element_1426d37b0* end;
};
void std_vector_Reallocate_2(Vector_1426d37b0* vector, size_t count);

// Reserves room for count 0x198-byte elements.
void std_vector_reserve_2(Vector_1426d37b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xA0A0A0A0A0A0A0) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(vector, count);
    }
}
}   // namespace f4m_1426d37b0

// @f4 0x1426d3800
// ?reserve@?$vector@VItem@Fulfillment@VCCS@bnet@@V?$StdAllocator@VItem@Fulfillment@VCCS@bnet@@@_impl@4@@std@@QEAAX_K@Z
namespace f4m_1426d3810 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3810 {
    char data[0x298];
};
struct Vector_1426d3810 {
    Element_1426d3810* first;
    Element_1426d3810* last;
    Element_1426d3810* end;
};
void std_vector_Reallocate_3(Vector_1426d3810* vector, size_t count);

// Reserves room for count 0x298-byte elements.
void std_vector_reserve_3(Vector_1426d3810* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x62B2E43DAFCEA6) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, count);
    }
}
}   // namespace f4m_1426d3810
