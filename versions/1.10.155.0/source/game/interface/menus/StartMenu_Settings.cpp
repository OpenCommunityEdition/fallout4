#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140bc10c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc10d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc10d0

// @f4 0x140bc1110
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc1120 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bc1120

// @f4 0x140bc36f0
// StartMenuBase::SendAudioOptions   startmenu_settings.cpp:406
#pragma push_macro("SF_INLINE")
namespace f4m_140bc3700 {
// The game's heap.  src: PC_PDB_2019 (class name)
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform



class TESForm;

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form type.  src: PC_PDB_2019 (enum name)
enum ENUM_FORM_ID {
};

// The game's loaded data.  src: PC_PDB_2019 (class name); layout src: reasoned (one array of forms per form type from
// +68)
class TESDataHandler {
public:
    // An array of form pointers.  src: reasoned (data, capacity, size; 0x18 bytes)
    struct FormArray {
        TESForm** data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
        struct iterator {
            iterator(TESForm** item) : current(item) {}
            TESForm*& operator*() const { return *current; }
            iterator& operator++()
            {
                ++current;
                return *this;
            }
            bool operator!=(const iterator& other) const { return current != other.current; }
            TESForm** current;
        };
        iterator begin()
        {
            TESForm** item = 0;
            if (size) {
                item = data;
            }
            return iterator(item);
        }
        iterator end()
        {
            TESForm** item;
            if (!size) {
                item = 0;
            } else {
                item = data + size;
            }
            return iterator(item);
        }
    };

