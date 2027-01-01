#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/oarchive/hkoarchive.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

class hkAabb;
class hkDisplayGeometry;
class hkStreamWriter;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDisplaySerializeOStream : public hkOArchive {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplaySerializeOStream);
    hkDisplaySerializeOStream(hkArray<char, hkContainerHeapAllocator> &);
    hkDisplaySerializeOStream(hkStreamWriter *);
    void writeQuadVector4(const hkVector4f &);
    void writeTransform(const hkTransformf &);
    void writeTriangle(const hkGeometry::Triangle &);
    void writeGeometry(const hkGeometry &);
    void writeVectorArray(const hkArrayBase<hkVector4f> &);
    void writeDisplayGeometry(hkDisplayGeometry *);
    void writeHash(const unsigned __int64 &);
    void writeAabb(const hkAabb &);
    static unsigned int computeBytesRequired(hkDisplayGeometry *);
    static unsigned int computeBytesRequired(const hkArrayBase<hkVector4f> &);
    static unsigned int computeBytesRequired(const hkGeometry &);
};
