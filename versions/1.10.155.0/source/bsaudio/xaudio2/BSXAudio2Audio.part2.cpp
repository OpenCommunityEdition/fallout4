#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x141af1150
// BSXAudio2Audio::GetGameSound   bsxaudio2audio.cpp:894
namespace f4m_141af1160 {
extern "C" {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

} // namespace BSResource

class BSGameSound {
public:
    virtual ~BSGameSound();
    uint8_t Pad08[192];
};

class BSXAudio2GameSound : public BSGameSound {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    uint8_t PadC8[0x248 - 200];
};

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Slot2();
    uint8_t Pad08[16];
};

class BSXAudio2Audio : public BSAudio {
protected:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);

private:
    unsigned char X3DInstance[20];
};

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

// src: PC_PDB_2019 0x141af1160
BSGameSound* BSXAudio2Audio::GetGameSound(const BSResource::ID& arFile) {
    AutoMemContext context(0x2F);
    void* mem = MemoryManager::GetSingleton()->Allocate(sizeof(BSXAudio2GameSound), 0, false);
    if (mem) {
        return new (mem) BSXAudio2GameSound(arFile);
    }
    return 0;
}
}   // namespace f4m_141af1160

// @f4 0x141af1200
// BSXAudio2Audio::ReleaseGameSound   bsxaudio2audio.cpp:902
namespace f4m_141af1210 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_141af1210
{
    explicit ScopedMemoryContext_141af1210(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_141af1210() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Object_141af1210
{
    virtual void v0();
    virtual void* Delete(uint32_t flags);
};

struct Audio_141af1210
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void BSXAudio2Audio_ReleaseGameSound(Object_141af1210* object);
};

void Audio_141af1210::BSXAudio2Audio_ReleaseGameSound(Object_141af1210* object)
{
    ScopedMemoryContext_141af1210 scope(0x2f);
    if (object)
        object->Delete(1);
}
}   // namespace f4m_141af1210

// @f4 0x141af13b0
// BSXAudio2Audio::ReleaseSourceVoice   bsxaudio2audio.cpp:983
namespace f4m_141af13c0 {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2Audio {
public:
    void ReleaseSourceVoice(IXAudio2SourceVoice* voice);
};

// src: PC_PDB_2019 0x141af13c0
void BSXAudio2Audio::ReleaseSourceVoice(IXAudio2SourceVoice* voice)
{
    AutoMemContext context(kAudioContext, false, __FILE__, __LINE__);
    if (voice)
        voice->DestroyVoice();
}
}   // namespace f4m_141af13c0

// @f4 0x141af14c0
// BSXAudio2Audio::Init   bsxaudio2audio.cpp:825
namespace f4m_141af14d0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kAudioContext = 46 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2AudioListener {
public:
    BSXAudio2AudioListener();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char baseState[0x48];

public:
    X3DAUDIO_LISTENER listener;
};

class BSXAudio2GameSound {
public:
    static void SetupDefaultOutputMatrices();
};

struct MasteringDevice {
    char deviceState[0x128];
    unsigned int channelMask;
    unsigned int channelCount;
};

class BSXAudio2Audio {
public:
    virtual bool Init();

private:
    BSXAudio2AudioListener* listener;
    unsigned int channelCount;
    bool initialized;
    __declspec(align(4)) X3DAUDIO_HANDLE audio3D;
};

extern "C" HMODULE DAT_145b0d6a8;
extern "C" MasteringDevice* DAT_145b0d6c0;
extern "C" BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern "C" X3DAUDIO_LISTENER* BSXAudio2GameSound_pXAudioListener;
extern "C" bool CreateGraphs();

// src: PC_PDB_2019 0x141af14d0
bool BSXAudio2Audio::Init()
{
    AutoMemContext context(kAudioContext);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (!DAT_145b0d6a8)
        DAT_145b0d6a8 = LoadLibraryA("XAudio2_7.dll");

    const bool success = CreateGraphs();
    if (success) {
        channelCount = DAT_145b0d6c0->channelCount;
        X3DAudioInitialize(DAT_145b0d6c0->channelMask, 24041.564453125f, audio3D);
        initialized = true;
        BSXAudio2AudioListener* newListener = new BSXAudio2AudioListener;
        listener = newListener;
        BSXAudio2GameSound_pAudioImplementation = this;
        BSXAudio2GameSound_pXAudioListener = &newListener->listener;
        BSXAudio2GameSound::SetupDefaultOutputMatrices();
    }
    return success;
}
}   // namespace f4m_141af14d0

