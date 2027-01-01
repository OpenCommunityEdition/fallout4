#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x14204f8e0
// BSUIMessageData::SendUIStringUIntMessage   bsuimessagedata.cpp:70
namespace f4m_14204f8f0 {
// src: PC_PDB_2019 0x14204f8f0

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};

template <class T, int A, class P>
class BSStringT;
class DynamicMemoryManagementPol;

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* DAT_1458d0ac8;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSUIMessageData::SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, const BSFixedString& arFixedString, unsigned int auiData)
{
    MemoryContextScope Context(0x42);
    if (DAT_1458d0ac8) {
        BSUIMessageData* p = new BSUIMessageData;
        std::unique_ptr<BSUIMessageData> pdata(p);
        p->FixedString = arFixedString;
        p->uiData = auiData;
        DAT_1458d0ac8->AddMessage(arMenuName, aeType, pdata);
    }
}
}   // namespace f4m_14204f8f0
