#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1418e2ab0
// hkMemoryTrack::~hkMemoryTrack   hkarraystreamwriter.cpp:27
namespace f4m_1418e2ac0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMemoryTrack_clear(void*);

void hkMemoryTrack_dtor(Object* apArg1)
{
    hkMemoryTrack_clear(apArg1);
    int value2 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        void* sectors = apArg1->m10;
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(sectors, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_1418e2ac0

// @f4 0x1418e2b10
// hkMemoryTrack::clear   hkarraystreamwriter.cpp:32
namespace f4m_1418e2b20 {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void clear();

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

// src: PC_PDB_2019 0x1418e2b20
void hkMemoryTrack::clear()
{
	for (int i = 0; i < m_sectors.getSize(); i++)
	{
		hkDeallocateChunk<hkUint8>(m_sectors[i], m_numBytesPerSector, HK_MEMORY_CLASS_ARRAY);
	}
	m_sectors.clearAndDeallocate();
	m_numBytesLastSector = m_numBytesPerSector;
	m_numBytesRead = 0;
	m_numSectorsUnloaded = 0;
}
}   // namespace f4m_1418e2b20

// @f4 0x1418e2be0
// hkMemoryTrack::write   hkarraystreamwriter.cpp:44
namespace f4m_1418e2bf0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// hkMemoryRouter::s_memoryRouter's TLS slot and hkContainerHeapAllocator::s_alloc.
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator_1418e2bf0 {
    virtual ~hkMemoryAllocator_1418e2bf0();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter_1418e2bf0 {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    hkMemoryAllocator_1418e2bf0* m_heap;
};

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* alloc, void* array, int sizeElem);
// hkString::memCpy
void hkString_memCpy(void* dst, const void* src, int n);

struct hkArrayCharPtr_1418e2bf0 {
    char** m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(char* const& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(char*));
        m_data[m_size++] = e;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);

    int m_numBytesPerBlock;
    int m_numBytesLastBlock;
    uint64_t unk08;
    hkArrayCharPtr_1418e2bf0 m_blocks;
};

// src: PC_PDB_2019 0x1418e2bf0
void hkMemoryTrack::write(const void* data, int numBytes)
{
    const char* cur = static_cast<const char*>(data);
    int bufIndex = m_blocks.m_size - 1;
    while (numBytes > 0)
    {
        int blockSize = m_numBytesPerBlock;
        int space = blockSize - m_numBytesLastBlock;
        if (space == 0)
        {
            hkMemoryRouter_1418e2bf0* router = static_cast<hkMemoryRouter_1418e2bf0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            char* block = static_cast<char*>(router->m_heap->blockAlloc(blockSize));
            m_blocks.pushBack(block);
            space = m_numBytesPerBlock;
            m_numBytesLastBlock = 0;
            bufIndex++;
        }
        char* dst = m_blocks.m_data[bufIndex] + m_numBytesLastBlock;
        if (numBytes > space)
        {
            hkString_memCpy(dst, cur, space);
            numBytes -= space;
            cur += space;
            m_numBytesLastBlock = m_numBytesPerBlock;
        }
        else
        {
            hkString_memCpy(dst, cur, numBytes);
            m_numBytesLastBlock += numBytes;
            break;
        }
    }
}
}   // namespace f4m_1418e2bf0

// @f4 0x1418e2cf0
// hkMemoryTrack::unloadReadSectors   hkarraystreamwriter.cpp:127
namespace f4m_1418e2d00 {
class hkMemoryTrack
{
public:
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray<unsigned char*, hkContainerHeapAllocator> m_sectors;

    void unloadReadSectors();
};

// src: PC_PDB_2019 0x1418e2d00
void hkMemoryTrack::unloadReadSectors()
{
    int count = (m_numBytesRead - m_numBytesPerSector * m_numSectorsUnloaded) / m_numBytesPerSector;
    for (int i = 0; i < count; ++i)
    {
        int sectorSize = m_numBytesPerSector;
        unsigned char* sector = m_sectors[0];
        hkMemoryRouter::getInstance().heap().blockFree(sector, sectorSize);
        m_sectors.removeAtAndCopy(0);
        m_numSectorsUnloaded++;
    }
}
}   // namespace f4m_1418e2d00

