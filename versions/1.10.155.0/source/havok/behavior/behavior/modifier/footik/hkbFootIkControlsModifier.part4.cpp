#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141ed79f0
// hkbFootIkControlsModifier::activate   hkbfootikcontrolsmodifier.cpp:64
namespace f4m_141ed7a00 {
struct Source_141ed7a00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct Result_141ed7a00
{
    void* data;
    uint32_t count;
};

Result_141ed7a00* hkbFootIkDriver_getInternalLegData(void* object);
void hkbFootIkControlsModifierUtils_setLegOutputProperties(void* dest, void* data, uint32_t count);

void hkbFootIkControlsModifier_activate(void* dest, Source_141ed7a00** source)
{
    void* object = (*source)->unk58;
    if (object)
    {
        Result_141ed7a00* result = hkbFootIkDriver_getInternalLegData(object);
        hkbFootIkControlsModifierUtils_setLegOutputProperties(dest, result->data, result->count);
    }
}
}   // namespace f4m_141ed7a00

// @f4 0x141ed7a30
// hkbFootIkControlsModifier::update   hkbfootikcontrolsmodifier.cpp:95
namespace f4m_141ed7a40 {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void hkQueue_enqueue(void *, const hkbEvent &);
class hkbFootIkDriver;
struct LegArray {
  void *m_data;
  int m_size;
};
extern const LegArray &hkbFootIkDriver_getInternalLegData(hkbFootIkDriver *self);
class hkbCharacter {
public:
  char m_characterData[0x58];
  hkbFootIkDriver *m_footIkDriver;
  char m_pad[0x20];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbFootIkControlsModifier : public hkbModifier {
public:
  struct Leg {
    char pad[0x10];
    hkbEventProperty m_ungroundedEvent;
    float m_verticalError;
    hkBool m_hitSomething;
    hkBool m_isPlantedMS;
    char pad2[10];
    __forceinline bool shouldSend() const { return m_isPlantedMS && !m_hitSomething && m_ungroundedEvent.m_id != -1; }
  };
  char m_controlPad[8];
  char m_controlData[0x50];
  hkArray<Leg> m_legs;
  virtual void update(const hkbContext &, float);
};
extern void hkbFootIkControlsModifierUtils_setLegOutputProperties(hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  hkQueue_enqueue(queue, event);
}

// src: PC_PDB_2019 0x141ed7a40
void hkbFootIkControlsModifier::update(const hkbContext &context, float timestep)
{
  hkbFootIkDriver *driver = context.m_character->m_footIkDriver;
  if (driver) {
    const LegArray &legs = hkbFootIkDriver_getInternalLegData(driver);
    hkbFootIkControlsModifierUtils_setLegOutputProperties(*this, legs.m_data, legs.m_size);
  }
  hkbEventQueue *queue = context.events();
  const int numLegs = m_legs.getSize();
  for (int i = 0; i < numLegs; ++i) {
    Leg *leg = &m_legs[i];
    if (leg->shouldSend())
      sendEventProperty(context, queue, this, leg->m_ungroundedEvent);
  }
}
}   // namespace f4m_141ed7a40

// @f4 0x141ed7b50
// hkbFootIkControlsModifier::modify   hkbfootikcontrolsmodifier.cpp:76
namespace f4m_141ed7b60 {
extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;

        void setTime() { m_time = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->setTime();
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;

class hkbFootIkDriver {
public:
    struct InternalLegData;
};

// hkbFootIkDriver's internal leg data accessor.
const hkArray<hkbFootIkDriver::InternalLegData>& hkbFootIkDriver_getInternalLegData(const hkbFootIkDriver* driver);

class hkbCharacter : public hkReferencedObject {
public:
    const hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
};

class hkbContext {
public:
    const hkbCharacter& getCharacter() const { return *m_character; }

private:
    hkbCharacter* m_character;
};

class hkbFootIkControlsModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);
};

class hkbFootIkControlsModifierUtils {
public:
    static void modifyInternal(hkbFootIkControlsModifier& modifier, hkbGeneratorOutput& output,
                               const hkbFootIkDriver::InternalLegData* legData, int numLegs);
};

// src: PC_PDB_2019 0x141ed7b60
void hkbFootIkControlsModifier::modify(const hkbContext& context, hkbGeneratorOutput& output)
{
    hkMonitorStream::getInstance().addTimerCommand("TtFootIkControlsModifier");

    const hkbFootIkDriver::InternalLegData* legData = nullptr;
    int numLegs = 0;
    if (const hkbFootIkDriver* driver = context.getCharacter().getFootIkDriver()) {
        legData = hkbFootIkDriver_getInternalLegData(driver).begin();
        numLegs = hkbFootIkDriver_getInternalLegData(driver).getSize();
    }
    hkbFootIkControlsModifierUtils::modifyInternal(*this, output, legData, numLegs);

    hkMonitorStream::getInstance().addTimerCommand("Et");
}
}   // namespace f4m_141ed7b60

// @f4 0x141ed7c30
// hkbFootIkControlsModifier::hkbFootIkControlsModifier   hkbfootikcontrolsmodifier.cpp:51
namespace f4m_141ed7c40 {
// src: PC_PDB_2019 0x141ed7c40 hkbFootIkControlsModifier::hkbFootIkControlsModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
struct hkQuaternionf { __m128 q; };
extern const __declspec(align(16)) hkQuaternionf DAT_143828650;
class __declspec(align(16)) hkbFootIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbFootIkControlsModifier();
  char pad3[0x78];        // 0x58..0xd0
  hkQuaternionf m_alignWithGroundRotation; // 0xd0
  hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbFootIkControlsModifier::hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  _mm_store_ps((float*)&m_alignWithGroundRotation, _mm_load_ps((const float*)&DAT_143828650));
  if (f.m_finishing) m_flagByte = 0x4c;
}
}   // namespace f4m_141ed7c40

// @f4 0x141ed80b0
// hkbFootIkControlsModifier::`scalar deleting destructor'
namespace f4m_141ed80c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkControlsModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141ed80c0(hkObj* self, uint32_t flags) {
    hkbFootIkControlsModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141ed80c0

// @f4 0x141ed8240
// hkArrayBase<hkbFootIkControlsModifier::Leg>::_setSize   hkarray.inl:310
namespace f4m_141ed8250 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141ed8250
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}

    __m128 m_quad;
};

// An hkVector4f constant in the game's data (the default ground position).
extern const hkVector4f DAT_143828470;

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    hkbEventBase() : m_id(-1) {}

    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbFootIkControlsModifier
{
public:
    struct Leg
    {
        Leg() : m_groundPosition(DAT_143828470), m_verticalError(0.0f)
        {
            m_hitSomething.m_bool = false;
            m_isPlantedMS.m_bool = false;
            unk26.m_bool = true;
        }

        hkVector4f       m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float            m_verticalError;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           unk26;
    };
};

template void hkArrayBase<hkbFootIkControlsModifier::Leg>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_141ed8250
