#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x141db8f20
// bhkMultithreadedSystem::bhkMultithreadedSystem   bhkmultithreadedsystem.cpp:275
namespace f4m_141db8f30 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int manualReset, int initiallySignaled, const char*);

class ThreadPool_141db8f30
{
public:
	ThreadPool_141db8f30* bhkMultithreadedSystem_ctor();

	uint64_t pad00;                              // 0x00
	SettingT<INISettingCollection> iNumThreads;  // 0x08
	uint32_t field20;                            // 0x20
	uint64_t field28;                            // 0x28
	uint64_t field30;                            // 0x30
	void* event;                                 // 0x38
	uint64_t field40;                            // 0x40
};

extern ThreadPool_141db8f30* DAT_1459db6b0;

ThreadPool_141db8f30* ThreadPool_141db8f30::bhkMultithreadedSystem_ctor()
{
	DAT_1459db6b0 = this;
	iNumThreads.SettingT<INISettingCollection>::SettingT("iNumThreads:HAVOK", 7);
	field20 = 0;
	field28 = 0;
	field30 = 0;
	event = CreateEventA(0, 0, 0, 0);
	field40 = 0;
	return this;
}
}   // namespace f4m_141db8f30
