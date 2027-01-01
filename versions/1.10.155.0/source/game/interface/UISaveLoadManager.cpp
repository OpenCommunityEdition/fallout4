#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x1412bc0d0
// UISaveLoadManager::Shutdown   uisaveloadmanager.cpp:142
namespace f4m_1412bc0e0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void SetUndefined()
            {
                if (IsManagedValue())
                {
                    ReleaseManagedValue();
                }
                type = 0;
            }

        private:
            ObjectInterface* objectInterface;   // 0x00
            uint32_t type;                      // 0x08
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class NiTexture;

class BSScaleformExternalTexture
{
public:
    bool SetTexture(NiTexture* texture);

    uint64_t unk00[3];
};

namespace BSTextureDB
{
    void PurgeUnusedTextures(bool force);
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();

    uint8_t unk00[0x140];
    void* field140;                     // 0x140
    void* field148;                     // 0x148
};

extern BGSSaveLoadManager* pSaveLoadManager;

class UISaveLoadManager
{
public:
    virtual ~UISaveLoadManager();
    void Shutdown();

    uint64_t unk08;                                     // 0x08
    BSScaleformExternalTexture ScreenshotTexture[1];    // 0x10
    Scaleform::GFx::Value SaveLoadEntryList;            // 0x28
    uint32_t uiCurrIndex;                               // 0x48
    uint64_t uiLastBatchUpdateTime;                     // 0x50
    uint8_t byBatchSize;                                // 0x58
    bool bLoadingSaves;                                 // 0x59
    bool bPlayWithoutSaving;                            // 0x5a
    bool bSaveLoadEntryListInitialized;                 // 0x5b
};

// src: PC_PDB_2019 0x1412bc0e0
void UISaveLoadManager::Shutdown()
{
    for (BSScaleformExternalTexture& texture : ScreenshotTexture)
    {
        texture.SetTexture(0);
    }
    BSTextureDB::PurgeUnusedTextures(false);
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->field140 = 0;
    pSaveLoadManager->field148 = 0;
}
}   // namespace f4m_1412bc0e0

// @f4 0x1412bc180
// UISaveLoadManager::ResetSaveList   uisaveloadmanager.cpp:156
namespace f4m_1412bc190 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetUndefined()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// Loads and saves games.  src: modding community (Buffout 4 PDB)
class BGSSaveLoadManager {
public:
    // BGSSaveLoadManager::DeleteSaveGameList  // src: modding community (Buffout 4 PDB)
    void BGSSaveLoadManager_DeleteSaveGameList();
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// The save list shared by the menus.  src: modding community (Buffout 4 PDB)
class UISaveLoadManager {
public:
    // UISaveLoadManager::ResetSaveList  // src: modding community (Buffout 4 PDB)
    void ResetSaveList();

    uint8_t pad000[0x28];  // src: reasoned (the list value starts at +0x28)
    Scaleform::GFx::Value saveList;
    uint32_t saveCount;  // src: reasoned (+0x48)
    void* selectedSave;  // src: reasoned (+0x50)
    bool listBuilt;
    bool listChanged;  // src: reasoned (+0x59)
};

// Drops the list of saved games and the movie's copy of it.
void UISaveLoadManager::ResetSaveList()
{
    pSaveLoadManager->BGSSaveLoadManager_DeleteSaveGameList();
    saveList.SetUndefined();
    saveCount = 0;
    selectedSave = 0;
    listChanged = false;
}
}   // namespace f4m_1412bc190

// @f4 0x1412bc1f0
// UISaveLoadManager::PerformSaveValidityChecks   uisaveloadmanager.cpp:191
namespace f4m_1412bc200 {
typedef void (*CallbackFunc)();

// src: reasoned name; calls the given callback if there is one and always reports success
bool InvokeOptionalCallback(void* a_context, CallbackFunc a_callback)
{
    if (a_callback)
        a_callback();
    return true;
}
}   // namespace f4m_1412bc200

// @f4 0x1412bc210
// UISaveLoadManager::IsSaveValid   uisaveloadmanager.cpp:461
namespace f4m_1412bc220 {
struct Type_145a735c8;
struct Type1_8;

struct Type_145a735c8
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x8];
	unsigned int u18;
};

struct Type1_8
{
	unsigned __int64 a0[1];
};

