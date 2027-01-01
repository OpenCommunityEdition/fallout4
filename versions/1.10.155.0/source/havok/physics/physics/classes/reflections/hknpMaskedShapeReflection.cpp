#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkcustomattributes.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"

extern const hkClass hknpMaskedShapeClass;
extern const hkClass hknpMaskedShapeMaskWrapperClass;
extern const hkClass hknpDecoratorShapeClass;
extern hkPostFinishAttribute hknpMaskedShape_hkPostFinish;
extern const hkClass hkPostFinishAttributeClass;
extern const hkClass hknpShapeKeyMaskClass;
extern const hkTypeInfo hknpMaskedShapeMaskWrapperTypeInfo;
extern const hkTypeInfo hknpMaskedShapeTypeInfo;

static const hkInternalClassMember hknpMaskedShape_MaskWrapperClass_Members[] = {
    {"maskedShape", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hknpMaskedShape::MaskWrapper, m_maskedShape), 0},
};

const hkClass hknpMaskedShapeMaskWrapperClass(
    "hknpMaskedShapeMaskWrapper",
    &hknpShapeKeyMaskClass,
    sizeof(hknpMaskedShape::MaskWrapper),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMaskedShape_MaskWrapperClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpMaskedShape::MaskWrapper::staticClass() {
    return hknpMaskedShapeMaskWrapperClass;
}

static void finishLoadedObjecthknpMaskedShapeMaskWrapper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaskedShape::MaskWrapper(f);
}

static void cleanupLoadedObjecthknpMaskedShapeMaskWrapper(void *p) {
    static_cast<hknpMaskedShape::MaskWrapper *>(p)->~MaskWrapper();
}

static const void *getVtablehknpMaskedShapeMaskWrapper() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMaskedShape::MaskWrapper)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMaskedShape::MaskWrapper(f);
    return u.pointer;
}

const hkTypeInfo hknpMaskedShapeMaskWrapperTypeInfo(
    "hknpMaskedShapeMaskWrapper",
    "!hknpMaskedShape::MaskWrapper",
    finishLoadedObjecthknpMaskedShapeMaskWrapper,
    cleanupLoadedObjecthknpMaskedShapeMaskWrapper,
    getVtablehknpMaskedShapeMaskWrapper(),
    sizeof(hknpMaskedShape::MaskWrapper));

const hkInternalCustomAttributes::Attribute hknpMaskedShape_AttributesList[] = {
    { "hk.PostFinish", &hknpMaskedShape_hkPostFinish, &hkPostFinishAttributeClass },
};

const hkInternalCustomAttributes hknpMaskedShape_Attributes = { hknpMaskedShape_AttributesList, 1 };

const hkClass hknpMaskedShapeClass("hknpMaskedShape", &hknpDecoratorShapeClass, sizeof(hknpMaskedShape), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(hknpMaskedShape::Members), 4, 0,
    reinterpret_cast<const hkCustomAttributes *>(&hknpMaskedShape_Attributes), 0, 0);

const hkClass &hknpMaskedShape::staticClass() {
    return hknpMaskedShapeClass;
}

static void finishLoadedObjecthknpMaskedShape(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaskedShape(f);
}

static void cleanupLoadedObjecthknpMaskedShape(void *p) {
    static_cast<hknpMaskedShape *>(p)->~hknpMaskedShape();
}

static const void *getVtablehknpMaskedShape() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpMaskedShape)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpMaskedShape(f);
    return u.pointer;
}

const hkTypeInfo hknpMaskedShapeTypeInfo(
    "hknpMaskedShape",
    "!hknpMaskedShape",
    finishLoadedObjecthknpMaskedShape,
    cleanupLoadedObjecthknpMaskedShape,
    getVtablehknpMaskedShape(),
    sizeof(hknpMaskedShape));
