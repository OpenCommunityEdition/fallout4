#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxVertexAnimation;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexAnimation : public hkReferencedObject {
public:
    struct UsageMap {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(UsageMap);
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        hkEnum<hkxVertexDescription::DataUsage, unsigned short> m_use;
        unsigned char m_useIndexOrig;
        unsigned char m_useIndexLocal;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexAnimation);
    static const hkClass &staticClass();
    hkxVertexAnimation(hkFinishLoadedObjectFlag f) : hkReferencedObject(f), m_vertData(f), m_vertexIndexMap(f), m_componentMap(f) {}
    hkxVertexAnimation();
    static const hkInternalClassMember Members[];
    float m_time;
    hkxVertexBuffer m_vertData;
    hkArray<int, hkContainerHeapAllocator> m_vertexIndexMap;
    hkArray<UsageMap, hkContainerHeapAllocator> m_componentMap;
};

class hkxVertexAnimationStateCache : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkxVertexAnimationStateCache);
    hkxVertexAnimationStateCache(const hkxVertexBuffer *);
    hkxVertexAnimationStateCache(hkxVertexBuffer *, bool);
    virtual ~hkxVertexAnimationStateCache();
    void apply(const hkxVertexAnimation *, float);
    void reset(hkxVertexBuffer *, bool);
    const hkxVertexBuffer &getState() const;
    float getKeyTime() const;
    const hkBitField &getTouchedData() const;
protected:
    void copyState(const hkxVertexBuffer *);
    hkxVertexBuffer *m_state;
    hkBitField m_alteredVerts;
    hkBool m_ownState;
    float m_curKeyTime;
};
