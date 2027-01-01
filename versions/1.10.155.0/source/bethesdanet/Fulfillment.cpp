#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>
#include <stdint.h>
#include <algorithm>
#include <cstring>

// @f4 0x142611860
// ??$Create@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@UniquePtrFactory@_impl@bnet@@SA?AV?$UniquePtr@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@2@PEAVUpdateFirstPartyEn
namespace f4m_142611870 {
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
}   // namespace f4m_142611870

// @f4 0x1426118a0
// ??$Delete@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@2@@Z
namespace f4m_1426118b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Delete(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426118b0

// @f4 0x1426118d0
// ??$Deleter@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@Memory@_impl@bnet@@SAXPEAVUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@2@@Z
namespace f4m_1426118e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void impl_Memory_Deleter(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426118e0

// @f4 0x142611900
// ??$New@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@PEBDAEBVGlobalInfo@4@W4Platform@4@AEBUExternalAuthInfo@4@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@4@@Memory@_impl
namespace f4m_142611910 {
extern void* (*impl_Memory_s_allocator)(size_t size);

class Object_FUN_14268a790
{
public:
    Object_FUN_14268a790(void* a, void* b, uint32_t c, void* d, void* e, void* f);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22668];
};

Object_FUN_14268a790* impl_Memory_New(void** a, void* b, const uint32_t* c, void* d, void** e, void* f)
{
    return new (impl_Memory_s_allocator(sizeof(Object_FUN_14268a790))) Object_FUN_14268a790(*a, b, *c, d, *e, f);
}
}   // namespace f4m_142611910

// @f4 0x1426119a0
// ??$New@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@PEBDAEBVGlobalInfo@4@W4Platform@4@PEBDAEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@4@@Memory@_impl@bnet@@SAPEAVUpdateFirs
namespace f4m_1426119b0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_14268a6c0 { public: _FUN_14268a6c0(void*,void*,unsigned int,void*,void*); };
_FUN_14268a6c0* impl_Memory_New_2(void* const& first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(impl_Memory_s_allocator(0x22668)) _FUN_14268a6c0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426119b0

// @f4 0x142611a50
// ??$PlacementNew@VEntitlement@Fulfillment@VCCS@bnet@@AEBV1234@@Memory@_impl@bnet@@SAPEAVEntitlement@Fulfillment@VCCS@2@PEAXAEBV3452@@Z
namespace f4m_142611a60 {
namespace Fulfillment_Entitlement_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Fulfillment_Entitlement_ctor::Entitlement* impl_Memory_PlacementNew(void* ptr, const Fulfillment_Entitlement_ctor::Entitlement& value)
{
    return ::new (ptr) Fulfillment_Entitlement_ctor::Entitlement(value);
}
}   // namespace f4m_142611a60

// @f4 0x142611a80
// ??$PlacementNew@VEntitlement@Fulfillment@VCCS@bnet@@V1234@@Memory@_impl@bnet@@SAPEAVEntitlement@Fulfillment@VCCS@2@PEAX$$QEAV3452@@Z
namespace f4m_142611a90 {
struct Object_FUN_142611de0
{
    Object_FUN_142611de0(const Object_FUN_142611de0& other);   // copy ctor (copies [rdx] first)
    char data[8];
};

Object_FUN_142611de0* impl_Memory_PlacementNew_2(void* where, const Object_FUN_142611de0& other)
{
    return new (where) Object_FUN_142611de0(other);
}
}   // namespace f4m_142611a90

// @f4 0x142611ab0
// ??$PlacementNew@VInfo@Currency@VCCS@bnet@@AEBV1234@@Memory@_impl@bnet@@SAPEAVInfo@Currency@VCCS@2@PEAXAEBV3452@@Z
namespace f4m_142611ac0 {
namespace Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Currency_Info_ctor::Entitlement* impl_Memory_PlacementNew_3(void* ptr, const Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) Currency_Info_ctor::Entitlement(value);
}
}   // namespace f4m_142611ac0

// @f4 0x142611ae0
// ??$PlacementNew@VInfo@Currency@VCCS@bnet@@V1234@@Memory@_impl@bnet@@SAPEAVInfo@Currency@VCCS@2@PEAX$$QEAV3452@@Z
namespace f4m_142611af0 {
namespace Currency_Info_ctor
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

Currency_Info_ctor::Entitlement* impl_Memory_PlacementNew_4(void* ptr, const Currency_Info_ctor::Entitlement& value)
{
    return ::new (ptr) Currency_Info_ctor::Entitlement(value);
}
}   // namespace f4m_142611af0

// @f4 0x142611b80
// ??0?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142611b90 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1426123e0::DynFixedString_1426123e0(const DynFixedString_1426123e0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_142611b90

// @f4 0x142611be0
// ??0?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@AEBV012@@Z
namespace f4m_142611bf0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString80 {
    StringHeapStorage heap;
    size_t length;
    char local[80];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void detail_FixedString_Append(const char*, size_t);
    InlineString80(const InlineString80& other);
};

// src: reasoned from inline character capacity and string append
InlineString80::InlineString80(const InlineString80& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    detail_FixedString_Append(other.data(), other.size());
}
}   // namespace f4m_142611bf0

