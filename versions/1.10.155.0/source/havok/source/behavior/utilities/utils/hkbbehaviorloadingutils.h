#pragma once

class hkBool;
class hkStringPtr;
class hkaAnimationBinding;
class hkaSkeleton;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetLoader;
class hkbAssetSaver;
class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbCharacterStringData;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkArray;
template <class T, class U> class hkStringMap;
template <class T> class hkArrayBase;

class hkbBehaviorLoadingUtils {
public:
    static hkbBehaviorGraph * loadBehavior(const char *, const char *, hkbAssetLoader &, hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &);
    static void saveBehavior(hkbBehaviorGraph *, const char *, const char *, hkbAssetSaver &, hkStringMap<hkbBehaviorGraph *, hkContainerHeapAllocator> &);
    static void loadClips(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, hkbBehaviorGraph *, const hkaSkeleton &, const char *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<const char *> *, hkPointerMap<void *, int, hkContainerHeapAllocator> *);
    static hkBool loadAnimations(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, const hkaSkeleton &, const char *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkArrayBase<const char *> *, hkPointerMap<void *, int, hkContainerHeapAllocator> *, hkArray<hkBool, hkContainerHeapAllocator> *);
    static hkBool unloadAnimations(const hkbCharacterStringData *, hkbAnimationBindingSet *, hkbAssetLoader &, const char *, const hkArrayBase<const char *> *, hkPointerMap<void *, int, hkContainerHeapAllocator> *, hkArray<hkBool, hkContainerHeapAllocator> *);
    static void loadRetargetingSkeletonMappers(hkbCharacterSetup *, hkbAssetLoader &, const char *, hkArray<hkStringPtr, hkContainerHeapAllocator> &);
private:
    static bool assignAnimationBinding(hkbAnimationBindingWithTriggers *, hkaAnimationBinding *, const hkStringMap<int, hkContainerHeapAllocator> *, const hkaSkeleton &);
};