extern Type_145a735c8* pSaveLoadManager;
unsigned char BGSSaveLoadFileEntry_IsCorrupt(unsigned __int64, unsigned __int64, Type_145a735c8*);
unsigned char BGSSaveLoadFileEntry_GetNeedsSync(unsigned __int64);

unsigned char UISaveLoadManager_IsSaveValid(void*, unsigned __int64 auiArg1)
{
	if ((int)((unsigned int)auiArg1) >= 0)
	{
	Type_145a735c8* v0 = (Type_145a735c8*)pSaveLoadManager;
	unsigned int v1 = v0->u18;
	if ((int)((unsigned int)auiArg1) < (int)v1)
	{
	unsigned __int64 v2 = v0->p8->a0[(unsigned __int64)((v1 - (unsigned int)auiArg1) - 1)];
	unsigned __int64 v4;
	v4 = (unsigned __int64)v0->p8;
	if (v2)
	{
	unsigned char r0 = BGSSaveLoadFileEntry_IsCorrupt(v2, auiArg1, v0);
	unsigned __int64 v3;
	v3 = r0;
	if (!(unsigned char)r0)
	{
	unsigned char r1 = BGSSaveLoadFileEntry_GetNeedsSync(v2);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	v3 = r1;
	}
	v4 = v3;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1412bc220

// @f4 0x1412bc270
// UISaveLoadManager::CanSaveOnCurrentDevice   uisaveloadmanager.cpp:226
namespace f4m_1412bc280 {
int UISaveLoadManager_CanSaveOnCurrentDevice()
{
    return 0;
}
}   // namespace f4m_1412bc280

// @f4 0x1412bc280
// UISaveLoadManager::SetSaveLoadListParams   uisaveloadmanager.cpp:236
namespace f4m_1412bc290 {
struct State_1412bc290
{
    uint8_t unk00[0x28];   
    void* unk28;           
    uint32_t unk30;        
    uint8_t unk34[4];      
    void* unk38;           
    uint8_t unk40[0x18];   
    uint8_t unk58;         
    uint8_t unk59[2];      
    uint8_t unk5b;         
};

void GFx_Value_op_assign(void** slot, void* context);
int Value_ObjectInterface_GetArraySize(void* first, void* second);

void UISaveLoadManager_SetSaveLoadListParams(State_1412bc290* state, void* context, uint8_t flag)
{
    GFx_Value_op_assign(&state->unk28, context);
    if ((state->unk30 & 0x8f) == 9) {
        int result = Value_ObjectInterface_GetArraySize(state->unk28, state->unk38);
        state->unk58 = flag;
        if (result == 0)
            state->unk5b = (uint8_t)result;
    } else {
        state->unk58 = flag;
    }
}
}   // namespace f4m_1412bc290

// @f4 0x1412bc790
// UISaveLoadManager::FillCharacterList   uisaveloadmanager.cpp:577
namespace f4m_1412bc7a0 {
union GfxPayload_1412bc7a0 {
    void* pointer;                  
    double number;                  
};

namespace Scaleform {
namespace GFx {

class Movie {
public:
    uint8_t unk00[0x18];
    void* pASMovieRoot;
};

class Value {
public:
    void* object;
    uint32_t flags;
    uint32_t unk0c;
    GfxPayload_1412bc7a0 payload;
    uint64_t dataAux;
};

}
}

typedef Scaleform::GFx::Value GfxValue_1412bc7a0;

struct SaveEntry_1412bc7a0 {
    uint64_t id;
    BSFixedString name;
    SaveEntry_1412bc7a0* next;
};

struct SaveManager_1412bc7a0 {
    uint8_t unk00[0x7c];            
    uint32_t entryCount;            
    uint8_t unk80[0x18];            
    SaveEntry_1412bc7a0* entries;   
};

struct CallbackContext_1412bc7a0 {
    Scaleform::GFx::Movie* movie;
    GfxValue_1412bc7a0* value;
    double* id;
    GfxValue_1412bc7a0* list;
};

class UISaveLoadManager {
public:
    uint8_t unk00[0x10];
    uint8_t ScreenshotTexture[0x18];
    Scaleform::GFx::Value SaveLoadEntryList;
    uint32_t uiCurrIndex;
    uint32_t unk4c;
    uint64_t uiLastBatchUpdateTime;
    uint8_t byBatchSize;
    bool bLoadingSaves;
    bool bPlayWithoutSaving;
    bool bSaveLoadEntryListInitialized;

    void FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList);
};

extern const char DAT_142d124d8[];
extern SaveManager_1412bc7a0* pSaveLoadManager;

bool Value_ObjectInterface_RemoveElements(void* object, void* data, uint32_t count, int mode);
void GFx_Movie_CreateObject(void* movie, GfxValue_1412bc7a0* value, uint32_t arg2, uint32_t arg3, uint32_t arg4);
bool Value_ObjectInterface_SetMember(void* object, void* data, const char* name, const GfxValue_1412bc7a0* value, bool flag);
void Value_ObjectInterface_ObjectRelease(void* object, GfxValue_1412bc7a0* value, void* data);
bool Value_ObjectInterface_PushBack(void* object, void* data, const GfxValue_1412bc7a0* value);
void BGSSaveLoadManager_FillPlayerIDNameMap(SaveManager_1412bc7a0* manager);
int lambda_1f2d4251_op_call(CallbackContext_1412bc7a0* context, uint64_t id, void* data);

struct SaveEntryIter_1412bc7a0 {
    SaveEntry_1412bc7a0* cur;
    SaveEntry_1412bc7a0* end;
    bool atEmpty() const { return cur < end && cur->next == 0; }
};

static inline bool HasBit_1412bc7a0(uint32_t value, unsigned int bit)
{
    return (value >> bit) & 1;
}

static inline void ReleaseValue_1412bc7a0(GfxValue_1412bc7a0& value)
{
    if (HasBit_1412bc7a0(value.flags, 6))
        Value_ObjectInterface_ObjectRelease(value.object, &value, value.payload.pointer);
}

static inline void SetMemberAndRelease_1412bc7a0(GfxValue_1412bc7a0& owner, const char* name, GfxValue_1412bc7a0& value)
{
    bool flag = (owner.flags & 0x8f) == 0xa;
    Value_ObjectInterface_SetMember(owner.object, owner.payload.pointer, name, &value, flag);
    ReleaseValue_1412bc7a0(value);
}

// src: PC_PDB_2019 0x1412bc7a0
void UISaveLoadManager::FillCharacterList(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arEntryList)
{
    Value_ObjectInterface_RemoveElements(arEntryList.object, arEntryList.payload.pointer, 0, -1);

    GfxValue_1412bc7a0 obj;
    obj.object = 0;
    obj.flags = 0;
    double id = 0.0;
    GFx_Movie_CreateObject(&arMovie, &obj, 0, 0, 0);

    {
        GfxValue_1412bc7a0 value;
        value.payload.pointer = const_cast<char*>("$Show All Saves");
        value.object = 0;
        value.flags = 6;
        SetMemberAndRelease_1412bc7a0(obj, "text", value);
    }
    {
        GfxValue_1412bc7a0 value;
        value.payload.number = id;
        value.object = 0;
        value.flags = 5;
        SetMemberAndRelease_1412bc7a0(obj, DAT_142d124d8, value);
    }

    Value_ObjectInterface_PushBack(arEntryList.object, arEntryList.payload.pointer, &obj);

    BGSSaveLoadManager_FillPlayerIDNameMap(pSaveLoadManager);

    {
    SaveEntry_1412bc7a0* begin = pSaveLoadManager->entries;
    CallbackContext_1412bc7a0 context;
    context.movie = &arMovie;
    context.value = &obj;
    context.id = &id;
    context.list = &arEntryList;

    SaveEntry_1412bc7a0* it = 0;
    SaveEntry_1412bc7a0* end = 0;
    if (begin) {
        SaveEntryIter_1412bc7a0 i;
        i.cur = begin;
        i.end = i.cur + pSaveLoadManager->entryCount;
        while (i.atEmpty())
            ++i.cur;
        it = i.cur;
        end = i.end;
    }
    SaveEntry_1412bc7a0* stop = 0;
    if (begin)
        stop = begin + pSaveLoadManager->entryCount;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = lambda_1f2d4251_op_call(&context, it->id, &it->name);
        do {
            ++it;
        } while (it < end && it->next == 0);
    }
    }

    ReleaseValue_1412bc7a0(obj);
}
}   // namespace f4m_1412bc7a0

// @f4 0x1412bc9b0
// UISaveLoadManager::SetCurrentCharacter   uisaveloadmanager.cpp:620
namespace f4m_1412bc9c0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* value, void* object);
            };

            bool IsManagedValue() const { return (type >> 6) & 1; }

            void ReleaseManagedValue()
            {
                objectInterface->ObjectRelease(this, object);
                objectInterface = 0;
            }

            void ChangeType(uint32_t newType)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                type = newType;
            }

            void SetUndefined() { ChangeType(0); }

        private:
            ObjectInterface* objectInterface;   // 0x00
        public:
            uint32_t type;                      // 0x08
        private:
            void* object;                       // 0x10
            uint64_t dataAux;                   // 0x18
        };
    }
}

