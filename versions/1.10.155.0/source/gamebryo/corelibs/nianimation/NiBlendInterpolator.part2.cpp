#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <cmath>

// @f4 0x141c29f60
// NiBlendInterpolator::IsEqual   niblendinterpolator.cpp:882
namespace f4m_141c29f70 {
class NiObject_141c29f70
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(NiObject_141c29f70* other);    // slot 31
};

struct Item_141c29f70 { char data[0x20]; };

bool NiInterpolator_IsEqual(void* self, void* other);
bool NiBlendInterpolator_InterpArrayItem_IsEqual(Item_141c29f70* a, Item_141c29f70* b);

struct Blend_141c29f70
{
    char pad00[0x18];
    uint8_t b18;                    // 0x18
    uint8_t count;                  // 0x19
    uint8_t b1a;                    // 0x1a
    uint8_t b1b;                    // 0x1b
    uint8_t b1c;                    // 0x1c
    uint8_t b1d;                    // 0x1d
    char pad1e[2];
    Item_141c29f70* items;          // 0x20
    NiObject_141c29f70* object;     // 0x28
    float f30;                      // 0x30
    float f34;                      // 0x34

    bool NiBlendInterpolator_IsEqual(Blend_141c29f70* other);
};

bool Blend_141c29f70::NiBlendInterpolator_IsEqual(Blend_141c29f70* other)
{
    if (!NiInterpolator_IsEqual(this, other))
        return false;
    if (count != other->count)
        return false;
    for (uint8_t i = 0; i < count; ++i)
    {
        if (!NiBlendInterpolator_InterpArrayItem_IsEqual(&items[i], &other->items[i]))
            return false;
    }
    if (b18 == other->b18 && f30 == other->f30 && b1a == other->b1a && b1b == other->b1b
        && (!object || object->IsEqual(other->object)) && object == other->object
        && f34 == other->f34 && b1c == other->b1c && b1d == other->b1d)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141c29f70

// @f4 0x141c2a4b0
// NiBlendInterpolator::ComputeNormalizedWeights   niblendinterpolator.cpp:339
namespace f4m_141c2a4c0 {
extern const float DAT_142c4b1f4;
extern const float DAT_142c4b1f0;

struct BlendItem {
  void *interpolator;
  float weight, normalizedWeight;
  signed char priority;
  float easeSpinner, updateTime;
};

struct BlendInterpolator {
  void *vtable;
  unsigned referenceCount;
  void *interpolationState;
  unsigned char flags, capacity, count, singleIndex;
  signed char highPriority, nextPriority;
  BlendItem *items;
  void *singleInterpolator;
  float threshold, singleTime;
  float highSum, nextSum, highEase;
};

extern void NiBlendInterpolator_ComputeNormalizedWeightsFor2(BlendInterpolator *blend);

void NiBlendInterpolator_ComputeNormalizedWeights(BlendInterpolator *blend) {
  if (!(blend->flags & 4))
    return;
  blend->flags &= ~4;
  if (blend->count == 1) {
    blend->items[blend->singleIndex].normalizedWeight = 1.0f;
    return;
  }
  if (blend->count == 2) {
    NiBlendInterpolator_ComputeNormalizedWeightsFor2(blend);
    return;
  }
  if (blend->highSum == DAT_142c4b1f4) {
    blend->highSum = 0.0f;
    blend->nextSum = 0.0f;
    blend->highEase = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (!item.interpolator)
        continue;
      float weighted = item.weight * item.easeSpinner;
      if (item.priority == blend->highPriority) {
        blend->highSum += weighted;
        if (item.easeSpinner > blend->highEase)
          blend->highEase = item.easeSpinner;
      } else if (item.priority == blend->nextPriority) {
        blend->nextSum += weighted;
      }
    }
  }
  float remaining = 1.0f - blend->highEase;
  float sum = blend->highEase * blend->highSum + remaining * blend->nextSum;
  float inverse = sum > 0.0f ? 1.0f / sum : 0.0f;
  for (unsigned char i = 0; i < blend->capacity; ++i) {
    BlendItem &item = blend->items[i];
    if (!item.interpolator)
      continue;
    if (item.priority == blend->highPriority)
      item.normalizedWeight = item.weight * blend->highEase * item.easeSpinner * inverse;
    else if (item.priority == blend->nextPriority)
      item.normalizedWeight = remaining * item.weight * item.easeSpinner * inverse;
    else
      item.normalizedWeight = 0.0f;
  }
  if (blend->threshold > 0.0f) {
    float total = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (item.interpolator && item.normalizedWeight != 0.0f) {
        if (item.normalizedWeight < blend->threshold)
          item.normalizedWeight = 0.0f;
        total += item.normalizedWeight;
      }
    }
    if (total != 1.0f) {
      float scale = total > 0.0f ? 1.0f / total : 0.0f;
      for (unsigned char i = 0; i < blend->capacity; ++i) {
        BlendItem &item = blend->items[i];
        if (item.normalizedWeight != 0.0f)
          item.normalizedWeight *= scale;
      }
    }
  }
  if (blend->flags & 2) {
    unsigned char largest = 0xff;
    float maximum = DAT_142c4b1f0;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      if (blend->items[i].normalizedWeight > maximum) {
        largest = i;
        maximum = blend->items[i].normalizedWeight;
      }
      blend->items[i].normalizedWeight = 0.0f;
    }
    blend->items[largest].normalizedWeight = 1.0f;
  }
}
}   // namespace f4m_141c2a4c0

