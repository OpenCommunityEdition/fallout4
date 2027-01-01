#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140bb6d40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb6d50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb6d50

// @f4 0x140bb6d90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb6da0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bb6da0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bb6da0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bb6da0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bb6da0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140bb6da0** item)
{
    EntryManager140bb6da0* manager = DAT_1458cd0a0;
    Entry140bb6da0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bb6da0

// @f4 0x140bb7150
// ScopeMenu::~ScopeMenu   scopemenu.cpp:257
namespace f4m_140bb7160 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

char* Interface3D_Renderer_GetByName(char*);
void Interface3D_Renderer_Disable(char*);
void Interface3D_Renderer_Release(char*);
void ImageSpaceModifierInstance_Stop(char*);
uint32_t BSInputEnableLayer_DecRef(char*);
void GameMenuBase_dtor(char*);
extern char DAT_142d24e48[];
extern char DAT_142d24ef8[];
extern char* pPlayer;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScopeMenu_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x48) - 0x48)) = DAT_142d24e48;
    *reinterpret_cast<char**>(((arg0 + 0x48) - 0x38)) = DAT_142d24ef8;
    char* value1 = pPlayer;
    *reinterpret_cast<uint8_t*>((value1 + 0xE01)) &= 0xF7;
    char* result2 = Interface3D_Renderer_GetByName((arg0 + 0x48));
    if (result2 != 0) {
        Interface3D_Renderer_Disable(result2);
        Interface3D_Renderer_Release(result2);
    }
    char* value6 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value6 != 0) {
        ImageSpaceModifierInstance_Stop(value6);
        char* value8 = *reinterpret_cast<char**>((arg0 + 0xF0));
        if (value8 != 0) {
            *reinterpret_cast<char**>((arg0 + 0xF0)) = 0;
            long value9 = _InterlockedDecrement(reinterpret_cast<long*>((value8 + 0x8)));
            if (value9 == 0) {
                char* value10 = *reinterpret_cast<char**>(value8);
                (*reinterpret_cast<void (***)(char*)>(value8))[1](value8);
            }
        }
    }
    char* value15 = *reinterpret_cast<char**>((arg0 + 0xF0));
    if (value15 != 0) {
        long value16 = _InterlockedDecrement(reinterpret_cast<long*>((value15 + 0x8)));
        if (value16 == 0) {
            char* value17 = *reinterpret_cast<char**>(value15);
            (*reinterpret_cast<void (***)(char*)>(value15))[1](value15);
        }
    }
    char* value21 = *reinterpret_cast<char**>((arg0 + 0xE8));
    if (value21 != 0) {
        uint32_t result22 = BSInputEnableLayer_DecRef(value21);
        if (result22 == 0) {
            int value23 = DAT_1438cce00;
            if (value23 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value21, false);
        }
    }
    char* value29 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value29 != 0) {
        long value30 = _InterlockedDecrement(reinterpret_cast<long*>((value29 + 0x8)));
        if (value30 == 0) {
            char* value31 = *reinterpret_cast<char**>(value29);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value29))[0](value29, 1);
        }
    }
    GameMenuBase_dtor(arg0);
}
}   // namespace f4m_140bb7160

// @f4 0x140bb7280
// ScopeMenu::ProcessMessage   scopemenu.cpp:278
namespace f4m_140bb7290 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject) throw();
void Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    unsigned UValue;
    bool BValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  explicit Value(bool b) : pObjectInterface(0), Type(VT_Boolean) {
    mValue.BValue = b;
  }
  explicit Value(unsigned u) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = u;
  }
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class BGSEquipIndex;
class BSInputDeviceManager;
class BSKeyboardDevice;
class HUDModeType;
class IFadeDoneCallback;
class IMenu;
class ImageSpaceModifierInstance;
class ImageSpaceModifierInstanceForm;
class NiAVObject;
class ScopeMenu;
namespace ScopeMenuUtil {
class FadeCallback;
}
class TESImageSpaceModifier;
class TESObjectWEAP;
class UI;
class UIMessageQueue;

extern class BSFixedString const &InterfaceStrings_QScopeMenu();
extern void IMenu_SetMenuCanBeVisible(IMenu *self, bool abMenuCanBeVisible) throw();
extern class ImageSpaceModifierInstanceForm *
ImageSpaceModifierInstanceForm_Trigger(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget) throw();
extern void *NiPointer_op_assign(void *self,
                           class ImageSpaceModifierInstance *apObject) throw();
extern bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager const *self) throw();
extern class BSKeyboardDevice *
BSInputDeviceManager_QGamepad(BSInputDeviceManager *self) throw();
extern class BSFixedString const &InterfaceStrings_QVATSMenu();
class UI {
public:
  bool UI_GetMenuOpen(const BSFixedString &) throw();
};
extern void *op_new(unsigned __int64 aSize) throw();
extern void *BSTSmartPointer_op_assign(void *self,
                           ScopeMenuUtil::FadeCallback *psrc) throw();
