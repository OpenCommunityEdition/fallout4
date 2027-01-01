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
