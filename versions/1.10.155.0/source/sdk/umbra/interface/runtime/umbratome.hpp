#pragma once

namespace Umbra { class Allocator; class InputStream; class OutputStream; class Tome; class TomeCollection; class Vector3; }

namespace Umbra {

class Tome {
public:
    enum Statistic {
        STAT_TOTAL_DATA_SIZE,
        STAT_PORTAL_DATA_SIZE,
        STAT_VIEWTREE_SIZE,
        STAT_ACCURATE_LOCATION_SIZE,
        STAT_PORTAL_GEOMETRY_SIZE,
        STAT_OBJECT_DATA_SIZE,
        STAT_TILE_COMMON_DATA_SIZE,
        STAT_CLUSTER_GRAPH_DATA_SIZE,
        STAT_MATCHING_DATA_SIZE,
    };
    enum Capability {
        CAPABILITY_TOMECOLLECTION_INPUT = 1,
        CAPABILITY_CONNECTIVITY_QUERIES,
        CAPABILITY_OBJECT_OPTIMIZATIONS = 4,
    };
    enum Status {
        STATUS_OK,
        STATUS_UNINITIALIZED,
        STATUS_CORRUPT,
        STATUS_OLDER_VERSION,
        STATUS_NEWER_VERSION,
        STATUS_BAD_ENDIAN,
        STATUS_BAD_ALIGN,
        STATUS_OUT_OF_MEMORY,
    };
    int getStatistic(Umbra::Tome::Statistic) const;
    Umbra::Tome::Status getStatus() const;
    int getVersion() const;
    unsigned int getSize() const;
    Umbra::Tome::Status checkCorruption() const;
    void getObjectBounds(int, Umbra::Vector3 &, Umbra::Vector3 &) const;
    int getObjectCount() const;
    int getClusterCount() const;
    int getClusterPortalCount() const;
    int getGateCount() const;
    int getCellCount() const;
    int getTileCount() const;
    void getBounds(Umbra::Vector3 &, Umbra::Vector3 &) const;
    int getObjectUserIDs(int, unsigned int *, int) const;
    unsigned int getObjectUserID(int) const;
    bool setObjectUserIDs(int, const unsigned int *, int);
    bool setObjectUserID(int, unsigned int);
    unsigned int getGateUserID(int) const;
    int findObjectIndex(unsigned int) const;
    int findGateIndex(unsigned int) const;
    unsigned __int64 getGateStateSize() const;
    void getClusterBounds(int, Umbra::Vector3 &, Umbra::Vector3 &) const;
    static Umbra::Tome::Status init(const Umbra::Tome **, const unsigned char *, unsigned __int64);
    static void swapEndianness(Umbra::Tome *, unsigned __int64);
    static const Umbra::Tome * updateVersion(const Umbra::Tome *, Umbra::Allocator *);
    bool testCapability(unsigned int) const;
};

class TomeCollection {
public:
    enum ErrorCode {
        SUCCESS,
        ERROR_OUT_OF_MEMORY,
        ERROR_INVALID_PARAM,
        ERROR_NO_MATCHING_DATA,
        ERROR_CORRUPT_TOME,
        ERROR_OVERLAPPING_TOMES,
        ERROR_IO,
        ERROR_OLDER_VERSION,
        ERROR_NEWER_VERSION,
        ERROR_CORRUPTED,
        ERROR_UNBUILT,
        ERROR_BAD_ENDIAN,
        ERROR_INVALID_INPUT_TOMES,
    };
private:
    TomeCollection(const Umbra::TomeCollection &);
public:
    TomeCollection(Umbra::Allocator *);
    ~TomeCollection();
    void init(void *, unsigned __int64);
    void init(Umbra::Allocator *);
    Umbra::TomeCollection::ErrorCode build(const Umbra::Tome **, int, const Umbra::Vector3 &, const Umbra::Vector3 &, Umbra::Allocator *, const Umbra::TomeCollection *);
    Umbra::TomeCollection::ErrorCode build(const Umbra::Tome **, int, Umbra::Allocator *, const Umbra::TomeCollection *);
    int getNumTomes() const;
    const Umbra::Tome * getTome(int) const;
    unsigned int getSize() const;
    int getClusterCount() const;
    int getClusterPortalCount() const;
    int getObjectCount() const;
    int getGateCount() const;
    int getObjectUserIDs(int, unsigned int *, int) const;
    unsigned int getObjectUserID(int) const;
    int findObjectIndex(unsigned int) const;
    unsigned int getGateUserID(int) const;
    int findGateIndex(unsigned int) const;
    unsigned __int64 getGateStateSize() const;
    void getObjectBounds(int, Umbra::Vector3 &, Umbra::Vector3 &) const;
    void getBounds(Umbra::Vector3 &, Umbra::Vector3 &) const;
    void findClusterIndex(int, int &, int &);
    void findPortalIndex(int, int &, int &);
    Umbra::TomeCollection::ErrorCode serialize(Umbra::OutputStream &) const;
    Umbra::TomeCollection::ErrorCode deserialize(Umbra::InputStream &, const Umbra::Tome **, int, Umbra::Allocator *);
private:
    Umbra::TomeCollection & operator=(const Umbra::TomeCollection &);
public:
    unsigned char m_mem[128];  // 0x0
};

}  // namespace Umbra
