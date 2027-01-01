#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"

class hknpBody;
class hknpShape;
class hknpShapeManager;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;

class hknpShapeManager {
public:
    struct MutableShapeInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MutableShapeInfo);
        MutableShapeInfo(hknpShapeManager *);
        ~MutableShapeInfo();
        void init(const hknpShape *);
        void deinit();
        void onShapeMutated(unsigned char);
        void onShapeDestroyed();
        hknpShapeManager *m_shapeManager;
        const hknpShape *m_shape;
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
        hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char> m_mutations;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeManager);
    hknpShapeManager();
    ~hknpShapeManager();
    void registerBodyWithMutableShape(hknpBody &);
    void deregisterBodyWithMutableShape(hknpBody &);
    hkBool isAnyShapeMutated() const;
    void processMutatedShapes(hknpWorld *);
protected:
    hkArray<MutableShapeInfo *, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo *, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};
