#include "f4_common.h"
#include <string.h>
#include "Setting.h"
#include <stdint.h>
#include <intrin.h>
#include <string>
#include <stddef.h>
#include <new>
#include "MemoryManager.h"
#include <stdexcept>
#include <vector>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"

// @f4 0x140669d10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140669d20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140669d20

// @f4 0x140669d20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140669d30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140669d30

// @f4 0x140669d70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140669d80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140669d80

// @f4 0x140669dc0
// BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile   bsfacegenbinaryfile.cpp:91
namespace f4m_140669dd0 {
extern const void* const DAT_142cea548[];
extern uint8_t* FutBinaryFileC_ctor(uint8_t*, const void* path);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSResourceFaceGenBinaryFile(uint8_t* fields, const void* path) {
    FutBinaryFileC_ctor(fields, path);
    *reinterpret_cast<const void* const**>(fields) = DAT_142cea548;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    return fields;
}
}   // namespace f4m_140669dd0

// @f4 0x14066a190
// BSResourceFaceGenBinaryFile::openForRead   bsfacegenbinaryfile.cpp:157
namespace f4m_14066a1a0 {
extern "C" int BSResource_GetOrCreateStream(void* a, void* b, int c, int d);
extern "C" bool BSResourceFaceGenBinaryFile_openForRead(void* self, void* a, void* b);

struct Cls_14066a1a0 {
    uint8_t unk00[0x18];
    uint64_t unk18;
};

struct Ref_14066a1a0 {
    void** vtbl;
    uint8_t unk08[4];
    volatile long refCount;
};

extern "C" bool BSResourceFaceGenBinaryFile_openForRead_2(Cls_14066a1a0* self, Cls_14066a1a0* other)
{
    bool result = false;
    void* local = nullptr;
    void* ptr;
    if (other->unk18 >= 0x10) {
        ptr = *reinterpret_cast<void**>(other);
    } else {
        ptr = other;
    }
    if (BSResource_GetOrCreateStream(ptr, &local, 0, 0) == 0) {
        result = BSResourceFaceGenBinaryFile_openForRead(self, other, &local);
    }
    Ref_14066a1a0* rc = static_cast<Ref_14066a1a0*>(local);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            eax = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = rc->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return result;
}
}   // namespace f4m_14066a1a0

// @f4 0x14066a240
// BSResourceFaceGenBinaryFile::read   bsfacegenbinaryfile.cpp:173
namespace f4m_14066a250 {
class BSResourceNiBinaryStream
{
public:
    virtual ~BSResourceNiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(unsigned __int64 auiOffset);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* apBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    unsigned __int64 bytesTransferred;
    bool Read(void* apData, unsigned int auiSize, unsigned int auiNum)
    {
        unsigned int uiBytes = auiSize * auiNum;
        unsigned __int64 uiRead;
        switch (auiSize)
        {
            case 1:
            case 2:
            case 4:
                uiRead = DoRead(apData, uiBytes);
                break;
            default:
                uiRead = DoRead(apData, uiBytes);
                break;
        }
        bytesTransferred += uiRead;
        return uiBytes == (unsigned int)uiRead;
    }
};

class FutBinaryFileC
{
public:
    virtual ~FutBinaryFileC();
    std::string fileName;
    std::string fileId;
    void* pFile;
};

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
    BSResourceNiBinaryStream* pStream;
public:
    virtual bool read(void* apData, unsigned int auiSize, unsigned int auiNum);
};

// src: PC_PDB_2019 0x14066a250
bool BSResourceFaceGenBinaryFile::read(void* apData, unsigned int auiSize, unsigned int auiNum)
{
    bool bResult = false;
    BSResourceNiBinaryStream* pStream = this->pStream;
    if (pStream)
    {
        bResult = pStream->Read(apData, auiSize, auiNum);
    }
    return bResult;
}
}   // namespace f4m_14066a250

