#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
struct hkInternalClassMember;
struct hknpBodyId;

class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer {
        static const hkClass &staticClass();
        static const hkInternalClassMember Members[];
        unsigned int m_collideWithLayerMask;
        hkBool m_isVolatile;
    };
    virtual int getNumLayers() const = 0;
    virtual const Layer &getLayer(unsigned char) const = 0;
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpBroadPhaseConfig);
    static const hkClass &staticClass();
    hknpBroadPhaseConfig(hkFinishLoadedObjectFlag);
    hknpBroadPhaseConfig();
    virtual ~hknpBroadPhaseConfig() {}
    static const hkInternalClassMember Members[];
};

class hknpDefaultBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpDefaultBroadPhaseConfig);
    static const hkClass &staticClass();
    hknpDefaultBroadPhaseConfig(hkFinishLoadedObjectFlag);
    hknpDefaultBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual const hknpBroadPhaseConfig::Layer &getLayer(unsigned char) const;
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const;
    static const hkInternalClassMember Members[];
protected:
    hknpBroadPhaseConfig::Layer m_layers[4];
};
