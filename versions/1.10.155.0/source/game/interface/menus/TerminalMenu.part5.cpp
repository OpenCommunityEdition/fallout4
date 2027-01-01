#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stdlib.h>

// @f4 0x140bca860
// TerminalMenu::OnButtonEventRelease   terminalmenu.cpp:2648
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bca870 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result, const char *name, const Value *args,
                   size_t argCount, bool isDisplayObject) throw();
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();

class Value {
public:
  enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_ConvertBit = 0x80,
                   VTC_TypeMask = VTC_ConvertBit | 0x0f };
  union ValueUnion {
    bool BValue;
    void *pData;
  };
  Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const throw() { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  bool IsDisplayObject() const throw() { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  bool GetBool() const throw() { return mValue.BValue; }
  void ReleaseManagedValue() throw() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args, size_t argCount) throw() {
    return Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args, argCount, IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BSFixedString {
public:
  const char *pString;
  BSFixedString(const char *) throw();
  bool operator==(const BSFixedString &arRHS) const throw() { return pString == arRHS.pString; }
};

namespace InterfaceStrings {
const BSFixedString &QMessageBoxMenu() throw();
const BSFixedString &QTerminalMenu() throw();
} // namespace InterfaceStrings
namespace UserEvents {
const BSFixedString &QAccept() throw();
const BSFixedString &QActivate() throw();
const BSFixedString &QXButton() throw();
} // namespace UserEvents
namespace HackingGame {
void MakeSelection() throw();
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA) throw();
}

extern unsigned DAT_145a66d78;
extern BSFixedString DAT_145a66d70;
extern void QCancel_2_destroy_CancelStr() throw();
static inline const BSFixedString &QCancel() throw() {
  if (!(DAT_145a66d78 & 1)) {
    DAT_145a66d78 |= 1;
    new (&DAT_145a66d70) BSFixedString("Cancel");
    atexit(QCancel_2_destroy_CancelStr);
  }
  return DAT_145a66d70;
}

class UI {
public:
  bool GetMenuOpen(const BSFixedString &aMenuName) throw();
};
enum UI_MESSAGE_TYPE { UI_MESSAGE_UPDATE = 0, UI_MESSAGE_SHOW = 1, UI_MESSAGE_HIDE = 3 };
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &arMenu, UI_MESSAGE_TYPE aeType) throw();
};
extern UI *DAT_1458d0898;
extern UIMessageQueue *DAT_1458d0ac8;
extern void *TerminalMenuUtils_pTerminalObj;
extern bool TerminalMenuUtils_bHolotapeButtonVisible, TerminalMenuUtils_bHolotapeButtonEnabled;
extern unsigned char HackingGame_ucFlags;

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
  void *back() throw() { return static_cast<void **>(data)[size - 1]; }
};

class TerminalMenu {
public:
  enum Mode { MODE_0, MODE_1, MODE_2, MODE_3, MODE_4, MODE_5, MODE_6, MODE_7 };
  char base[0x20];
  Value menuObj;
  char pad40[0x1d0 - 0x40];
  PointerArray stack;
  char pad1e8[0x240 - 0x1d0 - sizeof(PointerArray)];
  int eMode;
  char pad244[0x261 - 0x240 - sizeof(int)];
  bool bActive;

  bool OnButtonEventRelease(const BSFixedString &arUserEvent);
  void UpdateBackButtonText() throw();
  void PopulateList() throw();
  bool OnHolotapeActivate() throw();
  bool IsTextAnimating() throw();
  void SetMode(Mode aeNewMode) throw();
};

// src: PC_PDB_2019 0x140bca870
bool TerminalMenu::OnButtonEventRelease(const BSFixedString &arUserEvent) {
  UI *pUI = DAT_1458d0898;
  bool bHandled = false;
  if (pUI->GetMenuOpen(InterfaceStrings::QMessageBoxMenu())) {
    if (arUserEvent == QCancel()) {
      UIMessageQueue *pQueue = DAT_1458d0ac8;
      pQueue->AddMessage(InterfaceStrings::QMessageBoxMenu(), UI_MESSAGE_HIDE);
      bHandled = true;
    }
  } else if (arUserEvent == QCancel()) {
    if (bActive) {
      if (eMode == MODE_4) {
        menuObj.Invoke("FinishAnimatingText", 0, 0, 0);
        SetMode(MODE_3);
        bHandled = true;
      } else if (stack.size == 0) {
        UIMessageQueue *pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QTerminalMenu(), UI_MESSAGE_HIDE);
        bHandled = true;
      } else if (eMode == MODE_3) {
        TerminalMenuUtils_pTerminalObj = stack.back();
        --stack.size;
        UpdateBackButtonText();
        PopulateList();
        bHandled = true;
      }
    }
  } else if (eMode != MODE_7) {
    if (arUserEvent == UserEvents::QAccept() || arUserEvent == UserEvents::QActivate()) {
      if (eMode == MODE_1) {
        if (IsTextAnimating()) {
          menuObj.Invoke("FinishAnimatingText", 0, 0, 0);
          bHandled = true;
        } else if (eMode == MODE_1) {
          if ((HackingGame_ucFlags & 1) && !(HackingGame_ucFlags & 4)) {
            HackingGame::MakeSelection();
            UIUtils::PlayMenuSound("UITerminalCharEnter");
            bHandled = true;
          }
        }
      } else if (eMode == MODE_2 || eMode == MODE_4) {
        Value result;
        menuObj.Invoke("IsDisplayTextDone", &result, 0, 0);
        if (result.GetBool())
          SetMode(MODE_3);
        else
          menuObj.Invoke("DisplayTextNextPage", 0, 0, 0);
        bHandled = true;
      } else if (eMode == MODE_5) {
        SetMode(MODE_3);
        bHandled = true;
      }
    } else if (arUserEvent == UserEvents::QXButton()) {
      if (TerminalMenuUtils_bHolotapeButtonVisible && TerminalMenuUtils_bHolotapeButtonEnabled)
        bHandled = OnHolotapeActivate();
    }
  }
  return bHandled;
}
}   // namespace f4m_140bca870
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