// @f4 0x141c2ad00
// NiBlendInterpolator::ComputeNormalizedWeightsFor2   niblendinterpolator.cpp:494
namespace f4m_141c2ad10 {
class NiInterpolator : public NiObject {
public:
	float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator {
public:
	struct InterpArrayItem {
		NiInterpolator* m_spInterpolator;
		float m_fWeight;
		float m_fNormalizedWeight;
		char m_cPriority;
		float m_fEaseSpinner;
		float m_fUpdateTime;
	};

	unsigned char m_uFlags;
	unsigned char m_ucArraySize;
	unsigned char m_ucInterpCount;
	unsigned char m_ucSingleIdx;
	char m_cHighPriority;
	char m_cNextHighPriority;
	InterpArrayItem* m_pkInterpArray;
	NiInterpolator* m_pkSingleInterpolator;
	float m_fWeightThreshold;
	float m_fSingleTime;
	float m_fHighSumOfWeights;
	float m_fNextHighSumOfWeights;
	float m_fHighEaseSpinner;

	void ComputeNormalizedWeightsFor2();
};

// src: PC_PDB_2019 0x141c2ad10
void NiBlendInterpolator::ComputeNormalizedWeightsFor2()
{
	InterpArrayItem* pkItem1 = 0;
	InterpArrayItem* pkItem2 = 0;
	for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
		if (m_pkInterpArray[uc].m_spInterpolator != 0) {
			if (pkItem1 == 0) {
				pkItem1 = &m_pkInterpArray[uc];
			} else {
				pkItem2 = &m_pkInterpArray[uc];
				break;
			}
		}
	}

	float fInv;
	float fReal1 = pkItem1->m_fEaseSpinner * pkItem1->m_fWeight;
	float fReal2 = pkItem2->m_fEaseSpinner * pkItem2->m_fWeight;
	if (fReal1 == 0.0f && fReal2 == 0.0f) {
		pkItem1->m_fNormalizedWeight = 0.0f;
		pkItem2->m_fNormalizedWeight = 0.0f;
		return;
	}

