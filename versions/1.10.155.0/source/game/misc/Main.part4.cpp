#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d488c0
// SubtitleManager::~SubtitleManager
namespace f4m_140d488d0 {
struct Object;

struct Member8_Object
{
	char data[0x20];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member28_Object k28;
};

extern unsigned __int64 DAT_1458d0ae0;
unsigned __int64 BSTValueEventSource_dtor(void*);
unsigned __int64 BSTArray_dtor_5(void*);

void SubtitleManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTValueEventSource_dtor(&apThis->k28);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTArray_dtor_5(&apThis->k8);
	unsigned __int64 v1 = r1;
	DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d488d0

// @f4 0x140d48910
// UISaveLoadManager::~UISaveLoadManager   uisaveloadmanager.h:48
namespace f4m_140d48920 {
void Value_ObjectInterface_ObjectRelease(void* objectInterface, void* value, void* data) throw();
void BSScaleformExternalTexture_dtor(void* value) throw();

// src: community, Scaleform GFx::Value; the managed bit lives in bit 6 of the type.
struct ScaleformValue_FUN_142114350
{
    ~ScaleformValue_FUN_142114350() throw() { BSScaleformExternalTexture_dtor(this); }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

struct ScaleformValueInline
{
    ~ScaleformValueInline() throw()
    {
        if (IsManaged())
        {
            Value_ObjectInterface_ObjectRelease(objectInterface, this, value);
            objectInterface = 0;
        }
        type = 0;
    }
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

extern class UISaveLoadManager* DAT_1459da208;

struct Singleton_140d48920
{
    ~Singleton_140d48920() throw() { DAT_1459da208 = 0; }
    void* unknown08;
};

// src: RTTI (class name)
class UISaveLoadManager : public Singleton_140d48920
{
public:
    virtual ~UISaveLoadManager() throw();

    ScaleformValue_FUN_142114350 first;     // 0x10
    ScaleformValueInline second;            // 0x28
};

UISaveLoadManager::~UISaveLoadManager() throw()
{
}
}   // namespace f4m_140d48920

// @f4 0x140d48970
// `anonymous namespace'::VMInitThread::~VMInitThread
namespace f4m_140d48980 {
extern "C" {
    void* imp_CloseHandle[];
    void BSThread_dtor(void* self);
}

struct HandleContainer {
    uint8_t unk00[0x50];
    void* handle;
};

void VMInitThread_dtor(HandleContainer* self) {
    void* handle = self->handle;
    typedef int32_t (__stdcall *CloseHandleFunc)(void*);
    CloseHandleFunc CloseHandle = (CloseHandleFunc)imp_CloseHandle[0];
    
    CloseHandle(handle);
    BSThread_dtor(self);
}
}   // namespace f4m_140d48980

// @f4 0x140d48990
// PlayerCharacter::operator new   playercharacter.h:488
namespace f4m_140d489a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* PlayerCharacter_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140d489a0

// @f4 0x140d489e0
// NiPointer<BSParticleSystemManager>::operator=   nismartpointer.h:155
namespace f4m_140d489f0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d489f0
