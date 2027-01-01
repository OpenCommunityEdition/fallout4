#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
class hkClass;
class hkMemoryAllocator;
class hkMemoryTrack;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;
template <class T> class hkArrayBase;

class hkMemoryTrack {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryTrack(int);
    ~hkMemoryTrack();
    void clear();
    void write(const void *, int);
    void unloadReadSectors();
    void appendByMove(hkMemoryTrack *);
    int getSize() const;
    int getAvailable() const;
    int getNumBytesRead() const;
    bool hasReadAllData() const;
    void read(void *, int);
    int m_numBytesPerSector;  // 0x0
    int m_numBytesLastSector;  // 0x4
    int m_numBytesRead;  // 0x8
    int m_numSectorsUnloaded;  // 0xc
    hkArray<unsigned char *, hkContainerHeapAllocator> m_sectors;  // 0x10
};

class hkMemoryTrackStreamWriter : public hkStreamWriter {
public:
    enum TrackOwnership {
        TRACK_TAKE,
        TRACK_BORROW,
    };
    virtual void clear();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryTrackStreamWriter(hkMemoryTrack *, hkMemoryTrackStreamWriter::TrackOwnership);
    virtual ~hkMemoryTrackStreamWriter();
    virtual int write(const void *, int);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
protected:
    hkMemoryTrack * m_track;  // 0x10
    hkMemoryTrackStreamWriter::TrackOwnership m_ownerShip;  // 0x18
};

class hkMemoryTrackStreamReader : public hkStreamReader {
public:
    enum MemoryType {
        MEMORY_COPY,
        MEMORY_TAKE,
        MEMORY_INPLACE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryTrackStreamReader(const hkMemoryTrack *, hkMemoryTrackStreamReader::MemoryType, bool);
    virtual ~hkMemoryTrackStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const;
protected:
    const hkMemoryTrack * m_track;  // 0x10
    int m_overflowOffset;  // 0x18
    hkMemoryTrackStreamReader::MemoryType m_memType;  // 0x1c
    bool m_unloadSectorsAfterRead;  // 0x20
};

class hkArrayStreamWriter : public hkStreamWriter {
public:
    enum ArrayOwnership {
        ARRAY_TAKE,
        ARRAY_BORROW,
    };
    virtual void clear();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void nullTerminate();
    void * getData();
    int getDataSize();
    hkArrayStreamWriter(hkArrayBase<char> *, hkMemoryAllocator &, hkArrayStreamWriter::ArrayOwnership);
    hkArrayStreamWriter(hkArray<char, hkContainerHeapAllocator> *, hkArrayStreamWriter::ArrayOwnership);
    virtual ~hkArrayStreamWriter();
    virtual int write(const void *, int);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
    virtual const hkClass * getClassType() const;
protected:
    hkArrayBase<char> * m_arr;  // 0x10
    hkMemoryAllocator & m_allocator;  // 0x18
    int m_offset;  // 0x20
    hkArrayStreamWriter::ArrayOwnership m_ownerShip;  // 0x24
};
