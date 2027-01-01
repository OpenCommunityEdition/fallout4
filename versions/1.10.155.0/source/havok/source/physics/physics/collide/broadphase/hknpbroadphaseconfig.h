#pragma once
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
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        unsigned int m_collideWithLayerMask;  // 0x0
        hkBool m_isVolatile;  // 0x4
    };
    virtual int getNumLayers() const = 0;
    virtual const hknpBroadPhaseConfig::Layer & getLayer(unsigned char) const = 0;
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpBroadPhaseConfig(hkFinishLoadedObjectFlag);
    hknpBroadPhaseConfig();
    virtual ~hknpBroadPhaseConfig();
    static const hkInternalClassMember Members[0];
};

class hknpDefaultBroadPhaseConfig : public hknpBroadPhaseConfig {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDefaultBroadPhaseConfig(hkFinishLoadedObjectFlag);
    hknpDefaultBroadPhaseConfig();
    virtual int getNumLayers() const;
    virtual const hknpBroadPhaseConfig::Layer & getLayer(unsigned char) const;
    virtual void getLayerIndices(const hknpBodyId *, int, hknpBody *, unsigned char *) const;
    static const hkInternalClassMember Members[0];
protected:
    hknpBroadPhaseConfig::Layer m_layers[4];  // 0x10
};