class BGSSaveLoadManager
{
public:
    void DeleteSaveGameList();
    void ChangeDisplayPlayerID(uint64_t aID);
    void BuildSaveGameList(uint64_t aID);
};

extern BGSSaveLoadManager* pSaveLoadManager;

class UISaveLoadManager
{
public:
    void SetCurrentCharacter(uint64_t aCurrentID);

    char pad00[0x28];
    Scaleform::GFx::Value SaveLoadEntryList;    // 0x28
    uint32_t uiCurrIndex;                       // 0x48
    char pad4c[4];
    uint64_t uiLastBatchUpdateTime;             // 0x50
    char pad58;
    bool bLoadingSaves;                         // 0x59
};

// src: PC_PDB_2019 0x1412bc9c0
void UISaveLoadManager::SetCurrentCharacter(uint64_t aCurrentID)
{
    pSaveLoadManager->DeleteSaveGameList();
    SaveLoadEntryList.SetUndefined();
    uiCurrIndex = 0;
    uiLastBatchUpdateTime = 0;
    bLoadingSaves = false;
    pSaveLoadManager->ChangeDisplayPlayerID(aCurrentID);
    pSaveLoadManager->BuildSaveGameList(aCurrentID);
}
}   // namespace f4m_1412bc9c0

// @f4 0x1412bca40
// UISaveLoadManager::GetContinueCharacter   uisaveloadmanager.cpp:406
namespace f4m_1412bca50 {
extern void* pSaveLoadManager;
void* nsBGSSaveLoadManager_GetPlayerIDFromFileName(void* arg);

struct ArrayEntry { void* value; };
struct ArrayObject {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};
struct CountView {
    char pad[0x18];
    uint32_t count;
};

void* UISaveLoadManager_GetContinueCharacter()
{
    ArrayObject* arr = static_cast<ArrayObject*>(pSaveLoadManager);
    if (static_cast<CountView*>(pSaveLoadManager)->count != 0) {
        void** data = static_cast<void**>(arr->allocator.data);
        void* entry = data[arr->size - 1];
        if (entry != nullptr)
            return nsBGSSaveLoadManager_GetPlayerIDFromFileName(static_cast<ArrayEntry*>(entry)->value);
    }
    return nullptr;
}
}   // namespace f4m_1412bca50

