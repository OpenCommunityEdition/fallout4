#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141884700
// hknpEaseConstraintsAction::loosenConstraints   hknpeaseconstraintsaction.cpp:172
namespace f4m_141884710 {
// src: reasoned layout from this function
struct Object_141884710 {
    char unk00[0x28];
    float scale;      // 28
    float offset;     // 2c
    char data[8];     // 30
};

void* hknpEaseConstraintsAction_loosenConstraints(void* source, void* data);

// src: reasoned; resets scale to -1 and offset to 0, then fills the +0x30 data from the source. Name unknown.
void* hknpEaseConstraintsAction_loosenConstraints_2(Object_141884710* object, void* source)
{
    object->scale = -1.0f;
    object->offset = 0.0f;
    return hknpEaseConstraintsAction_loosenConstraints(source, object->data);
}
}   // namespace f4m_141884710

// @f4 0x141884760
// hknpEaseConstraintsAction::getDuration   hknpeaseconstraintsaction.cpp:259
namespace f4m_141884770 {
struct Self141884770 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float hknpEaseConstraintsAction_getDuration(Self141884770* self)
{
    return self->value;
}
}   // namespace f4m_141884770

// @f4 0x141884940
// hknpEaseConstraintsAction::_saveLimits   hknpeaseconstraintsaction.cpp:18
namespace f4m_141884950 {
// Havok types (not in shared headers - Q5 flagged, accepted)

// hkArrayBase<T>: m_data (ptr, 0), m_size (int32, 8), m_capacityAndFlags (int32, 0xC)
template<typename T>
struct hkArrayBase
{
    T*            m_data;
    int32_t       m_size;
    int32_t       m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename T, typename Alloc>
struct hkArray : hkArrayBase<T>
{
};

// hkResult enum for _reserve
struct hkResult
{
    int32_t m_enum;
};

// hkRefPtr<T> - just a raw pointer (offset 0: m_pntr)
template<typename T>
struct hkRefPtr
{
    T* m_pntr;
};

// hkpConstraintData - base of constraint data hierarchy
// vtable at offset 0, getType at vtable slot 4 (offset 0x20)
// Slots: 0=__first_virtual_table_function__, 1=~hkBaseObject, 2=getClassType, 3=~hkReferencedObject, 4=getType
struct hkpConstraintData
{
    void* __vftable;
    int16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    // ... derived fields extend beyond here ...
    virtual void __first_virtual_table_function__() {}
    virtual ~hkpConstraintData() {}
    virtual void* getClassType() const { return nullptr; }
    virtual void __destructor_3__() {}
    virtual int getType() const = 0;
};

// hknpConstraint (PDB layout, size 56)
struct hknpConstraint
{
    char        pad0[8];       // m_bodyIdA + m_bodyIdB
    hkRefPtr<hkpConstraintData> m_data;  // offset 8
    // ... rest not needed for this function ...
};

// hknpArrayAction (base of hknpEaseConstraintsAction)
struct hknpArrayAction
{
    char pad0[40];  // base class fields up to offset 40
};

// hknpEaseConstraintsAction (PDB layout, size 80)
struct hknpEaseConstraintsAction : hknpArrayAction
{
    float  m_duration;         // offset 40
    float  m_timePassed;       // offset 44
    char   pad48[32];          // m_constraintIds + m_originalLimits

    static void _saveLimits(hkArray<float, hkContainerHeapAllocator>& dst, hknpConstraint const& constraint);
};

// hkArrayUtil::_reserve
extern "C" void hkArrayUtil_reserve(
    hkResult* result,
    const void* allocator,
    hkArray<float, hkContainerHeapAllocator>* array,
    int newSize,
    int elementSize);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// src: PC_PDB_2019 0x141884950
void hknpEaseConstraintsAction::_saveLimits(
    hkArray<float, hkContainerHeapAllocator>& dst,
    hknpConstraint const& constraint)
{
    hkpConstraintData* m_pntr = constraint.m_data.m_pntr;
    int type = m_pntr->getType();

    if (type != 2)
    {
        if (type == 7)
        {
            __int64 m_size = dst.m_size;
            int needed = (int)m_size + 5;
            int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
            if (capacity < needed)
            {
                int doubled = capacity * 2;
                if (needed < doubled)
                    needed = doubled;
                hkResult result;
                hkArrayUtil_reserve(
                    &result,
                    hkContainerHeapAllocator_s_alloc,
                    &dst,
                    needed,
                    4);
            }
            dst.m_size += 5;
            float* m_data = dst.m_data;
            m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x15C);
            m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0x17C);
            m_data[m_size + 2] = *(float*)((uint8_t*)m_pntr + 0x178);
            m_data[m_size + 3] = *(float*)((uint8_t*)m_pntr + 0x13C);
            m_data[m_size + 4] = *(float*)((uint8_t*)m_pntr + 0x138);
        }
    }
    else
    {
        __int64 m_size = dst.m_size;
        int needed = (int)m_size + 2;
        int capacity = dst.m_capacityAndFlags & 0x3FFFFFFF;
        if (capacity < needed)
        {
            int doubled = capacity * 2;
            if (needed < doubled)
                needed = doubled;
            hkResult result;
            hkArrayUtil_reserve(
                &result,
                hkContainerHeapAllocator_s_alloc,
                &dst,
                needed,
                4);
        }
        dst.m_size += 2;
        float* m_data = dst.m_data;
        m_data[m_size] = *(float*)((uint8_t*)m_pntr + 0x100);
        m_data[m_size + 1] = *(float*)((uint8_t*)m_pntr + 0xFC);
    }
}
}   // namespace f4m_141884950

