#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbLayerGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbLayerGeneratorInternalState(hkFinishLoadedObjectFlag);
    hkbLayerGeneratorInternalState();
    static const hkInternalClassMember Members[0];
    int m_numActiveLayers;  // 0x10
    hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;  // 0x18
    hkBool m_initSync;  // 0x28
};
