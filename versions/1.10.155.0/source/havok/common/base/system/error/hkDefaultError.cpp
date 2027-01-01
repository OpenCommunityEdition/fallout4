#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419971e0
// hkDefaultError::hkDefaultError   hkdefaulterror.cpp:17
namespace f4m_1419971f0 {
// addr: 0x1419971f0
// src: reasoned name

class function;

class Err_1419971f0
{
public:
    Err_1419971f0() : unk08((uint32_t)0xffff0001) // init
    {}
    virtual ~Err_1419971f0();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct Map_1419971f0
{
    Map_1419971f0() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Arr_1419971f0
{
    Arr_1419971f0() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Msg_1419971f0
{
    Msg_1419971f0() : unk00(0)
    // init
    {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class hkDefaultError : public Err_1419971f0
{
public:
    hkDefaultError(void (__cdecl* errorReportFunction)(char const*,void*), void* errorReportObject)
        : m_disabledAssertIds(), m_sectionIds(), m_errorFunction((function*)errorReportFunction)
    // init
    {
        m_errorObject = errorReportObject;
        m_minimumMessageLevel.unk00 = 0;
    }

    Map_1419971f0 m_disabledAssertIds;   // 10 hkPointerMap<int,int,hkContainerHeapAllocator>
    Arr_1419971f0 m_sectionIds;   // 20 hkArray<int,hkContainerHeapAllocator>
    function* m_errorFunction;   // 30
    void* m_errorObject;   // 38
    Msg_1419971f0 m_minimumMessageLevel;   // 40 hkError::Message
};

hkDefaultError* hkDefaultError_ctor(hkDefaultError* self, void (__cdecl* f)(char const*,void*), void* o)
{
    self->hkDefaultError::hkDefaultError(f, o);
    return self;
}
}   // namespace f4m_1419971f0

// @f4 0x141997230
// hkDefaultError::setEnabled   hkdefaulterror.cpp:29
namespace f4m_141997240 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert(void*, void*, __int64, int);
void hkMapBase_remove(void*, void*, __int64);

void hkDefaultError_setEnabled(Object* apArg1, int apArg2, unsigned char apArg3)
{
    __int64 tmp;
    if (apArg3 != 0)
    {
        hkMapBase_remove(&apArg1->m10, &tmp, (__int64)apArg2);
        return;
    }
    hkMapBase_insert(&apArg1->m10, hkContainerHeapAllocator_s_alloc, (__int64)apArg2, 1);
}
}   // namespace f4m_141997240

// @f4 0x141997270
// hkDefaultError::isEnabled   hkdefaulterror.cpp:41
namespace f4m_141997280 {
struct hkBool {
    unsigned char value;
};

extern "C" int hkMapBase_getWithDefault(void* map, __int64 key, int flags);

// src: PC_PDB_2019 0x141997280
class hkDefaultError {
public:
    virtual hkBool isEnabled(int id);

private:
    void* unk08;
    void* m_disabledAssertIds;
};

hkBool hkDefaultError::isEnabled(int id)
{
    hkBool result;
    result.value = hkMapBase_getWithDefault(&m_disabledAssertIds, id, 0) == 0;
    return result;
}
}   // namespace f4m_141997280

// @f4 0x1419972a0
// hkDefaultError::enableAll   hkdefaulterror.cpp:46
namespace f4m_1419972b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    int m40; // +0x40
};

void hkMapBase_clear(void*);

void hkDefaultError_enableAll(Object* apArg1)
{
    apArg1->m40 = 0;
    hkMapBase_clear(&apArg1->m10);
}
}   // namespace f4m_1419972b0

// @f4 0x1419972c0
// hkDefaultError::setMinimumMessageLevel   hkdefaulterror.cpp:53
namespace f4m_1419972d0 {
// src: PC_PDB_2019 0x1419972d0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct hkDefaultError_setMinimumMessageLevel
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    void set(int v);
};

void hkDefaultError_setMinimumMessageLevel::set(int v)
{
    value = v;
}
}   // namespace f4m_1419972d0

// @f4 0x1419972d0
// hkDefaultError::getMinimumMessageLevel   hkdefaulterror.cpp:59
namespace f4m_1419972e0 {
// src: PC_PDB_2019 0x1419972e0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct hkDefaultError_getMinimumMessageLevel
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    int get() const;
};

int hkDefaultError_getMinimumMessageLevel::get() const
{
    return value;
}
}   // namespace f4m_1419972e0

