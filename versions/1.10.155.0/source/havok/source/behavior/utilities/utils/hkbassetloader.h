#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkRefVariant;
class hkStreamReader;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbAssetBundleStringData;

struct hkbAssetBundleStringData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAssetBundleStringData);
    static const hkClass & staticClass();
    hkbAssetBundleStringData(hkFinishLoadedObjectFlag flag) : m_bundleName(flag), m_assetNames(flag) {}
    hkbAssetBundleStringData(const hkbAssetBundleStringData &);
    hkbAssetBundleStringData() {}
    static const hkInternalClassMember Members[0];
    hkStringPtr m_bundleName;  // 0x0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_assetNames;  // 0x8
};

class hkbAssetBundle : public hkReferencedObject {
public:
    enum BundleType {
        ANIMATION_BUNDLE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbAssetBundle);
    static const hkClass & staticClass();
    hkbAssetBundle(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_assets(flag), m_name(flag) {}
    hkbAssetBundle();
    virtual ~hkbAssetBundle();
    static const hkInternalClassMember Members[0];
    hkArray<hkRefVariant, hkContainerHeapAllocator> m_assets;  // 0x10
    hkStringPtr m_name;  // 0x20
    hkEnum<hkbAssetBundle::BundleType, signed char> m_type;  // 0x28
};

class hkbAssetLoader : public hkReferencedObject {
public:
    virtual void * loadAsset(const char *, const char *, const hkClass &) = 0;
    virtual void unloadAsset(const char *, const char *) = 0;
    virtual void * loadAssetFromStream(const char *, const char *, hkStreamReader *, const hkClass &) = 0;
    virtual void * loadUniqueAsset(const char *, const char *, const hkClass &);
    virtual void unloadUniqueAsset(const char *, const char *, void *);
    HK_DECLARE_CLASS_ALLOCATOR(hkbAssetLoader);
};

class hkbAssetSaver : public hkReferencedObject {
public:
    virtual void saveAsset(void *, const char *, const char *, const hkClass &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkbAssetSaver);
};
