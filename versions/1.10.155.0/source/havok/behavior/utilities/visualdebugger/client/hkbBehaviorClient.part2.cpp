#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141f437b0
// hkbClientCharacterState::hkbClientCharacterState   hkbbehaviorclient.cpp:46
namespace f4m_141f437c0 {
// src: PC_PDB_2019 0x141f437c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __m128 DAT_143828650;
extern "C" __m128 DAT_143828480;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    unsigned char m_fields[0x58];
    hkMemoryAllocator* m_heap;
    static __forceinline hkMemoryRouter& getInstance() {
        return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    __forceinline hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
};

struct hkbClientSub16 {
    void* m_ptr;
    int m_a;
    int m_b;

    __forceinline hkbClientSub16() : m_ptr(0), m_a(0), m_b(-1) {}
    static void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().m_heap->blockAlloc((int)sz);
    }
};

class hkbClientCharacterState : public hkReferencedObject {
public:
    hkArray<void*> m_a10;
    hkArray<void*> m_a20;
    hkArray<void*> m_a30;
    hkArray<void*> m_a40;
    hkArray<void*> m_a50;
    hkArray<void*> m_a60;
    unsigned long long m_characterId;
    hkStringPtr m_s78;
    hkStringPtr m_s80;
    hkStringPtr m_s88;
    hkStringPtr m_s90;
    hkStringPtr m_s98;
    void* m_pA0;
    void* m_pA8;
    hkbClientSub16* m_pB0;
    bool m_bB8;
    int m_iBC;
    void* m_pC0;
    unsigned long long m_uC8;
    __m128 m_vD0;
    __m128 m_vE0;
    __m128 m_vF0;
    hkArray<void*> m_a100;
    hkArray<void*> m_a110;

    hkbClientCharacterState(unsigned long long characterId);
    virtual ~hkbClientCharacterState() {}
};

hkbClientCharacterState::hkbClientCharacterState(unsigned long long characterId)
    : m_characterId(characterId),
      m_pA0(0),
      m_pA8(0),
      m_pB0(0),
      m_bB8(false),
      m_iBC(0),
      m_pC0(0) {
    m_pB0 = new hkbClientSub16();
    m_vD0 = _mm_setzero_ps();
    m_vE0 = DAT_143828650;
    m_vF0 = DAT_143828480;
}
}   // namespace f4m_141f437c0

// @f4 0x141f439a0
// hkbClientCharacterState::~hkbClientCharacterState   hkbbehaviorclient.cpp:73
namespace f4m_141f439b0 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbAuxiliaryNodeInfo : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorGraphInternalState : public hkReferencedObject {};
class hkaSkeleton : public hkReferencedObject {};

struct __declspec(align(16)) hkQsTransformf {
    float m_data[12];
};

// src: PC_PDB_2019 0x141f439b0
class hkbClientCharacterState : public hkReferencedObject {
public:
    virtual ~hkbClientCharacterState();

    hkPodArray<uint64_t> m_deformableSkinIds;
    hkPodArray<uint64_t> m_rigidSkinIds;
    hkPodArray<int16_t> m_externalEventIds;
    hkObjectArray<hkRefPtr<hkbAuxiliaryNodeInfo> > m_auxiliaryInfo;
    hkPodArray<int16_t> m_activeEventIds;
    hkPodArray<int16_t> m_activeVariableIds;
    uint64_t m_characterId;
    hkStringPtr m_instanceName;
    hkStringPtr m_templateName;
    hkStringPtr m_fullPathToProject;
    hkStringPtr m_localScriptsPath;
    hkStringPtr m_remoteScriptsPath;
    hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
    hkRefPtr<hkbBehaviorGraphInternalState> m_behaviorInternalState;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_nodeIdToInternalStateMap;
    uint8_t m_visible;
    float m_elapsedSimulationTime;
    hkRefPtr<hkaSkeleton> m_skeleton;
    hkQsTransformf m_worldFromModel;
    hkPodArray<hkQsTransformf> m_poseModelSpace;
    hkPodArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

// src: PC_PDB_2019 0x141f439b0
hkbClientCharacterState::~hkbClientCharacterState() {
    delete m_nodeIdToInternalStateMap;
}
}   // namespace f4m_141f439b0