// @f4 0x142611c40
// ??0?$FixedString@D$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142611c50 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_1426123e0 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[16];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue16 : public DynFixedString_1426123e0 {
public:
    InlineStringValue16(const InlineStringValue16& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue16::InlineStringValue16(const InlineStringValue16& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_142611c50

// @f4 0x142611ca0
// ??0?$FixedString@D$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142611cb0 {
// Copy constructor (append function detail_FixedString_Append unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_142612520
{
public:
    DynFixedString_142612520(const DynFixedString_142612520& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void detail_FixedString_Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_142612520::DynFixedString_142612520(const DynFixedString_142612520& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    detail_FixedString_Append(other.c_str(), length);
}
}   // namespace f4m_142611cb0

// @f4 0x142611d10
// ??0Details@Fulfillment@VCCS@bnet@@QEAA@$$QEAV0123@@Z
namespace f4m_142611d20 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord_142611f30 copy ctor; reasoned: Record_142611d20, Empty_FUN_142611de0, Fulfillment_Details_ctor
struct StringRecord_142611f30 {
    __int64 data[71];
    StringRecord_142611f30(const StringRecord_142611f30& o);
    ~StringRecord_142611f30();
};
struct Empty_FUN_142611de0 {
    Empty_FUN_142611de0();
    ~Empty_FUN_142611de0();
};
struct Record_142611d20 {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_FUN_142611de0* p = (Empty_FUN_142611de0*)this; ::new ((void*)p) Empty_FUN_142611de0(); }
    void make_string(const Record_142611d20& o) { StringRecord_142611f30* p = (StringRecord_142611f30*)this; ::new ((void*)p) StringRecord_142611f30(*(const StringRecord_142611f30*)&o); }
};

Record_142611d20* Fulfillment_Details_ctor(Record_142611d20* self, const Record_142611d20& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace f4m_142611d20

// @f4 0x142611d70
// ??0Details@Fulfillment@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142611d80 {
// Copies a tagged record: copies the tag at +0x238, then constructs the payload in place
// depending on the tag (0 = default payload, 1 = string-record copy, max = nothing). Returns this.
// src: names from shared map: StringRecord_142611f30 copy ctor; reasoned: Record_142611d80, Empty_FUN_142611de0, Fulfillment_Details_ctor_2
struct StringRecord_142611f30 {
    __int64 data[71];
    StringRecord_142611f30(const StringRecord_142611f30& o);
    ~StringRecord_142611f30();
};
struct Empty_FUN_142611de0 {
    Empty_FUN_142611de0();
    ~Empty_FUN_142611de0();
};
struct Record_142611d80 {
    __int64 data[71];
    int tag;
    void make_empty() { Empty_FUN_142611de0* p = (Empty_FUN_142611de0*)this; ::new ((void*)p) Empty_FUN_142611de0(); }
    void make_string(const Record_142611d80& o) { StringRecord_142611f30* p = (StringRecord_142611f30*)this; ::new ((void*)p) StringRecord_142611f30(*(const StringRecord_142611f30*)&o); }
};

Record_142611d80* Fulfillment_Details_ctor_2(Record_142611d80* self, const Record_142611d80& o)
{
    self->tag = o.tag;
    if (self->tag != 0x7fffffff) {
        switch (self->tag) {
        case 0:
            self->make_empty();
            break;
        case 1:
            self->make_string(o);
            break;
        }
    }
    return self;
}
}   // namespace f4m_142611d80

// @f4 0x142611dd0
// ??0Entitlement@Fulfillment@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142611de0 {
void detail_FixedString_Append(void*, const char*, size_t);
void detail_FixedString_Append_2(void*, const char*, size_t);
namespace bnet { namespace _impl {
template<class C> class StdAllocator;
namespace _detail {
template<class C, int N, int Grow, int Terminate, class Alloc> class FixedString {
    std::vector<C> storage;
    size_t length;
    C local[N];
    void Append(const C*, size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        storage.clear();
        const C* data = other.storage.capacity() ? other.storage.data() : other.local;
        if (N == 80) detail_FixedString_Append(this,data,other.length);
        else if (N == 40) detail_FixedString_Append_2(this,data,other.length);
        else Append(data,other.length);
    }
};
template<class C,int N,int Terminate,class Alloc> class FixedString<C,N,0,Terminate,Alloc> {
    Alloc* allocator;
    size_t length;
    C local[N];
    void Append(const C*,size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        Append(other.local,other.length);
    }
};
}}}
using bnet::_impl::_detail::FixedString;
typedef bnet::_impl::StdAllocator<char> CharAllocator;
struct BnetStringRecord {
    uint64_t id;
    FixedString<char,50,1,1,CharAllocator> name;
    unsigned type;
    FixedString<char,80,1,1,CharAllocator> label;
    FixedString<char,256,0,1,CharAllocator> description;
    FixedString<char,40,1,1,CharAllocator> tag;
    bool enabled, active;
    BnetStringRecord(const BnetStringRecord& other);
};
// src: reasoned from memberwise copy construction of four fixed strings
BnetStringRecord::BnetStringRecord(const BnetStringRecord& other) : id(other.id), name(other.name), type(other.type), label(other.label), description(other.description), tag(other.tag), enabled(other.enabled), active(other.active) {}
}   // namespace f4m_142611de0

// @f4 0x142611f20
// ??0Info@Currency@VCCS@bnet@@QEAA@AEBV0123@@Z
namespace f4m_142611f30 {
// src: shared symbol map (DynFixedString_1426123e0: a fixed 16-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_1426123e0
{
public:
    DynFixedString_1426123e0(const DynFixedString_1426123e0& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        Append(rhs.GetString(), rhs.uiLength);
    }
    ~DynFixedString_1426123e0();

    void Append(const char* str, size_t len);
    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[16];         // +20
};

class DynFixedString_142612520;
void detail_FixedString_Append(DynFixedString_142612520* str, const char* text, size_t len);   // Append

// src: reasoned name, after its Append (detail_FixedString_Append): the same string with an 80-byte buffer
class DynFixedString_142612520
{
public:
    DynFixedString_142612520(const DynFixedString_142612520& rhs) :
        uiLength(0)
    {
        cBuffer[0] = 0;
        kHeap.clear();
        size_t len = rhs.uiLength;
        detail_FixedString_Append(this, rhs.GetString(), len);
    }
    ~DynFixedString_142612520();

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00  used once the text outgrows the buffer
    size_t uiLength;          // +18
    char cBuffer[80];         // +20
};

// src: reasoned name: a record of two short strings, a number and a longer string, held in an optional
// (callers copy it only when the flag after it is set)
struct StringRecord_142611f30
{
    StringRecord_142611f30(const StringRecord_142611f30& rhs);

    DynFixedString_1426123e0 kFirst;    // +00
    DynFixedString_1426123e0 kSecond;   // +30
    int iValue;                         // +60
    DynFixedString_142612520 kThird;    // +68
};

StringRecord_142611f30::StringRecord_142611f30(const StringRecord_142611f30& rhs) :
    kFirst(rhs.kFirst), kSecond(rhs.kSecond), iValue(rhs.iValue), kThird(rhs.kThird)
{
}
}   // namespace f4m_142611f30

// @f4 0x142612010
// ??1?$FixedString@$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142612020 {
struct BufferRange
{
    char* begin;
    char* end;
    char* capacityEnd;
};

extern void (*DAT_1465a34c0)(void* buffer);

void impl_FixedString_dtor(BufferRange* range)
{
    if (range->begin)
    {
        DAT_1465a34c0(range->begin);
        range->begin = 0;
        range->end = 0;
        range->capacityEnd = 0;
    }
}
}   // namespace f4m_142612020