// @f4 0x14066a290
// BSResourceFaceGenBinaryFile::readHeader   bsfacegenbinaryfile.cpp:187
namespace f4m_14066a2a0 {
struct Str_14066a2a0
{
    char buf[16];
    uint64_t size;
    uint64_t cap;
};

void std_basic_string_assign(Str_14066a2a0* dst, const void* src, uint64_t off, uint64_t count);
void futSetLastError(int code, Str_14066a2a0* s);

class BSResourceFaceGenBinaryFile
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool BSResourceFaceGenBinaryFile_readHeader(void* buffer, uint32_t a, uint32_t b);
    virtual void v7();
    virtual bool Read(void* buffer, uint32_t flag, uint32_t size);
    virtual void v9();
    virtual void Fail();

    char fileName[0x50 - 0x8];   // 0x08
    void* handle;       // 0x50
};

bool BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile_readHeader(void* buffer, uint32_t a, uint32_t b)
{
    if (handle)
    {
        bool ok = Read(buffer, 1, a * b);
        if (!ok)
        {
            Str_14066a2a0 s;
            s.cap = 0xf;
            s.size = 0;
            s.buf[0] = ok;
            std_basic_string_assign(&s, fileName, 0, (uint64_t)-1);
            futSetLastError(1, &s);
            Fail();
        }
        return ok;
    }
    return false;
}
}   // namespace f4m_14066a2a0

// @f4 0x14066a320
// BSResourceFaceGenBinaryFile::seek   bsfacegenbinaryfile.cpp:205
namespace f4m_14066a330 {
class DispatchInterface14066a330_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(int64_t) = 0;
};

uint8_t BSResourceFaceGenBinaryFile_seek(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        reinterpret_cast<DispatchInterface14066a330_13*>(value1)->Invoke(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2))));
        return 1;
    }
    return 0;
}
}   // namespace f4m_14066a330

// @f4 0x14066a350
// BSResourceFaceGenBinaryFile::close   bsfacegenbinaryfile.cpp:216
namespace f4m_14066a360 {
class DispatchInterface14066a360_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void BSResourceFaceGenBinaryFile_close(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14066a360_1a*>(value1)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0;
    return;
}
}   // namespace f4m_14066a360

