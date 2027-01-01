#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include <cstring>
#include <stdint.h>

// @f4 0x1428f6b10
// ??$get@D@StreamReader@Umbra@@QEAAXAEAD@Z
namespace f4m_1428f6b20 {
class Stream_1428f6b20 {
public:
    virtual void Unk00();
    virtual int Read(void* buffer, uint32_t size);  // slot 1
};
struct Reader_1428f6b20 {
    Stream_1428f6b20* stream;  // 00
    bool ok;                   // 08
};

// Reads one byte while the reader is ok, staying ok only when it was read.
void Umbra_StreamReader_get(Reader_1428f6b20* reader, uint8_t* out)
{
    if (reader->ok) {
        uint8_t value;
        reader->ok = reader->stream->Read(&value, 1) == 1;
        *out = value;
    }
}
}   // namespace f4m_1428f6b20

// @f4 0x1428f6bc0
// ??0MemOutputStream@Umbra@@QEAA@PEAVAllocator@1@@Z
namespace f4m_1428f6bd0 {
// src: PC_PDB_2019 0x1428f6bd0

extern const unsigned char DAT_1430a0c98[];
void* Umbra_getAllocator();

namespace Umbra
{
class OutputStream
{
public:
    OutputStream() {}
    virtual ~OutputStream();
};

class __declspec(novtable) MemOutputStream : public OutputStream
{
public:
    MemOutputStream(OutputStream* s);

    void* stream;
    unsigned __int64 field10;
    unsigned __int64 field18;
};
}

Umbra::MemOutputStream::MemOutputStream(OutputStream* s) : stream(s)
{
    if (!stream)
        stream = Umbra_getAllocator();
    *reinterpret_cast<const void**>(this) = DAT_1430a0c98; // the table is only set once the stream is known
    field10 = 0;
    field18 = 0;
}

}   // namespace f4m_1428f6bd0

// @f4 0x1428f6c20
// ??1MemOutputStream@Umbra@@UEAA@XZ
namespace f4m_1428f6c30 {
// src: PDB 1.10.155 0x1428f6c30

namespace Umbra
{
	class Allocator
	{
	public:
		virtual ~Allocator() {}
		virtual void* allocate(unsigned __int64 auiSize) = 0;
		virtual void deallocate(void* apPointer) = 0;
	};

	class SystemAllocator : public Allocator
	{
	public:
		virtual void* allocate(unsigned __int64 auiSize);
		virtual void deallocate(void* apPointer);

		int iTlsIndex;
	};

	Allocator* getAllocator();

	class OutputStream
	{
	public:
		OutputStream(Allocator* apAllocator) : pAllocator(apAllocator ? apAllocator : getAllocator()) {}
		virtual ~OutputStream() {}

		Allocator* pAllocator;
	};

	class MemOutputStream : public OutputStream
	{
	public:
		MemOutputStream(Allocator* apAllocator);
		virtual ~MemOutputStream();

		void* pBuffer;
		unsigned __int64 uiSize;
	};

	MemOutputStream::~MemOutputStream()
	{
		if (pBuffer) {
			pAllocator->deallocate(pBuffer);
		}
	}
}
}   // namespace f4m_1428f6c30

// @f4 0x1428f6c70
// ??1OutputStream@Umbra@@UEAA@XZ
namespace f4m_1428f6c80 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a0c88[];
}

void Umbra_OutputStream_dtor(void* self)
{
    *(void**)self = DAT_1430a0c88;
}
}   // namespace f4m_1428f6c80

// @f4 0x1428f6c80
// ??_GMemOutputStream@Umbra@@UEAAPEAXI@Z
namespace f4m_1428f6c90 {
extern const unsigned char DAT_1430a0c88[];
extern const unsigned char DAT_1430a0c98[];

extern "C" void op_delete(void*);

namespace Umbra
{
struct MemOutputStreamAllocator
{
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void release(void* buffer) = 0;
};

struct MemOutputStream
{
    const unsigned char* vftable;
    MemOutputStreamAllocator* allocator;
    void* buffer;

    MemOutputStream* scalar_deleting_destructor(unsigned int flags);
};

// Umbra::MemOutputStream::`scalar_deleting_destructor'(uint)  // src: PDB 1.10.155
MemOutputStream* MemOutputStream::scalar_deleting_destructor(unsigned int flags)
{
    try {
        vftable = DAT_1430a0c98;
        if (buffer != nullptr) {
            allocator->release(buffer);
            __nop();
        }
        vftable = DAT_1430a0c88;
        if ((flags & 1) != 0)
            op_delete(this);
        return this;
    } catch (...) {
        op_delete(this);
        throw;
    }
}
}
}   // namespace f4m_1428f6c90

