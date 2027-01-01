#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x14204fa10
// BSUIMessageData::SendUIStringFloatMessage   bsuimessagedata.cpp:88
namespace f4m_14204fa20 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
private:
    const char* data;
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;
protected:
    UIMessage();
private:
    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern UIMessageQueue* DAT_1458d0ac8;
extern __declspec(thread) unsigned int etMemContextS;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int replacement) : previous(etMemContextS) {
        etMemContextS = replacement;
    }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

class BSUIMessageData : public UIMessage {
public:
    BSUIMessageData() : argument(0) { value.integer = 0; }
    virtual ~BSUIMessageData();
    virtual void* GetData();
    virtual const void* GetData() const;
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* ptr) { MemoryManager::GetSingleton().Deallocate(ptr, false); }

    static void SendUIStringFloatMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                         const BSFixedString& text, float number);
private:
    void* argument;
    BSFixedString string;
    union {
        unsigned int integer;
        float number;
        void* pointer;
    } value;
};
static_assert(sizeof(BSUIMessageData) == 0x30, "UI message allocation layout");

// src: PC_PDB_2019 0x14204fa20
void BSUIMessageData::SendUIStringFloatMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type,
                                               const BSFixedString& text, float number) {
    ScopedMemoryContext memoryContext(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* data = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> message(data);
        data->string = text;
        data->value.number = number;
        DAT_1458d0ac8->AddMessage(menu, type, message);
    }
}
}   // namespace f4m_14204fa20
