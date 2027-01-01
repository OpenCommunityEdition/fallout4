#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/base/types/geometry/hkgeometry.h"

class hkAabb;
class hkDisplayGeometry;
class hkStreamReader;
class hkTransformf;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkDisplaySerializeIStream : public hkIArchive {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplaySerializeIStream);
    hkDisplaySerializeIStream(hkStreamReader *);
    void readQuadVector4(hkVector4f &);
    void readTransform(hkTransformf &);
    void readTriangle(hkGeometry::Triangle &);
    void readGeometry(hkGeometry &);
    void readVectorArray(hkArray<hkVector4f, hkContainerHeapAllocator> &);
    void readDisplayGeometry(hkDisplayGeometry *&);
    void readHash(unsigned __int64 &);
    void readAabb(hkAabb &);
};
