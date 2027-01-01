#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140f9a8a0
// BGShkMatFadeController::`scalar deleting destructor'
namespace f4m_140f9a8b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* BGShkMatFadeController_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f9a8b0

// @f4 0x140f9a910
// BSTDerivedCreator<BGShkMatFadeController,BShkNonTransformController>::Create   bstcreatefactory.h:110
namespace f4m_140f9a920 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (stand-in layouts)
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    uint32_t uiSource;
    void* spTarget;
    BShkNonTransformController() : uiSource(0), spTarget(0) {}
};

class BGShkMatFadeController : public BShkNonTransformController {
public:
    float fFade;
    BGShkMatFadeController() : fFade(3.402820018375656e+38f) {}
    virtual ~BGShkMatFadeController();
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
};

template <class T, class B>
struct BSTDerivedCreator {
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x140f9a920
template <class T, class B>
B* BSTDerivedCreator<T, B>::Create() const {
    return new T();
}

template BShkNonTransformController* BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Create() const;
}   // namespace f4m_140f9a920

// @f4 0x140f9a9a0
// BGShkMatFadeController::QAVObjectTarget   bgshkmatfadecontroller.cpp:92
namespace f4m_140f9a9b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGShkMatFadeController_QAVObjectTarget(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140f9a9b0

// @f4 0x140f9a9b0
// BGShkMatFadeController::Reset   bgshkmatfadecontroller.cpp:89
namespace f4m_140f9a9c0 {
// BGShkMatFadeController_Reset: stores a constant dword at offset 0x18.
// src: reasoned â€” immediate dword store shape.
struct Self140f9a9c0 { void* f00; void* f08; void* f10; int value; };
void BGShkMatFadeController_Reset(Self140f9a9c0* self) { self->value = 0x7f7fffee; }
}   // namespace f4m_140f9a9c0

// @f4 0x142be7f50
// `dynamic atexit destructor for 'registerFadeController''
namespace f4m_142be7f60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142ce9a90;
extern void* registerFadeController_f;

void destroy_registerFadeController()
{
    registerFadeController_f = &DAT_142ce9a90;
}
}   // namespace f4m_142be7f60