// @f4 0x1412bca70
// UISaveLoadManager::SaveNewGame   uisaveloadmanager.cpp:345
namespace f4m_1412bca80 {
extern void* pSaveLoadManager;

void BGSSaveLoadManager_SaveGame(void*, int, uint32_t, int, bool);

void UISaveLoadManager_SaveNewGame(void*, void*, uint32_t value3)
{
    BGSSaveLoadManager_SaveGame(pSaveLoadManager, 0, value3 | 0xffffffff, 0, true);
}
}   // namespace f4m_1412bca80

// @f4 0x1412bcaa0
// UISaveLoadManager::OverwriteSave   uisaveloadmanager.cpp:352
namespace f4m_1412bcab0 {
struct StackEntry;

// Stack of entries; index 0 is the most recent.
struct EntryStack
{
    void* allocator;
    StackEntry** data;  // 0x08
    uint32_t capacity;  // 0x10
    uint32_t pad14;
    uint32_t size;      // 0x18
};

extern EntryStack* pSaveLoadManager;

void BGSSaveLoadFileEntry_SaveGame(StackEntry* entry);

struct EntryStackView
{
    void UISaveLoadManager_OverwriteSave(int depth);
};

// Activates the entry depth places below the top of the global stack, if there is one.
void EntryStackView::UISaveLoadManager_OverwriteSave(int depth)
{
    if (depth >= 0)
    {
        EntryStack* stack = pSaveLoadManager;
        int size = (int)stack->size;
        if (depth < size)
        {
            StackEntry* entry = stack->data[stack->size - depth - 1];
            if (entry)
                BGSSaveLoadFileEntry_SaveGame(entry);
        }
    }
}
}   // namespace f4m_1412bcab0