// @f4 0x141884cb0
// hknpEaseConstraintsAction::_partiallyRestoreConstraint   hknpeaseconstraintsaction.cpp:102
namespace f4m_141884cc0 {
struct Object
{
    uint8_t pad0[0xfc];
    float mfc;
    float m100;
    uint8_t pad104[0x34];
    float m138;
    float m13c;
    uint8_t pad140[0x1c];
    float m15c;
    uint8_t pad160[0x18];
    float m178;
    float m17c;
};

struct Object2
{
    void* m0;
    Object* m8;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct AssertBuf
{
    uint8_t m0[0x20];
    uint8_t m20[0x200];
};

int hkError_messageError(int, const char*, const char*, int);
void* hkErrStream_ctor(void*, void*, int);
void hkErrStream_dtor(void*);
void* hkOstream_op_shift_left(void*, const char*);

int hknpEaseConstraintsAction_partiallyRestoreConstraint(Object2* apArg1, float* apArg2, float apArg3)
{
    Object* constraint = apArg1->m8;
    Object3* vtable = (Object3*)*(void**)constraint;
    int type = ((int (*)(Object*))*(void**)((uint8_t*)vtable + 0x20))(constraint);
    if (type != 2)
    {
        if (type != 7)
        {
            AssertBuf assertBuf;
            hkErrStream_ctor(&assertBuf.m0, &assertBuf.m20, 0x200);
            hkOstream_op_shift_left(&assertBuf.m0, "hknpEaseConstraintsAction does not handle this type of constraint.");
            int result = hkError_messageError(0x2e7f44e3, (const char*)&assertBuf.m20, "Extensions\\Actions\\EaseConstraints\\hknpEaseConstraintsAction.cpp", 0x83);
            if (result == 0)
            {
            }
            else
            {
                __debugbreak();
            }
            hkErrStream_dtor(&assertBuf.m0);
            return 0;
        }
        float value = constraint->m15c;
        float target = apArg2[0];
        constraint->m15c = (target - value) * apArg3 + value;
        value = constraint->m17c;
        target = apArg2[1];
        constraint->m17c = (target - value) * apArg3 + value;
        value = constraint->m178;
        target = apArg2[2];
        constraint->m178 = (target - value) * apArg3 + value;
        value = constraint->m13c;
        target = apArg2[3];
        constraint->m13c = (target - value) * apArg3 + value;
        value = constraint->m138;
        target = apArg2[4];
        constraint->m138 = (target - value) * apArg3 + value;
        return 5;
    }
    float value = constraint->m100;
    float target = apArg2[0];
    constraint->m100 = (target - value) * apArg3 + value;
    value = constraint->mfc;
    target = apArg2[1];
    constraint->mfc = (target - value) * apArg3 + value;
    return 2;
}
}   // namespace f4m_141884cc0

// @f4 0x141885110
// hknpEaseConstraintsAction::`scalar deleting destructor'
namespace f4m_141885120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpEaseConstraintsAction_dtor(void* self);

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

hkObj* target_141885120(hkObj* self, uint32_t flags) {
    hknpEaseConstraintsAction_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141885120

// @f4 0x141885250
// hknpArrayAction::getBodies   hknpaction.h:186
namespace f4m_141885260 {
// Havok physics action types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141885260

struct hknpBodyId
{
    unsigned int m_value; // 0x00
};

template <typename T>
class hkArray
{
public:
    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacityAndFlags; // 0x0c
};

class hknpAction
{
public:
    virtual ~hknpAction();

private:
    void* m_reserved[2]; // 0x08
};

class hknpArrayAction : public hknpAction
{
public:
    virtual void getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const;

private:
    hkArray<hknpBodyId> m_bodyIds; // 0x18
};

void hknpArrayAction::getBodies(const hknpBodyId*& bodiesOut, int& numBodiesOut) const
{
    bodiesOut = (const hknpBodyId*)m_bodyIds.m_data;
    numBodiesOut = m_bodyIds.m_size;
}
}   // namespace f4m_141885260

// @f4 0x141885260
// hknpArrayAction::removeBody   hknpaction.h:192
namespace f4m_141885270 {
struct hknpBodyId
{
	unsigned int unk00;
};

struct BodyIdArray_hy73
{
	hknpBodyId* m_data;
	int m_size;

	int indexOf(hknpBodyId id) const
	{
		for (int i = 0; i < m_size; ++i)
		{
			if (m_data[i].unk00 == id.unk00)
				return i;
		}
		return -1;
	}
};

struct hknpArrayAction
{
	void* unk00;
	void* unk08;
	void* unk10;
	BodyIdArray_hy73 m_bodyIds;

	void removeBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141885270
void hknpArrayAction::removeBody(hknpBodyId bodyId)
{
	for (;;)
	{
		int i = m_bodyIds.indexOf(bodyId);
		if (i == -1)
			return;
		m_bodyIds.m_data[i].unk00 = 0x7fffffff;
	}
}
}   // namespace f4m_141885270
