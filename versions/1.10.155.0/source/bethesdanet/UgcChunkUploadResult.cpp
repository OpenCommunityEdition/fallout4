#include "f4_common.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x1425e03a0
// ??1UgcChunkUploadResult@bnet@@QEAA@XZ
namespace f4m_1425e03b0 {
struct Mutex
{
	void impl_Mutex_lock();  // lock
	void impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc DAT_1465a34c0;

struct ScopedLock
{
	explicit ScopedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock)
			lock->mutex.impl_Mutex_lock();
	}
	~ScopedLock()
	{
		if (lock)
			lock->mutex.impl_Mutex_unlock();
	}
	SharedLock* lock;
};

struct Node;
class Owner
{
public:
	virtual void Unk00();
	virtual void Remove(Node* a_node);
};

struct Node
{
	Owner* owner;      // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	SharedLock* lock;  // 20

	void bnet_UgcChunkUploadResult_dtor();
};

void Node::bnet_UgcChunkUploadResult_dtor()
{
	{
		ScopedLock guard(lock);
		if (owner)
			owner->Remove(this);
	}
	SharedLock* l = lock;
	if (_InterlockedDecrement(&l->refCount) <= 0 && l)
	{
		l->Destroy(0);
		DAT_1465a34c0(l);
	}
}
}   // namespace f4m_1425e03b0

// @f4 0x1425e0420
// ?UploadNextChunk@UgcChunkUploadResult@bnet@@QEAA?AW4BNetError@2@PEBE_K@Z
namespace f4m_1425e0430 {
struct Lockable_1425e0430
{
    uint8_t pad00[0x10];
    uint8_t lock[0x10];         // 0x10
};

void impl_Mutex_lock(void* lock);
void impl_Mutex_unlock(void* lock);

struct Guard_1425e0430
{
    Lockable_1425e0430* owner;
    explicit Guard_1425e0430(Lockable_1425e0430* o) : owner(o) { if (owner) impl_Mutex_lock(owner->lock); }
    ~Guard_1425e0430() { if (owner) impl_Mutex_unlock(owner->lock); }
};

struct Target_1425e0430
{
    virtual uint64_t Invoke(uint64_t a, uint64_t b);
};

struct Obj_1425e0430
{
    Target_1425e0430* target;   // 0x00
    uint8_t pad08[0x18];
    Lockable_1425e0430* owner;  // 0x20

    uint64_t bnet_UgcChunkUploadResult_UploadNextChunk(uint64_t a, uint64_t b);
};

uint64_t Obj_1425e0430::bnet_UgcChunkUploadResult_UploadNextChunk(uint64_t a, uint64_t b)
{
    Guard_1425e0430 guard(owner);
    if (target)
        return target->Invoke(a, b);
    return 0x17000000000002ull;
}
}   // namespace f4m_1425e0430
