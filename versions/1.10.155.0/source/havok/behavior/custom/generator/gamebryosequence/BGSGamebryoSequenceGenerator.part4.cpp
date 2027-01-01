#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x14171d6c0
// BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger   bgsgamebryosequencegenerator.cpp:39
namespace f4m_14171d6d0 {
struct LumHandle {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;
    uint64_t field10;
};
LumHandle* BGSGamebryoSequenceTrigger_ctor(LumHandle* handle) {
    memset(&handle->field0, 0, 4);
    handle->field10 = 0;
    handle->field8 = 0xffffffff;
    return handle;
}
}   // namespace f4m_14171d6d0

// @f4 0x14171d6e0
// BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger   bgsgamebryosequencegenerator.cpp:45
namespace f4m_14171d6f0 {
// src: PC_PDB_2019 0x14171d6f0  BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
struct hkbEventBase { int m_iEventId; int m_pad; void* m_pEvent; };
struct hkbEventProperty : hkbEventBase { hkbEventProperty(int id) { m_iEventId = id; m_pEvent = 0; } };
struct BGSGamebryoSequenceTrigger {
    float m_fTime;
    hkbEventProperty m_Event;
    BGSGamebryoSequenceTrigger(float afTime, int aiEventID);
};
BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
    : m_fTime(afTime), m_Event(aiEventID) {}
}   // namespace f4m_14171d6f0

// @f4 0x14171d830
// BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger   bgsgamebryosequencegenerator.cpp:61
namespace f4m_14171d840 {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    uint16_t MemSize() const { return ((const uint16_t*)&memSizeAndRefCount)[1]; }

    void addReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old + 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
        }
    }
    void removeReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
            if ((uint16_t)value == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t memSizeAndRefCount;
};

struct RefSlot {
    uint32_t key;
    uint32_t pad04;
    uint32_t extra;
    uint32_t pad0c;
    hkReferencedObject* object;
};

RefSlot* BGSGamebryoSequenceTrigger_ctor_2(RefSlot* self, const RefSlot* src)
{
    self->key = src->key;
    self->extra = src->extra;
    self->object = 0;
    hkReferencedObject* obj = src->object;
    if (obj) {
        obj->addReference();
    }
    hkReferencedObject* old = self->object;
    if (old) {
        old->removeReference();
    }
    self->object = obj;
    return self;
}
}   // namespace f4m_14171d840

// @f4 0x14171d8d0
// BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator   bgsgamebryosequencegenerator.cpp:76
namespace f4m_14171d8e0 {
// src: RTTI (BGSGamebryoSequenceGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0xf, the sequence part (+0x88, stored before the final vtable, so it is a base),
// then the playback defaults: not looping, rate 1, no events, an empty array, start time -FLT_MAX, and the node
// flags at +0x30 cleared.

class hkbNode;
void hkbNode_ctor(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member141872490
{
    Member141872490() { hkbGeneratorPartitionInfo_ctor(); }
    void hkbGeneratorPartitionInfo_ctor() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member141872490 unk50;          // 50
    void* unk78;                    // 78
};

struct SequenceData14171d8e0
{
    SequenceData14171d8e0() : sequence(0) {}

    char unk80[0x88 - 0x80];
    void* sequence;   // 88
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray14171d8e0
{
    hkArray14171d8e0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Playback14171d8e0
{
    Playback14171d8e0() : looping(false), rate(1.0f), active(false), eventIndex(0) {}

    bool looping;                        // 00
    float rate;                          // 04
    bool active;                         // 08
    int32_t eventIndex;                  // 0c
};

struct Timing14171d8e0
{
    Timing14171d8e0() : startTime(-3.402823466e+38f), unkB4(false), unkB5(true) {}

    float startTime;                     // 00
    bool unkB4;                          // 04
    bool unkB5;                          // 05
};

// src: RTTI (BGSGamebryoSequenceGenerator)
class BGSGamebryoSequenceGenerator : public hkbGenerator, public SequenceData14171d8e0
{
public:
    BGSGamebryoSequenceGenerator();
    virtual ~BGSGamebryoSequenceGenerator();

    Playback14171d8e0 playback;          // 90
    hkArray14171d8e0<void*> events;      // a0
    Timing14171d8e0 timing;              // b0
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator()
    : hkbGenerator(0xf)
{
    flags = 0;
}
}   // namespace f4m_14171d8e0

// @f4 0x14171daf0
// BGSGamebryoSequenceGenerator::generate   bgsgamebryosequencegenerator.cpp:135
namespace f4m_14171db00 {
extern hkVector4f DAT_143828470;
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];

struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<const char *>(m_tracks));
  }
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<char *>(m_tracks));
  }
  __forceinline void clearPoseData() {
    if (hasTrack(2)) {
      const int numPoseLocal = getNumPoseLocal();
      char *base = reinterpret_cast<char *>(m_tracks);
      hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
      hkString::memSet16(poseLocal, &DAT_143828470, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

      const int numBoneWeights = getNumBoneWeights();
      float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
          + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
      hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
    }
  }
};