// @f4 0x141af15f0
// BSXAudio2Audio::Shutdown   bsxaudio2audio.cpp:861
namespace f4m_141af1600 {
extern "C" {
    __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);
    __declspec(dllimport) void __stdcall CoUninitialize();
}

extern __declspec(thread) uint32_t etMemContextS;

struct BSAutoMemContext {
    uint32_t prev;
    BSAutoMemContext(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~BSAutoMemContext() {
        etMemContextS = prev;
    }
};

struct IXAudio2Stub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void StopEngine() = 0;
};

struct IXAudio2VoiceStub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14(int) = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void DestroyVoice() = 0;
};

struct BSXAudio2Graph {
    void* vftable;
    IXAudio2Stub* pXAudio2;
};

extern void BSXAudio2Graph_scalar_deleting_destructor(BSXAudio2Graph*, uint32_t);

struct BSXAudio2Monitor {
    IXAudio2VoiceStub* pVoice0;
    IXAudio2VoiceStub* pVoice1;
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heap;
        T inlineData[N];
    };
    uint32_t size;

    T* data() {
        if (!size) {
            return 0;
        }
        return (capacity & 0x80000000) ? inlineData : heap;
    }
    T* begin() {
        return data();
    }
    T* end() {
        return !size ? 0 : data() + size;
    }
};

extern BSTSmallArray<BSXAudio2Monitor, 8> DAT_143842870;
extern BSTSmallArray<BSXAudio2Monitor, 8> DAT_143842900;
extern void* DAT_145b0d6a8;
extern BSXAudio2Graph* DAT_145b0d6c0;
extern BSXAudio2Graph* DAT_145b0d6c8;

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Slot1();
    virtual void Shutdown();

    uint8_t pad08[0x0C];
    bool bInitialized;
    uint8_t pad15[3];
};

class BSXAudio2Audio : public BSAudio {
public:
    virtual void Shutdown();

    uint8_t X3DInstance[20];
    uint8_t pad2C[4];
};

// src: PC_PDB_2019 0x141af1600
void BSXAudio2Audio::Shutdown() {
    BSAutoMemContext memCtx(0x2E);

    if (DAT_145b0d6c0 && DAT_145b0d6c0->pXAudio2) {
        DAT_145b0d6c0->pXAudio2->StopEngine();
    }
    if (DAT_145b0d6c8 && DAT_145b0d6c8->pXAudio2) {
        DAT_145b0d6c8->pXAudio2->StopEngine();
    }

    for (BSXAudio2Monitor* it = DAT_143842870.begin(), *end = DAT_143842870.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    for (BSXAudio2Monitor* it = DAT_143842900.begin(), *end = DAT_143842900.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    if (DAT_145b0d6c0) {
        BSXAudio2Graph* p = DAT_145b0d6c0;
        DAT_145b0d6c0 = 0;
        BSXAudio2Graph_scalar_deleting_destructor(p, 1);
    }
    if (DAT_145b0d6c8) {
        BSXAudio2Graph* p = DAT_145b0d6c8;
        DAT_145b0d6c8 = 0;
        BSXAudio2Graph_scalar_deleting_destructor(p, 1);
    }

    if (DAT_145b0d6a8) {
        FreeLibrary(DAT_145b0d6a8);
        DAT_145b0d6a8 = 0;
    }

    CoUninitialize();
    bInitialized = false;
}
}   // namespace f4m_141af1600

// @f4 0x141af1870
// BSXAudio2Audio::CreateMonitor   bsxaudio2audio.cpp:995
namespace f4m_141af1880 {
struct MonitorAPO {
  struct Methods {
    void *operations[14];
    void (*destroy)(MonitorAPO *, unsigned);
  } *methods;
  char state[40];
  __int64 accumulated;
  unsigned samples;
  float decay;
};
struct Voice {
  struct Methods {
    void *ops[16];
    long (*setOutputMatrix)(Voice *, Voice *, unsigned, unsigned, const float *,
                            unsigned);
  } *methods;
};
struct Monitor {
  MonitorAPO *effect;
  Voice *voice;
};
struct EffectDescriptor {
  MonitorAPO *effect;
  int enabled;
  unsigned channels;
};
struct EffectChain {
  unsigned count;
  // The audio API places the descriptor pointer immediately after the count.
  unsigned char effectDescriptors[sizeof(EffectDescriptor *)];
  EffectChain(unsigned n, EffectDescriptor *descriptors) : count(n) {
    memcpy(effectDescriptors, &descriptors, sizeof(descriptors));
  }
};
struct Engine {
  struct Methods {
    void *ops[9];
    long (*createSubmixVoice)(Engine *, Voice **, unsigned, unsigned, unsigned,
                              unsigned, void *, const EffectChain *);
  } *methods;
};
struct Backend {
  void *context;
  Engine *engine;
};
extern Backend *DAT_145b0d6c0;
extern BSSpinLock DAT_145b0d6b8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern char DAT_142c49db8[], DAT_142d19240[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern MonitorAPO *MonitorAPO_ctor(void *, float);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
struct BSScrapArrayAllocator {
  void *pool;
  float *data;
  unsigned capacity;
  void Deallocate();
};
struct Functor {
  const void *table;
  void *allocator;
};
struct ScrapFloats : BSScrapArrayAllocator, BSTArrayBase {
  explicit ScrapFloats(unsigned count) {
    pool = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase *>(this));
    size = 0;
    Functor reserve = {DAT_142c49db8,
                       static_cast<BSScrapArrayAllocator *>(this)};
    if (BSTArrayBase_InitialReserve(static_cast<BSTArrayBase *>(this), &reserve, count,
                      sizeof(float)) &&
        count)
      size = count;
    memset(data, 0, count * sizeof(float));
  }
  ~ScrapFloats() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase *>(this));
  }
};
struct MonitorArray {
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    Monitor *allocated;
    Monitor local[8];
  };
  BSTArrayBase base;
  Monitor *data() { return isLocal ? local : allocated; }
};
extern MonitorArray DAT_143842900, DAT_143842870;
class BSXAudio2Audio {
public:
  virtual unsigned CreateMonitor(float afDecayHalflife);
  char format[8];
  unsigned channels;
  unsigned speakerMask;
  unsigned char X3DInstance[20];
};

