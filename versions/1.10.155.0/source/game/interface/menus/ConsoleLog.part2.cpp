#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>
#include <memory>

// @f4 0x141262f40
// ConsoleLog::AddString   consolelog.cpp:142
namespace f4m_141262f50 {
class BSFixedString;
class DynamicMemoryManagementPol;

template <class T, int N, class Pol> class BSStringT {
public:
  bool Set(const T *apString, unsigned __int64 auiMaxLen);
  BSStringT &operator+=(const T *apString);
  const T *c_str() const { return pString ? pString : ""; }
  unsigned int Length() const { return sLen == 0xffff ? (unsigned int)strlen(pString) : sLen; }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0 };

class UIMessage {
public:
  virtual ~UIMessage();
  void *menu;
  UI_MESSAGE_TYPE type;
};
class IUIMessageData : public UIMessage {};
class ConsoleData : public IUIMessageData {
public:
  int eDataType;
};

class UIMessageDataFactory {
public:
  template <class T> static std::unique_ptr<T> CreateT();
};

class UIMessageQueue {
public:
  template <class T> void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T> &aspMessage);
};
extern UIMessageQueue *DAT_1458d0ac8;

namespace InterfaceStrings {
const BSFixedString &QConsole();
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

extern BSSpinLock AddStringLock;

class ConsoleLog {
public:
  void AddString(const char *apString);

  void *singleton;
  BSStringT<char, -1, DynamicMemoryManagementPol> Buffer;
  bool bUseConsoleOverlay;
};

// src: PC_PDB_2019 0x141262f50
void ConsoleLog::AddString(const char *apString)
{
  BSAutoLock<BSSpinLock> lock(AddStringLock);
  MemoryContext context(0x42);
  if (apString && *apString) {
    if (!Buffer.sLen) {
      std::unique_ptr<ConsoleData> pdata = UIMessageDataFactory::CreateT<ConsoleData>();
      pdata->eDataType = 0;
      UIMessageQueue *pQueue = DAT_1458d0ac8;
      pQueue->AddMessage(InterfaceStrings::QConsole(), UI_MESSAGE_UPDATE, pdata);
    }
    unsigned int uiLen = (unsigned int)strlen(apString);
    if (uiLen) {
      unsigned int uiTotal = Buffer.Length() + uiLen;
      if (uiTotal < 0xfffe) {
        if (uiTotal >= Buffer.sMaxLen)
          Buffer.Set(Buffer.c_str(), uiTotal * 2);
        Buffer += apString;
      }
    }
  }
}
}   // namespace f4m_141262f50
