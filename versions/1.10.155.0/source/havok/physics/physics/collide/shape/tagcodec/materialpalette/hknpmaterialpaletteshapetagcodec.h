#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/physics/physics/dynamics/material/hknpmateriallibrary.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PaletteInfo);
        unsigned int m_firstMaterialIndex;
        unsigned short m_numEntries;
    };
    typedef hkMap<const hknpMaterialPalette *, PaletteInfo, hkMapOperations<const hknpMaterialPalette *>, hkContainerHeapAllocator> PaletteMap;
    typedef hkPointerMap<const hknpCompositeShape *, const hknpMaterialPalette *, hkContainerHeapAllocator> ShapeMap;
    static unsigned short encode(hkHandle<unsigned short, 65535, hknpMaterialPaletteEntryIdDiscriminant>);
    HK_DECLARE_CLASS_ALLOCATOR(hknpMaterialPaletteShapeTagCodec);
    hknpMaterialPaletteShapeTagCodec(hknpMaterialLibrary *);
    virtual ~hknpMaterialPaletteShapeTagCodec() {}
    void registerShape(hknpCompositeShape *, const hknpMaterialPalette *);
    void unregisterShape(hknpCompositeShape *);
    virtual void decode(unsigned short, hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *, const hknpShape *, unsigned int, const hknpShape *, hknpQueryFilterData *) const;
    void getPaletteMaterials(const hknpMaterialPalette *, const hknpMaterialId **, int *) const;
    hkArray<hknpMaterialId, hkContainerHeapAllocator> &getPaletteMaterialsStorage();
    void onMaterialRemovedSignal(hknpMaterialId);
protected:
    __declspec(align(16)) hkArray<hknpMaterialId, hkContainerHeapAllocator> m_paletteMaterials;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkMap<const hknpMaterialPalette *, PaletteInfo, hkMapOperations<const hknpMaterialPalette *>, hkContainerHeapAllocator> m_paletteMap;
    hkPointerMap<const hknpCompositeShape *, const hknpMaterialPalette *, hkContainerHeapAllocator> m_shapeMap;
};
