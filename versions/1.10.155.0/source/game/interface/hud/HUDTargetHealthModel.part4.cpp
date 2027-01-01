#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <atomic>
#include <type_traits>
#include <stdlib.h>
#include "BSFixedString.h"
#include "TESForm.h"

// @f4 0x140adb5b0
// <lambda_fc4892b8dd79df846bd920ec7491852e>::operator()   hudtargethealthmodel.cpp:193
namespace f4m_140adb5c0 {
template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (hasValue && Value() == arValue)
			return 1;
		return 0;
	}

	bool SetValueIfDifferent(const T& arValue)
	{
		uint8_t bSame = HasEqualValue(arValue);
		bool bDifferent = bSame == 0;
		if (bDifferent)
		{
			if (hasValue)
			{
				Value() = arValue;
			}
			else
			{
				T* pValue = &Value();
				*pValue = arValue;
				hasValue = true;
			}
		}
		return bDifferent;
	}

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

// Target identity reported by the health meter.
struct TargetValue
{
	TargetValue() {}

	bool operator==(const TargetValue& arOther) const { return uiValue == arOther.uiValue; }

	uint32_t uiValue;
};

struct HUDTargetHealthModel
{
	const void* const* vtable;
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
	uint64_t unk58;
	uint64_t unk60;
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	BSTOptional<TargetValue> kTarget;  // 98
};

struct CachedVisibility
{
	const bool& BSTCachedCalculation_op_call_7();
};

struct TargetValueGetter
{
	TargetValue lambda_bf636fe8_op_call() const;
};

struct UpdateTargetClosure
{
	CachedVisibility* pVisible;
	HUDTargetHealthModel* pModel;
	const TargetValueGetter* pGetTarget;

	bool lambda_fc4892b8_op_call() const;
};

// Refreshes the cached target when the meter is visible; true if it changed.
bool UpdateTargetClosure::lambda_fc4892b8_op_call() const
{
	return pVisible->BSTCachedCalculation_op_call_7() && pModel->kTarget.SetValueIfDifferent(pGetTarget->lambda_bf636fe8_op_call());
}
}   // namespace f4m_140adb5c0
