#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/memory/system/hkmemorysystem.h"

hkMemorySystem::FrameInfo::FrameInfo(int aiValue) : m_solverBufferSize(aiValue) {}

void hkMemorySystem::replaceInstance(hkMemorySystem *apMemorySystem) {
    s_instance = apMemorySystem;
}

hkMemorySystem &hkMemorySystem::getInstance() {
    return *s_instance;
}

hkMemorySystem *hkMemorySystem::getInstancePtr() {
    return s_instance;
}

hkMemorySystem::~hkMemorySystem() {}

void hkMemorySystem::garbageCollectThread(hkMemoryRouter &arMemoryRouter) {}

void hkMemorySystem::garbageCollectShared() {}

void hkMemorySystem::garbageCollect() {
    garbageCollectThread(*hkMemoryRouter::getInstancePtr());
    garbageCollectShared();
}

hkResult hkMemorySystem::setHeapSoftLimit(int aiValue) {
    return hkResult(HK_FAILURE);
}

int hkMemorySystem::getHeapSoftLimit() const {
    return -1;
}

bool hkMemorySystem::solverCanAllocSingleBlock(int aiValue) {
    return true;
}

bool hkMemorySystem::heapCanAllocTotal(int aiValue) {
    return true;
}
