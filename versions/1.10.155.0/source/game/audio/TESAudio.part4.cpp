#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140c8c5b0
// TESAudio::UpdateTimeSensitiveAudio   tesaudio.cpp:1091
namespace f4m_140c8c5c0 {
extern bool DAT_145a6b062;
extern unsigned __int64 DAT_1458e2a30;
extern const float BSTimer_fGlobalTimeMultiplier;
extern const float DAT_142c48f30;
extern float flastTargetMultS;
extern float flastPlayerMultS;

float VATS_GetUpdateMult(void* vats, const void* reference);
float VATS_GetPlayerUpdateMult(void* vats);
void* BGSAudio_QMasterSoundCategory();
void BSSoundCategoryHandle_ctor(void* handle, void* category);
void BSSoundCategoryHandle_SetFrequency(void* handle, float frequency);
void PlayerOPMMgr_SetSoundFrequencyMult(float frequency);

namespace TESAudio
{
// src: PC_PDB_2019 0x140c8c5c0
void UpdateTimeSensitiveAudio()
{
    if (!DAT_145a6b062)
        return;

    float targetTimeScale = BSTimer_fGlobalTimeMultiplier;
    float targetMult = VATS_GetUpdateMult((void*)DAT_1458e2a30, nullptr) * targetTimeScale;
    float playerTimeScale = BSTimer_fGlobalTimeMultiplier;
    float playerMult = VATS_GetPlayerUpdateMult((void*)DAT_1458e2a30) * playerTimeScale;
    void* masterCategory = BGSAudio_QMasterSoundCategory();

    if (fabsf(targetMult - flastTargetMultS) > 0.001f)
    {
        void* hmasterCat;
        void* category = masterCategory ? (char*)masterCategory + 0x30 : nullptr;
        BSSoundCategoryHandle_ctor(&hmasterCat, category);
        BSSoundCategoryHandle_SetFrequency(&hmasterCat, targetMult);
        flastTargetMultS = targetMult;
    }

    if (fabsf(playerMult - flastPlayerMultS) > 0.001f)
    {
        PlayerOPMMgr_SetSoundFrequencyMult(playerMult);
        flastPlayerMultS = playerMult;
    }
}
}
}   // namespace f4m_140c8c5c0

// @f4 0x140c8da10
// TESAudio::PlayWeaponFireSounds   tesaudio.cpp:1573
namespace f4m_140c8da20 {
extern void* DAT_1458e2a30;
extern float BSTimer_fGlobalTimeMultiplierTarget;
extern uint16_t DAT_143787dd0;

struct Object_140c8da20
{
    uint8_t unk00[0x20];      
    uint32_t unk20;           
};

struct Subject_140c8da20
{
    uint8_t unk00[0xa0];      
    uint32_t unkA0;           
};

struct Source_140c8da20
{
    uint8_t unk00[0x80];              
    Object_140c8da20* lowTarget;      
    Object_140c8da20* fallbackTarget; 
    Object_140c8da20* highTarget;     
    float threshold;                  
};

float VATS_GetUpdateMult(void* data, uint32_t index);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* effect, uint32_t* value);
bool BSSoundHandle_IsValid(Object_140c8da20* object);
void BSSoundHandle_FadeOutAndRelease(Object_140c8da20* object, uint16_t mode);
void BSAudioManager_GetSoundHandle(void* effect, Object_140c8da20* object, uint32_t* field, float value, uint32_t flags, void* unused);
void BSSoundHandle_SetObjectToFollow(Object_140c8da20* object, Subject_140c8da20* subject);
void BSSoundHandle_Play(Object_140c8da20* object);
uint32_t TESAudio_QCurrentReverbClass();
Object_140c8da20* BGSSoundKeywordMapping_GetReverbDescriptor(Source_140c8da20* source, uint32_t selector);
bool TESAudio_QCurrentSpaceIsExterior();

static __forceinline void Apply_140c8da20(Object_140c8da20* object, Object_140c8da20* fieldObject,
                                          Subject_140c8da20* subject, float value)
{
    if (BSSoundHandle_IsValid(object))
        BSSoundHandle_FadeOutAndRelease(object, DAT_143787dd0);
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), object, &fieldObject->unk20, value, 0x10, 0);
    BSSoundHandle_SetObjectToFollow(object, subject);
    BSSoundHandle_Play(object);
}

void TESAudio_PlayWeaponFireSounds(Source_140c8da20* source, Subject_140c8da20* subject,
                   Object_140c8da20* first, Object_140c8da20* second)
{
    float scale = BSTimer_fGlobalTimeMultiplierTarget;
    float factor = VATS_GetUpdateMult(DAT_1458e2a30, 0) * scale;
    float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &subject->unkA0);

    Object_140c8da20* fieldObject;
    bool high;
    if (source->highTarget && factor <= source->threshold)
    {
        fieldObject = source->highTarget;
        high = true;
    }
    else
    {
        fieldObject = source->lowTarget;
        high = false;
    }

    if (fieldObject)
        Apply_140c8da20(first, fieldObject, subject, value);

    if (high)
        return;

    Object_140c8da20* secondaryField = BGSSoundKeywordMapping_GetReverbDescriptor(source, TESAudio_QCurrentReverbClass());
    if (!secondaryField)
    {
        if (!TESAudio_QCurrentSpaceIsExterior())
            return;
        secondaryField = source->fallbackTarget;
        if (!secondaryField)
            return;
    }
    Apply_140c8da20(second, secondaryField, subject, value);
}
}   // namespace f4m_140c8da20

