#include "f4_common.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "NiObject.h"
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <memory>

// @f4 0x140042900
// BGSMod::Attachment::LoadDataT<100>::~LoadDataT<100>
namespace f4m_140042900 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A hundred reference-counted pointers at +8 and one more at +0x338; Attachment_LoadDataT_dtor releases the single one, then the
// hundred last to first.
struct PointerTable42900
{
	void*                  unk000;       // 000
	NiPointer<NiRefObject> m_items[100]; // 008
	void*                  unk328;       // 328
	void*                  unk330;       // 330
	NiPointer<NiRefObject> m_extra;      // 338

	void Attachment_LoadDataT_dtor();
};

void PointerTable42900::Attachment_LoadDataT_dtor()
{
	m_extra.Release();
	NiPointer<NiRefObject>* item = m_items + 100;
	for (int i = 99; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace f4m_140042900
