#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e18c00
// hclInstantiationUtil::instantiateBuffers   hclinstantiationutil.cpp:188
namespace f4m_141e18c10 {
// hclInstantiationUtil_instantiateBuffers: walks the buffer definitions of a cloth setup and creates a runtime
// buffer for each one by its type; unknown types report an error.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" const char DAT_142e9acc0[];
extern "C" const char DAT_142e9ae50[];

class RefObject {
public:
    virtual ~RefObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();
    union {
        uint32_t sizeAndCount;  // +0x08
        struct {
            uint16_t refCount;  // +0x08
            uint16_t memSize;   // +0x0a
        };
    };
};

struct ResultFlag {
    char value;
    ResultFlag() {}
};

class BufferDef {
public:
    virtual ~BufferDef();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual ResultFlag Accept(RefObject* buffer);  // +0x28
    uint64_t unk08;
    uint64_t unk10;
    int32_t type;    // +0x18
    int32_t index;   // +0x1c
};

struct BufferDefList {
    uint8_t unk00[0x28];
    BufferDef** defs;  // +0x28
    int32_t count;     // +0x30
};

struct SourceArray {
    void** items;
    int32_t size;
    int32_t capacityAndFlags;
    void* operator[](int i) const { return items[i]; }
};

struct ClothData {
    uint64_t unk00;
    uint64_t unk08;
    BufferDefList* setup;  // +0x10
    uint64_t unk18;
    SourceArray sources;   // +0x20
};

class BlockAllocator {
public:
    virtual ~BlockAllocator();
    virtual void* BlockAlloc(int size);
};

struct ThreadMemory {
    uint8_t unk00[0x58];
    BlockAllocator* allocator;  // +0x58
};

class BufferInstantiator {
public:
    virtual ~BufferInstantiator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual RefObject* FindBufferA(BufferDef* def);              // +0x20
    virtual RefObject* FindBufferB(BufferDef* def);              // +0x28
    virtual void SetBufferA(int i, RefObject* buffer);           // +0x30
    virtual void SetBufferB(int i, RefObject* buffer);           // +0x38
    virtual void Begin();                                        // +0x40
    virtual void End();                                          // +0x48
    virtual void Rejected(int i);                                // +0x50
    virtual void Missing(int i);                                 // +0x58

    uint64_t unk08;
    ClothData** data;   // +0x10
    int32_t* result;    // +0x18
};

RefObject* hclSimClothInstance_createCurrentPositionsPlug(void* src);
RefObject* hclSimClothInstance_createPreviousPositionsPlug(void* src);
void hclInstantiationUtil_addCurrentPositionsBuffer(BufferInstantiator* self, int i, RefObject* buffer);
void hclInstantiationUtil_addScratchBuffer(BufferInstantiator* self, int i, RefObject* buffer);
void hclInstantiationUtil_addShadowBuffer(BufferInstantiator* self, int i, RefObject* buffer);
RefObject* hclScratchBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclShadowBuffer_ctor(void* mem, BufferDef* def);
RefObject* hclStaticShadowBuffer_ctor(void* mem, BufferDef* def);
void hkReferencedObject_removeReference(RefObject* obj);
void hkErrStream_ctor(void* stream, char* buf, int size);
void hkOstream_op_shift_left(void* stream, const char* text);
int hkError_messageWarning(int id, const char* msg, const char* file, int line);
void hkErrStream_dtor(void* stream);

static inline void RemoveRef(RefObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->sizeAndCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->sizeAndCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThis();
    }
}

static inline void* AllocBlock(int size)
{
    ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return tm->allocator->BlockAlloc(size);
}

