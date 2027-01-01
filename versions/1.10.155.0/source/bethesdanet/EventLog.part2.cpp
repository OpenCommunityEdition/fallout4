#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>

// @f4 0x1426068d0
// ??$?0W4BILoggingPlatform@Product@bnet@@@ToValue@_detail@_impl@bnet@@QEAA@W4BILoggingPlatform@Product@3@PEAX@Z
namespace f4m_1426068e0 {
extern void (*DAT_1465a34c0)(void*);

struct FixedFormatBuffer
{
    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];

    ~FixedFormatBuffer()
    {
        if (allocated)
            DAT_1465a34c0(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }
};

FixedFormatBuffer detail_ToValue_ctor(int value);

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer : private TextBytes
{
public:
    DynamicTextBuffer(int value);
    void detail_FixedString_Append(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const FixedFormatBuffer& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        detail_FixedString_Append(contents, textLength);
    }
};

// src: reasoned from the decimal formatter and buffer initialization
DynamicTextBuffer::DynamicTextBuffer(int value)
{
    Assign(detail_ToValue_ctor(value));
}
}   // namespace f4m_1426068e0

// @f4 0x142606990
// ??$AddKeyValue@$$T@JsonBuilder@_impl@bnet@@QEAAXPEBD$$T@Z
namespace f4m_1426069a0 {
extern void (*DAT_1465a34c0)(void* object);

struct Buffer_1426069a0
{
    void* data;
    uint8_t unk08[8];
    void* bufferPtr;
    uint8_t unk18[8];
    uint8_t buffer[0x710];

    void* Get() const
    {
        void* value = data;
        if (bufferPtr == value)
            value = (void*)buffer;
        return value;
    }

    ~Buffer_1426069a0()
    {
        if (data)
            DAT_1465a34c0(data);
    }
};

void impl_JsonBuilder_AddSeparator(void* object, void* data, void* source, void* extra);
void impl_JsonBuilder_AddKey(void* object, void* data);
Buffer_1426069a0 detail_ToValue_ctor_2(void* source);
void detail_FixedString_Append_2(void* object, void* value);

void impl_JsonBuilder_AddKeyValue(void* object, void* data, void* source, void* extra)
{
    impl_JsonBuilder_AddSeparator(object, data, source, extra);
    impl_JsonBuilder_AddKey(object, data);

    detail_FixedString_Append_2(object, detail_ToValue_ctor_2(source).Get());
}
}   // namespace f4m_1426069a0

// @f4 0x142606a20
// ??$AddKeyValue@PEBD@JsonBuilder@_impl@bnet@@QEAAXPEBD0@Z
namespace f4m_142606a30 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void impl_JsonBuilder_AddSeparator(void* self);
void impl_JsonBuilder_AddKey(void* self, void* a);
void detail_FixedString_Append_2(void* self, const char* s);

struct Text_142674f30;
Text_142674f30 detail_ToValue_ctor_3(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142674f30
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142674f30()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void impl_JsonBuilder_AddKeyValue_2(void* self, void* a, __int64 v)
{
    impl_JsonBuilder_AddSeparator(self);
    impl_JsonBuilder_AddKey(self, a);
    detail_FixedString_Append_2(self, detail_ToValue_ctor_3(v).c_str());
}
}   // namespace f4m_142606a30

// @f4 0x142606ab0
// ??$AddKeyValue@W4BILoggingPlatform@Product@bnet@@@JsonBuilder@_impl@bnet@@QEAAXPEBDW4BILoggingPlatform@Product@2@@Z
namespace f4m_142606ac0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void impl_JsonBuilder_AddSeparator(void* self);
void impl_JsonBuilder_AddKey(void* self, void* a);
void detail_FixedString_Append_2(void* self, const char* s);

struct Text_142685a00;
Text_142685a00 detail_ToValue_ctor_4(int v, int b);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_142685a00
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_142685a00()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void impl_JsonBuilder_AddKeyValue_3(void* self, void* a, int v)
{
    impl_JsonBuilder_AddSeparator(self);
    impl_JsonBuilder_AddKey(self, a);
    detail_FixedString_Append_2(self, detail_ToValue_ctor_4(v, 0).c_str());
}
}   // namespace f4m_142606ac0

