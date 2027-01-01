#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <locale.h>

// @f4 0x1416ddf60
// hkError::messageReport   hkerror.cpp:49
namespace f4m_1416ddf70 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* hkSingleton_s_instance;

void hkError_messageReport(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = hkSingleton_s_instance;
	v0->V4(0, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416ddf70

// @f4 0x1416ddfa0
// hkError::messageWarning   hkerror.cpp:54
namespace f4m_1416ddfb0 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* hkSingleton_s_instance;

void hkError_messageWarning(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = hkSingleton_s_instance;
	v0->V4(1, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416ddfb0

// @f4 0x1416ddfe0
// hkError::messageAssert   hkerror.cpp:59
namespace f4m_1416ddff0 {
// Minimal stand-in for the global object's vtable. The dispatch method lives at
// vtable offset 0x20 (fifth slot).  src: hkError_messageAssert (virtual call layout)
struct Vtbl_1416ddff0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*dispatch)(void* self, int, int, int64_t, void*, int);
};

struct Obj_1416ddff0 {
    Vtbl_1416ddff0* vtbl;
};

extern Obj_1416ddff0* hkSingleton_s_instance;

void hkError_messageAssert(int a, int64_t b, void* c, int d) // src: hkError_messageAssert
{
    Obj_1416ddff0* obj = hkSingleton_s_instance;
    obj->vtbl->dispatch(obj, 2, a, b, c, d);
}
}   // namespace f4m_1416ddff0

// @f4 0x1416de020
// hkError::messageError   hkerror.cpp:64
namespace f4m_1416de030 {
class Type_145b03130;

class Type_145b03130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned int);
};

extern Type_145b03130* hkSingleton_s_instance;

void hkError_messageError(unsigned int auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	Type_145b03130* v0 = hkSingleton_s_instance;
	v0->V4(3, (unsigned int)auiArg0, auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_1416de030

// @f4 0x1416de060
// hkErrStream::hkErrStream   hkerror.cpp:15
namespace f4m_1416de070 {
class hkClass;

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkBaseObject.h)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};

// src: Havok 2014.1.0 SDK (Common/Base/Object/hkReferencedObject.h and .inl)
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    void removeReference() const {
        if ((memSizeAndRefCount >> 16 & 0xFFFF) != 0) {
            uint32_t oldVal;
            uint32_t newVal;
            do {
                oldVal = memSizeAndRefCount;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&memSizeAndRefCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK (Common/Base/System/Io/Writer/hkStreamWriter.h)
class hkStreamWriter : public hkReferencedObject {
};

// Stand-in for the error stream: a ref-counted object whose writer sits at offset 0x10.
// src: Havok 2014.1.0 SDK (Common/Base/System/Error/hkError.h, hkErrStream; Common/Base/System/Io/OStream/hkOStream.h, hkOstream)
struct hkErrStream {
    void* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t field_0c;
    hkStreamWriter* writer;
};

extern char DAT_142dc0e20;

hkErrStream* hkOstream_ctor(hkErrStream* stream, int flag);
// A boolean wrapped in a class so that its size is fixed.  src: Havok 2014.1.0 SDK
class hkBool {
public:
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

hkStreamWriter* hkBufferedStreamWriter_ctor(void* memory, void* buf, int bufSize, hkBool isString);

// Builds a writer in the buffer's tail over the rest of the buffer and installs it as the stream's writer.
hkErrStream* hkErrStream_ctor(hkErrStream* stream, void* buf, int bufSize)
{
    hkOstream_ctor(stream, 0);
    stream->vtable = &DAT_142dc0e20;
    char* memory = static_cast<char*>(buf) - 0x30 + bufSize;
    hkStreamWriter* newWriter = memory ? hkBufferedStreamWriter_ctor(memory, buf, bufSize - 0x30, true) : 0;
    if (stream->writer && stream->writer != newWriter) {
        stream->writer->removeReference();
    }
    stream->writer = newWriter;
    return stream;
}
}   // namespace f4m_1416de070

// @f4 0x1416de120
// hkErrStream::~hkErrStream   hkerror.cpp:23
namespace f4m_1416de130 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
};
extern void* DAT_142dc0e20[];
void hkOstream_dtor(Object* apThis);

void hkErrStream_dtor(Object* apThis)
{
	apThis->u10 = 0;
	apThis->pVtable = DAT_142dc0e20;
	hkOstream_dtor(apThis);
}
}   // namespace f4m_1416de130

// @f4 0x1416de140
// hkReferenceCountError   hkerror.cpp:30
namespace f4m_1416de150 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8;
    void hkReferenceCountError_f(void* apArg2);
};

extern unsigned char DAT_142dc0e48[];
extern unsigned char DAT_142dc0e70[];
extern unsigned char DAT_142dc0e84[];
extern unsigned char DAT_142dc0e8c[];
extern unsigned char DAT_142dc0e90[];
extern unsigned char DAT_142dc0ec8[];
extern unsigned char DAT_142dc0f00[];
extern unsigned char DAT_142dc0f70[];
extern unsigned char DAT_142dc0f90[];
extern unsigned char DAT_142dc0fc8[];

int hkError_messageError(int, void*, const char*, int) throw();
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_op_shift_left(void*, void*);
void* hkOstream_op_shift_left_2(void*, void*);
void* hkOstream_op_shift_left_3(void*, int);
template<class T> inline T QLoad(const T& v) { return v; }

void Object::hkReferenceCountError_f(void* apArg2)
{
    unsigned char tmp[512];
    Object& self = *this;
    unsigned char tmp2[32];
    hkErrStream_ctor(tmp2, tmp, 0x200);
    int32_t value2 = QLoad(self.m8);
    void* result2 = hkOstream_op_shift_left_2(tmp2, DAT_142dc0e48);
    
    void* result3 = hkOstream_op_shift_left(result2, this);
    void* result5 = hkOstream_op_shift_left_3((hkOstream_op_shift_left_2(result3, DAT_142dc0e70)), value2);
    void* result6 = hkOstream_op_shift_left_2(result5, DAT_142dc0e84);
    void* result7 = hkOstream_op_shift_left_2(result6, apArg2);
    void* __restrict result8 = hkOstream_op_shift_left_2(result7, DAT_142dc0e8c);
    void* result9 = hkOstream_op_shift_left_2(result8, DAT_142dc0e90);
    void* result10 = hkOstream_op_shift_left_2(result9, DAT_142dc0ec8);
    void* result11 = hkOstream_op_shift_left_2(result10, DAT_142dc0f00);
    void* result12 = hkOstream_op_shift_left_2(result11, DAT_142dc0f70);
    hkOstream_op_shift_left_2(result12, DAT_142dc0f90);
    int result14 = hkError_messageError(0x2c66f2d8, tmp, (const char *)(DAT_142dc0fc8), 0x26);
    if (result14)
    {
        __debugbreak();
    }
    hkErrStream_dtor(tmp2);
}
}   // namespace f4m_1416de150

// @f4 0x1416de260
// hkErrorMessage   hkerror.cpp:44
namespace f4m_1416de270 {
extern "C" void hkErrStream_ctor(void* self, void* buf, uint32_t size);
extern "C" void hkOstream_op_shift_left_2(void* self, void* out);
extern "C" int hkError_messageError(uint32_t id, void* buf, const char* file, uint32_t line);
extern "C" void hkErrStream_dtor(void* self);

extern "C" const char DAT_142dc0fc8[];

extern "C" void hkErrorMessage_f(void* self)
{
    uint8_t buf40[0x200];
    uint8_t buf20[0x20];
    hkErrStream_ctor(buf20, buf40, 0x200);
    hkOstream_op_shift_left_2(buf20, self);
    if (hkError_messageError(0x2636fe25U, buf40, DAT_142dc0fc8, 0x2d) != 0) {
        __debugbreak();
    }
    hkErrStream_dtor(buf20);
}
}   // namespace f4m_1416de270

// @f4 0x1416de2e0
// hkErrStream::operator delete   hkerror.h:103
namespace f4m_1416de2f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkErrStream_op_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_1416de2f0

// @f4 0x1416de330
// hkErrStream::`scalar deleting destructor'
namespace f4m_1416de340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkErrStream_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1416de340(hkObj* self, uint32_t flags) {
    hkErrStream_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1416de340

// @f4 0x1416de3b0
// hkRefPtr<hkStreamWriter>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1416de3c0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1416de3c0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1416de3c0
template <>
void hkRefPtr<Obj_1416de3c0>::setAndDontIncrementRefCount(Obj_1416de3c0* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1416de3c0

// @f4 0x142ae0c30
// `dynamic initializer for 'hkSingletonRegisterhkError''   hkerror.cpp:11
namespace f4m_142ae0c40 {
extern "C" {
    extern void* hkSingletonInitList_f;
    extern void* DAT_14382c868;
    extern float hkSingletonRegisterhkError_f;
}

void init_hkSingletonRegisterhkError() {
    void* temp = hkSingletonInitList_f;
    DAT_14382c868 = temp;
    hkSingletonInitList_f = (void*)&hkSingletonRegisterhkError_f;
}
}   // namespace f4m_142ae0c40