// @f4 0x142612040
// ??1?$FixedString@$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_142612050 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void impl_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142612050

// @f4 0x142612070
// ??1?$FixedString@D$0BA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_142612080 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142612080

// @f4 0x1426120a0
// ??1?$FixedString@D$0FA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1426120b0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426120b0

// @f4 0x1426120d0
// ??1?$UniquePtr@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@bnet@@QEAA@XZ
namespace f4m_1426120e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426120e0

// @f4 0x142612110
// ??1Details@Fulfillment@VCCS@bnet@@QEAA@XZ
namespace f4m_142612120 {
struct Details;

__int64 __fastcall Fulfillment_Entitlement_dtor(Details* self);
__int64 __fastcall Currency_Info_dtor(Details* self);

struct Details {
    char pad[0x238];
    int state;
};

// bnet::VCCS::Fulfillment::Details::~Details  // src: PDB 1.10.155
void __fastcall Fulfillment_Details_dtor(Details* self) {
    int state = self->state;
    if (state != 0x7FFFFFFF) {
        switch (state) {
            case 0: Fulfillment_Entitlement_dtor(self); break;
            case 1: Currency_Info_dtor(self); break;
        }
    }
}
}   // namespace f4m_142612120

// @f4 0x142612140
// ??1Entitlement@Fulfillment@VCCS@bnet@@QEAA@XZ
namespace f4m_142612150 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void Fulfillment_Entitlement_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e8);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value811 == 0)) {
        DAT_1465a34c0(value811);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_142612150

// @f4 0x1426121c0
// ??1Info@Currency@VCCS@bnet@@QEAA@XZ
namespace f4m_1426121d0 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void Currency_Info_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value421 == 0)) {
        DAT_1465a34c0(value421);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value691 == 0)) {
        DAT_1465a34c0(value691);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_1426121d0

// @f4 0x142612230
// ??4Details@Fulfillment@VCCS@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_142612240 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void Fulfillment_Entitlement_dtor(void* p);
    void Currency_Info_dtor(void* p);
}
struct StringRecord_142611f30 {
    char m_pad[0x230];
    StringRecord_142611f30(const StringRecord_142611f30& other);
};
namespace Fulfillment_Entitlement_ctor { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* Fulfillment_Details_op_assign(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: Fulfillment_Entitlement_dtor(self); break;
        case 1: Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) Fulfillment_Entitlement_ctor::Obj(*(const Fulfillment_Entitlement_ctor::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord_142611f30(*(const StringRecord_142611f30*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace f4m_142612240

// @f4 0x1426122d0
// ??4Details@Fulfillment@VCCS@bnet@@QEAAAEAV0123@AEBV0123@@Z
namespace f4m_1426122e0 {
// src: reasoned -- tagged record; state at +0x238 selects destructor and
// copy-constructor variants in this assignment operator.
struct Record {
    char m_pad[0x238];
    int  m_state;
};
extern "C" {
    void Fulfillment_Entitlement_dtor(void* p);
    void Currency_Info_dtor(void* p);
}
struct StringRecord_142611f30 {
    char m_pad[0x230];
    StringRecord_142611f30(const StringRecord_142611f30& other);
};
namespace Fulfillment_Entitlement_ctor { struct Obj { Obj(const Obj& other); }; }

enum { INVALID_STATE = 0x7fffffff };

Record* Fulfillment_Details_op_assign_2(Record* self, const Record* src)
{
    if (self->m_state != INVALID_STATE) {
        switch (self->m_state) {
        case 0: Fulfillment_Entitlement_dtor(self); break;
        case 1: Currency_Info_dtor(self); break;
        }
    }
    int state = src->m_state;
    self->m_state = state;
    if (state != INVALID_STATE) {
        switch (state) {
        case 0: { void* q = self; new (q) Fulfillment_Entitlement_ctor::Obj(*(const Fulfillment_Entitlement_ctor::Obj*)src); (void)q; } break;
        case 1: { void* q = self; new (q) StringRecord_142611f30(*(const StringRecord_142611f30*)src); (void)q; } break;
        }
    }
    return self;
}
}   // namespace f4m_1426122e0

// @f4 0x142612370
// ??_GEntitlement@Fulfillment@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_142612380 {
void Fulfillment_Entitlement_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142612370(void* apArg1, int apArg2)
{
    Fulfillment_Entitlement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142612380

// @f4 0x1426123a0
// ??_GInfo@Currency@VCCS@bnet@@QEAAPEAXI@Z
namespace f4m_1426123b0 {
void Currency_Info_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1426123a0(void* apArg1, int apArg2)
{
    Currency_Info_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1426123b0

// @f4 0x1426127f0
// ?StatusStringToEnum@Fulfillment@VCCS@bnet@@YA?AV?$Optional@W4Status@EntitlementsType@bnet@@$00@3@PEBD@Z
namespace f4m_142612800 {
int impl_StringUtil_AsciiCaseCompare(const char* str, const char* ref);

extern const char DAT_142f0f440[];
extern const char DAT_142c71b68[];
extern const char DAT_142d16da4[];

struct Match {
    int result;
    uint8_t matched;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* VCCS_Fulfillment_StatusStringToEnum(void* self, const char* ref)
{
    Match* match = (Match*)self;
    Scratch s;
    s.v = 0;
    int r;

    r = impl_StringUtil_AsciiCaseCompare(DAT_142f0f440, ref);
    if (r == 0) {
        match->matched = 1;
        (&match->result)[0] = r;
        return match;
    }

    r = impl_StringUtil_AsciiCaseCompare(DAT_142c71b68, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 1;
        return match;
    }

    r = impl_StringUtil_AsciiCaseCompare(DAT_142d16da4, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 2;
        return match;
    }

    match->matched = 0;
    return match;
}
}   // namespace f4m_142612800

// @f4 0x1426128d0
// ?UpdateFirstPartyEntitlements@Fulfillment@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@AEBUExternalAuthInfo@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_1426128e0 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag_142612a10 {
    char* bnet_GlobalInfo_GetProduct() const;
};

class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void* target, void* tag, unsigned int id, void* data, void* context, void* data2);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder_142612a10 {
    ~JobHolder_142612a10()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_142612a10 {
    JobPtr_142612a10(JobHolder_142612a10&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_142612a10()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_142612a10 {
    bnet::AsyncOperationProxy bnet_Network_Push(JobPtr_142612a10&& job);
};

extern Service_142612a10* bnet_g_bnet;

uint32_t bnet_GetCurrentPlatform();
void* bnet_User_GetSessionId(void* source);
JobHolder_142612a10 impl_UniquePtrFactory_Create(UpdateFirstPartyEntitlementRequest* job);

bnet::AsyncOperationProxy VCCS_Fulfillment_UpdateFirstPartyEntitlements(void* source, void* data, void* data2)
{
    Tag_142612a10 tag;
    char* base = tag.bnet_GlobalInfo_GetProduct();
    void* context = base + 0xb0;
    uint32_t id = bnet_GetCurrentPlatform();
    void* target = bnet_User_GetSessionId(source);
    void* memory = impl_Memory_s_allocator(sizeof(UpdateFirstPartyEntitlementRequest));
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (memory) UpdateFirstPartyEntitlementRequest(target, &tag, id, data, context, data2)));
}
}   // namespace f4m_1426128e0

// @f4 0x142612a00
// ?UpdateFirstPartyEntitlements@Fulfillment@VCCS@bnet@@YA?AVAsyncOperationProxy@3@AEBVUser@3@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@3@@Z
namespace f4m_142612a10 {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*DAT_1465a34c0)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag_142612a10 {
    char* bnet_GlobalInfo_GetProduct() const;
};

class Job_FUN_14268a6c0 {
public:
    Job_FUN_14268a6c0(void* target, const Tag_142612a10& tag, uint32_t id, void* context, void* data);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder_142612a10 {
    ~JobHolder_142612a10()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr_142612a10 {
    JobPtr_142612a10(JobHolder_142612a10&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr_142612a10()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};



struct Service_142612a10 {
    bnet::AsyncOperationProxy bnet_Network_Push(JobPtr_142612a10&& job);
};

extern Service_142612a10* bnet_g_bnet;

uint32_t bnet_GetCurrentPlatform();
void* bnet_User_GetSessionId(void* source);
JobHolder_142612a10 impl_UniquePtrFactory_Create(Job_FUN_14268a6c0* job);

bnet::AsyncOperationProxy VCCS_Fulfillment_UpdateFirstPartyEntitlements_2(void* source, void* data)
{
    Tag_142612a10 tag;
    char* base = tag.bnet_GlobalInfo_GetProduct();
    void* context = base + 0xb0;
    uint32_t id = bnet_GetCurrentPlatform();
    void* target = bnet_User_GetSessionId(source);
    void* memory = impl_Memory_s_allocator(sizeof(Job_FUN_14268a6c0));
    return bnet_g_bnet->bnet_Network_Push(impl_UniquePtrFactory_Create(new (memory) Job_FUN_14268a6c0(target, tag, id, context, data)));
}
}   // namespace f4m_142612a10

// @f4 0x142612b80
// ?reset@?$UniquePtr@VUpdateFirstPartyEntitlementRequest@Fulfillment@VCCS@bnet@@@bnet@@QEAAXXZ
namespace f4m_142612b90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142612b90