// @f4 0x142606b40
// ??$AddKeyValue@_J@JsonBuilder@_impl@bnet@@QEAAXPEBD_J@Z
namespace f4m_142606b50 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void impl_JsonBuilder_AddSeparator(void* self);
void impl_JsonBuilder_AddKey(void* self, void* a);
void detail_FixedString_Append_2(void* self, const char* s);

struct Text_1426750a0;
Text_1426750a0 detail_ToValue_ctor_5(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_1426750a0
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_1426750a0()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void impl_JsonBuilder_AddKeyValue_4(void* self, void* a, __int64 v)
{
    impl_JsonBuilder_AddSeparator(self);
    impl_JsonBuilder_AddKey(self, a);
    detail_FixedString_Append_2(self, detail_ToValue_ctor_5(v).c_str());
}
}   // namespace f4m_142606b50

// @f4 0x142606bd0
// ??$AddKeyValue@_K@JsonBuilder@_impl@bnet@@QEAAXPEBD_K@Z
namespace f4m_142606be0 {
extern void (*DAT_1465a34c0)(void* p); // bnet free

void impl_JsonBuilder_AddSeparator(void* self);
void impl_JsonBuilder_AddKey(void* self, void* a);
void detail_FixedString_Append_2(void* self, const char* s);

struct Text_1426750f0;
Text_1426750f0 detail_ToValue_ctor_6(__int64 v);

// Temporary text buffer (bnet fixed-capacity string layout)
struct Text_1426750f0
{
    char* first;
    char* last;
    char* end;
    unsigned __int64 length;
    char buffer[0x710];
    __forceinline ~Text_1426750f0()
    {
        if (first)
            DAT_1465a34c0(first);
    }
    const char* c_str() const { return end == first ? buffer : first; }
};

void impl_JsonBuilder_AddKeyValue_5(void* self, void* a, __int64 v)
{
    impl_JsonBuilder_AddSeparator(self);
    impl_JsonBuilder_AddKey(self, a);
    detail_FixedString_Append_2(self, detail_ToValue_ctor_6(v).c_str());
}
}   // namespace f4m_142606be0

// @f4 0x142606f40
// ?AddGenericHeader@EventLog@bnet@@YAXAEBVGlobalInfo@2@AEAVJsonBuilder@_impl@2@W4EventType@EventLogType@2@_KV?$time_point@Usystem_clock@chrono@std@@V?$duration@_JU?$ratio@$00$0JIJGIA@@std@@@23@@chrono@s
namespace f4m_142606f50 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N, bool B1, bool B2, class A>
class FixedString {
public:
    const char* c_str() const { return kHeap.capacity() ? &*kHeap.begin() : acBuffer; }

    std::vector<char, A> kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Writes JSON text.
class JsonBuilder {
public:
    void AddSeparator();   // the comma before the next member
};

}  // namespace _impl
}  // namespace bnet

typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String_142606f50;
typedef bnet::_impl::JsonBuilder JsonBuilder;

struct Context_142606f50;

// The settings the context returns (only the members read here).
struct ContextObject_142606f50
{
    uint8_t unk00[0x80];
    char acGameVersion[0x5b0];        // 0x080
    uint32_t uiPlatformId;            // 0x630
};

// The telemetry service (only the members read here).
struct Telemetry_142606f50
{
    uint8_t unk00[0x1c769];
    uint8_t ucEnvironment;            // 0x1c769
    String_142606f50 kSessionId;      // 0x1c770
};

extern Telemetry_142606f50* bnet_g_bnet;
extern const char DAT_142c4bb83[];

// A point in time, passed by value.
struct TimeValue_142606f50 { uint64_t uiValue; };