// @f4 0x141f43e20
// hkbBehaviorClient::~hkbBehaviorClient   hkbbehaviorclient.cpp:85
namespace f4m_141f43e30 {
// src: PC_PDB_2019 0x141f43e30

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkStringMapOperations {};

template <class Ops, class Alloc>
class hkCachedHashMap {
public:
    uint8_t unk[0x18];
    ~hkCachedHashMap();
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener() {}
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    virtual ~hkbBehaviorClient();
    uint64_t unk18;                                                  // +0x18
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20;               // +0x20
    hkPodArray<uint64_t> m_unk30;                                    // +0x30
    hkRefPtr<hkReferencedObject> m_unk40;                            // +0x40
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk48; // +0x48
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_unk60; // +0x60
};

hkbBehaviorClient::~hkbBehaviorClient() {
}
}   // namespace f4m_141f43e30

// @f4 0x141f44250
// hkbBehaviorClient::setVariableValueWord   hkbbehaviorclient.cpp:176
namespace f4m_141f44260 {
// hkbBehaviorClient::setVariableValueWord: sends a "set word variable" command for one character.
// src: symbol map (?setVariableValueWord@hkbBehaviorClient@@QEAAX_KPEBDAEBVhkbVariableValue@@W4VariableType@hkbVariableInfo@@@Z)

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    uint32_t m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(const char* s);

    const char* m_stringAndFlag;
};

class hkbVariableValue
{
public:
    int m_value;
};

struct hkbVariableInfo
{
    enum VariableType
    {
        VARIABLE_TYPE_INVALID = -1
    };
};

template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    void operator=(ENUM e) { m_storage = (STORAGE)e; }

    STORAGE m_storage;
};

__declspec(align(16)) struct hkVector4f
{
    float v[4];
};

class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    hkbSetWordVariableCommand() {}

    uint64_t m_characterId;
    hkStringPtr m_variableName;
    hkbVariableValue m_value;
    hkVector4f m_quadValue;
    hkEnum<hkbVariableInfo::VariableType, int8_t> m_type;
    bool m_global;
};

class hkRemoteObjectClientSideListener
{
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);

    void* m_unk08;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void setVariableValueWord(unsigned __int64 characterId, const char* variableName,
        const hkbVariableValue& value, hkbVariableInfo::VariableType type);
};

void hkbBehaviorClient::setVariableValueWord(unsigned __int64 characterId, const char* variableName,
    const hkbVariableValue& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand command;
    command.m_characterId = characterId;
    command.m_global = false;
    command.m_variableName = variableName;
    command.m_value = value;
    command.m_type = type;
    sendObject(&command);
}
}   // namespace f4m_141f44260

// @f4 0x141f44430
// hkbBehaviorClient::setVariableValueQuadForAll   hkbbehaviorclient.cpp:218
namespace f4m_141f44440 {
class hkReferencedObject {
public:
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkbVariableInfo {
public:
    enum VariableType {};
};

class hkStringPtr {
public:
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(char const* string);

    uintptr_t m_stringAndFlags;
};

class hkbSetWordVariableCommand {
public:
    hkbSetWordVariableCommand() : m_memSizeAndRefCount(0xffff0001) { m_characterId = 0; }
    virtual void Reserved() {}

    uint32_t m_memSizeAndRefCount;
    uint64_t m_characterId;
    hkStringPtr m_variableName;
    uint64_t m_reserved20;
    hkVector4f m_value;
    uint8_t m_variableType;
    bool m_forAllCharacters;
};

class hkRemoteObjectClientSideListener {
public:
    virtual void Reserved() {}
    void sendObject(hkReferencedObject* object);
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type);
};

// src: PC_PDB_2019 0x141f44440
void hkbBehaviorClient::setVariableValueQuadForAll(char const* variableName, hkVector4f const& value, hkbVariableInfo::VariableType type)
{
    hkbSetWordVariableCommand cmd;
    cmd.m_forAllCharacters = true;
    cmd.m_variableName = variableName;
    cmd.m_value.m_quad = value.m_quad;
    cmd.m_variableType = type;
    sendObject(reinterpret_cast<hkReferencedObject*>(&cmd));
}
}   // namespace f4m_141f44440