extern void ScopeMenuUtil_FadeCallback_Transition(void *self, int aeTargetState) throw();
extern void ScopeMenu_OnExitingFade(ScopeMenu *self) throw();
extern void Scaleform_RefCountImpl_Release(void *self) throw();
extern class HUDModeType const &HUDMode_QScopeMenu();
extern void SendHUDMessage_PopHudMode(class HUDModeType const &arHUDMode) throw();
extern void SendUIMessage_ShowFaderMenu(bool abFadeOut, bool abBlackFade,
                          float afFadeDuration, bool abRemainVisible,
                          float afMinSeconds,
                          class IFadeDoneCallback *apCallback,
                          bool abBlockPlayerInput,
                          unsigned int aeDataFlags) throw();
class UIMessageQueue {
public:
  void UIMessageQueue_AddMessage(const BSFixedString &, int) throw();
};
extern void ImageSpaceModifierInstance_Stop(class ImageSpaceModifierInstance *apInstance) throw();
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };
enum UI_MESSAGE_TYPE { kUpdate, kShow, kHide = 3 };
struct ScopeMessageData {
  char messageData[0x28];
  int action;
};
class UIMessage {
public:
  virtual ~UIMessage();
  virtual void Visit();
  virtual ScopeMessageData *GetData() throw();
  BSFixedString menu;
  UI_MESSAGE_TYPE type;
};
class BGSEquipIndex {
public:
  unsigned index;
};
struct ZoomData {
  char cameraData[0x24];
  unsigned overlay;
  char scopeData[16];
  TESImageSpaceModifier *imageSpace;
};
struct InstanceData {
  virtual ~InstanceData();
  long refs;
  char fields[0x84];
  ZoomData *zoom;
};
class TESObjectWEAP {
public:
  char baseAndInstanceData[0x228];
  ZoomData *zoom;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  InstanceData *instanceData;
  ~BGSObjectInstanceT() throw() {
    InstanceData *data = instanceData;
    if (data) {
      unsigned remaining = _InterlockedDecrement(&data->refs);
      if (remaining == 0)
        delete data;
    }
  }
};
class Actor {
  struct Methods {
    void *beforeView[142];
    bool (*IsThirdPerson)(Actor *);
  };

public:
  Methods *methods;
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex) const throw();
};
class BSKeyboardDevice {
  struct Methods {
    void *deviceMethods[11];
    bool (*IsVita)(BSKeyboardDevice *) throw();
  };

public:
  Methods *methods;
  bool IsVita() { return methods->IsVita(this); }
};
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void DeleteThis();
  long refs;
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {};
class IFadeDoneCallback {
public:
  virtual ~IFadeDoneCallback();
  long refs;
};
namespace ScopeMenuUtil {
class FadeCallback : public IFadeDoneCallback {
public:
  int state;
  ScopeMenu *menu;
  bool interrupted;
  char fadeData[7];
  static void *operator new(size_t size) { return op_new(size); }
  explicit FadeCallback(void *) throw();
};
} // namespace ScopeMenuUtil
using ScopeMenuUtil::FadeCallback;
extern void ScopeMenuUtil_FadeCallback_Disable(FadeCallback *) throw();
extern Actor *pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern BSInputDeviceManager *DAT_145a5f668;
extern UI *DAT_1458d0898;
extern UIMessageQueue *DAT_1458d0ac8;
extern bool BSFadeNode_bMeshLODEnabled;
extern float DAT_143732bf0;
struct CameraState {
  char camera[0x40];
  unsigned state;
};
extern CameraState *DAT_1458e2a30;
static inline bool IsVATSOpen() {
  UI *ui = DAT_1458d0898;
  return ui->UI_GetMenuOpen(InterfaceStrings_QVATSMenu());
}
class IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &) throw();
  char menuData[0x18];
  Value menuObj;
  char gameMenuData[0xa0];
};
class ScopeMenu : public IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &) throw();
  FadeCallback *spFadeCallback;
  void *spInputLayer;
  ImageSpaceModifierInstance *spImageSpaceMod;
  bool bWasIn3rdPerson;
};

