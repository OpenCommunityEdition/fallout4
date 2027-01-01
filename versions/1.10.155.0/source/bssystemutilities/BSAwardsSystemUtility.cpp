#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d1d0
// BSAwardsSystemUtility::~BSAwardsSystemUtility   bsawardssystemutility.cpp:22
namespace f4m_14292d1e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430a2158[];
}

void BSAwardsSystemUtility_dtor(void* self)
{
    *(void**)self = DAT_1430a2158;
}
}   // namespace f4m_14292d1e0

// @f4 0x14292d1f0
// BSAwardsSystemUtility::BSAwardsSystemUtility   bsawardssystemutility.cpp:15
namespace f4m_14292d200 {
struct DispatchObject14292d200 { const void* dispatch; };
extern const char DAT_1430a2158[];

DispatchObject14292d200* BSAwardsSystemUtility_ctor(DispatchObject14292d200* self)
{
    self->dispatch = DAT_1430a2158;
    return self;
}
}   // namespace f4m_14292d200

// @f4 0x14292d210
// BSAwardsSystemUtility::DoInitialize   bsawardssystemutility.cpp:29
namespace f4m_14292d220 {
class BSAwardsSystemUtility {
public:
    virtual void DoInitialize();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoInitialize()
{
}
}   // namespace f4m_14292d220

// @f4 0x14292d220
// BSAwardsSystemUtility::DoClearAward   bsawardssystemutility.cpp:43
namespace f4m_14292d230 {
class BSAwardsSystemUtility {
public:
    virtual void DoClearAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoClearAward(int id)
{
}
}   // namespace f4m_14292d230

// @f4 0x14292d230
// BSAwardsSystemUtility::DoDestroy   bsawardssystemutility.cpp:36
namespace f4m_14292d240 {
class BSAwardsSystemUtility {
public:
    virtual void DoDestroy();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoDestroy()
{
}
}   // namespace f4m_14292d240

// @f4 0x14292d240
// BSAwardsSystemUtility::DoRegister   bsawardssystemutility.cpp:50
namespace f4m_14292d250 {
class BSSteamAwardsSystemUtility {
public:
    virtual void DoRegister();
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSSteamAwardsSystemUtility::DoRegister()
{
}
}   // namespace f4m_14292d250

// @f4 0x14292d250
// BSAwardsSystemUtility::DoUnlockAward   bsawardssystemutility.cpp:59
namespace f4m_14292d260 {
class BSAwardsSystemUtility {
public:
    virtual void DoUnlockAward(int id);
};

// src: RTTI identifies the owner. The modding community documents this BSAwardsSystemUtility slot.
void BSAwardsSystemUtility::DoUnlockAward(int id)
{
}
}   // namespace f4m_14292d260

// @f4 0x14292d260
// BSAwardsSystemUtility::DoGetUltimateAwardEarned   bsawardssystemutility.cpp:67
namespace f4m_14292d270 {
class BSAwardsSystemUtility;

bool BSAwardsSystemUtility_DoGetUltimateAwardEarned(const BSAwardsSystemUtility*)
{
    return false;
}
}   // namespace f4m_14292d270

// @f4 0x14292d270
// BSAwardsSystemUtility::`scalar deleting destructor'
namespace f4m_14292d280 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAwardsSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSAwardsSystemUtility
{
public:
	virtual ~BSAwardsSystemUtility() {}

	void* BSAwardsSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSAwardsSystemUtility::BSAwardsSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSAwardsSystemUtility::~BSAwardsSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d280