// @f4 0x141f444d0
// hkbBehaviorClient::updateCameraVariables   hkbbehaviorclient.cpp:235
namespace f4m_141f444e0 {
// src: PC_PDB_2019 0x141f444e0

struct hkContainerHeapAllocator {};
class hkMemoryAllocator {};

extern "C" {
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
}

class hkStringPtr {
public:
    const char* m_string;
};

class hkVector4f {
public:
    float m_values[4];
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacity;

    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* values, int count);
};

template <class T, class ALLOCATOR>
class hkArray : public hkArrayBase<T> {};

class hkReferencedObject {
public:
    hkReferencedObject(unsigned int count) : m_referenceCount(count) {}
    virtual ~hkReferencedObject();
    unsigned int m_referenceCount;
};

class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();
    void sendObject(hkReferencedObject* object);
};

class hkbCameraVariablesChangedCommand : public hkReferencedObject {
public:
    hkbCameraVariablesChangedCommand() : hkReferencedObject(0xffff0001) {}
    virtual ~hkbCameraVariablesChangedCommand();

    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraFloatNames;
    hkArray<float, hkContainerHeapAllocator> m_cameraFloatValues;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_cameraVectorNames;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_cameraVectorValues;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    void updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                               const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                               const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                               const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues);
};

void hkbBehaviorClient::updateCameraVariables(const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraFloatNames,
                                              const hkArray<hkStringPtr, hkContainerHeapAllocator>& cameraVectorNames,
                                              const hkArray<float, hkContainerHeapAllocator>& cameraFloatValues,
                                              const hkArray<hkVector4f, hkContainerHeapAllocator>& cameraVectorValues)
{
    hkbCameraVariablesChangedCommand cmd;
    cmd.m_cameraFloatValues._append(hkContainerHeapAllocator_s_alloc, cameraFloatValues.m_data, cameraFloatValues.m_size);
    cmd.m_cameraFloatNames._append(hkContainerHeapAllocator_s_alloc, cameraFloatNames.m_data, cameraFloatNames.m_size);
    cmd.m_cameraVectorValues._append(hkContainerHeapAllocator_s_alloc, cameraVectorValues.m_data, cameraVectorValues.m_size);
    cmd.m_cameraVectorNames._append(hkContainerHeapAllocator_s_alloc, cameraVectorNames.m_data, cameraVectorNames.m_size);
    sendObject(&cmd);
}
}   // namespace f4m_141f444e0