// src: PC_PDB_2019 0x140bb7290
UI_MESSAGE_RESULTS ScopeMenu::ProcessMessage(UIMessage &arMessage) throw() {
  UI_MESSAGE_RESULTS result = kPassOn;
  if (arMessage.menu.pData == InterfaceStrings_QScopeMenu().pData) {
    ScopeMessageData *data = arMessage.GetData() ? arMessage.GetData() : 0;
    switch (arMessage.type) {
    case kUpdate:
      if (!data)
        break;
      if (data->action == 0 && !IsVATSOpen()) {
        if (spFadeCallback)
          ScopeMenuUtil_FadeCallback_Disable(spFadeCallback);
        BSTSmartPointer_op_assign(&spFadeCallback, new FadeCallback(this));
        ScopeMenuUtil_FadeCallback_Transition(spFadeCallback, 1);
      } else if (data->action == 1 && spFadeCallback) {
        FadeCallback *callback = spFadeCallback;
        int previous = callback->state;
        callback->state = 4;
        if (previous != 4) {
          if (previous != 3)
            callback->interrupted = true;
          if (callback->menu)
            ScopeMenu_OnExitingFade(callback->menu);
          if (callback->menu)
            Scaleform_RefCountImpl_Release(callback->menu);
          callback->menu = 0;
          SendHUDMessage_PopHudMode(HUDMode_QScopeMenu());
          SendUIMessage_ShowFaderMenu(false, true, DAT_143732bf0, false, 0.0f, callback,
                        false, 1);
          BSFadeNode_bMeshLODEnabled = true;
        }
      } else if (!spFadeCallback && data->action == 1 &&
                 !DAT_1458e2a30->state) {
        UIMessageQueue *queue = DAT_1458d0ac8;
        queue->UIMessageQueue_AddMessage(InterfaceStrings_QScopeMenu(), kHide);
        if (spImageSpaceMod) {
          ImageSpaceModifierInstance_Stop(spImageSpaceMod);
          ImageSpaceModifierInstance *old = spImageSpaceMod;
          if (old) {
            spImageSpaceMod = 0;
            unsigned remaining = _InterlockedDecrement(&old->refs);
            if (remaining == 0)
              old->DeleteThis();
          }
        }
      }
      break;
    case kShow:
      if (data) {
        bWasIn3rdPerson = pPlayer->methods->IsThirdPerson(pPlayer);
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            pPlayer->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        ZoomData *zoom = weapon.object
                             ? (weapon.instanceData ? weapon.instanceData->zoom
                                                    : weapon.object->zoom)
                             : 0;
        unsigned objectType = menuObj.Type & Value::VTC_TypeMask;
        if (objectType - 8 <= 3) {
          Value overlayFrame(zoom ? zoom->overlay : 0u);
          Scaleform::GFx::Value_ObjectInterface_Invoke(
              menuObj.pObjectInterface, menuObj.mValue.pData, 0, "SetOverlay",
              &overlayFrame, 1, objectType == Value::VT_DisplayObject);
        }
        if (data->action == 2) {
          IMenu_SetMenuCanBeVisible(this, true);
          if (!spImageSpaceMod && zoom && zoom->imageSpace)
            NiPointer_op_assign(&spImageSpaceMod,
                          ImageSpaceModifierInstanceForm_Trigger(zoom->imageSpace, 1.0f, 0));
        }
        Value bIsVita(BSInputDeviceManager_QUsingGamepad(DAT_145a5f668) &&
                      BSInputDeviceManager_QGamepad(DAT_145a5f668) &&
                      BSInputDeviceManager_QGamepad(DAT_145a5f668)->IsVita());
        menuObj.Invoke("SetIsVita", 0, &bIsVita, 1);
      }
      break;
    case kHide:
      if (data && data->action == 3)
        result = kHandled;
      else if (spFadeCallback) {
        if (spFadeCallback->state == 5) {
          FadeCallback *callback = spFadeCallback;
          spFadeCallback = 0;
          if (callback) {
            unsigned remaining = _InterlockedDecrement(&callback->refs);
            if (remaining == 0)
              delete callback;
          }
        } else
          result = kIgnore;
      }
      break;
    }
  }
  return result;
}
}   // namespace f4m_140bb7290

// @f4 0x140bb7890
// ScopeMenu::OnEnteringFade   scopemenu.cpp:412
namespace f4m_140bb78a0 {
struct ScopeMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct ScopeMenu
{
    uint8_t pad0[0xf0];
    Object6* mf0;
    unsigned char mf8;
};

struct Object2
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
    uint8_t padc[0x84];
    void* m90;
};

struct Object3
{
    uint8_t pad0[0x228];
    void* m228;
};

struct Object4
{
    uint8_t pad0[0x38];
    void* m38;
};

struct Object5
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0(int);
    virtual void* vf1();
    int m8;
};

struct Object7
{
    uint8_t pad0[0xe01];
    unsigned char me01;
};

struct StackObj20
{
    Object3* m0;
    Object2* m8;
};

extern "C" void* IMenu_SetMenuCanBeVisible(void*, unsigned char);
extern "C" void* PlayerCamera_Force1stPerson(void*);
extern "C" void* TaskQueueInterface_QueueCullPlayerGeometry(void*, unsigned char, unsigned char);
extern "C" void* Actor_GetCurrentWeapon(void*, void*, int);
extern "C" void* ImageSpaceModifierInstanceForm_Stop(void*);
extern "C" void* ImageSpaceModifierInstanceForm_Trigger(void*, float, void*);