void hclInstantiationUtil_instantiateBuffers(BufferInstantiator* self)
{
    self->Begin();
    ClothData* data = *self->data;
    BufferDefList* setup = data->setup;
    *self->result = 0;
    for (int i = 0; i < setup->count; ++i) {
        BufferDef* def = setup->defs[i];
        RefObject* buffer;
        switch (def->type) {
        case 1:
            buffer = hclSimClothInstance_createCurrentPositionsPlug(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 2:
            buffer = hclSimClothInstance_createPreviousPositionsPlug(data->sources[def->index]);
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addCurrentPositionsBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        case 4:
            buffer = self->FindBufferA(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferA(i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 5:
            buffer = self->FindBufferB(def);
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                self->SetBufferB(i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        case 6: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclScratchBuffer_ctor(mem, def) : 0;
            if (def->Accept(buffer).value) {
                hclInstantiationUtil_addScratchBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                RemoveRef(buffer);
            }
            break;
        }
        case 7: {
            void* mem = AllocBlock(0x120);
            buffer = mem ? hclShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        case 8: {
            void* mem = AllocBlock(0x110);
            buffer = mem ? hclStaticShadowBuffer_ctor(mem, def) : 0;
            if (!buffer) {
                self->Missing(i);
            } else if (def->Accept(buffer).value) {
                hclInstantiationUtil_addShadowBuffer(self, i, buffer);
            } else {
                self->Rejected(i);
                hkReferencedObject_removeReference(buffer);
            }
            break;
        }
        default: {
            char buf[0x200];
            uint64_t stream[3];
            hkErrStream_ctor(stream, buf, 0x200);
            hkOstream_op_shift_left(stream, DAT_142e9ae50);
            hkError_messageWarning(0xabba38ad, buf, DAT_142e9acc0, 0x156);
            hkErrStream_dtor(stream);
            *self->result = 1;
            break;
        }
        }
    }
    self->End();
}
}   // namespace f4m_141e18c10

// @f4 0x141e19040
// hclInstantiationUtil::addDisplayBuffer   hclinstantiationutil.cpp:129
namespace f4m_141e19050 {
// hclInstantiationUtil_addDisplayBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void hclInstantiationUtil_addDisplayBuffer(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::hclInstantiationUtil_addDisplayBuffer(int index, hkReferencedObject* object)
{
    holder->target->hclClothInstance_setBuffer(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19050

// @f4 0x141e190a0
// hclInstantiationUtil::addStaticBuffer   hclinstantiationutil.cpp:136
namespace f4m_141e190b0 {
// hclInstantiationUtil_addStaticBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void hclInstantiationUtil_addStaticBuffer(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::hclInstantiationUtil_addStaticBuffer(int index, hkReferencedObject* object)
{
    holder->target->hclClothInstance_setBuffer(index, object);
    object->removeReference();
}
}   // namespace f4m_141e190b0

// @f4 0x141e19100
// hclInstantiationUtil::handleBufferVerificationError   hclinstantiationutil.cpp:78
namespace f4m_141e19110 {
struct hkBaseObject
{
    void* vtable;
};

struct hkReferencedObject : hkBaseObject
{
    unsigned int m_memSizeAndRefCount;
};

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1,
};

struct hkResult
{
    hkResultEnum m_enum;
};

struct hclBufferDefinition;
struct hclSimClothData;

struct hkContainerHeapAllocator
{
};

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int index) const
    {
        return m_data[index];
    }
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T>
{
};

struct hclClothData : hkReferencedObject
{
    hkStringPtr m_name;
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;
    hkArray<const hclBufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
};

struct hclClothInstance : hkReferencedObject
{
    const hclClothData* m_clothData;
};

struct hclBufferDefinition : hkReferencedObject
{
    hkStringPtr m_name;
    int m_type;
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationOutput
{
    hkResult m_result;
};

struct hkStreamWriter;

struct hkRefPtr
{
    void* m_pntr;
};

struct hkOstream : hkReferencedObject
{
    hkRefPtr m_writer;
};

struct hkErrStream : hkOstream
{
};

struct hclInstantiationUtil : hkReferencedObject
{
    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;

    void hclInstantiationUtil_handleBufferVerificationError(unsigned int bufferIndex); // hclInstantiationUtil::handleBufferVerificationError(uint)  // src: PDB 1.10.155
};

extern const char DAT_142e9acc0[]; // "Utilities\\Instantiation\\hclInstantiationUtil.cpp"
extern const char DAT_142e9ad60[]; // "Particle buffer definition ""
extern const char DAT_142e9ad80[]; // "" does not match generated buffer"
extern const char DAT_142e9ada8[]; // "Display buffer definition ""
extern const char DAT_142e9adc8[]; // "Static buffer definition ""
extern const char DAT_142e9ade8[]; // "Scratch buffer definition ""
extern const char DAT_142e9ae08[]; // "Shadow buffer definition ""
extern const char DAT_142e9ae28[]; // "Static shadow buffer definition ""

int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError::messageWarning  // src: PDB 1.10.155
void hkErrStream_ctor(hkErrStream* stream, void* buffer, int bufferSize);          // hkErrStream::hkErrStream  // src: PDB 1.10.155
void hkErrStream_dtor(hkErrStream* stream);                                        // hkErrStream::~hkErrStream  // src: PDB 1.10.155
hkOstream* hkOstream_op_shift_left(hkOstream* stream, const char* text);                  // hkOstream::operator<<  // src: PDB 1.10.155
hkOstream* hkOstream_op_shift_left_2(hkOstream* stream, const hkStringPtr& text);           // hkOstream::operator<<  // src: PDB 1.10.155

void hclInstantiationUtil::hclInstantiationUtil_handleBufferVerificationError(unsigned int bufferIndex)
{
    const hclBufferDefinition* definition = m_input->m_clothInstance->m_clothData->m_bufferDefinitions[bufferIndex];

    switch (definition->m_type)
    {
    case 1:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ad60);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FA, assertBuf, DAT_142e9acc0, 87);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 2:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ad60);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FB, assertBuf, DAT_142e9acc0, 92);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 4:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ada8);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FC, assertBuf, DAT_142e9acc0, 97);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 5:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9adc8);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FD, assertBuf, DAT_142e9acc0, 102);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 6:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ade8);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FE, assertBuf, DAT_142e9acc0, 107);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 7:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ae08);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA46FF, assertBuf, DAT_142e9acc0, 112);
        hkErrStream_dtor(&ostr);
        break;
    }
    case 8:
    {
        char assertBuf[512];
        hkErrStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 512);
        hkOstream* stream = hkOstream_op_shift_left(&ostr, DAT_142e9ae28);
        stream = hkOstream_op_shift_left_2(stream, definition->m_name);
        hkOstream_op_shift_left(stream, DAT_142e9ad80);
        hkError_messageWarning(0xABBA4600, assertBuf, DAT_142e9acc0, 117);
        hkErrStream_dtor(&ostr);
        break;
    }
    default:
        break;
    }

    m_output->m_result.m_enum = HK_FAILURE;
}
}   // namespace f4m_141e19110

