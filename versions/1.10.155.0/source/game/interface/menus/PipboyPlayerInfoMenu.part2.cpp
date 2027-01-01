#include "f4_common.h"
#include "Setting.h"
#include <cstring>
#include "MemoryManager.h"

// @f4 0x140b9d850
// PipboySubMenu::UpdateSimpleDataEntry<unsigned long,char>   pipboysubmenu.h:127
namespace f4m_140b9d860 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<char>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<char>* PipboyObject_GetPrimitiveMember(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, char>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<char>* member = object->PipboyObject_GetPrimitiveMember(memberName);
    out.SetMember(fieldName.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace f4m_140b9d860

// @f4 0x140b9d8e0
// PipboySubMenu::UpdateSimpleDataEntry<unsigned long,int>   pipboysubmenu.h:127
namespace f4m_140b9d8f0 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* PipboyObject_GetPrimitiveMember_2(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->PipboyObject_GetPrimitiveMember_2(memberName);
    out.SetMember(fieldName.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace f4m_140b9d8f0

// @f4 0x140b9d970
// PipboySubMenu::UpdateSimpleDataEntry<double,float>   pipboysubmenu.h:127
namespace f4m_140b9d980 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* BSFixedStringCS_QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* PipboyObject_GetPrimitiveMember_3(const BSFixedString& name);
};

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
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// PipboySubMenu::UpdateSimpleDataEntry<double,float>: copies a primitive member of the Pipboy data into a field of the menu's object.
// src: modding community (Buffout 4 PDB)
void PipboySubMenu_UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->PipboyObject_GetPrimitiveMember_3(memberName);
    out.SetMember(fieldName.BSFixedStringCS_QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace f4m_140b9d980