extern "C" void* DAT_1458ceb28;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" int BGSEquipIndex_DEFAULT;
extern "C" Object7* pPlayer;
extern "C" float DAT_142c48d60;

void ScopeMenu_OnEnteringFade(ScopeMenu* apThis)
{
    StackObj20 weapon;
    Object4* value6;
    Object6* value10;
    void* value5;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    result = IMenu_SetMenuCanBeVisible(apThis, true);
    if (0 != apThis->mf8)
    {
        result2 = PlayerCamera_Force1stPerson(DAT_1458ceb28);
    }
    result3 = TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
    result4 = Actor_GetCurrentWeapon(pPlayer, &weapon, BGSEquipIndex_DEFAULT);
    if (weapon.m0 != 0)
    {
        if (weapon.m8 != 0)
        {
            value6 = (Object4*)weapon.m8->m90;
            goto L_82;
        }
        value5 = weapon.m0->m228;
    }
    else
    {
        value5 = 0;
    }
    value6 = (Object4*)value5;
L_82:
    if ((apThis->mf0 == 0 && value6 != 0) && value6->m38 != 0)
    {
        result5 = ImageSpaceModifierInstanceForm_Stop(value6->m38);
        result6 = ImageSpaceModifierInstanceForm_Trigger(value6->m38, DAT_142c48d60, 0);
        if ((void*)apThis->mf0 != result6)
        {
            value10 = apThis->mf0;
            if (result6 != 0)
            {
                void* value9 = apThis->mf0;
                _InterlockedIncrement((long*)((uint8_t*)result6 + 8));
                value10 = (Object6*)value9;
            }
            apThis->mf0 = (Object6*)result6;
            if (value10 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value10->m8);
                if (count0 == 0)
                {
                    result7 = value10->vf1();
                }
            }
        }
    }
    pPlayer->me01 |= 4;
    if (weapon.m8 != 0)
    {
        Object2* value12 = weapon.m8;
        if (_InterlockedDecrement((long*)&weapon.m8->m8) == 0)
        {
            value12->vf0(1);
        }
    }
}
}   // namespace f4m_140bb78a0

// @f4 0x140bb79b0
// ScopeMenu::OnExitingFade   scopemenu.cpp:436
namespace f4m_140bb79c0 {
// src: PC_PDB_2019 0x140bb79c0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_1458ceb28;
extern uint64_t DAT_1458d0898;
extern uint64_t pPlayer;
extern uint64_t TaskQueueInterface_pInstance;
bool PlayerCamera_QCameraEquals(uint8_t*, uint32_t);
bool UI_GetMenuOpen(uint8_t*, uint8_t*);
uint8_t* InterfaceStrings_QVATSMenu();
void ImageSpaceModifierInstance_Stop(uint8_t*);
void TaskQueueInterface_QueueCullPlayerGeometry(uint8_t*, bool, bool);
void PlayerCamera_Force3rdPerson(uint8_t*);
void IMenu_SetMenuCanBeVisible(uint8_t*, bool);

void ScopeMenu_OnExitingFade(uint8_t* self)
{
    uint64_t t0;
    bool r1;
    uint64_t t2;
    uint8_t* r3;
    bool r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    int32_t r9;
    IMenu_SetMenuCanBeVisible(self, false);
    t0 = DAT_1458ceb28;
    r1 = PlayerCamera_QCameraEquals((uint8_t*)t0, 0xc);
    if (((uint8_t)r1 == (uint8_t)0x0)) {
        t2 = DAT_1458d0898;
        r3 = InterfaceStrings_QVATSMenu();
        r4 = UI_GetMenuOpen((uint8_t*)t2, r3);
        if (((uint8_t)r4 == (uint8_t)0x0)) {
            t5 = pPlayer;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5);
            r7 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x600))(t5, 0);
            if (((uint8_t)r7 == (uint8_t)0x0)) {
                if ((*(uint8_t*)(self + 0xf8) != (uint8_t)0x0)) {
                    PlayerCamera_Force3rdPerson((uint8_t*)DAT_1458ceb28);
                } else {
                    TaskQueueInterface_QueueCullPlayerGeometry((uint8_t*)TaskQueueInterface_pInstance, true, false);
                }
            }
        }
    }
    if ((*(uint64_t*)(self + 0xf0) != (uint64_t)0)) {
        ImageSpaceModifierInstance_Stop((uint8_t*)*(uint64_t*)(self + 0xf0));
        t8 = *(uint64_t*)(self + 0xf0);
        if ((t8 != (uint64_t)0)) {
            *(uint64_t*)(self + 0xf0) = (uint64_t)0;
            r9 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t8 + 0x8));
            if ((r9 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t8) + 0x8))();
            }
        }
    }
    *(uint8_t*)((uint8_t*)(uint8_t*)pPlayer + 0xe01) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)pPlayer + 0xe01) & (uint8_t)0xfb);
}
}   // namespace f4m_140bb79c0