// @f4 0x1418e2db0
// hkMemoryTrack::appendByMove   hkarraystreamwriter.cpp:76
namespace f4m_1418e2dc0 {
// src: PC_PDB_2019 0x1418e2dc0

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkMemoryTrack {
public:
    void write(const void* data, int numBytes);
    void clear();
    void appendByMove(hkMemoryTrack* other);

    int m_sectorSize;
    int m_curOffset;
    void* m_unk08;
    hkArray<void*> m_sectors;
};

void hkMemoryTrack::appendByMove(hkMemoryTrack* other) {
    int numSectors = other->m_sectors.m_size;
    for (int i = 0; i < numSectors - 1; ++i) {
        void* sec = other->m_sectors.m_data[i];
        write(sec, other->m_sectorSize);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(sec, sectorSize);
    }
    if (numSectors != 0) {
        void* lastSec = other->m_sectors.m_data[numSectors - 1];
        write(lastSec, other->m_curOffset);
        int sectorSize = other->m_sectorSize;
        void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ((hkMemoryAllocator*)tls[11])->blockFree(lastSec, sectorSize);
    }
    other->m_sectors.clearAndDeallocate();
    other->clear();
}
}   // namespace f4m_1418e2dc0

// @f4 0x1418e2ee0
// hkMemoryTrack::read   hkarraystreamwriter.cpp:96
namespace f4m_1418e2ef0 {
// Havok 2014.1 hkArrayStreamWriter.h
class hkMemoryTrack
{
public:
	void read(void* data, int numBytes);

	int m_numBytesPerSector;
	int m_numBytesLastSector;
	int m_numBytesRead;
	int m_numSectorsUnloaded;
	hkArray<hkUint8*> m_sectors;
};

void hkString_memCpy(void* dst, const void* src, int n);

// src: PC_PDB_2019 0x1418e2ef0
void hkMemoryTrack::read(void* data, int numBytes)
{
	int sectorIndex = m_numBytesRead / m_numBytesPerSector - m_numSectorsUnloaded;
	int offset = m_numBytesRead - (sectorIndex + m_numSectorsUnloaded) * m_numBytesPerSector;
	while (numBytes > 0)
	{
		int sectorSize = (sectorIndex < m_sectors.getSize() - 1) ? m_numBytesPerSector : m_numBytesLastSector;
		int numAvailable = sectorSize - offset;
		const hkUint8* src = m_sectors[sectorIndex] + offset;
		if (numBytes <= numAvailable)
		{
			hkString_memCpy(data, src, numBytes);
			m_numBytesRead += numBytes;
			return;
		}
		hkString_memCpy(data, src, numAvailable);
		m_numBytesRead += numAvailable;
		numBytes -= numAvailable;
		data = static_cast<hkUint8*>(data) + numAvailable;
		sectorIndex++;
		offset = 0;
	}
}
}   // namespace f4m_1418e2ef0

// @f4 0x1418e2fa0
// hkMemoryTrackStreamWriter::clear   hkarraystreamwriter.cpp:139
namespace f4m_1418e2fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkMemoryTrack_clear(void*);

void hkMemoryTrackStreamWriter_clear(Object* apArg1)
{
    hkMemoryTrack_clear(apArg1->m10);
}
}   // namespace f4m_1418e2fb0

// @f4 0x1418e2fb0
// hkMemoryTrackStreamWriter::write   hkarraystreamwriter.cpp:144
namespace f4m_1418e2fc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkMemoryTrack_write(void*, void*, int);

int hkMemoryTrackStreamWriter_write(Object* apArg1, void* apArg2, int apArg3)
{
    hkMemoryTrack_write(apArg1->m10, apArg2, apArg3);
    return apArg3;
}
}   // namespace f4m_1418e2fc0

// @f4 0x1418e2fd0
// hkMemoryTrackStreamReader::hkMemoryTrackStreamReader   hkarraystreamwriter.cpp:182
namespace f4m_1418e2fe0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

extern unsigned char DAT_142dd35d8[];

Object* hkMemoryTrackStreamReader_ctor(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m1c = apArg3;
    apArg1->m0 = DAT_142dd35d8;
    apArg1->m10 = apArg2;
    apArg1->m18 = 0xffffffff;
    apArg1->m20 = apArg4;
    return apArg1;
}
}   // namespace f4m_1418e2fe0