// @f4 0x1428f6cf0
// ??_GOutputStream@Umbra@@UEAAPEAXI@Z
namespace f4m_1428f6d00 {
void op_delete(void *object);

extern void *DAT_1430a0c88;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1428f6cf0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_1430a0c88;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1428f6d00

// @f4 0x1428f6ea0
// ?put@StreamWriter@Umbra@@QEAAXPEBDI@Z
namespace f4m_1428f6eb0 {
class Source_1428f6eb0 {
public:
    virtual void Unk00();
    virtual int State();  // slot 1
};
struct Object_1428f6eb0 {
    Source_1428f6eb0* source;  // 00
    bool active;               // 08
};

// While active, stays active only when the source's state (slot 1) is value.
void Umbra_StreamWriter_put(Object_1428f6eb0* object, void* unused, int value)
{
    if (object->active) {
        object->active = object->source->State() == value;
    }
}
}   // namespace f4m_1428f6eb0

// @f4 0x1428f6ee0
// ?putStr@StreamWriter@Umbra@@QEAAXPEBD@Z
namespace f4m_1428f6ef0 {
class Stream_1428f6ef0 {
public:
    virtual void Unk00();
    virtual int Write(const void* buffer, uint32_t size);  // slot 1
};
struct Writer_1428f6ef0 {
    Stream_1428f6ef0* stream;  // 00
    bool ok;                   // 08
};

// Writes the text while the writer is ok, staying ok only when all of it was written.
void Umbra_StreamWriter_putStr(Writer_1428f6ef0* writer, const char* text)
{
    uint32_t length = static_cast<uint32_t>(strlen(text));
    if (writer->ok) {
        writer->ok = writer->stream->Write(text, length) == static_cast<int>(length);
    }
}
}   // namespace f4m_1428f6ef0

// @f4 0x1428f6f20
// ?read@MemInputStream@Umbra@@UEAAIPEAXI@Z
namespace f4m_1428f6f30 {
extern "C" void* memcpy_f(void* dst, const void* src, size_t count);

struct Cls_1428f6f30 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t size;
};

extern "C" uint32_t Umbra_MemInputStream_read(Cls_1428f6f30* self, void* dst, uint32_t count)
{
    uint32_t avail = count;
    uint32_t* p = &count;
    if (count > self->size) {
        p = &self->size;
    }
    uint32_t n = *p;
    if (dst != nullptr) {
        memcpy_f(dst, self->data, n);
    }
    self->data += n;
    self->size -= n;
    return n;
}
}   // namespace f4m_1428f6f30

// @f4 0x1428f6f80
// ?readLineAppend@StreamReader@Umbra@@QEAAHAEAV?$Array@D@2@@Z
namespace f4m_1428f6f90 {
namespace Umbra {
// Growable array (reasoned name; size field at +0x14).
template <class T>
struct Array {
	T* data;
	int capacity;
	int pad0;
	int pad1;
	int size;
	bool pushBack(const T& value);
};
}

// Byte source with a virtual read (reasoned name).
struct UmbraInput {
	virtual void vfunc0();
	virtual int read(void* buffer, int count);
};

struct UmbraLineReader {
	UmbraInput* input;
	bool good;
};

// Reads one line (including the newline) into the array and terminates it
// with a zero byte; returns the number of bytes read, or -1 when none.
int ReadLine(UmbraLineReader* reader, Umbra::Array<char>* out)  // src: reasoned name
{
	int start = out->size;
	char item;
	char c;
	do {
		if (!reader->good)
			break;
		unsigned long long raw;
		bool got = reader->input->read(&raw, 1) == 1;
		c = (char)raw;
		item = c;
		reader->good = got;
		if (!got)
			break;
		out->pushBack(item);
	} while (c != '\n');
	int count = out->size - start;
	if (count == 0)
		return -1;
	item = 0;
	out->pushBack(item);
	return count;
}
}   // namespace f4m_1428f6f90

// @f4 0x1428f7020
// ?release@?$Array@D@Umbra@@AEAAXXZ
namespace f4m_1428f7030 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f7030(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f7030

// @f4 0x1428f7240
// ?write@MemOutputStream@Umbra@@UEAAIPEBXI@Z
namespace f4m_1428f7250 {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    template <class T>
    inline const T& max(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

class Allocator_1428f7250
{
public:
    virtual ~Allocator_1428f7250();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

class ByteArray_1428f7250
{
public:
    uint64_t pad00;
    Allocator_1428f7250* allocator;
    char* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t Umbra_MemOutputStream_write(const char* source, uint32_t count);
};

uint32_t ByteArray_1428f7250::Umbra_MemOutputStream_write(const char* source, uint32_t count)
{
    uint32_t newSize = size + count;
    uint32_t newCapacity = capacity;
    while (newSize > newCapacity)
        newCapacity = Umbra::max<uint32_t>(64u, newCapacity * 2);
    if (newCapacity != capacity)
    {
        char* newData = (char*)allocator->allocate(newCapacity, 0);
        if (!newData)
            throw Umbra::OutOfMemoryException();
        if (data)
        {
            if (size)
                memcpy(newData, data, size);
            allocator->deallocate(data);
        }
        data = newData;
        capacity = newCapacity;
    }
    memcpy(data + size, source, count);
    size = newSize;
    return count;
}
}   // namespace f4m_1428f7250