void bnet_Utilities_GetTimestamp(TimeValue_142606f50 akTime, uint64_t* apSeconds, uint64_t* apMilliseconds);   // splits a time into seconds and milliseconds
ContextObject_142606f50* bnet_GlobalInfo_GetProduct(const Context_142606f50* apContext);                     // the context's settings
void impl_JsonBuilder_ObjectBegin(JsonBuilder* apBuilder, const char* apKey);                                    // opens an object member
void impl_JsonBuilder_AddKeyValue_2(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds a string member
void impl_JsonBuilder_AddKeyValue_5(JsonBuilder* apBuilder, const char* apKey, const char* apValue);               // adds the product id member
void impl_JsonBuilder_AddKeyValue_3(JsonBuilder* apBuilder, const char* apKey, uint32_t auiValue);                 // adds a number member
void impl_JsonBuilder_AddKeyValue_4(JsonBuilder* apBuilder, const char* apKey, uint64_t auiValue);                 // adds a 64-bit number member
void impl_JsonBuilder_AddKey(JsonBuilder* apBuilder, const char* apKey);                                    // writes a member's key
void detail_FixedString_Append_2(JsonBuilder* apBuilder, const char* apValue);                                  // writes a string value
void impl_JsonBuilder_ObjectEnd(JsonBuilder* apBuilder);                                                       // closes the object
const char* FUN_142607660(uint8_t aucEnvironment);                                                // the environment's name
String_142606f50 detail_ToValue_ctor_2(int aiValue);                                                      // the text of an absent value ("null")

// src: reasoned name, 0x142606f50. Writes the "header" object of a telemetry event.
void bnet_EventLog_AddGenericHeader(const Context_142606f50* apContext, JsonBuilder* apBuilder, uint64_t auiEventType,
                   const char* apProductId, TimeValue_142606f50 akTime)
{
    uint8_t ucEnvironment = bnet_g_bnet->ucEnvironment;
    uint64_t uiMilliseconds;
    uint64_t uiSeconds;
    bnet_Utilities_GetTimestamp(akTime, &uiSeconds, &uiMilliseconds);
    ContextObject_142606f50* pObject = bnet_GlobalInfo_GetProduct(apContext);

    impl_JsonBuilder_ObjectBegin(apBuilder, "header");

    const char* pEventType;
    switch (auiEventType)
    {
    case 0: pEventType = "game_start"; break;
    case 1: pEventType = "game_stop"; break;
    case 2: pEventType = "login"; break;
    case 3: pEventType = "logout"; break;
    case 4: pEventType = "game_heartbeat"; break;
    default: pEventType = DAT_142c4bb83; break;
    }
    impl_JsonBuilder_AddKeyValue_2(apBuilder, "event_type", pEventType);
    impl_JsonBuilder_AddKeyValue_5(apBuilder, "product_id", apProductId);
    impl_JsonBuilder_AddKeyValue_2(apBuilder, "environment", FUN_142607660(ucEnvironment));
    impl_JsonBuilder_AddKeyValue_3(apBuilder, "platform_id",
                  bnet_GlobalInfo_GetProduct(apContext)->uiPlatformId ? bnet_GlobalInfo_GetProduct(apContext)->uiPlatformId : 1);
    impl_JsonBuilder_AddKeyValue_2(apBuilder, "game_version", pObject->acGameVersion);

    apBuilder->AddSeparator();
    impl_JsonBuilder_AddKey(apBuilder, "player_ip");
    detail_FixedString_Append_2(apBuilder, detail_ToValue_ctor_2(0).c_str());
    apBuilder->AddSeparator();
    impl_JsonBuilder_AddKey(apBuilder, "server_ip");
    detail_FixedString_Append_2(apBuilder, detail_ToValue_ctor_2(0).c_str());
    apBuilder->AddSeparator();
    impl_JsonBuilder_AddKey(apBuilder, "server_source");
    detail_FixedString_Append_2(apBuilder, detail_ToValue_ctor_2(0).c_str());
    apBuilder->AddSeparator();
    impl_JsonBuilder_AddKey(apBuilder, "server_version");
    detail_FixedString_Append_2(apBuilder, detail_ToValue_ctor_2(0).c_str());

    impl_JsonBuilder_AddKeyValue_4(apBuilder, "timestamp", uiSeconds);
    impl_JsonBuilder_AddKeyValue_4(apBuilder, "timestamp_ms", uiMilliseconds);
    impl_JsonBuilder_AddKeyValue_2(apBuilder, "session_id", bnet_g_bnet->kSessionId.c_str());
    impl_JsonBuilder_ObjectEnd(apBuilder);
}
}   // namespace f4m_142606f50