// @f4 0x140bb7a90
// ScopeMenu::PlayIronSightsSound   scopemenu.cpp:461
namespace f4m_140bb7aa0 {
class BGSKeyword;
class BGSSoundDescriptorForm;
class TBO_InstanceData;

// src: Fallout 4 RTTI (BGSDefaultObject)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* pForm;   // 20
};

// src: Fallout 4 RTTI (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESObjectWEAP
{
public:
    const IKeywordFormBase& AsKeywordFormBase() const { return KeywordFormBase; }

    void* vtable;                        // 000
    char TESBoundObject_[0x158 - 0x8];   // 008
    IKeywordFormBase KeywordFormBase;    // 158
};

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abPlayIfMenusOpen);
}

class ScopeMenu
{
public:
    enum ScopeReason
    {
        kReason_Enter = 0,
        kReason_Exit = 1
    };

    static void PlayIronSightsSound(const TESObjectWEAP& arWeapon, ScopeReason aeReason);
};

// Scope sound pairs per weapon keyword
struct IronSightsSoundEntry
{
    BGSDefaultObject* pKeyword;     // 00
    BGSDefaultObject* pEnterSound;  // 08
    BGSDefaultObject* pExitSound;   // 10
};
extern const IronSightsSoundEntry IronSightsSoundData[6];
extern BGSDefaultObject IronSightsSoundDefaultIn;   // default scope enter sound
extern BGSDefaultObject IronSightsSoundDefaultOut;   // default scope exit sound

// src: PC_PDB_2019 0x140bb7aa0 (Game/Interface/Menus/ScopeMenu.cpp)
void ScopeMenu::PlayIronSightsSound(const TESObjectWEAP& arWeapon, ScopeReason aeReason)
{
    BGSDefaultObject* pSound = 0;
    for (unsigned int i = 0; i < 6 && !pSound; ++i)
    {
        const BGSKeyword* pKeyword = (const BGSKeyword*)IronSightsSoundData[i].pKeyword->pForm;
        if (arWeapon.AsKeywordFormBase().HasKeyword(pKeyword, 0))
        {
            if (aeReason == kReason_Enter)
                pSound = IronSightsSoundData[i].pEnterSound;
            else
                pSound = IronSightsSoundData[i].pExitSound;
        }
    }
    if (!pSound)
        pSound = aeReason == kReason_Enter ? &IronSightsSoundDefaultIn : &IronSightsSoundDefaultOut;
    const BGSSoundDescriptorForm* pDescriptor = (const BGSSoundDescriptorForm*)pSound->pForm;
    if (pDescriptor)
        UIUtils::PlayMenuSound(pDescriptor, true);
}
}   // namespace f4m_140bb7aa0

// @f4 0x140bb7b60
// <lambda_6e1e59786354120ca49ce8da3275af1d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb7b70 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6e1e5978_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb7b70

// @f4 0x140bb7be0
// <lambda_ec016271203a0c7d11b98baef3a8d1af>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb7bf0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ec016271_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb7bf0

// @f4 0x140bb7c70
// <lambda_58a4c6b532a59347864ff12b9ee866d8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb7c80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58a4c6b5_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bb7c80

// @f4 0x140bb7cc0
// <lambda_58a4c6b532a59347864ff12b9ee866d8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb7cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_58a4c6b5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bb7cd0

// @f4 0x140bb7d40
// <lambda_7082840ba1c20e81c88813b025d6f76d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb7d50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7082840b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bb7d50

// @f4 0x140bb7d60
// <lambda_7082840ba1c20e81c88813b025d6f76d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb7d70 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_7082840b(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bb7d70

// @f4 0x140bb7db0
// Scaleform::Ptr<ScopeMenu>::Ptr<ScopeMenu>   sf_refcount.h:397
namespace f4m_140bb7dc0 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace f4m_140bb7dc0

// @f4 0x140bb7df0
// TMenuFactory<ScopeMenu,&g_pScopeMenuNameA>::TMenuFactory<ScopeMenu,&g_pScopeMenuNameA>   tmenufactory.h:39
namespace f4m_140bb7e00 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ScopeMenu creator with the UI, creating the UI on first use.  src: STRING "ScopeMenu"
Registration* TMenuFactory_ctor(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "ScopeMenu", TMenuFactory_CreateMenu, argument);
    return registration;
}
}   // namespace f4m_140bb7e00

// @f4 0x140bb7e50
// ScopeMenuUtil::FadeCallback::FadeCallback   scopemenu.cpp:78
namespace f4m_140bb7e60 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* object);