// @f4 0x14066a380
// BSResourceFaceGenBinaryFile::valid   bsfacegenbinaryfile.cpp:225
namespace f4m_14066a390 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSResourceFaceGenBinaryFile_valid(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_14066a390

// @f4 0x14066a390
// BSResourceFaceGenBinaryFile::GetFileSize   bsfacegenbinaryfile.cpp:230
namespace f4m_14066a3a0 {
struct InnerData
{
    uint8_t unk00[0x8];
    int32_t value;
};

struct OuterData
{
    uint8_t unk00[0x10];
    InnerData* inner;
};

struct TargetStruct
{
    uint8_t unk00[0x50];
    OuterData* outer;
};

extern "C" int32_t BSResourceFaceGenBinaryFile_GetFileSize(TargetStruct* self)
{
    if (self->outer != nullptr)
    {
        if (self->outer->inner != nullptr)
        {
            return self->outer->inner->value;
        }
    }

    return 0;
}
}   // namespace f4m_14066a3a0

// @f4 0x14066a3b0
// <lambda_0a8b590b195cedf8bfc21fb715cbe4c3>::<lambda_0a8b590b195cedf8bfc21fb715cbe4c3>   bsqueuedresourcecollection.h:216
namespace f4m_14066a3c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_0a8b590b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14066a3c0

// @f4 0x14066a3c0
// <lambda_0a8b590b195cedf8bfc21fb715cbe4c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14066a3d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_0a8b590b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14066a3d0

// @f4 0x14066a450
// <lambda_c1c98d0bf8abd816f4b818fcd54ba134>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14066a460 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_c1c98d0b_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14066a460

// @f4 0x14066a4a0
// <lambda_c1c98d0bf8abd816f4b818fcd54ba134>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14066a4b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1c98d0b(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14066a4b0

// @f4 0x14066a510
// std::operator==<char,std::char_traits<char>,std::allocator<char> >   string:188
namespace f4m_14066a520 {
extern uint32_t std_basic_string_compare(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

bool std_op_equals(int64_t argument1,char *argument2)
{
  int value1;
  int64_t value2;

  if (*argument2 == '\0') {
    value2 = 0;
  }
  else {
    value2 = strlen(argument2);
  }
  value1 = std_basic_string_compare((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(value2));
  return value1 == 0;
}
}   // namespace f4m_14066a520

// @f4 0x14066a560
// std::operator!=<char,std::char_traits<char>,std::allocator<char> >   string:218
namespace f4m_14066a570 {
// A std::string-like value (VS2012 layout: buffer, then size at 0x10).
struct String_14066a570
{
    bool std_op_differs(const char* text) const; // operator!=

    char   buffer[0x10]; // 0x00
    size_t size;         // 0x10
    size_t capacity;     // 0x18
};

int std_basic_string_compare(const String_14066a570* string, size_t offset, size_t count, const char* text, size_t length); // compare

bool String_14066a570::std_op_differs(const char* text) const
{
    size_t length = *text == 0 ? 0 : strlen(text);
    return std_basic_string_compare(this, 0, size, text, length) != 0;
}
}   // namespace f4m_14066a570

// @f4 0x14066a5d0
// std::_Move<char *,char *>   xutility:2485
namespace f4m_14066a5e0 {
extern "C" void* imp_memmove;

extern "C" void* std_Move(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14066a5e0

// @f4 0x14066a610
// std::_Move<char *,char *>   xutility:2474
namespace f4m_14066a620 {
extern "C" void* imp_memmove;

extern "C" void* std_Move_2(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14066a620

// @f4 0x14066a6a0
// std::vector<char,std::allocator<char> >::_Umove<char *>   vector:1557
namespace f4m_14066a6b0 {
void* std_vector_Umove(void* unused, char* first, char* last, char* dest)
{
    size_t n = last - first;
    return (char*)memmove(dest, first, n) + n;
}
}   // namespace f4m_14066a6b0

// @f4 0x14066a710
// std::_Uninit_move<char,char,char>   xmemory:458
namespace f4m_14066a720 {
char* std_Uninit_move(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_14066a720

// @f4 0x14066a780
// std::_Uninitialized_move<char *,char *,std::_Wrap_alloc<std::allocator<char> > >   xmemory:471
namespace f4m_14066a790 {
char* std_Uninitialized_move(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_14066a790

// @f4 0x14066a8a0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::basic_string<char,std::char_traits<char>,std::allocator<char> >   xstring:733
namespace f4m_14066a8b0 {
struct StringStorage
{
    enum { InlineCapacity = 15 };
    union
    {
        char inlineText[InlineCapacity + 1];
        char* heapText;
    };
    size_t length;
    size_t capacity;
};

StringStorage& std_basic_string_assign(StringStorage* destination, const StringStorage& source,
                            size_t offset, size_t count);

StringStorage* std_basic_string_ctor(StringStorage* destination, const StringStorage& source)
{
    destination->capacity = StringStorage::InlineCapacity;
    destination->length = 0;
    destination->inlineText[0] = '\0';
    std_basic_string_assign(destination, source, 0, static_cast<size_t>(-1));
    return destination;
}
}   // namespace f4m_14066a8b0

// @f4 0x14066a8e0
// std::vector<char,std::allocator<char> >::vector<char,std::allocator<char> >   vector:720
namespace f4m_14066a8f0 {
struct ByteVector_14066a8f0
{
    ByteVector_14066a8f0* std_vector_ctor(const ByteVector_14066a8f0* other);
    bool std_vector_Buy(uint64_t count) throw();

    char* first;        // 0x00
    char* last;         // 0x08
    char* end;          // 0x10
};

struct ConstIterator_14066a8f0
{
    explicit ConstIterator_14066a8f0(const char* p) : ptr(p) {}
    const char& operator*() const { return *ptr; }
    ConstIterator_14066a8f0& operator++() { ++ptr; return *this; }
    bool operator!=(const ConstIterator_14066a8f0& o) const { return ptr != o.ptr; }
    const char* ptr;
};

static char* UninitializedCopy(ConstIterator_14066a8f0 src, ConstIterator_14066a8f0 srcEnd, char* dest)
{
    for (; src != srcEnd; ++dest, ++src)
        new (dest) char(*src);
    return dest;
}

ByteVector_14066a8f0* ByteVector_14066a8f0::std_vector_ctor(const ByteVector_14066a8f0* other)
{
    first = 0;
    last = 0;
    end = 0;
    if (std_vector_Buy(other->last - other->first))
    {
        last = UninitializedCopy(ConstIterator_14066a8f0(other->first), ConstIterator_14066a8f0(other->last), first);
    }
    return this;
}
}   // namespace f4m_14066a8f0

// @f4 0x14066a950
// std::vector<char,std::allocator<char> >::vector<char,std::allocator<char> >   vector:695
namespace f4m_14066a960 {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};
void std_vector_resize(Object* apThis);

Object* std_vector_ctor_2(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	std_vector_resize(apThis);
	return apThis;
}
}   // namespace f4m_14066a960

// @f4 0x14066a980
// std::vector<char,std::allocator<char> >::~vector<char,std::allocator<char> >   vector:899
namespace f4m_14066a990 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VectorHolder_14066a990 : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;

    void std_vector_dtor();
};

void VectorHolder_14066a990::std_vector_dtor()
{
    if (first)
    {
        _Orphan_all();
        void* block = first;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14066a990

// @f4 0x14066a9f0
// BSResourceFaceGenBinaryFile::~BSResourceFaceGenBinaryFile   bsfacegenbinaryfile.h:31
namespace f4m_14066aa00 {
extern "C" void* DAT_142cea548;
extern "C" void FutBinaryFileC_dtor(void* self);

struct BSResourceFaceGenBinaryFile_14066aa00 {
    void* vtable;
    uint8_t unk08[0x48];
    void* ptr50;
};

extern "C" void BSResourceFaceGenBinaryFile_dtor(BSResourceFaceGenBinaryFile_14066aa00* self)
{
    self->vtable = &DAT_142cea548;
    void* p = self->ptr50;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, int);
        reinterpret_cast<Fn>(vtbl[0])(p, 1);
    }
    self->ptr50 = nullptr;
    FutBinaryFileC_dtor(self);
}
}   // namespace f4m_14066aa00

// @f4 0x14066aa30
// FutBinaryFileC::~FutBinaryFileC   binaryfile.hpp:55
namespace f4m_14066aa40 {
struct FUN_14066aa40_String {
    union {
        char buffer[16];
        char* pointer;
    };
    uint64_t size;
    uint64_t capacity;
};

struct FUN_14066aa40_Object {
    void** vtable;
    FUN_14066aa40_String first;
    FUN_14066aa40_String second;
};

void FutBinaryFileC_close(FUN_14066aa40_Object* object);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* DAT_142cea4d8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Destructor: runs the base destructor body, then releases and empties both string members.
void FutBinaryFileC_dtor(FUN_14066aa40_Object* object)
{
    object->vtable = DAT_142cea4d8;
    FutBinaryFileC_close(object);
    if (object->second.capacity >= 0x10) {
        char* heap = object->second.pointer;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, heap, 0);
    }
    object->second.capacity = 0xf;
    object->second.size = 0;
    object->second.buffer[0] = 0;
    if (object->first.capacity >= 0x10) {
        char* heap = object->first.pointer;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, heap, 0);
    }
    object->first.capacity = 0xf;
    object->first.size = 0;
    object->first.buffer[0] = 0;
}
}   // namespace f4m_14066aa40

// @f4 0x14066ab00
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::operator=   xstring:970
namespace f4m_14066ab10 {
uint64_t std_basic_string_assign(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_basic_string_op_assign(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == arg2) {
        return arg1;
    }
    std_basic_string_assign(arg1, arg2, 0, (arg4 | 0xffffffffffffffffULL));
    return arg1;
}
}   // namespace f4m_14066ab10

// @f4 0x14066abf0
// BSResourceFaceGenBinaryFile::`scalar deleting destructor'
namespace f4m_14066ac00 {
extern "C" {
void FutBinaryFileC_dtor(void* self);
void MemoryManager_Deallocate(void* pool, void* obj, void* zero);
void MemoryManager_UpdateInitState(void* pool, void* global);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
}

struct ReleasedResource {
    virtual void Release(int) = 0;
};

struct BSResourceFaceGenBinaryFile {
    virtual void vfn0();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    ReleasedResource* resource;

    BSResourceFaceGenBinaryFile(int flags);
};

// src: RTTI vtable and type descriptor for BSResourceFaceGenBinaryFile in the executable
BSResourceFaceGenBinaryFile::BSResourceFaceGenBinaryFile(int flags) {
    if (resource) {
        resource->Release(1);
    }
    resource = nullptr;
    FutBinaryFileC_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, nullptr);
    }
}
}   // namespace f4m_14066ac00

// @f4 0x14066ac70
// FutBinaryFileC::`scalar deleting destructor'
namespace f4m_14066ac80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FutBinaryFileC_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FutBinaryFileC_scalar_deleting_destructor(void* object, uint32_t flags)
{
    FutBinaryFileC_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14066ac80

// @f4 0x14066ace0
// BSFaceGenUtils::Read   bsfacegenbinaryfile.cpp:40
namespace f4m_14066acf0 {
struct ObjectInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(void* source, uint32_t expected);
};

struct Object : ObjectInterface
{
    uint64_t unknown008;
};

bool BSFaceGenUtils_Read(Object* object, void* source, uint32_t size, uint32_t count)
{
    uint32_t expected = size * count;
    uint64_t added;
    uint64_t compared;
    if (size == 1 || size == 2 || size == 4)
    {
        added = object->unknown028(source, expected);
        compared = added;
    }
    else
    {
        added = object->unknown028(source, expected);
        compared = (uint32_t)added;
    }
    object->unknown008 += added;
    return expected == (uint32_t)compared;
}
}   // namespace f4m_14066acf0

// @f4 0x14066ad40
// std::vector<char,std::allocator<char> >::_Buy   vector:1459
namespace f4m_14066ad50 {
struct Object_14066ad50
{
    void* begin;        
    void* end;          
    void* endCap;       
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142c67f50[];

extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" void* MemoryManager_Allocate(void* manager, size_t count, unsigned int itemSize, bool aligned);

namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

bool std_vector_Buy(Object_14066ad50* vector, size_t count)
{
    vector->begin = 0;
    vector->end = 0;
    vector->endCap = 0;

    if (count == 0)
        return false;

    if (count > (size_t)-1)
        std::_Xlength_error(DAT_142c67f50);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, count, 0, false);
    if (memory != 0)
    {
        vector->begin = memory;
        vector->end = memory;
        vector->endCap = (char*)memory + count;
        return true;
    }

    std::_Xbad_alloc();
}
}   // namespace f4m_14066ad50

// @f4 0x14066ae00
// std::_Fill_n   xutility:2684
namespace f4m_14066ae10 {
uint64_t memset(uint64_t, int32_t, uint64_t);

uint64_t std_Fill_n(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    memset(arg1, static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg3))), arg2);
    return arg1 + arg2;
}
}   // namespace f4m_14066ae10

// @f4 0x14066af90
// std::vector<char,std::allocator<char> >::_Reserve   vector:1525
namespace f4m_14066afa0 {
// std::vector<char>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct char_Vector {
    // char: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(_Grow_to(size() + count));
    }
}
}   // namespace f4m_14066afa0

