#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1414d7590
// hkRefCountedProperties::replaceProperty   hkrefcountedproperties.cpp:102
namespace f4m_1414d75a0 {
typedef uint64_t code_t(...);


void hkError_messageWarning(uint32_t a1,uint64_t a2,uint64_t a3,uint32_t a4);
uint64_t * hkErrStream_ctor(uint64_t *a1,int64_t a2,int a3);
void hkErrStream_dtor(uint64_t *a1);
int64_t hkOstream_op_shift_left(int64_t, uint64_t);
int64_t hkOstream_op_shift_left_2(int64_t a1,uint16_t a2);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkRefCountedProperties_replaceProperty(int64_t *a1,short a2,int64_t a3)
{

  int64_t l2;
  int64_t *pl3;
  int i4;
  uint64_t u5;
  int64_t l6;
  int64_t l7;


  uint8_t s238 [32];
  uint8_t s218 [512];
  
  i4 = (int)a1[1] + -1;
  l6 = (int64_t)i4;
  if (i4 >= 0) {
    l7 = l6 << 4;
    do {
      l2 = *a1;
      if (*(short *)(l2 + 8 + l7) == a2) {
        if ((a3 != 0)) {
          HkAddReference((void *)a3);
        }
        pl3 = *(int64_t **)(l2 + l7);
        if ((pl3 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl3);
        }
        *(int64_t *)(l2 + l7) = a3;
      }
      l7 = l7 + -0x10;
      l6 = l6 + -1;
    } while (l6 >= 0);
  }
  hkErrStream_ctor((uint64_t *)(s238),(int64_t)(s218),0x200);
  u5 = hkOstream_op_shift_left((int64_t)(s238),(uint64_t)("Failed to locate key "));
  u5 = hkOstream_op_shift_left_2(u5,a2);
  hkOstream_op_shift_left(u5,(uint64_t)(" among the existing properties!"));
  hkError_messageWarning(0x1d11daed,(uint64_t)(s218),(uint64_t)("Types\\Properties\\hkRefCountedProperties.cpp"),0x70);
                    
  hkErrStream_dtor((uint64_t *)(s238));
}
}   // namespace f4m_1414d75a0

// @f4 0x1414d76f0
// hkRefCountedProperties::accessProperty   hkrefcountedproperties.cpp:121
namespace f4m_1414d7700 {
// Havok 2014.1 hkRefCountedProperties.h
class hkRefCountedProperties
{
public:
	typedef hkUint16 PropertyKey;

	struct Entry
	{
		hkRefPtr<hkReferencedObject> m_object;
		PropertyKey m_key;
		hkUint16 m_flags;
	};

	hkReferencedObject* accessProperty(PropertyKey propertyKey) const;
	__forceinline int getNumKeys() const { return m_entries.getSize(); }
	__forceinline PropertyKey getKey(int idx) const { return m_entries[idx].m_key; }

protected:
	hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x1414d7700
hkReferencedObject* hkRefCountedProperties::accessProperty(PropertyKey propertyKey) const
{
	hkReferencedObject* result = 0;
	const Entry* entries = m_entries.begin();
	for (int k = getNumKeys() - 1; k >= 0; k--)
	{
		if (getKey(k) == propertyKey)
		{
			result = entries[k].m_object;
			break;
		}
	}
	return result;
}
}   // namespace f4m_1414d7700

// @f4 0x1414d7740
// hkRefCountedProperties::addPropertyInternal   hkrefcountedproperties.cpp:49
namespace f4m_1414d7750 {
// Havok 2014.1 hkRefCountedProperties.h, only what this function uses.
class hkRefCountedProperties
{
	public:

		typedef hkUint16 PropertyKey;

		struct Entry
		{
			public:

				enum
				{
					INVALID_PROPERTY_KEY	= (PropertyKey)-1,
				};

				Entry()
				:	m_object(0)
				,	m_key(INVALID_PROPERTY_KEY)
				,	m_flags(0)
				{}

				__forceinline PropertyKey getKey() const			{ return m_key; }
				__forceinline void setKey(PropertyKey newKey)		{ m_key = newKey; }

			public:

				hkRefPtr<hkReferencedObject> m_object;
				PropertyKey m_key;
				hkUint16 m_flags;
		};

	protected:

		enum ReferenceCountHandling
		{
			REFERENCE_COUNT_INCREMENT,
			REFERENCE_COUNT_IGNORE,
		};

		void addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

	protected:

		hkArray<Entry> m_entries;
};

// Replaces the object under a key, or appends a new entry for it.
// src: PC_PDB_2019 0x1414d7750
void hkRefCountedProperties::addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling)
{
	for (int i = m_entries.getSize() - 1; i >= 0; i--)
	{
		Entry& entry = m_entries[i];
		if ( entry.getKey() == propertyKey )
		{
			if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
			{
				entry.m_object = propertyObject;
			}
			else
			{
				entry.m_object = hkRefNew<hkReferencedObject>(propertyObject);
			}
			return;
		}
	}

	Entry& entry = m_entries.expandOne();
	entry.setKey(propertyKey);
	if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
	{
		entry.m_object = propertyObject;
	}
	else
	{
		entry.m_object.setAndDontIncrementRefCount(propertyObject);
	}
}
}   // namespace f4m_1414d7750