// @f4 0x1412bcae0
// UISaveLoadManager::LoadSavedGame   uisaveloadmanager.cpp:362
namespace f4m_1412bcaf0 {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x24];
    uint32_t m40; // +0x40
    uint8_t pad44[0x4];
    void* __restrict m48; // +0x48
};

struct Object2
{
    int8_t pad0[0x3c];
    float m3c; // +0x3c
    float m40; // +0x40
};

extern Object* __restrict pSaveLoadManager;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;
extern int LoadingMenu_uiLoadGameLevel;
unsigned int BGSSaveLoadFileEntry_GetPlayerLevel(void*) throw();
void BGSSaveLoadFileEntry_LoadData(void*, unsigned int, void*);

void UISaveLoadManager_LoadSavedGame(void* __restrict apArg1, int apArg2)
{
    if (0 <= apArg2 && apArg2 < pSaveLoadManager->m18)
    {
        auto t3 = (void**)pSaveLoadManager->m8;
        auto t7 = pSaveLoadManager->m18;
        void* __restrict value4 = (t3)[(unsigned int)((t7 - apArg2) - 1)];
        if (0 != (((void**)pSaveLoadManager->m8)[(unsigned int)((pSaveLoadManager->m18 - apArg2) - 1)]))
        {
            Object2* value;
            auto t5 = (&pSaveLoadManager->m18)[0];
            auto t2 = (void**)pSaveLoadManager->m8;
            auto t1 = pSaveLoadManager->m18;
            value = (Object2*)(((t2))[(unsigned int)((((t5)) - apArg2) - 1)]);
            auto t6 = (void**)pSaveLoadManager->m8;
            BGSSaveLoadFileEntry_LoadData((t6)[(unsigned int)((t1 - apArg2) - 1)], apArg2, pSaveLoadManager);
            float value2 = value->m40;
            float value3;
            value3 = value->m3c;
            LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(value);
            LoadingMenu_fLoadGameLevelProgress = value3;
            LoadingMenu_fLoadGameLevelThreshold = value2;
            pSaveLoadManager->m48 = value;
            (pSaveLoadManager->m40) |= 64;
            value4 = value;
        }
    }
}
}   // namespace f4m_1412bcaf0

// @f4 0x1412bcb80
// UISaveLoadManager::ContinueLastSavedGame   uisaveloadmanager.cpp:370
namespace f4m_1412bcb90 {
class IMessageBoxCallback;

// src: PC_PDB_2019 (enum key; the value name is reasoned: the type passed by this call)
enum WARNING_TYPES
{
    kWarningType6 = 6
};

// src: PC_PDB_2019 (class key, CreateOKMessage)
class MessageMenuManager
{
public:
    void CreateOKMessage(const char* apHeader, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, bool abFlag);
};

// src: PC_PDB_2019 (class key, IsCorrupt, GetNeedsSync)
class BGSSaveLoadFileEntry
{
public:
    bool IsCorrupt();
    bool GetNeedsSync() const;
};

// src: PC_PDB_2019 (class key, BuildSaveGameList); member names reasoned from their use, offsets from the game
class BGSSaveLoadManager
{
public:
    virtual ~BGSSaveLoadManager();
    void BuildSaveGameList(uint64_t auiTime);