class hkbCharacter {
public:
  char m_state[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  hkbGeneratorOutput *getGeneratorOutput() const { return m_generatorOutput; }
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class BGSGamebryoSequenceGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput, hkbGeneratorOutput &output,
                        hkReal timeOffset) const;
};

// src: PC_PDB_2019 0x14171db00
void BGSGamebryoSequenceGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                            hkbGeneratorOutput &output, hkReal timeOffset) const
{
  hkMonitorStream::getInstance().timer("TtBGSGamebryoSequenceGenerator::generate");
  output.accessWorldFromModel() = context.m_character->getGeneratorOutput()->getWorldFromModel();
  output.m_tracks->m_trackHeaders[0].m_onFraction = 1.0f;
  output.clearPoseData();
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14171db00

// @f4 0x14171dc70
// BGSGamebryoSequenceGenerator::activate   bgsgamebryosequencegenerator.cpp:170
namespace f4m_14171dc80 {
// src: reasoned layout: a counter at +0xb0 and a flag at +0xb4
struct State_14171dc80 {
    char unk000[0xb0];
    unsigned int count;  // b0
    bool dirty;          // b4
};

// src: reasoned; clears the counter and marks the state dirty. Name unknown.
void BGSGamebryoSequenceGenerator_activate(State_14171dc80* state)
{
    state->count = 0;
    state->dirty = true;
}
}   // namespace f4m_14171dc80

// @f4 0x14171df80
// BGSGamebryoSequenceGenerator::deactivate   bgsgamebryosequencegenerator.cpp:224
namespace f4m_14171df90 {
class hkReferencedObject  // src: RTTI (Havok)
{
public:
	virtual ~hkReferencedObject();
	virtual const void* getClassType() const;
	virtual void calcContentStatistics() const;
	virtual void deleteThisReferencedObject() const;  // 18

	void removeReference() const
	{
		if (memSizeAndFlags != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = *reinterpret_cast<const long*>(&memSizeAndFlags - 1);
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
			} while (_InterlockedCompareExchange(const_cast<long*>(reinterpret_cast<const long*>(&memSizeAndFlags - 1)), newValue, oldValue) != oldValue);
			if ((newValue & 0xFFFF) == 0)
				deleteThisReferencedObject();
		}
	}

	uint16_t referenceCount;   // 08
	uint16_t memSizeAndFlags;  // 0A
};

template <class T>
class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (pntr)
			pntr->removeReference();
		pntr = 0;
	}

	T* pntr;
};

struct SequenceEntry
{
	uint64_t                     unk00;     // 00
	uint64_t                     unk08;     // 08
	hkRefPtr<hkReferencedObject> sequence;  // 10
};

template <class T>
inline void DestructArray(T* a_data, int a_count)
{
	for (int i = a_count - 1; i >= 0; --i)
		a_data[i].~T();
}

struct GeneratorObserver
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnReset(void* a_generator);  // 10
};

extern GeneratorObserver* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

class SequenceGenerator
{
public:
	void BGSGamebryoSequenceGenerator_deactivate();

	uint8_t        unk00[0xA0];
	SequenceEntry* entries;           // A0
	int32_t        size;              // A8
	int32_t        capacityAndFlags;  // AC
	struct State
	{
		void Reset()
		{
			elapsed = -3.402823466e+38f;
			active = false;
		}

		float elapsed;  // 00
		bool  active;   // 04
	};
	State          state;             // B0
};

void SequenceGenerator::BGSGamebryoSequenceGenerator_deactivate()
{
	state.Reset();
	SequenceEntry* data = entries;
	int count = size;
	for (int i = count - 1; i >= 0; --i)
		data[i].~SequenceEntry();
	size = 0;
	if (IGamebryoSequenceGeneratorHolderSingleton_pInstance)
		IGamebryoSequenceGeneratorHolderSingleton_pInstance->OnReset(this);
}
}   // namespace f4m_14171df90

// @f4 0x14171e060
// BGSGamebryoSequenceGenerator::isValid   bgsgamebryosequencegenerator.cpp:156
namespace f4m_14171e070 {
void* hkStringPtr_op_assign(void* text, const char* message);

struct Object_14171e070 {
    char unk00[0x88];
    void* sequence;  // 88
};

// src: a string in the executable ("m_pSequence is NULL (unset)."); validates the sequence, writing the error. Name unknown.
bool BGSGamebryoSequenceGenerator_isValid(const Object_14171e070* object, void* unused, void* error)
{
    if (!object->sequence) {
        hkStringPtr_op_assign(error, "m_pSequence is NULL (unset).");
        return false;
    }
    return true;
}
}   // namespace f4m_14171e070