// src: PC_PDB_2019 0x141af1880
unsigned BSXAudio2Audio::CreateMonitor(float afDecayHalflife) {
  unsigned index = ~0u;
  BSAutoLock<BSSpinLock> lock(DAT_145b0d6b8);
  bool created = true;
  Monitor newMonitor;
  if (DAT_143842900.base.size) {
    newMonitor = DAT_143842900.data()[0];
    MonitorAPO *monitor = newMonitor.effect;
    monitor->accumulated = 0;
    monitor->samples = 0;
    monitor->decay = afDecayHalflife > 0.001f ? afDecayHalflife : 0.001f;
    const unsigned size = DAT_143842900.base.size;
    unsigned last = size - 1;
    unsigned move = last < 1 ? last : 1;
    unsigned source = size - move;
    DAT_143842900.base.MoveItems(DAT_143842900.data(), 0, source, move,
                                 sizeof(Monitor));
    --DAT_143842900.base.size;
  } else {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    void *storage = MemoryManager_Allocate(DAT_1438cc980, sizeof(MonitorAPO), 0, false);
    newMonitor.effect = storage ? MonitorAPO_ctor(storage, afDecayHalflife) : 0;
    EffectDescriptor effectsA = {newMonitor.effect, 1, 1};
    EffectChain effectChain(1, &effectsA);
    Engine *engine = DAT_145b0d6c0->engine;
    if (engine->methods->createSubmixVoice(engine, &newMonitor.voice, 1, 48000,
                                           0, ~0u, 0, &effectChain) < 0) {
      if (newMonitor.effect)
        newMonitor.effect->methods->destroy(newMonitor.effect, 1);
      created = false;
    }
  }
  if (created) {
    ScrapFloats outputMatrix(channels);
    newMonitor.voice->methods->setOutputMatrix(newMonitor.voice, 0, 1, channels,
                                               outputMatrix.data, 0);
    for (unsigned i = 0; i < DAT_143842870.base.size && index == ~0u; ++i) {
      if (!DAT_143842870.data()[i].effect) {
        DAT_143842870.data()[i] = newMonitor;
        index = i;
      }
    }
    if (index > DAT_143842870.base.size) {
      Functor functor = {DAT_142d19240, &DAT_143842870};
      index = DAT_143842870.base.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          DAT_143842870.capacity, sizeof(Monitor));
      if (index != ~0u) {
        Monitor *dest = DAT_143842870.data() + index;
        if (dest)
          *dest = newMonitor;
      }
    }
  }
  return index;
}
}   // namespace f4m_141af1880