// @f4 0x141f445e0
// hkbBehaviorClient::setBehavior   hkbbehaviorclient.cpp:263
namespace f4m_141f445f0 {
class hkbGenerator : public hkReferencedObject {};
class hkbBehaviorGraph : public hkbGenerator {
public:
  char m_nodeState[176];
  hkRefPtr<hkbGenerator> m_rootGenerator;
  void setRootGenerator(hkbGenerator *);
};
class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
  char m_referenceState[128];
  hkRefPtr<hkbBehaviorGraph> m_behavior;
};
class hkbSetBehaviorCommand : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraph> m_behavior;
  hkRefPtr<hkbGenerator> m_rootGenerator;
  hkArray<hkRefPtr<hkbBehaviorGraph>> m_referencedBehaviors;
  int m_startStateIndex;
  hkBool m_randomizeSimulation;
  int m_padding;
  hkbSetBehaviorCommand() : m_startStateIndex(-1) {}
  virtual ~hkbSetBehaviorCommand();
};
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct BehaviorTempAllocator {
  hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
extern const hkClass hkbBehaviorReferenceGeneratorClass;
extern void hkbUtils_collectNodesByClass(const hkClass &, hkbBehaviorGraph *,
                          const hkbBehaviorGraph *, int, void *);
class hkRemoteObjectClientSideListener {
public:
  void sendObject(hkReferencedObject *);
};
class hkbBehaviorClient {
public:
  char m_clientState[16];
  hkRemoteObjectClientSideListener m_remote;
  void setBehavior(hkUint64, hkbBehaviorGraph *, hkbGenerator *, int, bool);
};
// src: PC_PDB_2019 0x141f445f0
void hkbBehaviorClient::setBehavior(hkUint64 characterId,
                                    hkbBehaviorGraph *behavior,
                                    hkbGenerator *rootGenerator,
                                    int startStateIndex,
                                    bool randomizeSimulation) {
  hkRefPtr<hkbGenerator> saved;
  if (behavior) {
    saved = behavior->m_rootGenerator.val();
    behavior->setRootGenerator(rootGenerator);
  }
  hkbSetBehaviorCommand cmd;
  cmd.m_characterId = characterId;
  cmd.m_behavior = behavior;
  cmd.m_rootGenerator = rootGenerator;
  cmd.m_startStateIndex = startStateIndex;
  cmd.m_randomizeSimulation = randomizeSimulation;
  if (behavior) {
    hkArray<hkbBehaviorReferenceGenerator *, BehaviorTempAllocator>
        behaviorReferenceGenerators;
    hkbUtils_collectNodesByClass(hkbBehaviorReferenceGeneratorClass, behavior, 0, 0, &behaviorReferenceGenerators);
    for (int i = 0; i < behaviorReferenceGenerators.getSize(); ++i) {
      hkbBehaviorGraph *child = behaviorReferenceGenerators[i]->m_behavior;
      if (child)
        cmd.m_referencedBehaviors.pushBack(child);
    }
  }
  m_remote.sendObject(&cmd);
  if (behavior)
    behavior->setRootGenerator(saved);
}
}   // namespace f4m_141f445f0

// @f4 0x141f451f0
// hkbBehaviorClient::aiControlPathTo   hkbbehaviorclient.cpp:494
namespace f4m_141f45200 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

class hkRemoteObjectClientSideListener
{
public:
    void sendObject(hkReferencedObject* obj);
};

class hkbAiControlPathToCommand : public hkReferencedObject
{
public:
    unsigned __int64 m_id;
    unsigned char m_padding18_20[8];
    hkVector4f m_goalPoint;
};

class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener
{
public:
    void aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint);
};

// src: PC_PDB_2019 0x141f45200
void hkbBehaviorClient::aiControlPathTo(unsigned __int64 id, const hkVector4f& goalPoint)
{
    hkbAiControlPathToCommand command;
    command.m_memSizeAndRefCount = 0xffff0001;
    command.m_id = id;
    _mm_store_ps(reinterpret_cast<float*>(&command.m_goalPoint), goalPoint.m_quad);
    hkRemoteObjectClientSideListener::sendObject(&command);
}
}   // namespace f4m_141f45200

// @f4 0x141f45490
// hkbBehaviorClient::handleCharacterAddedInfo   hkbbehaviorclient.cpp:572
namespace f4m_141f454a0 {
class hkaSkeleton : public hkReferencedObject {};
class hkbBehaviorGraphData : public hkReferencedObject {};

class hkbCharacterAddedInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  hkbClientCharacterState(hkUint64 characterId);
  char m_pad0[0x60];
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName;
  hkStringPtr m_fullPathToProject;
  hkStringPtr m_localScriptsPath;
  hkStringPtr m_remoteScriptsPath;
  char m_pad1[0x20];
  hkRefPtr<hkaSkeleton> m_skeleton;
  char m_pad2[8];
  hkQsTransformf m_worldFromModel;
  hkArray<hkQsTransformf> m_poseModelSpace;
  hkArray<hkQsTransformf> m_rigidAttachmentTransforms;
};

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
};

extern void hkString_memCpy(void *dst, const void *src, int numBytes);
extern int hkError_messageWarning(int, const char *, const char *, int);

class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState> > m_characters;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleCharacterAddedInfo(const hkbCharacterAddedInfo &info);
};