// @f4 0x1418e3000
// hkMemoryTrackStreamReader::~hkMemoryTrackStreamReader   hkarraystreamwriter.cpp:190
namespace f4m_1418e3010 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x4];
    int m1c; // +0x1c
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142dd35d8[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamReader_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd35d8;
    if (apArg1->m1c == 1)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            hkMemoryTrack_dtor(apArg1->m10);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x20);
            apArg1->m0 = DAT_142c4a7c0;
            return DAT_142c4a7c0;
        }
        apArg1->m0 = DAT_142c4a7c0;
        return DAT_142c4a7c0;
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418e3010

// @f4 0x1418e3090
// hkMemoryTrackStreamReader::read   hkarraystreamwriter.cpp:198
namespace f4m_1418e30a0 {
// src: PC_PDB_2019 0x1418e2ef0
class hkMemoryTrack
{
public:
    void read(void* buf, int nbytes);
    void unloadReadSectors();
    void clear();

    int getSize() const
    {
        return (m_numUnloadedSectors - 1 + m_sectors.getSize()) * m_sectorSize + m_lastSectorSize;
    }

    int getAvailable() const
    {
        return getSize() - m_readOffset;
    }

    int getReadOffset() const
    {
        return m_readOffset;
    }

private:
    // src: reasoned from the track size and read position
    int m_sectorSize;
    int m_lastSectorSize;
    int m_readOffset;
    int m_numUnloadedSectors;
    hkArray<unsigned char*> m_sectors;
};

// src: RTTI and stream reader virtual methods
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

// src: PC_PDB_2019 0x1418e30a0
class hkMemoryTrackStreamReader : public hkStreamReader
{
public:
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

private:
    enum MemoryType : int;
    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e30a0
int hkMemoryTrackStreamReader::read(void* buf, int nbytes)
{
    if (isOk()) {
        const int bytesRead = hkMath::min2(nbytes, m_track->getAvailable());
        if (nbytes > m_track->getAvailable()) {
            m_overflowOffset = m_track->getReadOffset() + nbytes;
            return 0;
        }

        const_cast<hkMemoryTrack*>(m_track)->read(buf, bytesRead);
        if (m_unloadSectorsAfterRead) {
            const_cast<hkMemoryTrack*>(m_track)->unloadReadSectors();
            if (m_track->getReadOffset() == m_track->getSize()) {
                const_cast<hkMemoryTrack*>(m_track)->clear();
                m_overflowOffset = -1;
            }
        }

        return bytesRead;
    }

    return 0;
}
}   // namespace f4m_1418e30a0

// @f4 0x1418e3180
// hkMemoryTrackStreamReader::skip   hkarraystreamwriter.cpp:233
namespace f4m_1418e3190 {
struct Obj_1418e3190
{
    int hkMemoryTrackStreamReader_skip();
};

int Obj_1418e3190::hkMemoryTrackStreamReader_skip()
{
    return 0;
}
}   // namespace f4m_1418e3190

// @f4 0x1418e3190
// hkArrayStreamWriter::clear   hkarraystreamwriter.cpp:152
namespace f4m_1418e31a0 {
struct HashSlot;
struct HashTable;

struct ByteBuffer_1418e31a0
{
    uint8_t* data;        
    uint32_t length;      
    uint32_t capacity;    
};

struct Slot_1418e31a0
{
    uint32_t value;       
};

struct Owner_1418e31a0
{
    uint32_t unk00;       
    uint32_t unk04;       
    uint32_t unk08;       
    uint32_t unk0c;       
    ByteBuffer_1418e31a0* buffer;  
    void* key;            
    uint32_t unk20;       
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkArrayStreamWriter_clear(Owner_1418e31a0* owner)
{
    owner->buffer->length = 0;
    owner->unk20 = 0;

    int wanted = owner->buffer->length + 1;
    int count = owner->buffer->capacity & 0x3fffffff;
    if (count < wanted)
    {
        int doubled = count * 2;
        if (wanted < doubled)
            wanted = doubled;
        Slot_1418e31a0 slot;
        hkArrayUtil_reserve((HashSlot*)&slot, owner->key, (HashTable*)owner->buffer, wanted, 1);
    }

    owner->buffer->data[(int64_t)(int32_t)owner->buffer->length] = 0;
}
}   // namespace f4m_1418e31a0

// @f4 0x1418e3200
// hkArrayStreamWriter::write   hkarraystreamwriter.cpp:159
namespace f4m_1418e3210 {
struct hkMemoryAllocator;

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkResult_8e3210
{
    int m_value;
};

extern "C" hkResult_8e3210 hkArrayUtil_reserve(hkResult_8e3210* result, hkMemoryAllocator* allocator, void** data, int capacity,
                                  int elementSize);
extern "C" void hkString_memCpy(void* dst, const void* src, int size);

class hkArrayStreamWriter
{
public:
    virtual int write(void const* mem, int size);