    // Calls the functor on each form of a type until it stops.  src: modding community (Buffout 4 PDB name
    // TESDataHandler::ForEachFormOfType); body src: reasoned (the game's out-of-line copy)
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID type, F& functor)
    {
        FormArray& forms = formArrays[type];
        for (FormArray::iterator it = forms.begin(), end = forms.end(); it != end; ++it) {
            if (*it && functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad000[0x68];
    FormArray formArrays[1];   // +68
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;

// The audio system.  src: PC_PDB_2019 (class name); layout src: reasoned (the volume the audio settings show)
class BSAudioManager {
public:
    uint8_t pad000[0x210];
    float masterVolume;   // +210
};
// BSAudioManager::QPlatformInstance  // src: PC_PDB_2019 0x141ac9a70
BSAudioManager* BSAudioManager_QInstance();

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

namespace Scaleform {
namespace GFx {
    // A Scaleform movie.  src: PC_PDB_2019 (class name)
    class Movie;
}
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Marks the settings of each form as shown in the movie.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (the movie and the options array)
    class MarkAsShownFunctor {
    public:
        MarkAsShownFunctor(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value& options) : movie(movie), options(&options) {}
        // src: PC_PDB_2019 (bound name)
        BSContainer::ForEachResult operator()(TESForm* form);
        Scaleform::GFx::Movie* movie;
        Scaleform::GFx::Value* options;
    };
}

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: IMenu::uiMovie at +40)
class StartMenuBase {
public:
    uint8_t pad000[0x40];
    Scaleform::GFx::Movie* uiMovie;   // +40
protected:
    void SendAudioOptions(Scaleform::GFx::Value& arOptionArray);
};

// Fills the first audio option from the master volume, then marks the settings shown.  src: PC_PDB_2019 0x140bc3700
void StartMenuBase::SendAudioOptions(Scaleform::GFx::Value& arOptionArray)
{
    Scaleform::GFx::Value option;
    if (arOptionArray.GetElement(0, &option)) {
        float volume = BSAudioUtil::AudioVolumeToSlider(BSAudioManager_QInstance()->masterVolume);
        option.SetMember("ID", Scaleform::GFx::Value(27u));
        option.SetMember("value", Scaleform::GFx::Value(volume));
        option.SetMember("defaultVal", Scaleform::GFx::Value(1.0));
    }
    TESDataHandler* dataHandler = DAT_1458cf080;
    if (dataHandler) {
        nsStartMenu_Settings::MarkAsShownFunctor functor(uiMovie, arOptionArray);
        dataHandler->ForEachFormOfType(ENUM_FORM_ID(134), functor);
    }
}
}   // namespace f4m_140bc3700
#pragma pop_macro("SF_INLINE")

// @f4 0x140bc41d0
// <lambda_88faa18a03f5c021aa208621e58b3829>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc41e0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_88faa18a_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140bc41e0

// @f4 0x140bc4250
// <lambda_75af4ba4a30aa8d0b98dc6b437ddf71e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc4260 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_75af4ba4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc4260

// @f4 0x140bc42e0
// <lambda_b1befb8165520509d12f18f825d3a657>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc42f0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b1befb81_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bc42f0

// @f4 0x140bc4300
// <lambda_b1befb8165520509d12f18f825d3a657>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bc4310 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_b1befb81(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bc4310

// @f4 0x140bc4350
// <lambda_2ded65893956763beefad3438bd8191c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc4360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2ded6589_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140bc4360

// @f4 0x140bc43a0
// <lambda_2ded65893956763beefad3438bd8191c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bc43b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2ded6589(ManagedObject* const& object)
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
}   // namespace f4m_140bc43b0

// @f4 0x140bc4420
// TESDataHandler::ForEachFormOfType<nsStartMenu_Settings::MarkAsShownFunctor>   tesdatahandler.h:384
namespace f4m_140bc4430 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int nsStartMenu_Settings_MarkAsShownFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && nsStartMenu_Settings_MarkAsShownFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140bc4430

// @f4 0x140bc44a0
// nsStartMenu_Settings::MarkAsShownFunctor::operator()   startmenu_settings.cpp:162
#pragma push_macro("SF_INLINE")
namespace f4m_140bc44b0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        bool PushBack(void* data, const Value& value);
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform




// A Scaleform movie.  src: PC_PDB_2019 (class name)
namespace Scaleform {
namespace GFx {
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void GFx_Movie_CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

class TESFile;
class TESForm;
// A part of a form.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitializeDataComponent(TESFile* file);
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

// A form.  src: PC_PDB_2019 (class name and layout)
class TESForm : public BaseFormComponent {
public:
    uint64_t SourceFiles;            // +08 (a TESFileContainer)
    unsigned int iFormFlags;         // +10
    unsigned int iFormID;            // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;         // +1A
    uint8_t pad1B[0x5];
};

// A form's name.  src: PC_PDB_2019 (class name); virtual functions src: modding community (CommonLibF4)
class TESFullName : public BaseFormComponent {
public:
    virtual const char* GetFullName() const;
    virtual unsigned int GetFullNameLength() const;
    uint8_t pad08[0x8];
};

// The audio side of a sound category.  src: PC_PDB_2019 (class name)
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// A sound category, with its volume and whether the settings menu shows it.  src: PC_PDB_2019 (class name and bases);
// layout src: reasoned (the volume, the flags and the default menu volume the settings menu reads)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    // The category's flags.  src: reasoned (bit 1: shown in the settings menu)
    enum {
        kShouldAppearOnMenu = 1 << 1,
    };
    uint8_t pad38[0x10];
    float volumeMult;                 // +48
    uint8_t pad4C[0x14];
    unsigned int flags;               // +60
    uint8_t pad64[0x10];
    uint16_t defaultMenuValue;        // +74
};

// What a visitor returns.  src: PC_PDB_2019 (enum name BSContainer::ForEachResult); values src: reasoned
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// Audio conversions.  src: PC_PDB_2019 (namespace name)
namespace BSAudioUtil {
    // src: PC_PDB_2019 (bound name)
    float AudioVolumeToSlider(float volume);
}

// The start menu's settings helpers.  src: PC_PDB_2019 (namespace name)
namespace nsStartMenu_Settings {
    // Adds an entry for each sound category the settings menu shows.  src: PC_PDB_2019 (class name and layout)
    class MarkAsShownFunctor {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);
        Scaleform::GFx::Movie& rUIMovie;
        Scaleform::GFx::Value& rEntryList;
    };
}

// Adds a settings entry (name, id, volume and default volume) for a sound category that the menu shows.
// src: PC_PDB_2019 0x140bc44b0
BSContainer::ForEachResult nsStartMenu_Settings::MarkAsShownFunctor::operator()(TESForm* apForm)
{
    BGSSoundCategory* category = static_cast<BGSSoundCategory*>(apForm);
    bool shown = (category->flags & BGSSoundCategory::kShouldAppearOnMenu) != 0;
    if (shown) {
        Scaleform::GFx::Value entry;
        float volume = BSAudioUtil::AudioVolumeToSlider(category->volumeMult);
        float defaultVolume = BSAudioUtil::AudioVolumeToSlider((float)category->defaultMenuValue * (1.0f / 65535.0f));
        rUIMovie.GFx_Movie_CreateObject(&entry, 0, 0, 0);
        entry.SetMember("text", Scaleform::GFx::Value(category->GetFullName()));
        entry.SetMember("ID", Scaleform::GFx::Value(category->iFormID));
        entry.SetMember("value", Scaleform::GFx::Value(volume));
        entry.SetMember("defaultVal", Scaleform::GFx::Value(defaultVolume));
        rEntryList.PushBack(entry);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140bc44b0
#pragma pop_macro("SF_INLINE")

// @f4 0x142a8af90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a8afa0 {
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
}   // namespace f4m_142a8afa0

// @f4 0x142a8afc0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a8afd0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a8afd0

// @f4 0x142a8afd0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a8afe0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8afe0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a8afe0

// @f4 0x142a8b020
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a8b030 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a8b030

// @f4 0x142a8b030
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a8b040 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a8b040

// @f4 0x142a8b040
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a8b050 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a8b050

// @f4 0x142a8b050
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8b060 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8b060

// @f4 0x142a8b070
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8b080 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8b080

// @f4 0x142a8b090
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8b0a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8b0a0

// @f4 0x142a8b0a0
// `dynamic initializer for 'bCrosshairEnabled''   startmenu_settings.cpp:104
namespace f4m_142a8b0b0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bCrosshairEnabled_f;   // INIPrefSetting "bCrosshairEnabled"
void SettingT_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void destroy_bCrosshairEnabled();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bCrosshairEnabled": registers it with the INIPrefSettingCollection.
// src: STRING "bCrosshairEnabled" (the key of the setting at bCrosshairEnabled_f)
void InitINIPrefSetting_bCrosshairEnabled()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bCrosshairEnabled_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bCrosshairEnabled);
}
}   // namespace f4m_142a8b0b0