// src: PC_PDB_2019 0x141f454a0
void hkbBehaviorClient::handleCharacterAddedInfo(const hkbCharacterAddedInfo &info) {
  if (!getCharacterStateById(info.m_characterId)) {
    hkbClientCharacterState *state = new hkbClientCharacterState(info.m_characterId);
    state->m_instanceName = info.m_instanceName;
    state->m_templateName = info.m_templateName;
    state->m_fullPathToProject = info.m_fullPathToProject;
    state->m_localScriptsPath = info.m_localScriptsPath;
    state->m_remoteScriptsPath = info.m_remoteScriptsPath;
    state->m_skeleton = info.m_skeleton;
    state->m_worldFromModel = info.m_worldFromModel;
    state->m_poseModelSpace.setSize(info.m_poseModelSpace.getSize());
    hkString_memCpy(state->m_poseModelSpace.begin(), info.m_poseModelSpace.begin(),
                     info.m_poseModelSpace.getSize() * sizeof(hkQsTransformf));
    m_characters.pushBack(state);
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onCharacterAdded(this, info.m_characterId, info.m_instanceName);
    state->removeReference();
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character already exists in client.";
    hkError_messageWarning(0x4fda0112, assertBuf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 599);
  }
}
}   // namespace f4m_141f454a0

// @f4 0x141f45820
// hkbBehaviorClient::handleCharacterInfo   hkbbehaviorclient.cpp:604
namespace f4m_141f45830 {
class hkbCharacterInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkUint8 m_event;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  char stateData[104];
  hkStringPtr m_instanceName;
  char behaviorState[56];
  hkBool m_visible;
};
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *, const void *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
};

extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;
  void handleCharacterInfo(const hkbCharacterInfo &);
};
// src: PC_PDB_2019 0x141f45830
void hkbBehaviorClient::handleCharacterInfo(const hkbCharacterInfo &info) {
  switch (info.m_event) {
  case 0: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      hkStringPtr instanceName(state->m_instanceName);
      m_characterStates.removeAt(m_characterStates.indexOf(state));
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterRemoved(this, info.m_characterId,
                                           instanceName);
    } else {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Character does not exist in client.";
      hkError_messageWarning(0x4fda0113, assertBuf,
                    "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 627);
    }
    break;
  }
  case 1: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = true;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterShown(this, info.m_characterId,
                                         state->m_instanceName);
    }
    break;
  }
  case 2: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      state->m_visible = false;
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterHidden(this, info.m_characterId,
                                          state->m_instanceName);
    }
    break;
  }
  case 3: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterActivated(this, info.m_characterId,
                                             state->m_instanceName);
    }
    break;
  }
  case 4: {
    hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
    if (state) {
      for (int i = 0; i < m_listeners.getSize(); ++i)
        m_listeners[i]->onCharacterDeactivated(this, info.m_characterId,
                                               state->m_instanceName);
    }
    break;
  }
  }
}
}   // namespace f4m_141f45830