    // 08: the save-game list (BSTArray of entries: data, capacity, size)
    BGSSaveLoadFileEntry** ppSaveGames;     // 08
    uint32_t uiSaveGamesCapacity;           // 10
    uint32_t uiPad14;                       // 14
    uint32_t uiNumSaveGames;                // 18
    uint32_t uiPad1C;                       // 1c
    bool bSaveGameListBuilt;                // 20
    uint32_t uiNumSaves;                    // 24
    uint8_t unk028[0xd8 - 0x28];
    uint64_t uiListTime;                    // d8
};

extern BGSSaveLoadManager* pSaveLoadManager;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char DAT_142c4bb83[];
extern const char* DAT_14372e8a0;
extern const char* DAT_14372ea38;

class UISaveLoadManager
{
public:
    bool ContinueLastSavedGame();

protected:
    void QueueLoadGame(BGSSaveLoadFileEntry* apEntry);
};

// src: PC_PDB_2019 0x1412bcb90
bool UISaveLoadManager::ContinueLastSavedGame()
{
    bool bResult = false;
    if (pSaveLoadManager->uiNumSaves > 0)
    {
        if (!pSaveLoadManager->bSaveGameListBuilt)
        {
            pSaveLoadManager->BuildSaveGameList(pSaveLoadManager->uiListTime);
        }

        BGSSaveLoadFileEntry* pEntry = pSaveLoadManager->ppSaveGames[pSaveLoadManager->uiNumSaveGames - 1];
        if (!pEntry)
        {
            DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, DAT_14372e8a0, 0, kWarningType6, false);
        }
        else if (pEntry->IsCorrupt() || pEntry->GetNeedsSync())
        {
            DAT_1458d0ae8->CreateOKMessage(DAT_142c4bb83, DAT_14372ea38, 0, kWarningType6, false);
        }
        else
        {
            QueueLoadGame(pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1412bcb90

// @f4 0x1412bcc50
// UISaveLoadManager::DeleteSave   uisaveloadmanager.cpp:436
namespace f4m_1412bcc60 {
struct ItemListHolder_1412bcc60 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    int32_t count;                   
};

struct GlobalItemList_1412bcc60 {
    uint64_t unk00;                  
    void** items;                    
};

struct ActiveItem_1412bcc60 {
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint64_t unk38;                  
    uint64_t unk40;                  
    int32_t refCount;                
    uint64_t unk50;                  
    uint8_t unk58;                   
    uint8_t flagged;                 
};

extern GlobalItemList_1412bcc60* pSaveLoadManager;

void BGSSaveLoadFileEntry_DeleteGame(void* item);

void UISaveLoadManager_DeleteSave(ActiveItem_1412bcc60* owner, int32_t index)
{
    if (index < 0)
        return;

    ItemListHolder_1412bcc60* list = (ItemListHolder_1412bcc60*)pSaveLoadManager;
    int32_t count = list->count;
    if (index >= count)
        return;

    uint32_t slot = (uint32_t)(count - index - 1);
    void* item = ((GlobalItemList_1412bcc60*)list)->items[slot];
    if (item == 0)
        return;

    BGSSaveLoadFileEntry_DeleteGame(item);

    if (owner->flagged != 0)
        owner->refCount--;
}
}   // namespace f4m_1412bcc60

// @f4 0x1412bd000
// UISaveLoadManager::ParseDateString   uisaveloadmanager.cpp:519
namespace f4m_1412bd010 {
struct _FILETIME {
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct _SYSTEMTIME {
    unsigned short wYear;
    unsigned short wMonth;
    unsigned short wDayOfWeek;
    unsigned short wDay;
    unsigned short wHour;
    unsigned short wMinute;
    unsigned short wSecond;
    unsigned short wMilliseconds;
};

extern "C" __declspec(dllimport) int __stdcall FileTimeToLocalFileTime(const _FILETIME* lpFileTime, _FILETIME* lpLocalFileTime);
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const _FILETIME* lpFileTime, _SYSTEMTIME* lpSystemTime);

class BSString {
public:
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

int FormatBSString(BSString* apString, const char* apFormat, ...);

class BGSSaveLoadFileEntry {
public:
    void GetSaveCreationFileTime(_FILETIME& arFileTime);
};

class UISaveLoadManager {
public:
    bool UISaveLoadManager_ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const;
};

// src: PC_PDB_2019 0x1412bd010 (UISaveLoadManager::ParseDateString)
bool UISaveLoadManager::UISaveLoadManager_ParseDateString(BGSSaveLoadFileEntry* apSaveEntry, BSString& arOutString) const {
    _FILETIME fileTime;
    apSaveEntry->GetSaveCreationFileTime(fileTime);
    if (fileTime.dwHighDateTime == 0 && fileTime.dwLowDateTime == 0) {
        return false;
    }
    _FILETIME localTime;
    FileTimeToLocalFileTime(&fileTime, &localTime);
    _SYSTEMTIME systemTime;
    FileTimeToSystemTime(&localTime, &systemTime);
    FormatBSString(&arOutString, "%u/%u/%d", systemTime.wMonth, systemTime.wDay, systemTime.wYear % 100);
    return true;
}
}   // namespace f4m_1412bd010

// @f4 0x1412bd0a0
// UISaveLoadManager::QueueLoadGame   uisaveloadmanager.cpp:420
namespace f4m_1412bd0b0 {
struct SoundEvent
{
    const char* resourceName;
    uint8_t initializationState[0x30];
    uint32_t instanceId;
    float volume;
    float pitch;
};

struct AudioManager
{
    uint8_t managerState[0x40];
    uint32_t flags;
    SoundEvent* activeEvent;
};

struct AudioEventVisitor;

extern AudioManager* pSaveLoadManager;
extern uint32_t LoadingMenu_uiLoadGameLevel;
extern float LoadingMenu_fLoadGameLevelProgress;
extern float LoadingMenu_fLoadGameLevelThreshold;

void BGSSaveLoadFileEntry_LoadData(SoundEvent* event);
uint32_t BGSSaveLoadFileEntry_GetPlayerLevel(SoundEvent* event);

void UISaveLoadManager_QueueLoadGame(AudioEventVisitor* visitor, SoundEvent* event)
{
    if (event)
    {
        BGSSaveLoadFileEntry_LoadData(event);
        const float pitch = event->pitch;
        const float volume = event->volume;
        LoadingMenu_uiLoadGameLevel = BGSSaveLoadFileEntry_GetPlayerLevel(event);
        LoadingMenu_fLoadGameLevelProgress = volume;
        LoadingMenu_fLoadGameLevelThreshold = pitch;
        AudioManager* manager = pSaveLoadManager;
        manager->flags |= 0x40;
        manager->activeEvent = event;
    }
}
}   // namespace f4m_1412bd0b0

// @f4 0x1412bd140
// `anonymous namespace'::SetLocationName   uisaveloadmanager.cpp:60
namespace f4m_1412bd150 {
// src: PC_PDB_2019 0x1412bd150
// anonymous-namespace helper that writes a save entry's display name into a movie text field.

struct Movie;

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void* vtable;
        Movie* pMovie;
        bool SetMember(void* object, const char* name, const Value& value, bool convert);
        void ObjectRelease(Value* value, void* object);
    };
    struct ValueUnion { void* pObject; };

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

} // namespace GFx
} // namespace Scaleform

struct BGSSaveLoadFileEntry;
extern void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* entry);

struct BGSSaveLoadFileEntry {
    char* pFileName;
    char* pPlayerName;
    char* pPlayerTitle;
    char* pLocation;
    char* pPlayTime;
    char* pRaceName;
    int iVersion;
    unsigned int uiSaveGameNumber;
    unsigned int iPlayerLevel;
    float fLevelProgress;
    float fLevelThreshold;
    unsigned int iScreenshotWidth;
    unsigned int iScreenshotHeight;
    unsigned int iScreenshotOffset;

