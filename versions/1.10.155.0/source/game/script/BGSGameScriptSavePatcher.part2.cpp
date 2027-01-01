#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141353a60
// GameScript::SavePatcher::~SavePatcher   bgsgamescriptsavepatcher.cpp:17
namespace f4m_141353a70 {
struct DispatchObject141353a70 { const void* dispatch; };
extern const char DAT_142d90fd8[];
void BSScript_ISavePatcherInterface_dtor(DispatchObject141353a70* self);

void GameScript_SavePatcher_dtor(DispatchObject141353a70* self)
{
    self->dispatch = DAT_142d90fd8;
    BSScript_ISavePatcherInterface_dtor(self);
}
}   // namespace f4m_141353a70

// @f4 0x141353a90
// GameScript::SavePatcher::`scalar deleting destructor'
namespace f4m_141353aa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSScript_ISavePatcherInterface_dtor(void* object);

namespace GameScript
{
// src: RTTI (GameScript::SavePatcher, vtable slot 0 is its scalar deleting destructor)
	class SavePatcher
	{
	public:
		virtual ~SavePatcher() { BSScript_ISavePatcherInterface_dtor(this); }

		void* GameScript_SavePatcher_scalar_deleting_destructor(unsigned int flags);
	};

	void* SavePatcher::GameScript_SavePatcher_scalar_deleting_destructor(unsigned int flags)
	{
		this->SavePatcher::~SavePatcher();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			MemoryManager_Deallocate(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_141353aa0
