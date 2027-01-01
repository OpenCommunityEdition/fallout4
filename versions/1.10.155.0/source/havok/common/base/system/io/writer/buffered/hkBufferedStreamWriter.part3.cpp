#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141897260
// hkBufferedStreamWriter::~hkBufferedStreamWriter   hkbufferedstreamwriter.cpp:57
namespace f4m_141897270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void alignedFree(hkMemoryAllocator& allocator, void* p) throw();

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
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
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkStreamWriter : public hkReferencedObject
{
};

class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkBufferedStreamWriter() throw();
    virtual void flush() throw();

    hkStreamWriter* m_stream;           // 0x10
    char* m_buf;                        // 0x18
    int m_bufSize;                      // 0x20
    int m_bufCapacity;                  // 0x24
    bool m_ownBuffer;                   // 0x28
};

// src: PC_PDB_2019 0x141897270
hkBufferedStreamWriter::~hkBufferedStreamWriter() throw()
{
    flush();
    if (m_stream)
        m_stream->removeReference();
    if (m_ownBuffer)
    {
        char* buf = m_buf;
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), buf);
    }
}
}   // namespace f4m_141897270

// @f4 0x141897300
// hkBufferedStreamWriter::write   hkbufferedstreamwriter.cpp:94
namespace f4m_141897310 {
struct Object_141897310
{
    uint8_t unk00[0x18];
    uint8_t* data;      
    int position;       
    int capacity;       
};

void hkString_memCpy(void* destination, const void* source, uint32_t size);
int hkBufferedStreamWriter_flushBuffer(Object_141897310* buffer);

int hkBufferedStreamWriter_write(Object_141897310* buffer, const uint8_t* source, int size)
{
    int remaining = size;
    int available = buffer->capacity - buffer->position;

    while (remaining > available)
    {
        hkString_memCpy(buffer->data + buffer->position, source, available);
        buffer->position += available;
        int oldPosition = buffer->position;
        source += available;
        remaining -= available;
        if (hkBufferedStreamWriter_flushBuffer(buffer) != oldPosition)
        {
            return size - remaining;
        }
        available = buffer->capacity - buffer->position;
    }

    hkString_memCpy(buffer->data + buffer->position, source, remaining);
    buffer->position += remaining;
    return size;
}
}   // namespace f4m_141897310

// @f4 0x141897490
// hkBufferedStreamWriter::seek   hkbufferedstreamwriter.cpp:145
namespace f4m_1418974a0 {
// hkBufferedStreamWriter_seek: 155 bytes, hkBufferedStreamWriter, virtual function slot 8.
// Real name (PC_PDB_2019): hkBufferedStreamWriter::seek
// Declaration: virtual hkResult hkBufferedStreamWriter::seek(int relOffset, hkStreamWriter::SeekWhence whence)
// Decorated: ?seek@hkBufferedStreamWriter@@UEAA?AUhkResult@@HW4SeekWhence@hkStreamWriter@@@Z
// Original source file: Havok/Common/Base/System/Io/Writer/Buffered/hkBufferedStreamWriter.cpp
// Tag it: // src: PC_PDB_2019 0x1418974a0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1418974a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: Havok (hkBool: a bool stored as a char)
class hkBool
{
public:
    char m_bool;
};

// src: Havok (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkClass;
class hkStatisticsCollector;

// src: Havok (hkStreamWriter virtual interface)
class hkStreamWriter
{
public:
    enum SeekWhence
    {
        STREAM_SET = 0,
        STREAM_CUR = 1,
        STREAM_END = 2
    };

    virtual ~hkStreamWriter();
    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void calcContentStatistics(hkStatisticsCollector* collector, const hkClass* cls) const;
    virtual hkBool isOk() const = 0;
    virtual int write(const void* buf, int nbytes) = 0;
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

    unsigned int m_memSizeAndFlags;     // 08 hkReferencedObject
    int m_referenceCount;
};

// src: PC_PDB_2019 0x1418974a0
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int relOffset, SeekWhence whence);

protected:
    int flushBuffer();

    hkStreamWriter* m_stream;           // 10
    char* m_buf;                        // 18
    int m_bufSize;                      // 20
    int m_bufCapacity;                  // 24
    hkBool m_ownBuffer;                 // 28
};

hkResult hkBufferedStreamWriter::seek(int relOffset, SeekWhence whence)
{
    if (m_stream)
    {
        flushBuffer();
        return m_stream->seek(relOffset, whence);
    }
    else
    {
        int absOffset = -1;
        switch (whence)
        {
        case STREAM_SET:
            absOffset = relOffset;
            break;
        case STREAM_CUR:
            absOffset = m_bufSize + relOffset;
            break;
        case STREAM_END:
            absOffset = m_bufSize - relOffset;
            break;
        default:
            break;
        }
        hkResult result = HK_SUCCESS;
        if (absOffset < 0)
        {
            absOffset = 0;
            result = HK_FAILURE;
        }
        else if (absOffset > m_bufCapacity)
        {
            result = HK_FAILURE;
            absOffset = m_bufCapacity;
        }
        m_bufSize = absOffset;
        return result;
    }
}
}   // namespace f4m_1418974a0
