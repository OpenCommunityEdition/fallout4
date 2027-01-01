#pragma once

class hclClothInstance;
class hclClothState;
class hclCollidable;
class hclSimClothInstance;
class hkBitField;
class hkBool;
class hkQsTransformf;
class hkTransformf;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;

class hclCharacterUtils {
public:
    static void constructInstanceToDataCollidableMap(const hclClothInstance *, hkPointerMap<const hclCollidable *, const hclCollidable *, hkContainerHeapAllocator> &);
    static void repositionPerInstanceCollidables(hclClothInstance *, hclSimClothInstance *);
    static void repositionPerInstanceCollidables(hclClothInstance *);
    static void transferMotion(hclSimClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
    static void transferMotion(hclClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
    static void transferMotionPrevBufferOnly(hclSimClothInstance *, hkQsTransformf &, hkQsTransformf &, float, float);
    static void resetPreviousTransferMotionTransform(hclClothInstance *, hclSimClothInstance *);
    static void resetPreviousTransferMotionTransform(hclSimClothInstance *, hkTransformf &);
    static void teleport(hclSimClothInstance *, const hkQsTransformf &, const hkQsTransformf &, hkBool);
    static void teleport(hclClothInstance *, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, hkBool);
    static hkBool getTransformSetTransformUsage(const hclClothState *, unsigned int, hkBitField &, hkBitField &, hkBitField &);
    static hkBool getTransformSetTransformUsage(hclClothInstance *, unsigned int, hkBitField &, hkBitField &, hkBitField &);
private:
    static void _calculateWorldDelta(const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &);
    static void _calculateWorldDelta(hkQsTransformf &, hkQsTransformf &, float, float, hkQsTransformf &);
    static void _transferMotion(hclSimClothInstance *, hkQsTransformf &);
    static void _teleport(hclSimClothInstance *, hkQsTransformf &, hkBool);
};