struct FadeCallbackBase
{
    uint32_t field8;
    uint32_t pad0c;
    FadeCallbackBase() : field8(0) {}
};

namespace ScopeMenuUtil
{
    class FadeCallback : public FadeCallbackBase
    {
    public:
        virtual void Callback();
        uint32_t field10;
        uint32_t pad14;
        void* object;
        uint8_t field20;
        FadeCallback(void* object);
        __forceinline void ClearFlag() { field20 = 0; }
    };
}

ScopeMenuUtil::FadeCallback::FadeCallback(void* object)
{
    field10 = 0;
    if (object != 0)
        Scaleform_RefCountImpl_AddRef(object);
    this->object = object;
    uint8_t* flag = &field20;
    *flag = 0;
}
}   // namespace f4m_140bb7e60

// @f4 0x140bb7ed0
// ScopeMenuUtil::FadeCallback::~FadeCallback
namespace f4m_140bb7ee0 {
void Scaleform_RefCountImpl_Release(char*);
extern char DAT_142c7dad8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScopeMenuUtil_FadeCallback_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        Scaleform_RefCountImpl_Release(value1);
    }
    *reinterpret_cast<char**>(arg0) = DAT_142c7dad8;
}
}   // namespace f4m_140bb7ee0

// @f4 0x140bb7f00
// BSTSmartPointer<ScopeMenuUtil::FadeCallback,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140bb7f10 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140bb7f10

// @f4 0x140bb7f40
// Scaleform::Ptr<ScopeMenu>::operator=   sf_refcount.h:455
namespace f4m_140bb7f50 {
struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_RefCountImpl_AddRef(void* value);
void Scaleform_RefCountImpl_Release(void* value);

ReferenceHolder* Scaleform_Ptr_op_assign(ReferenceHolder* object, void* value)
{
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    void* previousValue = object->unknown000;
    if (previousValue != NULL)
        Scaleform_RefCountImpl_Release(previousValue);
    object->unknown000 = value;
    return object;
}
}   // namespace f4m_140bb7f50