// @f4 0x142a8b100
// `dynamic initializer for 'bInvertMovementThumbstick''   startmenu_settings.cpp:119
namespace f4m_142a8b110 {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace f4m_142a8b110

// @f4 0x142a8b160
// `dynamic initializer for 'bSaveOnPause''   startmenu_settings.cpp:52
namespace f4m_142a8b170 {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace f4m_142a8b170

// @f4 0x142a8b1c0
// `dynamic initializer for 'bSaveOnRest''   startmenu_settings.cpp:49
namespace f4m_142a8b1d0 {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace f4m_142a8b1d0

// @f4 0x142a8b220
// `dynamic initializer for 'bSaveOnTravel''   startmenu_settings.cpp:51
namespace f4m_142a8b230 {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace f4m_142a8b230

// @f4 0x142a8b280
// `dynamic initializer for 'bSaveOnWait''   startmenu_settings.cpp:50
namespace f4m_142a8b290 {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace f4m_142a8b290

// @f4 0x142a8b2e0
// `dynamic initializer for 'bShowFloatingQuestMarkers''   startmenu_settings.cpp:48
namespace f4m_142a8b2f0 {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace f4m_142a8b2f0

// @f4 0x142a8b340
// `dynamic initializer for 'bShowQuestMarkers''   startmenu_settings.cpp:47
namespace f4m_142a8b350 {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace f4m_142a8b350

// @f4 0x142a8b3a0
// `dynamic initializer for 'fActorLODMax''   startmenu_settings.cpp:67
namespace f4m_142a8b3b0 {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace f4m_142a8b3b0

// @f4 0x142a8b410
// `dynamic initializer for 'fActorLODMin''   startmenu_settings.cpp:66
namespace f4m_142a8b420 {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace f4m_142a8b420

// @f4 0x142a8b480
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8b490 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8b490

// @f4 0x142a8b4a0
// `dynamic initializer for 'fGamepadHeadingSensitivityMax''   startmenu_settings.cpp:117
namespace f4m_142a8b4b0 {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace f4m_142a8b4b0

// @f4 0x142a8b510
// `dynamic initializer for 'fGamepadHeadingSensitivityMin''   startmenu_settings.cpp:116
namespace f4m_142a8b520 {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace f4m_142a8b520

// @f4 0x142a8b5f0
// `dynamic initializer for 'fItemLODMax''   startmenu_settings.cpp:65
namespace f4m_142a8b600 {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace f4m_142a8b600

// @f4 0x142a8b660
// `dynamic initializer for 'fItemLODMin''   startmenu_settings.cpp:64
namespace f4m_142a8b670 {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace f4m_142a8b670

// @f4 0x142a8b6d0
// `dynamic initializer for 'fLightLODFadeMax''   startmenu_settings.cpp:77
namespace f4m_142a8b6e0 {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace f4m_142a8b6e0

// @f4 0x142a8b740
// `dynamic initializer for 'fLightLODFadeMin''   startmenu_settings.cpp:76
namespace f4m_142a8b750 {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142a8b750

// @f4 0x142a8b7b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8b7c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8b7c0

// @f4 0x142a8b7d0
// `dynamic initializer for 'fMeshLODFadeScalarMax''   startmenu_settings.cpp:63
namespace f4m_142a8b7e0 {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace f4m_142a8b7e0

// @f4 0x142a8b840
// `dynamic initializer for 'fMeshLODFadeScalarMin''   startmenu_settings.cpp:62
namespace f4m_142a8b850 {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace f4m_142a8b850

// @f4 0x142a8b8b0
// `dynamic initializer for 'fMouseHeadingSensitivityMax''   startmenu_settings.cpp:114
namespace f4m_142a8b8c0 {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace f4m_142a8b8c0

// @f4 0x142a8b920
// `dynamic initializer for 'fMouseHeadingSensitivityMin''   startmenu_settings.cpp:113
namespace f4m_142a8b930 {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace f4m_142a8b930

// @f4 0x142a8b990
// `dynamic initializer for 'fObjectLODMax''   startmenu_settings.cpp:61
namespace f4m_142a8b9a0 {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace f4m_142a8b9a0

// @f4 0x142a8ba00
// `dynamic initializer for 'fObjectLODMin''   startmenu_settings.cpp:60
namespace f4m_142a8ba10 {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace f4m_142a8ba10

// @f4 0x142a8ba70
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8ba80 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8ba80

// @f4 0x142a8ba90
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8baa0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8baa0

// @f4 0x142a8bab0
// `dynamic initializer for 'fSpecularLODFadeMax''   startmenu_settings.cpp:82
namespace f4m_142a8bac0 {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace f4m_142a8bac0

// @f4 0x142a8bb20
// `dynamic initializer for 'fSpecularLODFadeMin''   startmenu_settings.cpp:81
namespace f4m_142a8bb30 {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142a8bb30

// @f4 0x142a8bb90
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8bba0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68b84;
extern float DAT_145a68b88;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68b84 = fBS2HkScaleSC_f;
    DAT_145a68b88 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8bba0

// @f4 0x142a8bbc0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8bbd0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68b74;
extern float DAT_145a68b78;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68b74 = fHk2BSScaleSC;
    DAT_145a68b78 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8bbd0

// @f4 0x142bd03d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd03e0 {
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
}   // namespace f4m_142bd03e0

// @f4 0x142bd0430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd0440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd0440

// @f4 0x142bd0440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd0450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd0450

// @f4 0x142bd0450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd0460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd0460

// @f4 0x142bd0460
// `dynamic atexit destructor for 'bCrosshairEnabled''
namespace f4m_142bd0470 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "bCrosshairEnabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bCrosshairEnabled_f;

void SettingDestructor_bCrosshairEnabled()
{
    bCrosshairEnabled_f = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&bCrosshairEnabled_f);