// @f4 0x14066b010
// std::vector<char,std::allocator<char> >::_Tidy   vector:1535
namespace f4m_14066b020 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_Tidy(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_14066b020

// @f4 0x14066b090
// std::vector<char,std::allocator<char> >::_Xlen   vector:1666
namespace f4m_14066b0a0 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14066b0a0

// @f4 0x14066b100
// std::vector<char,std::allocator<char> >::clear   vector:1413
namespace f4m_14066b110 {
// The C++ runtime's container base, as the game's DLL runtime exports it (iterator debugging off: no state).
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}

// A vector laid out as the runtime's vector: first, last, end of storage.
struct Vector_14066b110 : std::_Container_base0
{
	void** m_first;  // 00
	void** m_last;   // 08
	void** m_end;    // 10

	void std_vector_clear();
};

// Empties the vector the way the runtime's vector::clear does: orphans the iterators, then last = first.
void Vector_14066b110::std_vector_clear()
{
	_Orphan_all();
	m_last = m_first;
}
}   // namespace f4m_14066b110

// @f4 0x14066b120
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::compare   xstring:2138
namespace f4m_14066b130 {
// Forwards the string and its length.  src: traced callee
extern "C" void std_basic_string_compare(void* self, int iMode, void* pField10,
                              const char* pString, size_t uLength);

// The object holding the target field.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x10];
    void* m_pField10;   // +0x10
};

