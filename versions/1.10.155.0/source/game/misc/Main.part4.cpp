#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d48500
// MovementControllerSetDescriptions::~MovementControllerSetDescriptions
namespace f4m_140d48510 {
void BSTArray_dtor(void* storage);
void BSTArray_dtor_2(void* storage);
void BSTArray_dtor_3(void* storage);
void BSTArray_dtor_4(void* storage);

struct StorageRegistry;
extern StorageRegistry* DAT_145aa4728;
extern void* DAT_145ac6110;
extern void* DAT_145ac6118;
extern void* DAT_145ac6120;
extern void* DAT_145ac6128;
extern void* DAT_145ac6130;
extern void* DAT_145ac6138;
extern void* DAT_145ac6140;
extern void* DAT_145ac6148;
extern void* DAT_145ac6150;
extern void* DAT_145ac6158;
extern void* DAT_145ac6160;
extern void* DAT_145ac6168;
extern void* DAT_145ac6170;
extern void* DAT_145ac6178;
extern void* DAT_145ac6180;
extern void* DAT_145ac6188;
extern void* DAT_145ac6190;
extern void* DAT_145ac6198;
extern void* DAT_145ac61a0;
extern void* DAT_145ac61a8;
extern void* DAT_145ac61b0;
extern void* DAT_145ac61b8;
extern void* DAT_145ac61c0;
extern void* DAT_145ac61c8;

struct SmallStoragePair {
    uint8_t first[0x50];
    uint8_t second[0x110];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_3(second);
        BSTArray_dtor_4(first);
    }
};

template<size_t TailSize>
struct LargeStoragePair {
    uint8_t first[0x110];
    uint8_t second[TailSize];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_2(second);
        BSTArray_dtor(first);
    }
};

struct StorageRegistry {
    uint8_t unknown00[8];
    SmallStoragePair small[4];
    LargeStoragePair<0x538> group4;
    LargeStoragePair<0x510> group5;
    LargeStoragePair<0x530> group6;
    LargeStoragePair<0x530> group7;
    LargeStoragePair<0x528> group8;
    LargeStoragePair<0x518> group9;
    LargeStoragePair<0x510> group10;
    LargeStoragePair<0x510> group11;
    LargeStoragePair<0x520> group12;
    LargeStoragePair<0x518> group13;
    LargeStoragePair<0x518> group14;
    LargeStoragePair<0x538> group15;
    LargeStoragePair<0x538> group16;
    LargeStoragePair<0x518> group17;
    LargeStoragePair<0x518> group18;
    LargeStoragePair<0x510> group19;
    LargeStoragePair<0x510> group20;
    LargeStoragePair<0x410> group21;
    LargeStoragePair<0x410> group22;
    LargeStoragePair<0x410> group23;
};

// src: clears the active storage pointers and releases both containers of each group in reverse order.
void ReleaseStorageGroups(StorageRegistry* registry) {
    registry->group23.Clear(DAT_145ac61c8);
    registry->group22.Clear(DAT_145ac61c0);
    registry->group21.Clear(DAT_145ac61b8);
    registry->group20.Clear(DAT_145ac61b0);
    registry->group19.Clear(DAT_145ac61a8);
    registry->group18.Clear(DAT_145ac61a0);
    registry->group17.Clear(DAT_145ac6198);
    registry->group16.Clear(DAT_145ac6190);
    registry->group15.Clear(DAT_145ac6188);
    registry->group14.Clear(DAT_145ac6180);
    registry->group13.Clear(DAT_145ac6178);
    registry->group12.Clear(DAT_145ac6170);
    registry->group11.Clear(DAT_145ac6168);
    registry->group10.Clear(DAT_145ac6160);
    registry->group9.Clear(DAT_145ac6158);
    registry->group8.Clear(DAT_145ac6150);
    registry->group7.Clear(DAT_145ac6148);
    registry->group6.Clear(DAT_145ac6140);
    registry->group5.Clear(DAT_145ac6138);
    registry->group4.Clear(DAT_145ac6130);
    registry->small[3].Clear(DAT_145ac6128);
    registry->small[2].Clear(DAT_145ac6120);
    registry->small[1].Clear(DAT_145ac6118);
    registry->small[0].Clear(DAT_145ac6110);
    DAT_145aa4728 = 0;
}
}   // namespace f4m_140d48510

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
