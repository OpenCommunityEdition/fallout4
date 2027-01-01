#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
class hkClass;
class hkMemoryAllocator;
class hkMemoryTrack;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkMemoryTrack {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMemoryTrack);
    hkMemoryTrack(int);
    ~hkMemoryTrack();
    void clear();
    void write(const void *, int);
    void unloadReadSectors();
    void appendByMove(hkMemoryTrack *);
    int getSize() const { return (m_numSectorsUnloaded - 1 + m_sectors.getSize()) * m_numBytesPerSector + m_numBytesLastSector; }
    int getAvailable() const {
        return (m_numSectorsUnloaded - 1 + m_sectors.getSize()) * m_numBytesPerSector - m_numBytesRead + m_numBytesLastSector;
    }
    int getNumBytesRead() const { return m_numBytesRead; }
    bool hasReadAllData() const {
        return m_numBytesRead == (m_numSectorsUnloaded - 1 + m_sectors.getSize()) * m_numBytesPerSector + m_numBytesLastSector;
    }
    void read(void *, int);
    int m_numBytesPerSector;
    int m_numBytesLastSector;
    int m_numBytesRead;
    int m_numSectorsUnloaded;
    hkArray<unsigned char *, hkContainerHeapAllocator> m_sectors;
};

class hkMemoryTrackStreamWriter : public hkStreamWriter {
public:
    enum TrackOwnership {
        TRACK_TAKE,
        TRACK_BORROW,
    };
    virtual void clear();
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryTrackStreamWriter);
    hkMemoryTrackStreamWriter(hkMemoryTrack *track, TrackOwnership ownership) : m_track(track), m_ownerShip(ownership) {}
    virtual ~hkMemoryTrackStreamWriter() {
        if (m_ownerShip == TRACK_TAKE) {
            delete m_track;
        }
    }

    virtual int write(const void *, int);
    virtual hkBool isOk() const { return hkBool(true); }
    virtual hkBool seekTellSupported() const { return hkBool(false); }
    virtual hkResult seek(int, hkStreamWriter::SeekWhence) { return hkResult(HK_FAILURE); }
    virtual int tell() const {
        return (m_track->m_numSectorsUnloaded - 1 + m_track->m_sectors.getSize()) * m_track->m_numBytesPerSector + m_track->m_numBytesLastSector;
    }
protected:
    hkMemoryTrack *m_track;
    TrackOwnership m_ownerShip;
};

class hkMemoryTrackStreamReader : public hkStreamReader {
public:
    enum MemoryType {
        MEMORY_COPY,
        MEMORY_TAKE,
        MEMORY_INPLACE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryTrackStreamReader);
    hkMemoryTrackStreamReader(const hkMemoryTrack *, MemoryType, bool);
    virtual ~hkMemoryTrackStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const {
        return hkBool((m_track->m_numSectorsUnloaded - 1 + m_track->m_sectors.getSize()) * m_track->m_numBytesPerSector + m_track->m_numBytesLastSector > m_overflowOffset);
    }
protected:
    const hkMemoryTrack *m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

extern const hkClass hkArrayStreamWriterClass;

class hkArrayStreamWriter : public hkStreamWriter {
public:
    enum ArrayOwnership {
        ARRAY_TAKE,
        ARRAY_BORROW,
    };
    virtual void clear();
    HK_DECLARE_CLASS_ALLOCATOR(hkArrayStreamWriter);
    void nullTerminate() {
        m_arr->_reserve(m_allocator, m_arr->getSize() + 1);
        *m_arr->end() = 0;
    }

    void *getData();
    int getDataSize();
    hkArrayStreamWriter(hkArrayBase<char> *arr, hkMemoryAllocator &allocator, ArrayOwnership ownership) : m_arr(arr), m_allocator(allocator), m_offset(arr->getSize()), m_ownerShip(ownership) {
        nullTerminate();
    }

    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator> *arr, ArrayOwnership ownership) : m_arr(arr), m_allocator(hkContainerHeapAllocator().get(arr)), m_offset(arr->getSize()), m_ownerShip(ownership) {
        nullTerminate();
    }

    virtual ~hkArrayStreamWriter() {
        if (m_ownerShip == ARRAY_TAKE) {
            delete m_arr;
        }
    }

    virtual int write(const void *, int);
    virtual hkBool isOk() const { return hkBool(true); }
    virtual hkBool seekTellSupported() const { return hkBool(true); }
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const { return m_offset; }
    virtual const hkClass *getClassType() const { return &hkArrayStreamWriterClass; }
protected:
    hkArrayBase<char> *m_arr;
    hkMemoryAllocator &m_allocator;
    int m_offset;
    ArrayOwnership m_ownerShip;
};
