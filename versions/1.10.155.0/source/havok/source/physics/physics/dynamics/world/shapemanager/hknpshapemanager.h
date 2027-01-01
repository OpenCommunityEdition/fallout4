#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"

class hknpBody;
class hknpShape;
class hknpShapeManager;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyId;

class hknpShapeManager {
public:
    struct MutableShapeInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MutableShapeInfo(hknpShapeManager *);
        ~MutableShapeInfo();
        void init(const hknpShape *);
        void deinit();
        void onShapeMutated(unsigned char);
        void onShapeDestroyed();
        hknpShapeManager * m_shapeManager;  // 0x0
        const hknpShape * m_shape;  // 0x8
        hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;  // 0x10
        hkFlags<hknpShapeSignals::MutationFlagsEnum, unsigned char> m_mutations;  // 0x20
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpShapeManager();
    ~hknpShapeManager();
    void registerBodyWithMutableShape(hknpBody &);
    void deregisterBodyWithMutableShape(hknpBody &);
    hkBool isAnyShapeMutated() const;
    void processMutatedShapes(hknpWorld *);
protected:
    hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator> m_mutableShapeInfos;  // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *, hkContainerHeapAllocator> m_freeMutableShapeInfos;  // 0x10
    hkBool m_isAnyShapeMutated;  // 0x20
};