// @f4 0x141e193f0
// hclInstantiationUtil::handleBufferInstantiationError   hclinstantiationutil.cpp:27
namespace f4m_141e19400 {
// hclInstantiationUtil_handleBufferInstantiationError: hclInstantiationUtil::handleBufferInstantiationError  // src: PDB 1.10.155

extern "C" {
void hkErrStream_ctor(void* stream, void* buffer, unsigned int capacity);
void* hkOstream_op_shift_left(void* stream, const char* text);
void* hkOstream_op_shift_left_2(void* stream, const wchar_t** value);
void hkError_messageWarning(unsigned int code, const char* message, const char* file, int line);
void hkErrStream_dtor(void* stream);
}

extern const char DAT_142e9ac90[];  // "Particle buffer \""
extern const char DAT_142e9aca8[];  // "\" failed to instantiate"
extern const char DAT_142e9acc0[];  // "Utilities\\Instantiation\\hclInstantiationUtil.cpp"
extern const char DAT_142e9acf8[];  // "Display buffer \""
extern const char DAT_142e9ad10[];  // "Static buffer \""
extern const char DAT_142e9ad20[];  // "Scratch buffer \""
extern const char DAT_142e9ad38[];  // "Shadow buffer \""
extern const char DAT_142e9ad48[];  // "Static shadow buffer \""

struct BufferInfo
{
    char pad0[0x10];
    const wchar_t* name;  // +0x10
    int type;             // +0x18
};

struct InputHead
{
    void* inner;  // +0
};

struct InputMiddle
{
    char pad0[0x10];
    void* next;  // +0x10
};

struct InputTail
{
    char pad0[0x28];
    BufferInfo** buffers;  // +0x28
};

struct InstantiationUtil
{
    char pad0[0x10];
    InputHead* input;   // +0x10
    int* output;        // +0x18
};

void hclInstantiationUtil_handleBufferInstantiationError(InstantiationUtil* self, int index)
{
    InputHead* head = self->input;
    InputMiddle* middle = (InputMiddle*)head->inner;
    InputTail* tail = (InputTail*)middle->next;
    BufferInfo* info = tail->buffers[index];

    char stream[0x20];
    char message[0x200];

    switch (info->type)
    {
    case 1:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ac90);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16fa, message, DAT_142e9acc0, 36);
        hkErrStream_dtor(stream);
        break;
    case 2:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ac90);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16fb, message, DAT_142e9acc0, 41);
        hkErrStream_dtor(stream);
        break;
    case 4:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9acf8);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16fc, message, DAT_142e9acc0, 46);
        hkErrStream_dtor(stream);
        break;
    case 5:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ad10);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16fd, message, DAT_142e9acc0, 51);
        hkErrStream_dtor(stream);
        break;
    case 6:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ad20);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16fe, message, DAT_142e9acc0, 56);
        hkErrStream_dtor(stream);
        break;
    case 7:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ad38);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba16ff, message, DAT_142e9acc0, 61);
        hkErrStream_dtor(stream);
        break;
    case 8:
        hkErrStream_ctor(stream, message, 0x200);
        {
            void* out = hkOstream_op_shift_left(stream, DAT_142e9ad48);
            out = hkOstream_op_shift_left_2(out, &info->name);
            hkOstream_op_shift_left(out, DAT_142e9aca8);
        }
        hkError_messageWarning(0xabba1600, message, DAT_142e9acc0, 66);
        hkErrStream_dtor(stream);
        break;
    default:
        break;
    }

    *self->output = 1;
}
}   // namespace f4m_141e19400

