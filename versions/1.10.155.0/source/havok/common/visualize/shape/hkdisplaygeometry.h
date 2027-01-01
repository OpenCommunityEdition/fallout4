#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/visualize/shape/hkdisplaygeometrytypes.h"

class hkMemoryAllocator;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class Allocator> class hkArray;
template <class T> class hkArrayBase;

class hkDisplayGeometry : public hkReferencedObject {
public:
    virtual void buildGeometry() = 0;
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &, hkMemoryAllocator &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayGeometry);
    hkDisplayGeometry(hkDisplayGeometryType);
    virtual ~hkDisplayGeometry();
    hkGeometry *getGeometry();
    const hkGeometry *getGeometry() const;
    const hkTransformf &getTransform() const;
    void setTransform(const hkTransformf &);
    void setTranslation(const hkVector4f &);
    hkDisplayGeometryType getType() const;
    void releaseGeometry();
    void getWireframeGeometry(hkArray<hkVector4f, hkContainerHeapAllocator> &);
protected:
    hkGeometry *m_geometry;
    hkTransformf m_transform;
    hkDisplayGeometryType m_type;
};
