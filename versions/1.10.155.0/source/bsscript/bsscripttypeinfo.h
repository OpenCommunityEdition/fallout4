#pragma once
#include "bssystem/bstsmartpointer.h"

namespace BSScript {
class IComplexType;
class ObjectTypeInfo;
class StructTypeInfo;
class TypeInfo;
}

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
        RAWTYPE_FORCE_UINT32_SIZE = 0xffffffff,
    };
    TypeInfo(StructTypeInfo *arOther, bool abIsArray);
    TypeInfo(const BSTSmartPointer<StructTypeInfo> &arOther, bool abIsArray);
    TypeInfo(ObjectTypeInfo *arOther, bool abIsArray);
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo> &arOther, bool abIsArray);

    TypeInfo(RawType aeRawType) {
        MakeNone();
        uData.eRawType = aeRawType;
    }

    TypeInfo(const TypeInfo &arOther, bool abIsArray) : uData(arOther.uData) {
        bool bIsArray = QIsArrayType();
        if (bIsArray != abIsArray) {
            if (bIsArray) {
                if (QIsTypePtr())
                    uData.uiComplexType &= ~uiComplexTypeIsArrayFlagC;
                else
                    uData.eRawType = GetElementType(uData.eRawType);
            } else {
                if (QIsTypePtr())
                    uData.uiComplexType |= uiComplexTypeIsArrayFlagC;
                else
                    uData.eRawType = GetArrayType(uData.eRawType);
            }
        }
    }

    TypeInfo(const TypeInfo &arOther) : uData(arOther.uData) {}
    TypeInfo() { MakeNone(); }

    TypeInfo &operator=(const TypeInfo &arOther) {
        uData = arOther.uData;
        return *this;
    }

    void MakeNone() {
        uData.uiComplexType = 0;
        uData.eRawType = NONE;
    }

    RawType GetRawType() const;
    ObjectTypeInfo *GetObjectTypeInfo() const;
    StructTypeInfo *GetStructTypeInfo() const;

    bool QIsArrayType() const {
        return IsArrayType(uData.eRawType) || (QIsTypePtr() && (uData.uiComplexType & uiComplexTypeIsArrayFlagC) != 0);
    }

    RawType GetArrayRawType() const { return QIsArrayType() ? GetElementType(GetRawType()) : NONE; }
    ObjectTypeInfo *GetArrayObjectTypeInfo() const;
    StructTypeInfo *GetArrayStructTypeInfo() const;

    bool operator==(const TypeInfo &arOther) const { return arOther.uData.uiComplexType == uData.uiComplexType; }
    bool operator!=(const TypeInfo &arOther) const { return !(*this == arOther); }

    static bool ValidRawType(unsigned char aucType) {
        bool bInGap = aucType >= TYPE_MAX && aucType <= ARRAY_TYPE_START;
        return !bInGap && aucType < ARRAY_TYPE_MAX;
    }

    static bool IsArrayType(RawType aeType) { return aeType > ARRAY_TYPE_START && aeType < ARRAY_TYPE_MAX; }

    static RawType GetArrayType(RawType aeElementType) {
        return IsArrayType(aeElementType) ? aeElementType : static_cast<RawType>(aeElementType + ARRAY_TYPE_START);
    }

    static RawType GetElementType(RawType aeArrayType) {
        return IsArrayType(aeArrayType) ? static_cast<RawType>(aeArrayType - ARRAY_TYPE_START) : aeArrayType;
    }

private:
    // A value above all raw types is a pointer to an object or structure type. Its lowest bit says that it is an array of them.
    bool QIsTypePtr() const { return static_cast<unsigned int>(uData.eRawType) >= ARRAY_TYPE_MAX; }

    IComplexType *QComplexTypePtr() const {
        return QIsTypePtr() ? (QIsArrayType() ? reinterpret_cast<IComplexType *>(uData.uiComplexType & ~uiComplexTypeIsArrayFlagC)
                                              : uData.pComplexTypeInfo) : 0;
    }

    static const unsigned __int64 uiComplexTypeIsArrayFlagC = 1;
    union {
        RawType eRawType;
        IComplexType *pComplexTypeInfo;
        unsigned __int64 uiComplexType;
    } uData;
};

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

inline TypeInfo::RawType TypeInfo::GetRawType() const {
    RawType eretVal = uData.eRawType;
    if (QIsTypePtr()) {
        IComplexType *pcomplexType = QComplexTypePtr();
        eretVal = static_cast<RawType>((QIsArrayType() ? ARRAY_TYPE_START : 0) + pcomplexType->GetRawType());
    }
    return eretVal;
}

}  // namespace BSScript
