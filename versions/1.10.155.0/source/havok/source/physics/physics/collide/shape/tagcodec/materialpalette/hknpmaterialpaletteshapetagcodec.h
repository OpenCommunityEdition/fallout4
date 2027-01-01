#pragma once
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"

class hknpBody;
class hknpCompositeShape;
class hknpMaterialLibrary;
class hknpMaterialPalette;
class hknpMaterialPaletteEntryIdDiscriminant;
class hknpShape;
struct hkContainerHeapAllocator;
struct hknpMaterialId;
struct hknpQueryFilterData;
template <class T, int U, class V> struct hkHandle;
template <class T> struct hkMapOperations;

class hknpMaterialPaletteShapeTagCodec : public hknpShapeTagCodec {
public:
    struct PaletteInfo {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned int m_firstMaterialIndex;  // 0x0
        unsigned short m_numEntries;  // 0x4
    };
    typedef hkMap<const hknpMaterialPalette *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<const hknpMaterialPalette *>, hkContainerHeapAllocator> PaletteMap;
    typedef hkPointerMap<const hknpCompositeShape *, const hknpMaterialPalette *, hkContainerHeapAllocator> ShapeMap;
    static unsigned short encode(hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant>);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMaterialPaletteShapeTagCodec(hknpMaterialLibrary *);
    virtual ~hknpMaterialPaletteShapeTagCodec();
    void registerShape(hknpCompositeShape *, const hknpMaterialPalette *);
    void unregisterShape(hknpCompositeShape *);
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    void getPaletteMaterials(const hknpMaterialPalette *, const hknpMaterialId **, int *) const;
    hkArray<hknpMaterialId, hkContainerHeapAllocator> & getPaletteMaterialsStorage();
    void onMaterialRemovedSignal(hknpMaterialId);
protected:
    hkArray<hknpMaterialId, hkContainerHeapAllocator> m_paletteMaterials;  // 0x20
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;  // 0x30
    hkMap<const hknpMaterialPalette *, hknpMaterialPaletteShapeTagCodec::PaletteInfo, hkMapOperations<const hknpMaterialPalette *>, hkContainerHeapAllocator> m_paletteMap;  // 0x38
    hkPointerMap<const hknpCompositeShape *, const hknpMaterialPalette *, hkContainerHeapAllocator> m_shapeMap;  // 0x48
};