	if (pkItem1->m_cPriority > pkItem2->m_cPriority) {
		if (pkItem1->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
			return;
		}
		float fOneMinus = 1.0f - pkItem1->m_fEaseSpinner;
		fInv = 1.0f / (fOneMinus * fReal2 + pkItem1->m_fEaseSpinner * fReal1);
		pkItem1->m_fNormalizedWeight = fReal1 * pkItem1->m_fEaseSpinner * fInv;
		pkItem2->m_fNormalizedWeight = fOneMinus * fReal2 * fInv;
	} else if (pkItem1->m_cPriority < pkItem2->m_cPriority) {
		if (pkItem2->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
			return;
		}
		float fTerm1 = (1.0f - pkItem2->m_fEaseSpinner) * fReal1;
		float fSum = pkItem2->m_fEaseSpinner * fReal2 + fTerm1;
		fInv = 1.0f / fSum;
		pkItem1->m_fNormalizedWeight = fTerm1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * pkItem2->m_fEaseSpinner * fInv;
	} else {
		fInv = 1.0f / (fReal1 + fReal2);
		pkItem1->m_fNormalizedWeight = fReal1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * fInv;
	}

	if (m_uFlags & 2) {
		if (pkItem1->m_fNormalizedWeight < pkItem2->m_fNormalizedWeight) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
		} else {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
		}
	} else if (m_fWeightThreshold > 0.0f) {
		bool bReset = false;
		if (pkItem1->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (pkItem2->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem2->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (bReset) {
			pkItem2->m_fNormalizedWeight = 1.0f;
		}
	}
}
}   // namespace f4m_141c2ad10

// @f4 0x141c2b080
// NiBlendInterpolator::InterpArrayItem::IsEqual   niblendinterpolator.cpp:770
namespace f4m_141c2b090 {
// src: PC_PDB_2019 0x141c2b090 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the destructor and slot 31, IsEqual, with its parameter); the slots this function does not call
// are named by their vtable offsets
// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};

// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiBlendInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
};

// True when kDest blends an equal interpolator with the same weights, priority and ease spinner.
bool NiBlendInterpolator::InterpArrayItem::IsEqual(InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_fWeight != kDest.m_fWeight || m_fNormalizedWeight != kDest.m_fNormalizedWeight ||
        m_cPriority != kDest.m_cPriority || m_fEaseSpinner != kDest.m_fEaseSpinner)
    {
        return false;
    }

    return true;
}
}   // namespace f4m_141c2b090

// @f4 0x141c2b110
// NiBlendInterpolator::GetActiveTimeRangeImpl   niblendinterpolator.cpp:979
namespace f4m_141c2b120 {
struct Interp_141c2b120;
void NiInterpolator_GetActiveTimeRange(Interp_141c2b120* interp, float* a, float* b, int flag);

struct Item_141c2b120
{
    Interp_141c2b120* interp;         // 0x00
    char pad[0x18];
};

struct Blend_141c2b120
{
    char pad00[0x19];
    uint8_t count;                    // 0x19
    uint8_t mode;                     // 0x1a
    uint8_t special;                  // 0x1b
    char pad1c[4];
    Item_141c2b120* items;            // 0x20
    Interp_141c2b120* single;         // 0x28

    Interp_141c2b120* Get(uint8_t i) const
    {
        if (mode == 1 && i == special)
            return single;
        return items[i].interp;
    }

    void NiBlendInterpolator_GetActiveTimeRangeImpl(float& start, float& end);
};

void Blend_141c2b120::NiBlendInterpolator_GetActiveTimeRangeImpl(float& start, float& end)
{
    start = 3.402823466e+38f;
    end = -3.402823466e+38f;
    int n = count;
    for (uint8_t i = 0; i < n; ++i)
    {
        Interp_141c2b120* interp = Get(i);
        if (interp)
        {
            float lo = 0.0f;
            float hi = 0.0f;
            NiInterpolator_GetActiveTimeRange(interp, &lo, &hi, 0);
            start = start < lo ? start : lo;
            end = end > hi ? end : hi;
        }
    }
}
}   // namespace f4m_141c2b120

// @f4 0x142af0fe0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af0ff0 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af0ff0

// @f4 0x142af1000
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af1010 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142af1010