// @f4 0x1419972e0
// hkDefaultError::message   hkdefaulterror.cpp:117
namespace f4m_1419972f0 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkArrayInt
{
    int getSize() const { return m_size; }
    int& back() { return m_data[m_size - 1]; }
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkError
{
public:
    enum Message
    {
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING = 1,
        MESSAGE_ASSERT = 2,
        MESSAGE_ERROR = 3
    };

    virtual ~hkError();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int message(Message msg, int id, const char* description, const char* file, int line) = 0;
    virtual void v5();
    virtual hkBool isEnabled(int id) = 0;
    virtual void v7();
    virtual Message getMinimumMessageLevel() = 0;

    char reserved[8];
};

class hkDefaultError : public hkError
{
public:
    virtual int message(Message msg, int id, const char* description, const char* file, int line);
    virtual hkBool isEnabled(int id);
    virtual Message getMinimumMessageLevel();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void showMessage(const char* what, int id, const char* description, const char* file, int line, hkBool stackTrace);

    char m_disabledAssertIds[16];       // 0x10
    hkArrayInt m_sectionIds;            // 0x20
};

// src: PC_PDB_2019 0x1419972f0
int hkDefaultError::message(Message msg, int id, const char* description, const char* file, int line)
{
    if (id == -1 && m_sectionIds.getSize())
        id = m_sectionIds.back();
    if (msg < getMinimumMessageLevel())
        return 0;
    if (!isEnabled(id))
        return 0;
    const char* what = "";
    hkBool stackTrace = false;
    switch (msg)
    {
    case MESSAGE_REPORT:
        what = "Report";
        break;
    case MESSAGE_WARNING:
        what = "Warning";
        break;
    case MESSAGE_ASSERT:
        what = "Assert";
        stackTrace = true;
        break;
    case MESSAGE_ERROR:
        what = "Error";
        stackTrace = true;
        break;
    }
    showMessage(what, id, description, file, line, stackTrace);
    return msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR;
}
}   // namespace f4m_1419972f0

// @f4 0x1419973d0
// hkDefaultError::sectionBegin   hkdefaulterror.cpp:162
namespace f4m_1419973e0 {
struct IntArray_1419973e0 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_1419973e0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
    IntArray_1419973e0 array;  
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_1419973e0* array, uint32_t allocatorTag);

void hkDefaultError_sectionBegin(IntArrayOwner_1419973e0* owner, int32_t value)
{
    IntArray_1419973e0* array = &owner->array;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1419973e0

// @f4 0x141997420
// hkDefaultError::sectionEnd   hkdefaulterror.cpp:167
namespace f4m_141997430 {
// src: PC_PDB_2019 0x141997430  virtual void hkDefaultError::sectionEnd()
struct hkDefaultError_sectionEnd
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hkDefaultError_sectionEnd::dec()
{
    --value;
}
}   // namespace f4m_141997430

// @f4 0x141997590
// hkDefaultError::~hkDefaultError
namespace f4m_1419975a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void* hkDefaultError_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    hkMapBase_clearAndDeallocate(&apArg1->m10, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419975a0

// @f4 0x141997610
// hkDefaultError::operator delete   hkdefaulterror.h:23
namespace f4m_141997620 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDefaultError_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141997620

// @f4 0x141997660
// hkDefaultError::`scalar deleting destructor'
namespace f4m_141997670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDefaultError_dtor(void* self);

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

hkObj* target_141997670(hkObj* self, uint32_t flags) {
    hkDefaultError_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141997670