    bool IsAutosave();
    bool IsQuicksave();
    bool IsModded();
    // LoadData called by placeholder below
    const char* GetLocation() const {
        if (!pLocation)
            BGSSaveLoadFileEntry_LoadData((BGSSaveLoadFileEntry*)this);
        return pLocation;
    }
};

static __inline const char* EnsureLocation(BGSSaveLoadFileEntry* e) {
    if (!e->pLocation)
        BGSSaveLoadFileEntry_LoadData(e);
    return e->pLocation;
}

extern bool BGSSaveLoadFileEntry_IsModded(BGSSaveLoadFileEntry* entry);
extern void UIUtils_CreateManagedString(Movie& movie, Scaleform::GFx::Value* value, const char* text);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);

extern const char DAT_142c4bb83[];
extern const char* DAT_14372e930;
extern const char* DAT_14372e948;
extern const char* DAT_14372e990;

void SetLocationName_f(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    char ptemp[0x104];
    strcpy_s(ptemp, sizeof(ptemp), BGSSaveLoadFileEntry_IsModded(apEntry) ? "[M] " : DAT_142c4bb83);

    const char* location;
    if (apEntry->IsQuicksave()) {
        location = DAT_14372e948;
    } else if (apEntry->IsAutosave()) {
        location = DAT_14372e930;
    } else {
        const char* loc = EnsureLocation(apEntry);
        if (loc && loc[0]) {
            loc = EnsureLocation(apEntry);
            location = loc;
        } else {
            location = DAT_14372e990;
        }
    }
    strcat_s(ptemp, sizeof(ptemp), location);

    Scaleform::GFx::Value newValue;
    newValue.pObjectInterface = 0;
    newValue.Type = 0;
    UIUtils_CreateManagedString(*arPanelObj.pObjectInterface->pMovie, &newValue, ptemp);

    arPanelObj.pObjectInterface->SetMember(arPanelObj.mValue.pObject, "text", newValue,
                                            (arPanelObj.Type & 0x8f) == 0xa);

    bool release = (((unsigned int)newValue.Type >> 6) & 1) != 0;
    if (release)
        newValue.pObjectInterface->ObjectRelease(&newValue, newValue.mValue.pObject);
}
}   // namespace f4m_1412bd150

