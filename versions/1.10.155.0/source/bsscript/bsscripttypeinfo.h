#pragma once
#include "bssystem/bstsmartpointer.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IComplexType; class ObjectTypeInfo; class StructTypeInfo; class TypeInfo; }

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        NONE,
        OBJECT,
        STRING,
        INT,
        FLOAT,
        BOOL,
        VAR,
        STRUCT,
        TYPE_MAX,
        ARRAY_TYPE_START = 10,
        ARRAY_OBJECT,
        ARRAY_STRING,
        ARRAY_INT,
        ARRAY_FLOAT,
        ARRAY_BOOL,
        ARRAY_VAR,
        ARRAY_STRUCT,
        ARRAY_TYPE_MAX,
        RAWTYPE_FORCE_UINT32_SIZE = -1,
    };
    TypeInfo(BSScript::StructTypeInfo * arOther, bool abIsArray);
    TypeInfo(const BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> & arOther, bool abIsArray);
    TypeInfo(BSScript::ObjectTypeInfo * arOther, bool abIsArray);
    TypeInfo(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> & arOther, bool abIsArray);
    TypeInfo(BSScript::TypeInfo::RawType aeRawType);
    TypeInfo(const BSScript::TypeInfo & arOther, bool abIsArray);
    TypeInfo(const BSScript::TypeInfo & aeRawType);
    TypeInfo();
    BSScript::TypeInfo & operator=(const BSScript::TypeInfo & arOther);
    void MakeNone();
    BSScript::TypeInfo::RawType GetRawType() const;
    BSScript::ObjectTypeInfo * GetObjectTypeInfo() const;
    BSScript::StructTypeInfo * GetStructTypeInfo() const;
    bool QIsArrayType() const;
    BSScript::TypeInfo::RawType GetArrayRawType() const;
    BSScript::ObjectTypeInfo * GetArrayObjectTypeInfo() const;
    BSScript::StructTypeInfo * GetArrayStructTypeInfo() const;
    bool operator==(const BSScript::TypeInfo & arOther) const;
    bool operator!=(const BSScript::TypeInfo & arOther) const;
    static bool ValidRawType(unsigned char aucType);
    static bool IsArrayType(BSScript::TypeInfo::RawType aeType);
    static BSScript::TypeInfo::RawType GetArrayType(BSScript::TypeInfo::RawType aeElementType);
    static BSScript::TypeInfo::RawType GetElementType(BSScript::TypeInfo::RawType aeArrayType);
private:
    bool QIsTypePtr() const;
    BSScript::IComplexType * QComplexTypePtr() const;
    static const unsigned __int64 uiComplexTypeIsArrayFlagC;
    union {
        BSScript::TypeInfo::RawType eRawType;
        BSScript::IComplexType * pComplexTypeInfo;
    } uData;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual BSScript::TypeInfo::RawType GetRawType() const = 0;
};

}  // namespace BSScript