// Forwards the string with its length.  src: reasoned name
void std_basic_string_compare_2(Self* self, const char* pString)
{
    size_t uLength;

    if (pString[0] == 0)
        uLength = 0;
    else
        uLength = strlen(pString);

    std_basic_string_compare(self, 0, self->m_pField10, pString, uLength);
}
}   // namespace f4m_14066b130

// @f4 0x14066b160
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::compare   xstring:2151
namespace f4m_14066b170 {
extern const char DAT_142c67130[];  // "invalid string position"

extern "C" int memcmp(const char* a, const char* b, size_t n);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message);

    template<class T> struct char_traits;
    template<class T> class allocator;

    template<class _Elem, class _Traits, class _Ax>
    class basic_string
    {
    public:
        int compare(size_t off, size_t n0, const _Elem* ptr, size_t count) const;
    private:
        char buffer[16];
        size_t size;
        size_t capacity;
    };
}

// src: PC_PDB_2019 0x14066b170
int std::basic_string<char, std::char_traits<char>, std::allocator<char> >::compare(
    size_t offset, size_t length, const char* other, size_t count) const
{
    size_t mysize = this->size;
    if (mysize < offset)
        std::_Xout_of_range(DAT_142c67130);

    if (mysize - offset < length)
        length = mysize - offset;

    const char* data = this->capacity < 16 ? this->buffer : *reinterpret_cast<char* const*>(this->buffer);
    size_t n = length < count ? length : count;

    size_t ans = n == 0 ? 0 : memcmp(data + offset, other, n);
    return ans != 0 ? static_cast<int>(ans) : (length < count ? -1 : (length == count ? 0 : 1));
}
}   // namespace f4m_14066b170