// @f4 0x141e196e0
// hclInstantiationUtil::addScratchBuffer   hclinstantiationutil.cpp:143
namespace f4m_141e196f0 {
// Object with a 16-bit reference count packed with a 16-bit owner count; slot 3 destroys it.
class PackedCountObject
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Destroy();

    union
    {
        long counts;  // 0x08
        struct
        {
            uint16_t refCount;    // 0x08
            uint16_t ownerCount;  // 0x0a
        };
    };
};

struct Context
{
    void* data;
};

struct Handler
{
    uint8_t pad00[0x10];
    Context* context;  // 0x10

    void hclInstantiationUtil_addScratchBuffer(void* unused, PackedCountObject* object);
};

void hclClothInstance_setBuffer(void* data);

// Notifies the context, then drops one reference from an owned object, destroying it on the last one.
void Handler::hclInstantiationUtil_addScratchBuffer(void* unused, PackedCountObject* object)
{
    hclClothInstance_setBuffer(context->data);
    if (object->ownerCount != 0)
    {
        long oldCounts;
        long newCounts;
        do
        {
            oldCounts = object->counts;
            newCounts = (oldCounts & 0xffff0000) | ((oldCounts - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->counts, newCounts, oldCounts) != oldCounts);
        if ((uint16_t)newCounts == 0)
        {
            object->Destroy();
        }
    }
}
}   // namespace f4m_141e196f0