// @f4 0x140c8e500
// TESAudio::RegisterRepeaterRef   tesaudio.cpp:2848
namespace f4m_140c8e510 {
class BGSSoundDescriptorForm;
class TESSound : public TESForm {
public:
  char boundAnimObjectFields[0x48];
  BGSSoundDescriptorForm *pDescriptor;
  struct {
    float MinDelay, MaxDelay;
    bool Stackable;
  } RepeatData;
};
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0xa0];
  struct {
    char transform[0x20];
    TESForm *pObjectReference;
  } data;
  RefHandle GetHandle() throw(); // Q14: no unwind from this call
};

class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
  bool
  FadeOutAndRelease(unsigned short) throw(); // Q14: no unwind from this call
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned,
                 unsigned) throw(); // Q14: no unwind from this call
}
namespace BSRandom {
float Float(float, float) throw(); // Q14: no unwind from this call
}
extern void *op_new(size_t) throw(); // Q14: no unwind from this call
namespace TESAudio {
namespace {
struct RepeaterData {
  volatile long refCount;
  BSSoundHandle soundHandle;
  TESSound *sound;
  float delay;
  RepeaterData(TESSound *marker, float interval) throw()
      : refCount(0), sound(marker), delay(interval) {}
  ~RepeaterData() throw() {
    if (soundHandle.iSoundID != ~0u)
      soundHandle.FadeOutAndRelease(500);
  }
  static void *operator new(size_t size) throw() { return op_new(size); }
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
} // namespace
} // namespace TESAudio
using namespace TESAudio;
extern void *BSTSmartPointer_op_assign(void *,
                           void *) throw(); // Q14: no unwind from this call
struct RepeaterPtr {
  RepeaterData *ptr;
  RepeaterPtr() throw() : ptr(0) {}
  ~RepeaterPtr() throw() {
    if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
      RepeaterData *data = ptr;
      data->~RepeaterData();
      RepeaterData::operator delete(data);
    }
  }
};
struct RepeaterEntry {
  unsigned key;
  RepeaterData *value;
  RepeaterEntry *next;
};
struct RepeaterTable {
  unsigned flags, capacity, freeCount, lastFree;
  RepeaterEntry *sentinel;
  void *allocator;
  RepeaterEntry *entries;
  RepeaterEntry *Find(unsigned hash, const unsigned &key) throw() {
    RepeaterEntry *found = 0;
    if (entries) {
      RepeaterEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(unsigned hash, const unsigned &key, RepeaterData *&data) throw() {
    RepeaterEntry *entry = Find(hash, key);
    bool valid = entry != 0;
    if (valid)
      data = entry->value;
    return valid;
  }
};
extern RepeaterTable DAT_1437881c8;
extern bool BSTScatterTableKernel_SetAt(void *, void *, unsigned, void *, void *,
                          void *) throw(); // Q14: no unwind from this call
extern void BSTScatterTableBase_Rehash(void *) throw(); // Q14: no unwind from this call
namespace TESAudio {
// src: PC_PDB_2019 0x140c8e510
void RegisterRepeaterRef(TESObjectREFR &arMarkerRef) {
  TESSound *sound = static_cast<TESSound *>(arMarkerRef.data.pObjectReference);
  if (!sound || sound->cFormType != 0x12 ||
      (sound->RepeatData.MinDelay == 0 && sound->RepeatData.MaxDelay == 0) ||
      !sound->pDescriptor)
    return;
  RefHandle markerHndl = arMarkerRef.GetHandle();
  RepeaterPtr spdata;
  unsigned hash;
  BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
  RepeaterData *data;
  if (DAT_1437881c8.GetAt(hash, markerHndl.value, data)) {
    RepeaterData *value = data;
    if (value) {
      _InterlockedIncrement(&value->refCount);
      spdata.ptr = value;
      return;
    }
  }
  float delay =
      BSRandom::Float(sound->RepeatData.MinDelay, sound->RepeatData.MaxDelay);
  BSTSmartPointer_op_assign(&spdata, new RepeaterData(sound, delay));
  unsigned insertHash;
  BSCRC32::GenerateCRC(insertHash, markerHndl.value, 0);
  const unsigned hashValue = insertHash;
  struct NoOpPreviousValueFunctor {
  } handler;
  while (!BSTScatterTableKernel_SetAt(&DAT_1437881c8, DAT_1437881c8.entries, hashValue,
                        &markerHndl, &spdata, &handler))
    BSTScatterTableBase_Rehash(&DAT_1437881c8);
}
} // namespace TESAudio
}   // namespace f4m_140c8e510

// @f4 0x140c915d0
// <lambda_b8533e123c19b201f44378bca55b9501>::operator()   tesaudio.cpp:1836
namespace f4m_140c915e0 {
// src: PC_PDB_2019 0x140c915e0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BGSSoundCategory : public TESForm
{
public:
	char cPad20[0x4c - sizeof(TESForm)];
	float fCurrentMult;   // 0x4c  guess: name from use
};

class BGSSoundCategorySnapshot
{
public:
	float GetCategoryMult(BGSSoundCategory* apCategory) const;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline bool SetAtImpl(unsigned int uiHash, const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel_SetAt_2(this, this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			BSTScatterTableBase_Rehash_2(this);
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue, Key akHashKey)
	{
		return SetAtImpl(this->GetHash(akHashKey), akKey, akValue);
	}

};

namespace TESAudio
{
	namespace
	{
		struct SnapTransitionData
		{
			float fStep;     // guess: name from use
			float fTarget;   // guess: name from use
		};
	}
}

typedef BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> SnapEntry;
typedef BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<SnapEntry>, 8> SnapTraits;
typedef BSTScatterTableBase<SnapTraits> SnapTable;

extern SnapTable DAT_143788018;

// BSTScatterTableKernel<...SnapTransitionData...>::SetAt<NoOpPreviousValueFunctor> (the value type is file-local)
bool BSTScatterTableKernel_SetAt_2(BSTScatterTableKernel<SnapTraits>* apThis, SnapEntry* apEntries, unsigned int auiHash, BGSSoundCategory* const& akKey, const TESAudio::SnapTransitionData& akValue, BSTScatterTableKernel<SnapTraits>::NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...SnapTransitionData...>::Rehash
void BSTScatterTableBase_Rehash_2(BSTScatterTableBase<SnapTraits>* apThis);
extern const float DAT_142c48d60;   // 1.0f

struct lambda_b8533e123c19b201f44378bca55b9501
{
	BSContainer::ForEachResult operator()(TESForm* apForm) const;

	BGSSoundCategorySnapshot*& rpSnapshot;
	const float& rfTime;
};

// src: PC_PDB_2019 0x140c915e0
BSContainer::ForEachResult lambda_b8533e123c19b201f44378bca55b9501::operator()(TESForm* apForm) const
{
	bool bDeleted = (apForm->iFormFlags >> 5) & 1;
	if (!bDeleted)
	{
		BGSSoundCategory* pcat = static_cast<BGSSoundCategory*>(apForm);
		float fMult = rpSnapshot ? rpSnapshot->GetCategoryMult(pcat) : DAT_142c48d60;
		if (static_cast<BGSSoundCategory*>(apForm)->fCurrentMult != fMult)
		{
			TESAudio::SnapTransitionData newData;
			// __restrict (project rules allow it): tells cl the newData stores cannot alias the captured time,
			// so the post-RA scheduler hoists the fTarget store above subss/divss like the game.
			const float* __restrict pfTime = &rfTime;
			newData.fStep = (fMult - static_cast<BGSSoundCategory*>(apForm)->fCurrentMult) / *pfTime;
			newData.fTarget = fMult;
			DAT_143788018.SetAt(pcat, newData, static_cast<BGSSoundCategory*>(apForm));
		}
	}
	return BSContainer::kContinue;
}
}   // namespace f4m_140c915e0

// @f4 0x140c91bc0
// <lambda_b8ce10882cabfc6ba6079006b52f6bde>::operator()   tesaudio.cpp:2272
namespace f4m_140c91bd0 {
struct AudioRefPoint_140c91bd0 {
    float x;
    float y;
    float z;
};

struct AudioObject_140c91bd0 {
    void** vtbl;
    char pad08[0xc8];
    float x;
    float y;
    float z;
};

struct AudioShape_140c91bd0;

extern "C" float lambda_804b1305_op_call(void* context, AudioShape_140c91bd0* shape);

class AudioFunctor_140c91bd0 {
public:
    void* context;
    const AudioRefPoint_140c91bd0* refPoint;
    const float* limit;

    bool operator()(AudioObject_140c91bd0* obj) const;
};

// src: PC_PDB_2019 0x140c91bd0
bool AudioFunctor_140c91bd0::operator()(AudioObject_140c91bd0* obj) const
{
    float distance;
    AudioShape_140c91bd0* shape = (AudioShape_140c91bd0*)((void* (__fastcall*)(AudioObject_140c91bd0*))obj->vtbl[0x5c])(obj);
    if (shape) {
        distance = lambda_804b1305_op_call(context, shape);
    }
    else {
        __m128 delta;
        delta.m128_f32[0] = refPoint->x - obj->x;
        delta.m128_f32[1] = refPoint->y - obj->y;
        delta.m128_f32[2] = refPoint->z - obj->z;
        __m128 squared = _mm_mul_ps(delta, delta);
        __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
        squared = _mm_add_ss(squared, shuffled);
        shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
        squared = _mm_add_ss(squared, shuffled);
        distance = _mm_cvtss_f32(_mm_shuffle_ps(squared, squared, 0));
    }
    return distance <= *limit;
}
}   // namespace f4m_140c91bd0