// @f4 0x14066b240
// std::vector<char,std::allocator<char> >::erase   vector:1381
namespace f4m_14066b250 {
// std::_Container_base0 is the empty base of MSVC's non-debug STL containers.
// Declaring it dllimport keeps the _Orphan_all call that invalidates iterators.
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
}

// A one-pointer iterator, as returned by vector::erase.
struct Iter { char* p; };

// The two live pointers of the byte vector: first element and one-past-the-last.
struct ByteVec : std::_Container_base0 {
    char* first;
    char* last;
};

// src: reasoned name; this is the release-mode std::vector<char>::erase(first, last)
// body: erase everything, else copy the tail down over the hole, and hand the
// returned iterator back through ret.
Iter* std_vector_erase(ByteVec* v, Iter* ret, Iter first, Iter last)
{
    char* f = first.p;
    char* l = last.p;
    if (f == v->first && l == v->last) {
        v->_Orphan_all();
        v->last = v->first;
    } else if (f != l) {
        size_t count = (size_t)(v->last - l);
        memmove(f, l, count);
        v->last = f + count;
    }
    ret->p = first.p;
    return ret;
}
}   // namespace f4m_14066b250

// @f4 0x14066b420
// FutBinaryFileC::valid   binaryfile.hpp:76
namespace f4m_14066b430 {
// FutBinaryFileC_valid: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object_14066b430 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool FutBinaryFileC_valid();
};

bool Object_14066b430::FutBinaryFileC_valid()
{
    return value != 0;
}
}   // namespace f4m_14066b430

// @f4 0x142a53210
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a53220 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a53220

// @f4 0x142a53220
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a53230 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a53230

// @f4 0x142a53230
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a53240 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a53240

// @f4 0x142bb6f10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bb6f20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bb6f20

// @f4 0x142bb6f20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bb6f30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bb6f30
