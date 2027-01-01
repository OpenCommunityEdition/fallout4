#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x14204fd80
// BSUIScaleformData::SendUIScaleformEvent   bsuimessagedata.cpp:136
namespace f4m_14204fd90 {
class BSFixedString;
namespace Scaleform {
namespace GFx {
class Event;
}
}

enum UI_MESSAGE_TYPE { kScaleformEvent = 5 };

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" __declspec(thread) uint32_t etMemContextS;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

private:
    char messageData[0x10];
};

class IUIMessageData : public UIMessage {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class BSUIScaleformData : public IUIMessageData {
public:
    BSUIScaleformData() : event(nullptr) {}
    virtual ~BSUIScaleformData();
    static void SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event);

private:
    Scaleform::GFx::Event* event;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& data);
};

extern "C" UIMessageQueue* DAT_1458d0ac8;

// src: PC_PDB_2019 0x14204fd90
void BSUIScaleformData::SendUIScaleformEvent(const BSFixedString& menu, Scaleform::GFx::Event* event)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    if (DAT_1458d0ac8) {
        std::unique_ptr<BSUIScaleformData> data(new BSUIScaleformData);
        if (data) {
            data->event = event;
            DAT_1458d0ac8->AddMessage(menu, kScaleformEvent, data);
        }
    }
}
}   // namespace f4m_14204fd90