    Setting_dtor(&bCrosshairEnabled_f);
}
}   // namespace f4m_142bd0470

// @f4 0x142bd04a0
// `dynamic atexit destructor for 'bInvertMovementThumbstick''
namespace f4m_142bd04b0 {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace f4m_142bd04b0

// @f4 0x142bd04e0
// `dynamic atexit destructor for 'bSaveOnPause''
namespace f4m_142bd04f0 {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace f4m_142bd04f0

// @f4 0x142bd0520
// `dynamic atexit destructor for 'bSaveOnRest''
namespace f4m_142bd0530 {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace f4m_142bd0530

// @f4 0x142bd0560
// `dynamic atexit destructor for 'bSaveOnTravel''
namespace f4m_142bd0570 {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace f4m_142bd0570

// @f4 0x142bd05a0
// `dynamic atexit destructor for 'bSaveOnWait''
namespace f4m_142bd05b0 {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace f4m_142bd05b0

// @f4 0x142bd05e0
// `dynamic atexit destructor for 'bShowFloatingQuestMarkers''
namespace f4m_142bd05f0 {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace f4m_142bd05f0

// @f4 0x142bd0620
// `dynamic atexit destructor for 'bShowQuestMarkers''
namespace f4m_142bd0630 {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace f4m_142bd0630

// @f4 0x142bd0660
// `dynamic atexit destructor for 'fActorLODMax''
namespace f4m_142bd0670 {
// src: PC_PDB_2019 0x142a8b3b0: fActorLODMax. One definition, two functions: its dynamic initializer 0x142a8b3b0 and its atexit
// destructor 0x142bd0670.
SettingT<INISettingCollection> fActorLODMax("fActorLODMax:LOD", 15.0f);
}   // namespace f4m_142bd0670

// @f4 0x142bd06a0
// `dynamic atexit destructor for 'fActorLODMin''
namespace f4m_142bd06b0 {
// src: PC_PDB_2019 0x142a8b420: fActorLODMin. One definition, two functions: its dynamic initializer 0x142a8b420 and its atexit
// destructor 0x142bd06b0.
SettingT<INISettingCollection> fActorLODMin("fActorLODMin:LOD", 5.0f);
}   // namespace f4m_142bd06b0

// @f4 0x142bd06e0
// `dynamic atexit destructor for 'fGamepadHeadingSensitivityMax''
namespace f4m_142bd06f0 {
// src: PC_PDB_2019 0x142a8b4b0: fGamepadHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b4b0 and its atexit
// destructor 0x142bd06f0.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMax("fGamepadHeadingSensitivityMax:Controls", 1.5556f);
}   // namespace f4m_142bd06f0

// @f4 0x142bd0720
// `dynamic atexit destructor for 'fGamepadHeadingSensitivityMin''
namespace f4m_142bd0730 {
// src: PC_PDB_2019 0x142a8b520: fGamepadHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b520 and its atexit
// destructor 0x142bd0730.
SettingT<INISettingCollection> fGamepadHeadingSensitivityMin("fGamepadHeadingSensitivityMin:Controls", 0.4445f);
}   // namespace f4m_142bd0730

// @f4 0x142bd0760
// `dynamic atexit destructor for 'fHUDOpacity''
namespace f4m_142bd0770 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c556f0;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fHUDOpacity" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fHUDOpacity_f;

void SettingDestructor_fHUDOpacity()
{
    fHUDOpacity_f = &DAT_142c556f0;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&fHUDOpacity_f);

