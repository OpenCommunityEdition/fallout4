#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbLayer;
class hkbLayerGenerator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;
namespace hkTrait { template <bool B> struct TraitBool; }

class hkbLayerGenerator : public hkbGenerator {
public:
    enum LayerFlagBits {
        FLAG_SYNC = 1,
    };
    struct LayerInternalState {
        enum FadingState {
            FADING_STATE_NONE,
            FADING_STATE_IN,
            FADING_STATE_OUT,
        };
        static const hkClass & staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(LayerInternalState);
        char operator==(const hkTrait::TraitBool<1> &) const;
        LayerInternalState(hkFinishLoadedObjectFlag flag) {}
        LayerInternalState();
        static const hkInternalClassMember Members[0];
        float m_weight;  // 0x0
        float m_timeElapsed;  // 0x4
        float m_onFraction;  // 0x8
        hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char> m_fadingState;  // 0xc
        hkBool m_useMotion;  // 0xd
        hkBool m_syncNextFrame;  // 0xe
        hkBool m_isActive;  // 0xf
    };
    typedef hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short> LayerFlags;
    HK_DECLARE_CLASS_ALLOCATOR(hkbLayerGenerator);
    static const hkClass & staticClass();
    hkbLayerGenerator(hkFinishLoadedObjectFlag flag);
protected:
    hkbLayerGenerator(const hkbLayerGenerator &);
public:

    hkbLayerGenerator();

    virtual ~hkbLayerGenerator();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void setLocalTime(const hkbContext &, float);
    virtual void startEcho(float);
    int getNumGenerators() const;
    hkbGenerator * getGenerator(int) const;
    void setGenerator(int, hkbGenerator *);
    void setGeneratorWeight(int, float);
    void setBoneWeight(int, int, float);
    float getBoneWeight(int, int) const;
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    hkbLayer * getLayer(int index) const { return m_layers.begin()[index]; }
    hkbLayerGenerator::LayerInternalState * getLayerInternalState(int index) {
        if (index >= 0 && index < m_layerInternalStates.getSize())
            return &m_layerInternalStates.begin()[index];
        return 0;
    }
    const hkbLayerGenerator::LayerInternalState * getLayerInternalState(int index) const {
        if (index >= 0 && index < m_layerInternalStates.getSize())
            return &m_layerInternalStates.begin()[index];
        return 0;
    }
    static const hkInternalClassMember Members[0];
    hkArray<hkbLayer *, hkContainerHeapAllocator> m_layers;  // 0x88
    short m_indexOfSyncMasterChild;  // 0x98
    hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short> m_flags;  // 0x9a
protected:
    int m_numActiveLayers;  // 0x9c
    hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;  // 0xa0
    hkBool m_initSync;  // 0xb0
};