// @f4 0x141af1c10
// BSXAudio2Audio::ReleaseMonitor   bsxaudio2audio.cpp:1050
namespace f4m_141af1c20 {
namespace {
class XAudio2Monitor {
public:
    void* pSourceVoice;
    void* pCallback;
};
}

// BSTSmallArray<XAudio2Monitor, 8>: the capacity's top bit marks the inline storage.
class XAudio2MonitorArray {
public:
    XAudio2Monitor* GetData() { return bLocal ? reinterpret_cast<XAudio2Monitor*>(acLocal) : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        XAudio2Monitor* pHeap;
        char acLocal[8 * sizeof(XAudio2Monitor)];
    };
    uint32_t uiSize;
};

extern BSSpinLock DAT_145b0d6b8;              // MonitorLock
extern XAudio2MonitorArray DAT_143842870;     // ActiveMonitorsA
extern unsigned char DAT_143842900[];         // InactiveMonitorsA
void BSTArray_Add(void* apArray, XAudio2Monitor* apMonitor);  // BSTArray<XAudio2Monitor,...>::Add

class BSXAudio2Audio {
public:
    virtual void ReleaseMonitor(uint32_t auiMonitorID);
};

// src: PC_PDB_2019 0x141af1c20
void BSXAudio2Audio::ReleaseMonitor(uint32_t auiMonitorID)
{
    BSAutoLock<BSSpinLock> kLock(DAT_145b0d6b8);
    if (auiMonitorID < DAT_143842870.uiSize) {
        if (DAT_143842870.GetData()[auiMonitorID].pSourceVoice && DAT_143842870.GetData()[auiMonitorID].pCallback) {
            BSTArray_Add(DAT_143842900, &DAT_143842870.GetData()[auiMonitorID]);
            DAT_143842870.GetData()[auiMonitorID].pSourceVoice = nullptr;
            DAT_143842870.GetData()[auiMonitorID].pCallback = nullptr;
        }
    }
}
}   // namespace f4m_141af1c20

// @f4 0x141af1e50
// BSXAudio2Audio::InitSDM   bsxaudio2audio.cpp:781
namespace f4m_141af1e60 {
extern __declspec(align(8)) char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Growth>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::Entry* entries, unsigned int hash, const typename Traits::KeyType& key,
        const typename Traits::ValueType& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = Traits::Hash::Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();
    unsigned char storage[0xd8];
    typename Traits::Entry* entries;
};

template <class Key, class Value, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
    template <class Entry> struct Allocator;
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, Allocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Table;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, unsigned int Capacity, template <class> class Singleton = BSTSingletonImplicit>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, Capacity, Singleton>>
{
public:
    typedef Key KeyType;
    typedef Creator CreatorType;
    typedef BSTStaticHashMapBase<Key, const Creator*, Capacity, BSTScatterTableDefaultHashPolicy> CreatorMap;

    void Register(const Key& key, const Creator* creator) { creators.SetAt(key, creator); }

private:
    unsigned __int64 state;
    typename CreatorMap::Table creators;
};

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() = 0;
    virtual Product* Create() const = 0;
    virtual void Destroy(Product* product) const = 0;
};

template <class Derived, class Product>
struct BSTDerivedCreator : IBSTCreator<Product>
{
    Product* Create() const override;
    void Destroy(Product* product) const override;
};

template <class Key, class Product, unsigned int Capacity>
class BSTCreateFactoryManager : public BSTFactoryManager<Key, IBSTCreator<Product>, Capacity>
{
public:
    typedef Product ProductType;
};

template <class Creator, class Factory>
class AutoRegisterFactory : public Creator
{
public:
    explicit AutoRegisterFactory(typename Factory::KeyType& key) { Factory::QInstance().Register(key, this); }
    virtual ~AutoRegisterFactory();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);
};

template <class Derived, class Factory>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>
{
    explicit AutoRegisterCreator(typename Factory::KeyType& key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>(key)
    {}
};

class BSAudio;
class BSXAudio2Audio
{
public:
    static void InitSDM();
};

typedef BSTCreateFactoryManager<BSFixedString, BSAudio, 4> AudioFactory;
typedef AutoRegisterCreator<BSXAudio2Audio, AudioFactory> AudioRegistration;
extern AudioRegistration* registerBSXAudio2Audio;
extern BSFixedString DAT_145b0d6b0;

// src: PC_PDB_2019 0x141af1e60
void BSXAudio2Audio::InitSDM()
{
    registerBSXAudio2Audio = new AudioRegistration(DAT_145b0d6b0);
}
}   // namespace f4m_141af1e60