// @f4 0x140bb7fe0
// ScopeMenuUtil::FadeCallback::`scalar deleting destructor'
namespace f4m_140bb7ff0 {
// ScopeMenuUtil::FadeCallback, virtual function slot 0.  src: RTTI (??_7IFadeDoneCallback@@6B@) and pack owner.
// Releases the owned object, installs the IFadeDoneCallback vtable, and optionally re-registers the callback.

extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void MemoryManager_UpdateInitState(char*, int32_t*);
extern "C" void MemoryManager_Deallocate(char*, void*, int);
extern "C" char  DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" char  DAT_142c7dad8[];   // ??_7IFadeDoneCallback@@6B@

struct FadeCallback {
    void*    vtable;   // 0x00
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    void*    unk18;    // 0x18
};

FadeCallback* ScopeMenuUtil_FadeCallback_scalar_deleting_destructor(FadeCallback* self, int flag)
{
    void* owned = self->unk18;
    if (owned)
        Scaleform_RefCountImpl_Release(owned);
    self->vtable = DAT_142c7dad8;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140bb7ff0

// @f4 0x140bb8050
// ScopeMenu::`scalar deleting destructor'
namespace f4m_140bb8060 {
extern "C" void ScopeMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ScopeMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::ScopeMenu_scalar_deleting_destructor(unsigned int flag)
{
    ScopeMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bb8060

// @f4 0x140bb8120
// ScopeMenuUtil::FadeCallback::Disable   scopemenu.cpp:81
namespace f4m_140bb8130 {
// Releases the held object.  src: reasoned name
extern "C" void Scaleform_RefCountImpl_Release(void* aObject);

// The object being reset.  src: reasoned name
struct Self
{
    char pad000[0x10];
    unsigned int m_u10;  // 0x10
    char pad014[0x04];
    void* m_p18;         // 0x18
};

// Releases the held object and clears the state.
// src: reasoned name
void ScopeMenuUtil_FadeCallback_Disable(Self* self)
{
    if (self->m_p18 != NULL)
        Scaleform_RefCountImpl_Release(self->m_p18);
    void** pObject = &self->m_p18;
    *pObject = NULL;
    self->m_u10 = 6;
}
}   // namespace f4m_140bb8130

// @f4 0x140bb8180
// ScopeMenuUtil::FadeCallback::OnFadeComplete   scopemenu.cpp:145
namespace f4m_140bb8190 {
struct FadeTarget_140bb78a0;
void ScopeMenu_OnEnteringFade(void* p);
void SendUIMessage_ShowFaderMenu(void* a, bool b, float c, int d, float e, void* cb, bool f, int g);
void* HUDMode_QScopeMenu();
void SendHUDMessage_PushHudMode(void* p);
void* InterfaceStrings_QScopeMenu();
void UIMessageQueue_AddMessage(void* a, void* b, int c);
extern void* DAT_1458d0ac8;
extern float DAT_143732bc0;

namespace ScopeMenuUtil {
class FadeCallback {
public:
    virtual void Dummy0();
    virtual void ScopeMenuUtil_FadeCallback_OnFadeComplete();
    void* pad08;
    int state;
    void* target;
    bool skip;
};

void FadeCallback::Dummy0() {}

void FadeCallback::ScopeMenuUtil_FadeCallback_OnFadeComplete()
{
    if (skip) {
        skip = false;
        return;
    }
    switch (state) {
    case 1:
        state = 2;
        if (target)
            f4m_140bb8190::ScopeMenu_OnEnteringFade(target);
        f4m_140bb8190::SendUIMessage_ShowFaderMenu(0, true, DAT_143732bc0, 0, 0.0f, this, false, 1);
        f4m_140bb8190::SendHUDMessage_PushHudMode(f4m_140bb8190::HUDMode_QScopeMenu());
        break;
    case 2:
        state = 3;
        break;
    case 4:
        state = 5;
        void* d = DAT_1458d0ac8;
        f4m_140bb8190::UIMessageQueue_AddMessage(d, f4m_140bb8190::InterfaceStrings_QScopeMenu(), 3);
        break;
    }
}
}
}   // namespace f4m_140bb8190

// @f4 0x140bb8250
// UserEvents::QSteady   usereventdefines.h:206
namespace f4m_140bb8260 {
extern int DAT_145a68838;
extern unsigned char DAT_145a68830[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QSteady_2_destroy_SteadyStr();

void* UserEvents_QSteady()
{
    if ((DAT_145a68838 & 1) == 0)
    {
        DAT_145a68838 = DAT_145a68838 | 1;
        BSFixedString_ctor(DAT_145a68830, "Steady");
        atexit_f(QSteady_2_destroy_SteadyStr);
    }
    return DAT_145a68830;
}
}   // namespace f4m_140bb8260

// @f4 0x140bb8330
// ScopeMenuUtil::FadeCallback::Transition   scopemenu.cpp:85
namespace f4m_140bb8340 {
struct Object1_140bb8340;
struct Object2_140bb8340;
struct Object3_140bb8340;
struct Object4_140bb8340;
struct Object5_140bb8340;
struct EffectData_140bb8340;

struct FadeCallback_140bb8340
{
    int64_t unk00;                          
    int64_t unk08;                          
    int32_t state;                          
    int32_t unk14;                          
    Object1_140bb8340* menu;
    int8_t changed;                         
};

struct EffectData_140bb8340
{
    int8_t unk00[0x20];                     
    float speed;                             
};

struct WeaponInstance_140bb8340
{
    int8_t unk00[0x230];                    
    EffectData_140bb8340* effect;            
};

struct WeaponObject_140bb8340
{
    virtual void unk00(int32_t flags) = 0; 
    long refCount;                           
    int8_t unk0c[0x8c];                     
    EffectData_140bb8340* effect;            
};

struct WeaponResult_140bb8340
{
    WeaponInstance_140bb8340* instance;      
    WeaponObject_140bb8340* weapon;          
};

extern "C" {
extern int8_t BSFadeNode_bMeshLODEnabled;
extern int32_t BGSEquipIndex_DEFAULT;
extern Object2_140bb8340* pPlayer;
extern Object3_140bb8340* DAT_1458d0ac8;
extern float DAT_143732bf0;
extern float DAT_143732bc0;
extern float TESObjectWEAP_fDefaultSightedTransitionSeconds;
extern float DAT_142c5442c;
extern float DAT_143732ba8;
}

extern "C" const Object4_140bb8340& InterfaceStrings_QScopeMenu();
extern "C" void UIMessageQueue_AddMessage(Object3_140bb8340* queue, const Object4_140bb8340& text, int32_t messageType);
extern "C" void ScopeMenu_OnExitingFade(Object1_140bb8340* menu);
extern "C" void ScopeMenu_OnEnteringFade(Object1_140bb8340* menu);
extern "C" void Scaleform_RefCountImpl_Release(Object1_140bb8340* menu);
extern "C" const Object5_140bb8340& HUDMode_QScopeMenu();
extern "C" void SendHUDMessage_PopHudMode(const Object5_140bb8340& mode);
extern "C" void SendHUDMessage_PushHudMode(const Object5_140bb8340& mode);
extern "C" void SendUIMessage_ShowFaderMenu(bool first, bool second, float duration, bool fourth, float fifth, FadeCallback_140bb8340* callback, bool seventh, int32_t eighth);
extern "C" void Actor_GetCurrentWeapon(Object2_140bb8340* actor,WeaponResult_140bb8340* result, int32_t equipIndex);

static inline void FUN_1413a0600_helper_140bb8340(WeaponObject_140bb8340* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

// src: PC_PDB_2019 0x140bb8340
void ScopeMenuUtil_FadeCallback_Transition(FadeCallback_140bb8340* callback, int32_t nextState)
{
    int32_t previousState = callback->state;
    callback->state = nextState;

    switch (nextState)
    {
    case 1:
        if (previousState != 0)
            callback->changed = 1;
        {
            WeaponResult_140bb8340 weapon;
            Actor_GetCurrentWeapon(pPlayer, &weapon, BGSEquipIndex_DEFAULT);
            float fade;
            if (weapon.instance != 0)
            {
                float speed;
                if (weapon.weapon != 0 && weapon.weapon->effect != 0)
                    speed = weapon.weapon->effect->speed;
                else if (weapon.instance->effect != 0)
                    speed = weapon.instance->effect->speed;
                else
                    speed = TESObjectWEAP_fDefaultSightedTransitionSeconds;
                fade = speed - DAT_142c5442c;
                if (!(fade > DAT_142c5442c))
                    fade = DAT_142c5442c;
            }
            else
            {
                fade = DAT_143732ba8;
            }
            SendUIMessage_ShowFaderMenu(true, true, fade, true, 0.0f, callback, false, 1u);
            BSFadeNode_bMeshLODEnabled = 0;
            if (weapon.weapon != 0)
                FUN_1413a0600_helper_140bb8340(weapon.weapon);
        }
        break;

    case 2:
        if (callback->menu != 0)
            ScopeMenu_OnEnteringFade(callback->menu);
        SendUIMessage_ShowFaderMenu(false, true, DAT_143732bc0, false, 0.0f, callback, false, 1u);
        return SendHUDMessage_PushHudMode(HUDMode_QScopeMenu());

    case 4:
        if (previousState == 4)
            break;
        if (previousState != 3)
            callback->changed = 1;
        if (callback->menu != 0)
            ScopeMenu_OnExitingFade(callback->menu);
        if (callback->menu != 0)
            Scaleform_RefCountImpl_Release(callback->menu);
        callback->menu = 0;
        SendHUDMessage_PopHudMode(HUDMode_QScopeMenu());
        SendUIMessage_ShowFaderMenu(false, true, DAT_143732bf0, false, 0.0f, callback, false, 1u);
        BSFadeNode_bMeshLODEnabled = 1;
        break;

    case 5:
        {
            Object3_140bb8340* queue = DAT_1458d0ac8;
            const Object4_140bb8340& text = InterfaceStrings_QScopeMenu();
            return UIMessageQueue_AddMessage(queue, text, 3u);
        }
    }
}
}   // namespace f4m_140bb8340

// @f4 0x142a8a560
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8a570 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a8a570

// @f4 0x142a8a590
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8a5a0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8a5a0

// @f4 0x142a8a5a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8a5b0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a5b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8a5b0

// @f4 0x142a8a5f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8a600 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8a600

// @f4 0x142a8a600
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8a610 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8a610

// @f4 0x142a8a610
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8a620 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8a620

// @f4 0x142a8a620
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8a630 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8a630

// @f4 0x142a8a640
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8a650 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8a650

// @f4 0x142a8a660
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8a670 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8a670

// @f4 0x142a8a670
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8a680 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8a680

// @f4 0x142a8a690
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8a6a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8a6a0

// @f4 0x142a8a6b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8a6c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8a6c0

// @f4 0x142a8a6d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8a6e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8a6e0

// @f4 0x142a8a6f0
// `dynamic initializer for 'g_ScopeMenuFactory''   scopemenu.cpp:59
namespace f4m_142a8a700 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_ScopeMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "ScopeMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a700

// @f4 0x142a8a730
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8a740 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68824;
extern float DAT_145a68828;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68824 = fBS2HkScaleSC_f;
    DAT_145a68828 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8a740

// @f4 0x142a8a760
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8a770 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68814;
extern float DAT_145a68818;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68814 = fHk2BSScaleSC;
    DAT_145a68818 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8a770

// @f4 0x142bcfe00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcfe10 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bcfe10() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcfe10

// @f4 0x142bcfe60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bcfe70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bcfe70

// @f4 0x142bcfe70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bcfe80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bcfe80

// @f4 0x142bcfe80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bcfe90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bcfe90

// @f4 0x142bcfe90
// `UserEvents::QSteady'::`2'::`dynamic atexit destructor for 'SteadyStr''
namespace f4m_142bcfea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a68830;
void BSFixedString_dtor(void *object);

void QSteady_2_destroy_SteadyStr() { BSFixedString_dtor(&DAT_145a68830); }
}   // namespace f4m_142bcfea0
