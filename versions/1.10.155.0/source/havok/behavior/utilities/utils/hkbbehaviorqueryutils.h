#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/utils/hkbutils.h"

class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbClipGenerator;
struct hkContainerHeapAllocator;
struct hkbAssetBundleStringData;
struct hkbFootIkTransforms;
struct hkbHandIkTransforms;
template <class T, class U> class hkArray;

class hkbBehaviorQueryUtils {
public:
    enum CoordinateSpace {
        LOCAL,
        MODEL,
        WORLD,
    };
    static int getLoadedAnimations(const hkbAnimationBindingSet *, hkArray<const hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator> &);
    static int getLoadedBundles(const hkbAnimationBindingSet *, hkArray<const hkbAssetBundle *, hkContainerHeapAllocator> &);
    static int getReferencedAssetsToLoad(const hkbBehaviorGraph *, hkArray<const char *, hkContainerHeapAllocator> &);
    static int getReferencedAnimations(const hkbBehaviorGraph *, hkArray<const char *, hkContainerHeapAllocator> &);
    static int getReferencedBundles(const hkbBehaviorGraph *, hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> &);
    static bool isNodeActive(const hkbBehaviorGraph *, const char *);
    static bool isStateActive(const hkbBehaviorGraph *, const char *, bool);
    static bool isClipInRange(const hkbBehaviorGraph *, const hkbClipGenerator *, int, int, bool);
    static int getHandIkTransforms(const hkbCharacter *, hkArray<hkbHandIkTransforms, hkContainerHeapAllocator> &, hkbBehaviorQueryUtils::CoordinateSpace);
    static int getFootIkTransforms(const hkbCharacter *, hkArray<hkbFootIkTransforms, hkContainerHeapAllocator> &, hkbBehaviorQueryUtils::CoordinateSpace);
    static void getActiveEventsAndVariables(const hkbBehaviorGraph *, hkArray<short, hkContainerHeapAllocator> &, hkArray<short, hkContainerHeapAllocator> &, bool);
    static int getNodesByName(const hkbBehaviorGraph *, const char *, hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator> &, hkbNodeType, int);
};

struct hkbHandIkTransforms {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkQsTransformf m_shoulderTransform;  // 0x0
    hkQsTransformf m_shoulderSiblingTransform;  // 0x30
    hkQsTransformf m_elbowTransform;  // 0x60
    hkQsTransformf m_elbowSiblingTransform;  // 0x90
    hkQsTransformf m_wristTransform;  // 0xc0
};

struct hkbFootIkTransforms {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkQsTransformf m_hipTransform;  // 0x0
    hkQsTransformf m_kneeTransform;  // 0x30
    hkQsTransformf m_ankleTransform;  // 0x60
};