// @f4 0x141f45d70
// hkbBehaviorClient::handleBehaviorInfo   hkbbehaviorclient.cpp:717
namespace f4m_141f45d80 {
class hkbBehaviorGraphData : public hkReferencedObject {};
class hkbBehaviorInfo : public hkReferencedObject {
public:
  struct IdToNamePair {
    hkStringPtr m_behaviorName, m_nodeName;
    hkUint16 m_toolType, m_id;
  };
  hkUint64 m_characterId;
  hkRefPtr<hkbBehaviorGraphData> m_data;
  hkArray<IdToNamePair> m_idToNamePairs;
};
class hkbClientCharacterState : public hkReferencedObject {
public:
  hkArray<hkUint64> m_deformableSkinIds, m_rigidSkinIds;
  hkArray<hkInt16> m_externalEventIds;
  hkArray<hkRefPtr<hkReferencedObject>> m_auxiliaryInfo;
  hkArray<hkInt16> m_activeEventIds, m_activeVariableIds;
  hkUint64 m_characterId;
  hkStringPtr m_instanceName;
  hkStringPtr m_templateName, m_fullPathToProject, m_localScriptsPath,
      m_remoteScriptsPath;
  hkRefPtr<hkbBehaviorGraphData> m_behaviorData;
  hkRefPtr<hkReferencedObject> m_behaviorInternalState;
  void *m_nodeIdToInternalStateMap;
  hkBool m_visible;
  float m_elapsedSimulationTime;
};
extern const char DAT_142ea2850[];
extern void hkMapBase_clear(void *);
class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void onCharacterAdded(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterRemoved(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterHidden(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterShown(hkbBehaviorClient *, hkUint64, const char *);
  virtual void onCharacterActivated(hkbBehaviorClient *, hkUint64,
                                    const char *);
  virtual void onCharacterDeactivated(hkbBehaviorClient *, hkUint64,
                                      const char *);
  virtual void onCharacterSkinChanged(hkbBehaviorClient *, hkUint64);
  virtual void onCharacterBehaviorChanged(hkbBehaviorClient *, hkUint64,
                                          const char *,
                                          const hkbBehaviorInfo *);
  virtual void OnCharacterStepped(hkbBehaviorClient *, hkUint64, float);
  virtual void onStateChanged();
  virtual void onVariablesChanged();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *, hkUint64,
                                       const char *);
  virtual void onRemoteUpdate();
  virtual void onRemoteChange();
  virtual void onCharacterStateChanged(hkbBehaviorClient *, hkUint64);
};
extern int hkError_messageWarning(int, const char *, const char *, int);
class hkbBehaviorClient : public hkReferencedObject {
public:
  char clientState[16];
  hkArray<hkRefPtr<hkbClientCharacterState>> m_characterStates;
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64) const;

private:
  void handleBehaviorInfo(const hkbBehaviorInfo &);
};

// src: PC_PDB_2019 0x141f45d80
void hkbBehaviorClient::handleBehaviorInfo(const hkbBehaviorInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_behaviorData = info.m_data;
    state->m_behaviorInternalState = 0;
    hkMapBase_clear(state->m_nodeIdToInternalStateMap);
    state->m_elapsedSimulationTime = 0;
    state->m_activeEventIds.clear();
    state->m_auxiliaryInfo.clear();
    state->m_activeVariableIds.clear();
    state->m_externalEventIds.clear();
    for (int i = 0; i < m_listeners.getSize(); ++i) {
      for (int j = 0; j < info.m_idToNamePairs.getSize(); ++j) {
        if (info.m_idToNamePairs[j].m_id <= 0) {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << DAT_142ea2850;
          hkError_messageWarning(0x4fda0115, assertBuf,
                        "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 740);
          return;
        }
      }
      m_listeners[i]->onCharacterBehaviorChanged(this, info.m_characterId,
                                                 state->m_instanceName, &info);
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId,
                                              state->m_instanceName);
      m_listeners[i]->onCharacterStateChanged(this, info.m_characterId);
    }
  } else {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, assertBuf,
                  "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 758);
  }
}
}   // namespace f4m_141f45d80

// @f4 0x141f462b0
// hkbBehaviorClient::handleEventRaisedInfo   hkbbehaviorclient.cpp:786
namespace f4m_141f462c0 {
// Havok behavior client: forwards an event-raised message from the remote
// behavior server to every registered client listener.

typedef unsigned long long hkUint64;

// src: Havok (class name)
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: Havok (class name)
class hkStringPtr {
public:
    enum {
        OWNED_FLAG = 0x1  // src: Havok
    };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok SDK
    int16_t m_referenceCount;    // src: Havok SDK
};

class hkStreamWriter;

// src: PC_PDB_2019 (class name)
class hkOstream : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x14174d030
    hkOstream& operator<<(const char* str);

    hkStreamWriter* m_writer;  // src: Havok SDK
};

// src: PC_PDB_2019 (class name)
class hkErrStream : public hkOstream {
public:
    // src: PC_PDB_2019 0x1416de070
    hkErrStream(void* buffer, int bufferSize);
    // src: PC_PDB_2019 0x1416de130
    virtual ~hkErrStream();
};

int hkError_messageWarning(int id, const char* description, const char* file, int line);

