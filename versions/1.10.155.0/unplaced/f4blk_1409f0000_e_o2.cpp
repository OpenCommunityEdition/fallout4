#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>


// 1.10.163: 0x1409fe698
namespace f4m_1409fe698 {
// src: RTTI PipboyCompanionService and its secondary event sink
// Model the deleting destructor slot shared by both interfaces.
class PipboyCompanionService;
struct CompanionServiceInterface
{
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
    std::aligned_storage<0x190, 8>::type serviceState;
};

struct CompanionEventInterface
{
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
};

// src: PC_PDB_2019 0x1409fe698
template<class Service, class Sink>
class CompanionServiceDispatch : public Service, public Sink
{
public:
    CompanionServiceDispatch() {}
    virtual PipboyCompanionService* FUN_1409fe860(unsigned int flags);
};

template CompanionServiceDispatch<CompanionServiceInterface, CompanionEventInterface>::CompanionServiceDispatch();
}   // namespace f4m_1409fe698

// 1.10.163: 0x1409fe6a4
namespace f4m_1409fe6a4 {
// src: PC_PDB_2019 0x1409fe6a4
class PipboyCompanionService;

// src: RTTI BSCompanionService, modeled at the deleting destructor ABI.
// The service state is opaque up to the secondary virtual table.
template <class T>
class BSCompanionService
{
public:
    virtual void* FUN_1409fe860(unsigned int flags) = 0;

private:
    std::aligned_storage<0x1A0 - sizeof(void*), 8>::type serviceState;
};

// src: reasoned from the event sink's deleting destructor in slot zero
struct EventSinkDeletion
{
    virtual void* FUN_1409fe860(unsigned int flags) = 0;
};

// src: RTTI PipboyCompanionService
// Both base slots dispatch to the same deleting destructor.
template <class T>
class CompanionServiceDeletion : public BSCompanionService<T>, public EventSinkDeletion
{
public:
    CompanionServiceDeletion() {}
    virtual void* FUN_1409fe860(unsigned int flags);
};

template CompanionServiceDeletion<PipboyCompanionService>::CompanionServiceDeletion();
}   // namespace f4m_1409fe6a4