    Setting_dtor(&fHUDOpacity_f);
}
}   // namespace f4m_142bd0770

// @f4 0x142bd07a0
// `dynamic atexit destructor for 'fItemLODMax''
namespace f4m_142bd07b0 {
// src: PC_PDB_2019 0x142a8b600: fItemLODMax. One definition, two functions: its dynamic initializer 0x142a8b600 and its atexit
// destructor 0x142bd07b0.
SettingT<INISettingCollection> fItemLODMax("fItemLODMax:LOD", 10.0f);
}   // namespace f4m_142bd07b0

// @f4 0x142bd07e0
// `dynamic atexit destructor for 'fItemLODMin''
namespace f4m_142bd07f0 {
// src: PC_PDB_2019 0x142a8b670: fItemLODMin. One definition, two functions: its dynamic initializer 0x142a8b670 and its atexit
// destructor 0x142bd07f0.
SettingT<INISettingCollection> fItemLODMin("fItemLODMin:LOD", 1.5f);
}   // namespace f4m_142bd07f0

// @f4 0x142bd0820
// `dynamic atexit destructor for 'fLightLODFadeMax''
namespace f4m_142bd0830 {
// src: PC_PDB_2019 0x142a8b6e0: fLightLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8b6e0 and its atexit
// destructor 0x142bd0830.
SettingT<INISettingCollection> fLightLODFadeMax("fLightLODFadeMax:LOD", 3000.0f);
}   // namespace f4m_142bd0830

// @f4 0x142bd0860
// `dynamic atexit destructor for 'fLightLODFadeMin''
namespace f4m_142bd0870 {
// src: PC_PDB_2019 0x142a8b750: fLightLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8b750 and its atexit
// destructor 0x142bd0870.
SettingT<INISettingCollection> fLightLODFadeMin("fLightLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142bd0870

// @f4 0x142bd08a0
// `dynamic atexit destructor for 'fMeshLODFadeScalarMax''
namespace f4m_142bd08b0 {
// src: PC_PDB_2019 0x142a8b7e0: fMeshLODFadeScalarMax. One definition, two functions: its dynamic initializer 0x142a8b7e0 and its atexit
// destructor 0x142bd08b0.
SettingT<INISettingCollection> fMeshLODFadeScalarMax("fMeshLODFadeScalarMax:LOD", 3.0f);
}   // namespace f4m_142bd08b0

// @f4 0x142bd08e0
// `dynamic atexit destructor for 'fMeshLODFadeScalarMin''
namespace f4m_142bd08f0 {
// src: PC_PDB_2019 0x142a8b850: fMeshLODFadeScalarMin. One definition, two functions: its dynamic initializer 0x142a8b850 and its atexit
// destructor 0x142bd08f0.
SettingT<INISettingCollection> fMeshLODFadeScalarMin("fMeshLODFadeScalarMin:LOD", 1.0f);
}   // namespace f4m_142bd08f0

// @f4 0x142bd0920
// `dynamic atexit destructor for 'fMouseHeadingSensitivityMax''
namespace f4m_142bd0930 {
// src: PC_PDB_2019 0x142a8b8c0: fMouseHeadingSensitivityMax. One definition, two functions: its dynamic initializer 0x142a8b8c0 and its atexit
// destructor 0x142bd0930.
SettingT<INISettingCollection> fMouseHeadingSensitivityMax("fMouseHeadingSensitivityMax:Controls", 0.06f);
}   // namespace f4m_142bd0930

// @f4 0x142bd0960
// `dynamic atexit destructor for 'fMouseHeadingSensitivityMin''
namespace f4m_142bd0970 {
// src: PC_PDB_2019 0x142a8b930: fMouseHeadingSensitivityMin. One definition, two functions: its dynamic initializer 0x142a8b930 and its atexit
// destructor 0x142bd0970.
SettingT<INISettingCollection> fMouseHeadingSensitivityMin("fMouseHeadingSensitivityMin:Controls", 0.01f);
}   // namespace f4m_142bd0970

// @f4 0x142bd09a0
// `dynamic atexit destructor for 'fObjectLODMax''
namespace f4m_142bd09b0 {
// src: PC_PDB_2019 0x142a8b9a0: fObjectLODMax. One definition, two functions: its dynamic initializer 0x142a8b9a0 and its atexit
// destructor 0x142bd09b0.
SettingT<INISettingCollection> fObjectLODMax("fObjectLODMax:LOD", 30.0f);
}   // namespace f4m_142bd09b0

// @f4 0x142bd09e0
// `dynamic atexit destructor for 'fObjectLODMin''
namespace f4m_142bd09f0 {
// src: PC_PDB_2019 0x142a8ba10: fObjectLODMin. One definition, two functions: its dynamic initializer 0x142a8ba10 and its atexit
// destructor 0x142bd09f0.
SettingT<INISettingCollection> fObjectLODMin("fObjectLODMin:LOD", 5.0f);
}   // namespace f4m_142bd09f0

// @f4 0x142bd0a20
// `dynamic atexit destructor for 'fSpecularLODFadeMax''
namespace f4m_142bd0a30 {
// src: PC_PDB_2019 0x142a8bac0: fSpecularLODFadeMax. One definition, two functions: its dynamic initializer 0x142a8bac0 and its atexit
// destructor 0x142bd0a30.
SettingT<INISettingCollection> fSpecularLODFadeMax("fSpecularLODFadeMax:LOD", 0.2f);
}   // namespace f4m_142bd0a30

// @f4 0x142bd0a60
// `dynamic atexit destructor for 'fSpecularLODFadeMin''
namespace f4m_142bd0a70 {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142bd0a70