// src: PC_PDB_2019 (class name)
class hkbEventRaisedInfo : public hkReferencedObject {
public:
    hkUint64 m_characterId;  // src: reasoned name
    hkStringPtr m_eventName; // src: reasoned name
    hkBool m_raisedBySdk;    // src: reasoned name
    int m_senderId;          // src: reasoned name
};

class hkbClientCharacterState;
class hkbBehaviorClient;

// src: PC_PDB_2019 (class name)
class hkbBehaviorClientListener {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    // src: reasoned name
    virtual void eventRaisedCallback(hkbBehaviorClient* client, hkUint64 characterId, const char* eventName, bool raisedBySdk, int senderId);
};

// src: PC_PDB_2019 (class name)
class hkRemoteObjectClientSideListener {
public:
    virtual ~hkRemoteObjectClientSideListener();

    void* unk08;
};

// src: PC_PDB_2019 (class name)
class hkbBehaviorClient : public hkReferencedObject, public hkRemoteObjectClientSideListener {
public:
    // src: PC_PDB_2019 0x141f44c00
    hkbClientCharacterState* getCharacterStateById(hkUint64 characterId) const;

    void handleEventRaisedInfo(const hkbEventRaisedInfo& info);

    hkArray<hkbClientCharacterState*, hkContainerHeapAllocator> m_characterStates;  // src: reasoned name
    hkArray<hkbBehaviorClientListener*, hkContainerHeapAllocator> m_listeners;      // src: reasoned name
};

// src: PC_PDB_2019 0x141f462c0
void hkbBehaviorClient::handleEventRaisedInfo(const hkbEventRaisedInfo& info)
{
    if (getCharacterStateById(info.m_characterId)) {
        for (int i = 0; i < m_listeners.getSize(); i++) {
            m_listeners[i]->eventRaisedCallback(this, info.m_characterId, info.m_eventName.cString(), info.m_raisedBySdk, info.m_senderId);
        }
    } else {
        char buf[512];
        hkErrStream ostr(buf, sizeof(buf));
        ostr << "Character does not exist in client.";
        hkError_messageWarning(0x4fda0115, buf, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 798);
    }
}
}   // namespace f4m_141f462c0

// @f4 0x141f470f0
// hkbBehaviorClient::handleBehaviorEventsInfo   hkbbehaviorclient.cpp:1081
namespace f4m_141f47100 {
class hkbBehaviorEventsInfo : public hkReferencedObject {
public:
  hkUint64 m_characterId;
  hkArray<hkInt16> m_externalEventIds;
  int m_padding;
};

class hkbClientCharacterState : public hkReferencedObject {
public:
  char m_pad0[0x30 - sizeof(hkReferencedObject)];
  hkArray<hkInt16> m_externalEventIds;
  char m_pad1[0x78 - 0x40];
  hkStringPtr m_instanceName;
};

extern int hkError_messageWarning(int id, const char *description, const char *file, int line);

class hkbBehaviorClient;
class hkbBehaviorClientListener {
public:
  virtual ~hkbBehaviorClientListener();
  virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
  virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
  virtual void v58();
  virtual void onBehaviorEventsChanged(hkbBehaviorClient *client, hkUint64 characterId, const char *name);
};

class hkbBehaviorClient : public hkReferencedObject {
public:
  char m_pad[0x20];
  hkArray<hkbBehaviorClientListener *> m_listeners;
  hkbClientCharacterState *getCharacterStateById(hkUint64 id) const throw();
  void handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info);
};

// src: PC_PDB_2019 0x141f47100
void hkbBehaviorClient::handleBehaviorEventsInfo(const hkbBehaviorEventsInfo &info) {
  hkbClientCharacterState *state = getCharacterStateById(info.m_characterId);
  if (state) {
    state->m_externalEventIds = info.m_externalEventIds;
    for (int i = 0; i < m_listeners.getSize(); ++i)
      m_listeners[i]->onBehaviorEventsChanged(this, info.m_characterId, state->m_instanceName.cString());
  } else {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "Character does not exist in client.";
    hkError_messageWarning(0x4fda0114, text, "VisualDebugger\\Client\\hkbBehaviorClient.cpp", 1095);
  }
}
}   // namespace f4m_141f47100