// @f4 0x141e19740
// hclInstantiationUtil::addCurrentPositionsBuffer   hclinstantiationutil.cpp:150
namespace f4m_141e19750 {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 DAT_143828650;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkMatrix4f
{
    hkVector4f m_col0, m_col1, m_col2, m_col3;
    void setIdentity()
    {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
        m_col3.m_quad = DAT_143828650;
    }
};

class hclBuffer : public hkReferencedObject
{
public:
    char pad[0x70];
    hkMatrix4f m_worldFromMesh;   // 0x80
    hkMatrix4f m_meshFromWorld;   // 0xc0
    uint32_t m_currentShadowIndex;
};

struct hclClothInstance
{
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};

struct hclInstantiationInput
{
    hclClothInstance* m_instance;
};

struct hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
protected:
    void addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer);

    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;
};

// src: PC_PDB_2019 0x141e19750
void hclInstantiationUtil::addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* instance = m_input->m_instance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    instance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}
}   // namespace f4m_141e19750

// @f4 0x141e19820
// hclInstantiationUtil::addPreviousPositionsBuffer   hclinstantiationutil.cpp:162
namespace f4m_141e19830 {
// hclInstantiationUtil::addPreviousPositionsBuffer
// src: PC_PDB_2019 0x141e19830 (Havok/Cloth/Cloth/Utilities/Instantiation/hclInstantiationUtil.cpp)

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001])
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;
extern const hkVector4f DAT_143828650;

// src: Havok (hkMatrix4f, column major)
class hkMatrix4f
{
public:
    void setIdentity()
    {
        m_col0 = DAT_143828620;
        m_col1 = DAT_143828630;
        m_col2 = DAT_143828640;
        m_col3 = DAT_143828650;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

class hclBuffer : public hkReferencedObject
{
public:
    char m_vectorBuffers[0x70];   // 10 m_positions, m_triangles, m_normals, m_tangents, m_biTangents (not used here)
    hkMatrix4f m_worldFromMesh;   // 80
    hkMatrix4f m_meshFromWorld;   // c0
};

class hclClothInstance
{
public:
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};

// src: reasoned (the cloth instance being built is the input's first member)
class hclInstantiationInput
{
public:
    hclClothInstance* m_clothInstance;   // 00
};

class hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
public:
    void addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer);

    hclInstantiationInput* m_input;     // 10
    hclInstantiationOutput* m_output;   // 18
};

void hclInstantiationUtil::addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* clothInstance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    clothInstance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}
}   // namespace f4m_141e19830

// @f4 0x141e19900
// hclInstantiationUtil::addShadowBuffer   hclinstantiationutil.cpp:174
namespace f4m_141e19910 {
// hclInstantiationUtil_addShadowBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void hclInstantiationUtil_addShadowBuffer(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::hclInstantiationUtil_addShadowBuffer(int index, hkReferencedObject* object)
{
    holder->target->hclClothInstance_setBuffer(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19910

// @f4 0x141e19960
// hclInstantiationUtil::addStaticShadowBuffer   hclinstantiationutil.cpp:181
namespace f4m_141e19970 {
// hclInstantiationUtil_addStaticShadowBuffer: hands an index and a reference-counted object to the target its holder points at (hclClothInstance_setBuffer,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void hclClothInstance_setBuffer(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void hclInstantiationUtil_addStaticShadowBuffer(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::hclInstantiationUtil_addStaticShadowBuffer(int index, hkReferencedObject* object)
{
    holder->target->hclClothInstance_setBuffer(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19970

// @f4 0x141e199b0
// hclScratchBuffer::operator new   hclscratchbuffer.h:22
namespace f4m_141e199c0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclScratchBuffer_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e199c0

// @f4 0x141e199e0
// hclShadowBuffer::operator new   hclshadowbuffer.h:22
namespace f4m_141e199f0 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclShadowBuffer_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e199f0

// @f4 0x141e19a10
// hclStaticShadowBuffer::operator new   hclstaticshadowbuffer.h:22
namespace f4m_141e19a20 {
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclStaticShadowBuffer_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e19a20