    uint8_t pad8[0x8];
    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    int m_ownerShip;
};

// src: PC_PDB_2019 0x1418e3210
int hkArrayStreamWriter::write(void const* mem, int size)
{
    hkArrayBaseChar* arr = m_arr;
    int oldSize = arr->m_size;
    int available = oldSize - m_offset;
    int newSize;

    if (size > available)
    {
        newSize = oldSize - available + size;
        int capacity = arr->m_capacityAndFlags & 0x3fffffff;
        int required = newSize + 1;
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkResult_8e3210 result;
            hkArrayUtil_reserve(&result, m_allocator, (void**)&arr->m_data, required, 1);
        }
        m_arr->m_size = newSize;
        m_arr->m_data[newSize] = 0;
    }
    else
    {
        newSize = oldSize;
        if ((arr->m_capacityAndFlags & 0x3fffffff) > newSize)
            arr->m_data[newSize] = 0;
    }

    hkString_memCpy(&m_arr->m_data[m_offset], mem, size);
    m_offset += size;
    return size;
}
}   // namespace f4m_1418e3210

// @f4 0x1418e32d0
// hkArrayStreamWriter::seek   hkarraystreamwriter.cpp:239
namespace f4m_1418e32e0 {
class hkMemoryAllocator;

// src: Havok (hkResultEnum)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
inline void constructWithCopy(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>, reduced to what seek uses)
template <class T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        reserve(alloc, n);
        constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    void setSizeUnchecked(int n) { m_size = n; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: Havok (hkStreamWriter)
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

    int m_memSizeAndFlags;      // 08
};

// src: PC_PDB_2019 0x1418e32e0
class hkArrayStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int offset, SeekWhence whence);

    hkArrayBase<char>* m_arr;           // 10
    hkMemoryAllocator* m_allocator;     // 18
    int m_offset;                       // 20
    int m_ownerShip;                    // 24
};

// src: PC_PDB_2019 0x1418e32e0
hkResult hkArrayStreamWriter::seek(int offset, SeekWhence whence)
{
    int absOffset = m_offset;
    switch (whence)
    {
        case STREAM_SET:
            absOffset = offset;
            break;
        case STREAM_CUR:
            absOffset = m_offset + offset;
            break;
        case STREAM_END:
            absOffset = m_arr->getSize() - offset;
            break;
        default:
            break;
    }

    if (absOffset >= 0)
    {
        if (absOffset > m_arr->getSize())
        {
            m_arr->_setSize(*m_allocator, absOffset + 1, 0);
            m_arr->setSizeUnchecked(absOffset);
        }
        m_offset = absOffset;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1418e32e0

// @f4 0x1418e3770
// hkMemoryTrackStreamReader::isOk   hkarraystreamwriter.h:163
namespace f4m_1418e3780 {
// Private layouts, since the shared headers do not define these types yet.
struct hkBool {
    char m_bool;

    hkBool(bool value) : m_bool(value) {}
    hkBool(const hkBool& other) : m_bool(other.m_bool) {}
};

struct hkMemoryTrack {
    int m_scale;
    int m_bias;
    int m_reserved08;
    int m_count;
    int m_reserved10;
    int m_reserved14;
    int m_extent;
};

struct hkStreamReader {
    virtual ~hkStreamReader() {}
    void* m_reserved08;
};

class hkMemoryTrackStreamReader : public hkStreamReader {
public:
    enum MemoryType : int {
        MEMORY_TYPE_NONE = 0
    };

    virtual hkBool isOk() const;

    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e3780
hkBool hkMemoryTrackStreamReader::isOk() const {
    const hkMemoryTrack* track = m_track;
    int end = (track->m_count - 1 + track->m_extent) * track->m_scale + track->m_bias;
    return hkBool(end > m_overflowOffset);
}
}   // namespace f4m_1418e3780

// @f4 0x142ae3000
// `dynamic initializer for 'hkArrayStreamWriterClass''   hkarraystreamwriter.cpp:15
namespace f4m_142ae3010 {
extern unsigned char hkArrayStreamWriterClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkArrayStreamWriterClass()
{
    hkClass_ctor(hkArrayStreamWriterClass_f, "hkArrayStreamWriter", 0, 40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae3010
