#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f8b300
// hknpBallGun::reset   hknpballgun.cpp:189
namespace f4m_141f8b310 {
extern "C" void hknpWorld_removeBodies(void*, void*, int, int);

struct hknpWorld
{
};

struct hknpBodyQueue
{
    int* m0;
    int m8;
    int mc;
    uint8_t pad10[4];
    int m14;
};

struct hknpBallBody
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(int, hknpWorld*);
};

struct hknpBallGun
{
    void hknpBallGun_reset(hknpWorld* world);

    uint8_t pad0[0x28];
    hknpBallBody** m28;
    int m30;
    uint8_t pad34[0x3c];
    hknpBodyQueue* m70;
};

void hknpBallGun::hknpBallGun_reset(hknpWorld* world)
{
    hknpBodyQueue* queue = m70;
    if (queue->m14 == 0)
        return;

    int bodyId;
    do
    {
        bodyId = queue->m0[queue->mc];
        ++queue->mc;
        if (queue->mc == queue->m8)
            queue->mc = 0;
        --queue->m14;

        int lastBody = m30 - 1;
        int64_t bodyIndex = lastBody;
        if (lastBody >= 0)
        {
            do
            {
                hknpBallBody* body = m28[bodyIndex];
                body->vf5(bodyId, world);
                --bodyIndex;
            } while (bodyIndex >= 0);
        }

        hknpWorld_removeBodies(world, &bodyId, 1, 1);
        queue = m70;
    } while (queue->m14 != 0);
}
}   // namespace f4m_141f8b310

// @f4 0x141f8b440
// hknpFirstPersonGun::SweepSphereOut::SweepSphereOut
namespace f4m_141f8b450 {
class hknpFirstPersonGun {
public:
    struct SweepSphereOut {
        SweepSphereOut();
    };
};

// src: PC_PDB_2019 0x141f8b450
hknpFirstPersonGun::SweepSphereOut::SweepSphereOut() {
}
}   // namespace f4m_141f8b450

// @f4 0x141f8b510
// hknpBallGun::operator delete   hknpballgun.h:22
namespace f4m_141f8b520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpBallGun_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f8b520

// @f4 0x141f8b580
// hkQueue<hknpBodyId>::`scalar deleting destructor'
namespace f4m_141f8b590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkQueue_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_141f8b590(void* self, uint32_t flags) {
    hkQueue_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace f4m_141f8b590

// @f4 0x141f8b5d0
// hknpBallGun::`scalar deleting destructor'
namespace f4m_141f8b5e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBallGun_dtor(void* self);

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

hkObj* target_141f8b5e0(hkObj* self, uint32_t flags) {
    hknpBallGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f8b5e0

// @f4 0x141f8b660
// hkQueue<hknpBodyId>::enqueue   hkqueue.inl:154
namespace f4m_141f8b670 {
// Havok 2014.1 hknpTypes.h
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

// Havok 2014.1 hkQueue.h / hkQueue.inl

template <typename T>
class hkQueue
{
public:
	void setCapacity(int n);
	void enqueue(const T& element);

private:
	inline void increaseCapacity()
	{
		if (m_capacity == 0)
		{
			setCapacity(8);
		}
		else
		{
			setCapacity(m_capacity * 2);
		}
	}

	T* m_data;
	int m_capacity;
	int m_head;
	int m_tail;
	int m_elementsInUse;
};

// src: PC_PDB_2019 0x141f8b670
template <>
void hkQueue<hknpBodyId>::enqueue(const hknpBodyId& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}

	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}

	m_data[m_tail++] = element;

	m_elementsInUse++;
}
}   // namespace f4m_141f8b670

// @f4 0x141f8b700
// hknpFirstPersonGun::initGun   hknpfirstpersongun.h:94
namespace f4m_141f8b710 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_initGun() {
}
}   // namespace f4m_141f8b710

// @f4 0x141f8b880
// hknpFirstPersonGun::stepGun   hknpfirstpersongun.h:100
namespace f4m_141f8b890 {
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_stepGun() {
}
}   // namespace f4m_141f8b890
