#include "gamebryo/corelibs/nisystem/niallocator.h"
#include "gamebryo/corelibs/nisystem/niinitoptions.h"

NiInitOptions::NiInitOptions(NiAllocator *pkAllocator) : m_pkAllocator(pkAllocator), m_bAllocatedInternally(false) {}

NiInitOptions::~NiInitOptions() {
    if (m_bAllocatedInternally && m_pkAllocator)
        delete m_pkAllocator;
}

NiAllocator *NiInitOptions::GetAllocator() const {
    return m_pkAllocator;
}