// @f4 0x14171e0a0
// BGSGamebryoSequenceGenerator::cloneNode   bgsgamebryosequencegenerator.cpp:121
namespace f4m_14171e0b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BGSGamebryoSequenceGenerator_ctor(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_14171e0b0(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xb8);
    return mem ? BGSGamebryoSequenceGenerator_ctor(mem, arg) : 0;
}
}   // namespace f4m_14171e0b0

// @f4 0x14171e0f0
// BGSGamebryoSequenceGenerator::GetBlendPercentage   bgsgamebryosequencegenerator.cpp:235
namespace f4m_14171e100 {
struct FadeState14171e100 {
    char pad[0x90];
    int8_t direction;
    char pad91[3];
    float progress;
};

inline float ClampFloat(float value, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}

// src: reasoned name (fade alpha from the direction and progress, clamped to [0,1])
float GetFadeAlpha(const FadeState14171e100* state)
{
    float alpha = 1.0f;
    switch (state->direction) {
    case 1:
        alpha = state->progress;
        break;
    case 2:
        alpha = 1.0f - state->progress;
        break;
    }
    return ClampFloat(alpha, 0.0f, 1.0f);
}
}   // namespace f4m_14171e100

// @f4 0x14171e150
// BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator   bgsgamebryosequencegenerator.cpp:108
namespace f4m_14171e160 {
extern "C" void* DAT_142dc2218;
extern "C" void* DAT_142dc24f8;
void hkbNode_ctor_2(void*, const void*);
void hkbGeneratorPartitionInfo_ctor(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad8[0x28];
    void* m30;
    uint8_t pad38[0x18];

    hkbNode(const hkbNode& other)
    {
        hkbNode_ctor_2(this, &other);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        hkbGeneratorPartitionInfo_ctor(this);
    }
};

struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m78;
    uint8_t pad80[0x8];

    hkbGenerator(const hkbGenerator& other)
        : hkbNode(other)
        , m_partitionInfo((vftable = &DAT_142dc2218, 0))
    {
        m78 = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct BGSGamebryoSequenceGenerator : hkbGenerator {
    char* m_pSequence;
    int8_t m_eBlendModeFunction;
    float m_fPercent;
    int8_t m_eUseTimePercentage;
    float m_fTimePercent;
    hkArray m_events;
    float m_fTime;
    uint8_t m_bDelayedActivate;
    uint8_t m_bLooping;

    BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy);
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy)
    : hkbGenerator(arCopy)
    , m_pSequence((vftable = &DAT_142dc24f8, arCopy.m_pSequence))
    , m_eBlendModeFunction(arCopy.m_eBlendModeFunction)
    , m_fPercent(arCopy.m_fPercent)
    , m_eUseTimePercentage(arCopy.m_eUseTimePercentage)
    , m_fTimePercent(arCopy.m_fTimePercent)
    , m_events()
    , m_fTime(arCopy.m_fTime)
    , m_bDelayedActivate(0)
    , m_bLooping(1)
{
    m30 = 0;
}
}   // namespace f4m_14171e160

// @f4 0x14171e500
// BGSGamebryoSequenceGenerator::`scalar deleting destructor'
namespace f4m_14171e510 {
void BGSGamebryoSequenceGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BGSGamebryoSequenceGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSGamebryoSequenceGenerator(void* object, uint32_t flags) {
    BGSGamebryoSequenceGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171e510

// @f4 0x14171e780
// BGSGamebryoSequenceGenerator::canRecycleOutput   bgsgamebryosequencegenerator.h:115
namespace f4m_14171e790 {
class BGSGamebryoSequenceGenerator;

bool BGSGamebryoSequenceGenerator_canRecycleOutput(const BGSGamebryoSequenceGenerator*)
{
    return true;
}
}   // namespace f4m_14171e790

// @f4 0x14171e910
// hkbGeneratorOutput::clearPoseData   hkbgeneratoroutput.inl:440
namespace f4m_14171e920 {
extern hkVector4f DAT_143828470;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  void clearPoseData();
};

// src: PC_PDB_2019 0x14171e920
void hkbGeneratorOutput::clearPoseData()
{
  if (hasTrack(2)) {
    const int numPoseLocal = getNumPoseLocal();
    char *base = reinterpret_cast<char *>(m_tracks);
    hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
    hkString::memSet16(poseLocal, &DAT_143828470, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

    const int numBoneWeights = getNumBoneWeights();
    float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
        + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
    hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
  }
}
}   // namespace f4m_14171e920

// @f4 0x14171ea00
// BGSGamebryoSequenceGenerator::setLocalTime   bgsgamebryosequencegenerator.h:120
namespace f4m_14171ea10 {
struct Record_14171ea10
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    float value;
};
void BGSGamebryoSequenceGenerator_setLocalTime(Record_14171ea10* record, unsigned int context, float value)
{
    record->value = value;
}
}   // namespace f4m_14171ea10