// @f4 0x1412bd6f0
// <lambda_0bc98640ea0a5bcdbc3037d1c7bedf5b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bd700 {
struct FUN_1412bd700_Target;

struct FUN_1412bd700_Registry {
    uint8_t base[0x200];
    uint8_t table[1];
};

void BSResource_Streamer_RescheduleEntry(void* table, FUN_1412bd700_Target* target, uint32_t id);

extern FUN_1412bd700_Registry* DAT_1438ccfd0;

// Registers the target under the given id when one is supplied; always reports false.
bool lambda_0bc98640_op_call(const uint32_t* id, FUN_1412bd700_Target** target)
{
    if (*target) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, *target, *id);
    }
    return false;
}
}   // namespace f4m_1412bd700

// @f4 0x1412bd770
// <lambda_e421da7c43fd20e94045391b2d1d84f8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412bd780 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e421da7c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412bd780

// @f4 0x1412bd800
// <lambda_2899106d20868059a98f28b9b846d8a6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412bd810 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412bd810 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412bd810 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412bd810* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412bd810* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2899106d_op_call(void* context, Entry1412bd810** item)
{
    EntryManager1412bd810* manager = DAT_1438ccfd0;
    Entry1412bd810* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412bd810

// @f4 0x1412bd850
// <lambda_2899106d20868059a98f28b9b846d8a6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412bd860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2899106d(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1412bd860

// @f4 0x1412bd8d0
// <lambda_3c50c1a09281a001c3b6377c86b0271a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412bd8e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3c50c1a0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412bd8e0

// @f4 0x1412bd8f0
// <lambda_3c50c1a09281a001c3b6377c86b0271a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412bd900 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_3c50c1a0(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412bd900

// @f4 0x1412bd930
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSFixedString,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:1505
namespace f4m_1412bd940 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StringTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1f2d4251e3d5752285bb7ed3bee06bcd_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_: the work done on each entry (its type has no name in C++).
struct Work1f2d4251 {
    // _lambda_1f2d4251e3d5752285bb7ed3bee06bcd_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_1f2d4251_op_call(uint64_t key, BSFixedString& value);

    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& value) { return lambda_1f2d4251_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void StringTable::BSTScatterTableBase_ForEachImpl<Work1f2d4251>(Work1f2d4251& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1412bd940

// @f4 0x142ad1350
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ad1360 {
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
}   // namespace f4m_142ad1360

// @f4 0x142ad1380
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ad1390 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ad1390

// @f4 0x142ad1390
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142ad13a0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ad13a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ad13a0

// @f4 0x142ad13e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ad13f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ad13f0

// @f4 0x142ad13f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ad1400 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ad1400

// @f4 0x142ad1400
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad1410 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad1410

// @f4 0x142bf6860
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf6870 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bf6870

// @f4 0x142bf68c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf68d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf68d0

// @f4 0x142bf68d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf68e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf68e0
