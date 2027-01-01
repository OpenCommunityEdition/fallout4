#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkxVertexAnimation;
class hkxVertexBuffer;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxVertexAnimation : public hkReferencedObject {
public:
    struct UsageMap {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkEnum<hkxVertexDescription::DataUsage, unsigned short> m_use;  // 0x0
        unsigned char m_useIndexOrig;  // 0x2
        unsigned char m_useIndexLocal;  // 0x3
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxVertexAnimation(hkFinishLoadedObjectFlag);
    hkxVertexAnimation();
    static const hkInternalClassMember Members[0];
    float m_time;  // 0x10
    hkxVertexBuffer m_vertData;  // 0x18
    hkArray<int, hkContainerHeapAllocator> m_vertexIndexMap;  // 0xa0
    hkArray<hkxVertexAnimation::UsageMap, hkContainerHeapAllocator> m_componentMap;  // 0xb0
};

class hkxVertexAnimationStateCache : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkxVertexAnimationStateCache(const hkxVertexBuffer *);
    hkxVertexAnimationStateCache(hkxVertexBuffer *, bool);
    virtual ~hkxVertexAnimationStateCache();
    void apply(const hkxVertexAnimation *, float);
    void reset(hkxVertexBuffer *, bool);
    const hkxVertexBuffer & getState() const;
    float getKeyTime() const;
    const hkBitField & getTouchedData() const;
protected:
    void copyState(const hkxVertexBuffer *);
    hkxVertexBuffer * m_state;  // 0x10
    hkBitField m_alteredVerts;  // 0x18
    hkBool m_ownState;  // 0x30
    float m_curKeyTime;  // 0x34
};
