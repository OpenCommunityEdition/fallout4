#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <string.h>

// @f4 0x1426fd350
// BSScript::BoundScript::SimpleValue::SimpleValue   bsscriptboundscript.cpp:143
namespace f4m_1426fd360 {
class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *, const BSFixedString&);
extern BSFixedString& BSFixedString_op_assign(BSFixedString *, const BSFixedString&);
class BSFixedString {
public:
    const char *data;
    BSFixedString(const BSFixedString& rhs) { BSFixedString_ctor(this, rhs); }
    BSFixedString& operator=(const BSFixedString& rhs) { return BSFixedString_op_assign(this, rhs); }
};

namespace BSScript {
class BoundScript {
public:
    enum ValueType {
        String = 2, Struct = 7,
        ObjectArray = 11, StringArray, IntegerArray, FloatArray, BoolArray, VariableArray, StructArray
    };
    enum DiffType { Unchanged, Modified, Inherited, Added };
    class SimpleValue {
    public:
        unsigned eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
        SimpleValue(const SimpleValue& arOther);
        void BoundScript_SimpleValue_ConstructStruct(unsigned auiSize);
        void BoundScript_SimpleValue_ConstructArray(unsigned auiSize);
        void BoundScript_SimpleValue_DestructValue();
        SimpleValue& operator=(const SimpleValue& rhs) {
            if (&rhs != this) {
                BoundScript_SimpleValue_DestructValue();
                new (this) SimpleValue(rhs);
            }
            return *this;
        }
        static bool IsArrayType(unsigned type) {
            switch (type) {
                case ObjectArray:
                case StringArray:
                case IntegerArray:
                case FloatArray:
                case BoolArray:
                case VariableArray:
                case StructArray:
                    return true;
                default:
                    return false;
            }
        }
        void GetSize(unsigned& size, bool valid) const {
            if (valid) size = static_cast<unsigned>(data[0]);
        }
        template<class T> T *Elements() const { return reinterpret_cast<T *>(data[1]); }
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };
};

// src: PC_PDB_2019 0x1426fd360
BoundScript::SimpleValue::SimpleValue(const SimpleValue& arOther)
    : eType(arOther.eType), eDiffType(arOther.eDiffType) {
    if (eType == String) {
        new (data) BSFixedString(*reinterpret_cast<const BSFixedString *>(arOther.data));
    } else if (eType == Struct) {
        unsigned size = 0;
        arOther.GetSize(size, arOther.eType == Struct);
        BoundScript_SimpleValue_ConstructStruct(size);
        if (size) {
            PropertySetting *dst = Elements<PropertySetting>();
            for (unsigned i = 0; i < size; ++i)
                dst[i] = arOther.Elements<PropertySetting>()[i];
        } else {
            data[1] = 0;
        }
    } else if (eType >= ObjectArray && eType <= StructArray) {
        unsigned size = 0;
        arOther.GetSize(size, IsArrayType(arOther.eType));
        BoundScript_SimpleValue_ConstructArray(size);
        if (size) {
            if (eType == ObjectArray) {
                __int64 *dst = Elements<__int64>();
                for (unsigned i = 0; i < size; ++i)
                    dst[i] = arOther.Elements<__int64>()[i];
            } else if (eType == StructArray) {
                SimpleValue *dst = Elements<SimpleValue>();
                for (unsigned i = 0; i < size; ++i)
                    dst[i] = arOther.Elements<SimpleValue>()[i];
            } else {
                __int64 *dst = Elements<__int64>();
                for (unsigned i = 0; i < size; ++i) {
                    if (eType == StringArray)
                        reinterpret_cast<BSFixedString *>(dst)[i] = arOther.Elements<BSFixedString>()[i];
                    else
                        dst[i] = arOther.Elements<__int64>()[i];
                }
            }
        } else {
            data[1] = 0;
        }
    } else {
        data[0] = arOther.data[0];
        data[1] = arOther.data[1];
    }
}
}
}   // namespace f4m_1426fd360

// @f4 0x1426fd7f0
// BSScript::BoundScript::SimpleValue::FromArray   bsscriptboundscript.cpp:310
namespace f4m_1426fd800 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aString);

private:
    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template<class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType {};

    class SimpleValue
    {
    public:
        SimpleValue(const SimpleValue& aValue);
        SimpleValue& operator=(const SimpleValue& aValue);
        void AsObjectHandle(unsigned __int64& arValue) const;
        void AsInt(int& arValue) const;
        void AsFloat(float& arValue) const;
        void AsString(BSFixedString& arValue) const;
        void AsBool(bool& arValue) const;
        void FromArray(const BSScrapArray<SimpleValue>& akValue);

        // src: reasoned (the same inline test-then-read shows in FromArray and AsArray)
        unsigned int GetArraySize() const
        {
            unsigned int uiArraySize = 0;
            if (eType - 11 <= 6)
                uiArraySize = static_cast<unsigned int>(data[0]);
            return uiArraySize;
        }

    private:
        void DestructValue();
        void ConstructArray(unsigned int auiSize);
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): a value, or element count and array pointer
    };
};
}


// @f4-second-body 0x1426fd5f0
// src: PC_PDB_2019 0x1426fd5f0
BSScript::BoundScript::SimpleValue& BSScript::BoundScript::SimpleValue::operator=(const SimpleValue& aValue)
{
    if (&aValue != this)
    {
        DestructValue();
        new (this) SimpleValue(aValue);
    }
    return *this;
}

// @f4-second-body 0x1426fdc30
// src: PC_PDB_2019 0x1426fdc30
void BSScript::BoundScript::SimpleValue::AsObjectHandle(unsigned __int64& arValue) const
{
    if (eType == 1)
        arValue = data[0];
    else
        arValue = 0;
}

// @f4-second-body 0x1426fdc50
// src: PC_PDB_2019 0x1426fdc50
void BSScript::BoundScript::SimpleValue::AsInt(int& arValue) const
{
    if (eType == 3)
        arValue = *reinterpret_cast<const int*>(data);
    else
        arValue = 0;
}

// @f4-second-body 0x1426fdc70
// src: PC_PDB_2019 0x1426fdc70
void BSScript::BoundScript::SimpleValue::AsFloat(float& arValue) const
{
    if (eType == 4)
        arValue = *reinterpret_cast<const float*>(data);
    else
        arValue = 0.0f;
}

// @f4-second-body 0x1426fdc90
// src: PC_PDB_2019 0x1426fdc90
void BSScript::BoundScript::SimpleValue::AsString(BSFixedString& arValue) const
{
    arValue = eType == 2 ? *reinterpret_cast<const BSFixedString*>(data) : BSShaderDataEmptyPath();
}

// @f4-second-body 0x1426fdd00
// src: PC_PDB_2019 0x1426fdd00
void BSScript::BoundScript::SimpleValue::AsBool(bool& arValue) const
{
    arValue = eType == 5 && *reinterpret_cast<const bool*>(data);
}

// src: PC_PDB_2019 0x1426fd800
void BSScript::BoundScript::SimpleValue::FromArray(const BSScrapArray<SimpleValue>& akValue)
{
    unsigned int uiSize = akValue.size;
    bool bValid = uiSize != 0;
    int eElementType = 0;
    if (bValid)
    {
        eElementType = akValue[0].eType;
        bValid = eElementType != 0 && eElementType < 8;
    }
    if (bValid)
    {
        unsigned int eArrayType = eElementType;
        if (eElementType - 11u > 6)
            eArrayType = eElementType + 10;
        if (eArrayType != eType || GetArraySize() != uiSize)
        {
            DestructValue();
            eType = eArrayType;
            ConstructArray(uiSize);
        }
        for (unsigned int i = 0; i < uiSize; ++i)
        {
            switch (eElementType)
            {
            case 1:
            {
                unsigned __int64 uiHandle;
                akValue[i].AsObjectHandle(uiHandle);
                reinterpret_cast<unsigned __int64*>(data[1])[i] = uiHandle;
                break;
            }
            case 3:
            {
                int iValue;
                akValue[i].AsInt(iValue);
                reinterpret_cast<__int64*>(data[1])[i] = iValue;
                break;
            }
            case 4:
            {
                float fValue;
                akValue[i].AsFloat(fValue);
                reinterpret_cast<float*>(data[1])[i] = fValue;
                break;
            }
            case 5:
            {
                bool bValue;
                akValue[i].AsBool(bValue);
                reinterpret_cast<__int64*>(data[1])[i] = bValue ? 1 : 0;
                break;
            }
            case 2:
            {
                BSFixedString str;
                akValue[i].AsString(str);
                reinterpret_cast<BSFixedString*>(data[1])[i] = str;
                break;
            }
            case 7:
                reinterpret_cast<SimpleValue*>(data[1])[i] = akValue[i];
                break;
            }
        }
    }
    else
    {
        DestructValue();
        eType = 0;
    }
}
}   // namespace f4m_1426fd800

// @f4 0x1426fdac0
// BSScript::BoundScript::SimpleValue::FromStruct   bsscriptboundscript.cpp:404
namespace f4m_1426fdad0 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    BSFixedString(BSFixedString&&);
    BSFixedString& operator=(BSFixedString&&);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

class ScrapHeap;

template <class T>
void BSSwap(T& a, T& b);

template <>
inline void BSSwap<BSFixedString>(BSFixedString& a, BSFixedString& b)
{
    BSFixedString tmp(static_cast<BSFixedString&&>(a));
    a = static_cast<BSFixedString&&>(b);
    b = static_cast<BSFixedString&&>(tmp);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;

    BSTTuple(const T1& aFirst, const T2& aSecond)
        : first(aFirst), second(aSecond) {}

    BSTTuple& operator=(BSTTuple&& aOther)
    {
        BSSwap(aOther.first, first);
        BSSwap(second, aOther.second);
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    class const_iterator
    {
    public:
        static inline bool IsEmpty(const entry_type* p, const entry_type* end)
        {
            return p < end && !p->pNext;
        }

        static inline const entry_type* Seek(const entry_type* p, const entry_type* end)
        {
            while (IsEmpty(p, end))
                ++p;
            return p;
        }

        const_iterator(const entry_type* apCur, const entry_type* apEnd)
            : pCur(apCur), pEnd(apEnd)
        {
        }

        const_iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& aOther) const
        {
            return pCur != aOther.pCur;
        }

        BSTTuple<key_type, mapped_type> operator*() const
        {
            return BSTTuple<key_type, mapped_type>(pCur->key, pCur->value);
        }

    private:
        const entry_type* pCur;
        const entry_type* pEnd;
    };

    const_iterator begin() const
    {
        const entry_type* pCur = 0;
        const entry_type* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCur = const_iterator::Seek(pTable, pEnd);
        }
        return const_iterator(pCur, pEnd);
    }

    const_iterator end() const
    {
        const entry_type* pEnd = 0;
        if (pTable)
            pEnd = pTable + this->uiSize;
        return const_iterator(pEnd, pEnd);
    }

    unsigned int QSize() const
    {
        return this->uiSize - this->uiFree;
    }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScrapScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > > {};

namespace BSScript
{
class BoundScript
{
public:
    class SimpleValue
    {
    public:
        SimpleValue(const SimpleValue&);
        ~SimpleValue() { DestructValue(); }
        void FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& aValue);

    private:
        void DestructValue();
        void ConstructStruct(unsigned int auiCount);

        unsigned short eType;
        unsigned short eDiffType;
        struct
        {
            unsigned int uiCount;
            BSTTuple<BSFixedString, SimpleValue>* pElements;
        } data;
    };
};

// src: PC_PDB_2019 0x1426fdad0
void BoundScript::SimpleValue::FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& aValue)
{
    unsigned int uiCount = aValue.QSize();
    if (eType != 7 || data.uiCount != uiCount)
    {
        DestructValue();
        eType = 7;
        ConstructStruct(uiCount);
    }
    if (uiCount > 0)
    {
        BSTTuple<BSFixedString, SimpleValue>* pstructElementsA = data.pElements;
        unsigned int uicurElement = 0;
        auto fn = [&pstructElementsA, &uicurElement](BSTTuple<BSFixedString, SimpleValue>&& entry) {
            pstructElementsA[uicurElement] = static_cast<BSTTuple<BSFixedString, SimpleValue>&&>(entry);
        };
        for (auto it = aValue.begin(), end = aValue.end(); it != end; ++it)
        {
            fn(*it);
            ++uicurElement;
        }
    }
}
}
}   // namespace f4m_1426fdad0

// @f4 0x1426fdd10
// BSScript::BoundScript::SimpleValue::AsArray   bsscriptboundscript.cpp:477
namespace f4m_1426fdd20 {
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  void Deallocate();
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(pBuffer)[index]; }
  void Clear() {
    T *elements = static_cast<T *>(pBuffer);
    if (elements) {
      if (size) {
        size_t count = size;
        do {
          elements->~T();
          ++elements;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern bool BSTArray_SetSize(void *, unsigned);
extern void BoundScript_SimpleValue_FromString(void *, const BSFixedString &);

namespace BSScript {
namespace BoundScript {
class SimpleValue {
  unsigned eType : 16;
  unsigned eDiffType : 16;
  union {
    unsigned __int64 data[2];
    int intValue;
    bool boolValue;
    float floatValue;
    struct {
      unsigned count;
      void *array;
    } values;
  };

public:
  SimpleValue(const SimpleValue &);

private:
  void DestructValue();

public:
  ~SimpleValue() { DestructValue(); }
  void FromObjectHandle(unsigned __int64 value) {
    DestructValue();
    eType = ObjectHandle;
    data[0] = value;
  }
  void FromInt(int value) {
    DestructValue();
    eType = Integer;
    intValue = value;
  }
  void FromBool(bool value) {
    DestructValue();
    eType = Boolean;
    boolValue = value;
  }
  enum RawType {
    ObjectHandle = 1,
    Integer = 3,
    Float = 4,
    Boolean = 5,
    ArrayObject = 11,
    ArrayString,
    ArrayInt,
    ArrayFloat,
    ArrayBool,
    ArrayVar,
    ArrayStruct
  };
  RawType GetType() const { return static_cast<RawType>(eType); }
  bool IsArray() const { return eType >= ArrayObject && eType <= ArrayStruct; }
  void GetArraySize(unsigned &count) const {
    unsigned type = GetType();
    if (type >= ArrayObject && type <= ArrayStruct)
      count = values.count;
  }
  void AsArray(BSScrapArray<SimpleValue> &arkValue) const;
};

// src: PC_PDB_2019 0x1426fdd20
void SimpleValue::AsArray(BSScrapArray<SimpleValue> &arkValue) const {
  arkValue.Clear();
  if (IsArray() && values.array) {
    unsigned count = 0;
    GetArraySize(count);
    BSTArray_SetSize(&arkValue, count);
    for (unsigned i = 0; i < count; ++i) {
      switch (eType) {
      case ArrayObject:
        arkValue[i].FromObjectHandle(
            static_cast<unsigned __int64 *>(values.array)[i]);
        break;
      case ArrayInt:
        arkValue[i].FromInt(
            static_cast<int>(static_cast<unsigned __int64 *>(values.array)[i]));
        break;
      case ArrayFloat: {
        float value = static_cast<float *>(values.array)[i];
        SimpleValue &dest = arkValue[i];
        dest.DestructValue();
        dest.eType = Float;
        dest.floatValue = value;
        break;
      }
      case ArrayBool:
        arkValue[i].FromBool(static_cast<unsigned __int64 *>(values.array)[i] !=
                             0);
        break;
      case ArrayString:
        BoundScript_SimpleValue_FromString(&arkValue[i],
                      static_cast<BSFixedString *>(values.array)[i]);
        break;
      case ArrayStruct: {
        const SimpleValue &source = static_cast<SimpleValue *>(values.array)[i];
        SimpleValue &dest = arkValue[i];
        if (&source != &dest) {
          dest.~SimpleValue();
          new (&dest) SimpleValue(source);
        }
        break;
      }
      }
    }
  }
}
} // namespace BoundScript
} // namespace BSScript
}   // namespace f4m_1426fdd20

// @f4 0x1426fe290
// BSScript::BoundScript::SimpleValue::ConstructArray   bsscriptboundscript.cpp:650
namespace f4m_1426fe2a0 {
extern char DAT_1438cc980[];  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType { kUnchanged = 1 };  // enumerator name guessed; 1 is the constructed value

    class SimpleValue
    {
    public:
        SimpleValue()
        {
            eType = 0;
            eDiffType = kUnchanged;
            data[1] = 0;
            data[0] = 0;
        }
        ~SimpleValue() { DestructValue(); }

    private:
        void ConstructArray(unsigned int auiSize);
        void DestructValue();
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): string, or element count and array pointer.
    };
};
}

// src: PC_PDB_2019 0x1426fe2a0
void BSScript::BoundScript::SimpleValue::ConstructArray(unsigned int auiSize)
{
    data[0] = auiSize;
    if (auiSize)
    {
        // Type codes read as the Papyrus array types (guess from the element types built).
        if (eType == 11)  // object array: 8-byte handles, zeroed
        {
            __int64* pArray = new __int64[auiSize];
            memset(pArray, 0, auiSize * sizeof(__int64));
            data[1] = reinterpret_cast<__int64>(pArray);
        }
        else if (eType == 17)  // struct array
        {
            data[1] = reinterpret_cast<__int64>(new SimpleValue[auiSize]);
        }
        else if (eType == 12)  // string array
        {
            data[1] = reinterpret_cast<__int64>(new BSFixedString[auiSize]);
        }
        else  // int, float, bool and other 8-byte values
        {
            __int64* pArray = new __int64[auiSize];
            memset(pArray, 0, auiSize * sizeof(__int64));
            data[1] = reinterpret_cast<__int64>(pArray);
        }
    }
    else
    {
        data[1] = 0;
    }
}
}   // namespace f4m_1426fe2a0

// @f4 0x1426fe460
// BSScript::BoundScript::SimpleValue::ConstructStruct   bsscriptboundscript.cpp:684
namespace f4m_1426fe470 {
extern char DAT_1438cc980[];  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType { kUnchanged = 1 };  // enumerator name guessed; 1 is the constructed value

    class SimpleValue
    {
    public:
        SimpleValue()
        {
            eType = 0;
            eDiffType = kUnchanged;
            data[1] = 0;
            data[0] = 0;
        }
        ~SimpleValue();

    private:
        void ConstructStruct(unsigned int auiSize);
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // Value storage, including struct size and member pointer.
    };
};
}

// Struct member name inferred from its key and value.
struct StructMember
{
    BSFixedString name;
    BSScript::BoundScript::SimpleValue value;
};

// src: PC_PDB_2019 0x1426fe470
void BSScript::BoundScript::SimpleValue::ConstructStruct(unsigned int auiSize)
{
    data[0] = auiSize;
    if (auiSize)
        data[1] = reinterpret_cast<__int64>(new StructMember[auiSize]);
    else
        data[1] = 0;
}
}   // namespace f4m_1426fe470

// @f4 0x1426fe560
// BSScript::BoundScript::SimpleValue::DestructValue   bsscriptboundscript.cpp:697
namespace f4m_1426fe570 {
extern char DAT_1438cc980[];  // cbuffer
extern unsigned int DAT_1438cce00;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

inline void operator delete[](void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}

class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* data;
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType { kUnchanged = 1 };  // enumerator name guessed; 1 is the constructed value

    class SimpleValue
    {
    public:
        ~SimpleValue() { DestructValue(); }

    private:
        void DestructValue();
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): string, or element count and array pointer.
    };
};
}

// Struct member name inferred from its key and value.
struct StructMember
{
    BSFixedString name;
    BSScript::BoundScript::SimpleValue value;
};

// src: PC_PDB_2019 0x1426fe570
void BSScript::BoundScript::SimpleValue::DestructValue()
{
    // Type numbers as stored; their meanings (2 string, 7 struct, 11-17 arrays) are inferred from the element types.
    if (eType == 2)
    {
        reinterpret_cast<BSFixedString*>(&data[0])->~BSFixedString();
    }
    else if (eType == 7)
    {
        unsigned int uiCount = static_cast<unsigned int>(data[0]);
        StructMember* pMembers = reinterpret_cast<StructMember*>(data[1]);
        for (unsigned int i = 0; i < uiCount; ++i)
            pMembers[i].~StructMember();
        delete[] pMembers;
    }
    else if (eType >= 11 && eType <= 17)
    {
        if (eType == 11)
            delete[] reinterpret_cast<__int64*>(data[1]);
        else if (eType == 17)
            delete[] reinterpret_cast<SimpleValue*>(data[1]);
        else if (eType == 12)
            delete[] reinterpret_cast<BSFixedString*>(data[1]);
        else
            delete[] reinterpret_cast<__int64*>(data[1]);
    }
    data[1] = 0;
    data[0] = 0;
}
}   // namespace f4m_1426fe570

// @f4 0x1426fe720
// BSScript::BoundScript::Create   bsscriptboundscript.cpp:778
namespace f4m_1426fe730 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ref_FUN_1426ff4c0 {long count;Ref_FUN_1426ff4c0(void*,unsigned,unsigned,void*);static void* operator new(size_t,unsigned n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate((size_t)n*32+24,0,false);}void BSScript_BoundScript_scalar_deleting_destructor(unsigned);};
struct Source {char fields[0x10];unsigned packed;char unknown[4];char entries;};
struct Owner {Ref_FUN_1426ff4c0* ref;void BSScript_BoundScript_Create(void*,unsigned,unsigned,void*);};
void Owner::BSScript_BoundScript_Create(void* arg,unsigned value,unsigned n,void* entries){Context scope(0x16);Ref_FUN_1426ff4c0* result=new(n) Ref_FUN_1426ff4c0(arg,value,n,entries);Ref_FUN_1426ff4c0* old=ref;if(result!=old){if(result)_InterlockedIncrement(&result->count);ref=result;if(old&&!_InterlockedDecrement(&old->count))old->BSScript_BoundScript_scalar_deleting_destructor(1);}}
}   // namespace f4m_1426fe730

// @f4 0x1426fe810
// BSScript::BoundScript::Create   bsscriptboundscript.cpp:788
namespace f4m_1426fe820 {
// src: PC_PDB_2019 0x1426fe820

namespace BSStringPool { class Entry; }

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {};

// src: PC_PDB_2019 (class name)
template <class T, class R>
class BSTSmartPointer {
public:
    __forceinline BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pPtr;
        if (apObject != pOld) {
            if (apObject) apObject->IncRef();
            pPtr = apObject;
            if (pOld && pOld->DecRef() == 0) BSScript_BoundScript_scalar_deleting_destructor(pOld, 1);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSScript { class BoundScript; }
void* BSScript_BoundScript_scalar_deleting_destructor(BSScript::BoundScript* p, unsigned int f);

struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
class TypeInfo {
public:

    unsigned __int64 uiRawType;
};

// src: PC_PDB_2019 (class name)
class Variable {
public:
    Variable() { uiValue = 0; VarType.uiRawType = 0; }
    Variable(int) : VarType(), uiValue(0) {}
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// src: PC_PDB_2019 (class name)
class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType { kNone };
    struct Property {
        __forceinline Property() : usA(0), usB(1) {}
        BSFixedString sName;
        unsigned short usA;
        unsigned short usB;
        Variable kValue;
    };

    __forceinline BoundScript(const BSFixedString& asType, DiffType aeDiffType) : sType(asType), eDiffType(aeDiffType), uiPropertyCount(0)
    {
        for (unsigned int i = 0; i < uiPropertyCount; ++i)
            new (reinterpret_cast<Property*>(this + 1) + i) Property();
    }
    ~BoundScript();
    void* operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
    void operator delete(void* p);

    static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arOutResult, const BSFixedString& asType, DiffType aeDiffType);

    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned int uiPropertyCount : 29;
};

void BoundScript::Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arOutResult, const BSFixedString& asType, DiffType aeDiffType)
{
    MemoryContextScope kScope(0x16);
    arOutResult = new BoundScript(asType, aeDiffType);
}
}
}   // namespace f4m_1426fe820

// @f4 0x1426fe950
// BSScript::BoundScript::Create   bsscriptboundscript.cpp:799
namespace f4m_1426fe960 {
struct PropertySetting { char data[32]; };
struct BoundScript {
    int refCount;
    int pad;
    BSFixedString sType;
    unsigned int eDiffType : 3;
    unsigned int uiPropertyCount : 29;
    int pad2;
    PropertySetting properties[1];
};
struct BoundScriptPtr { BoundScript* pPtr; };

void* MemoryManager_Allocate(void* mgr, size_t size, unsigned int align, bool aligned);
void MemoryManager_UpdateInitState(void* mgr, unsigned int* fence);
BoundScript* BSScript_BoundScript_ctor(void* mem, const BSFixedString& type, int diff, unsigned int count, const PropertySetting* props);
void BSScript_BoundScript_scalar_deleting_destructor(BoundScript* obj, unsigned int flags);
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x1426fe960
void BoundScript_Create(BoundScriptPtr& arOutResult, const BSFixedString& asType, int aeDiffType, const BoundScript& arCopyFrom)
{
    struct ScopedContext {
        uint32_t previous;
        ScopedContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~ScopedContext() { etMemContextS = previous; }
    } scoped(22);
    unsigned int count = arCopyFrom.uiPropertyCount;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, (size_t)count * 32 + 24, 0, false);
    BoundScript* obj = mem ? BSScript_BoundScript_ctor(mem, asType, aeDiffType, count, count ? arCopyFrom.properties : 0) : 0;
    BoundScript* old = arOutResult.pPtr;
    if (obj != old) {
        if (obj)
            _InterlockedIncrement((long*)obj);
        arOutResult.pPtr = obj;
        if (old && _InterlockedDecrement((long*)old) == 0)
            BSScript_BoundScript_scalar_deleting_destructor(old, 1);
    }
}
}   // namespace f4m_1426fe960

// @f4 0x1426fec70
// BSScript::BoundScript::Copy   bsscriptboundscript.cpp:809
namespace f4m_1426fec80 {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int DAT_1438cce00;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ref_FUN_1426ff4c0 {long count;Ref_FUN_1426ff4c0(void*,unsigned,unsigned,void*);static void* operator new(size_t,unsigned n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate((size_t)n*32+24,0,false);}void BSScript_BoundScript_scalar_deleting_destructor(unsigned);};
struct Source {char fields[0x10];unsigned packed;char unknown[4];char entries;};
struct Owner {Ref_FUN_1426ff4c0* ref;void BSScript_BoundScript_Copy(Source*);};
void Owner::BSScript_BoundScript_Copy(Source* source){Context scope(0x16);unsigned n=source->packed>>3;Ref_FUN_1426ff4c0* result=new(n) Ref_FUN_1426ff4c0(&source->fields[8],(int)(source->packed<<29)>>29,n,n?&source->entries:0);Ref_FUN_1426ff4c0* old=ref;if(result!=old){if(result)_InterlockedIncrement(&result->count);ref=result;if(old&&!_InterlockedDecrement(&old->count))old->BSScript_BoundScript_scalar_deleting_destructor(1);}}
}   // namespace f4m_1426fec80

// @f4 0x1426fee60
// BSScript::BoundScript::MakeDiff   bsscriptboundscript.cpp:879
namespace f4m_1426fee70 {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct Unknown1426fee70ContextScope {
    Unknown1426fee70ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown1426fee70ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1426fee70Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown1426fee70Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray on the scrap heap.
template <class T>
class Unknown1426fee70Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1426fee70Array(uint32_t count)
    {
        heap = nullptr;
        data = nullptr;
        capacity = 0;
        BSTArrayBase_ctor(this);
        Unknown1426fee70Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }
    ~Unknown1426fee70Array()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            DestroyItems(items, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    uint32_t Add(const T& item)
    {
        Unknown1426fee70Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
        return index;
    }
};

struct BSTSmartPointerIntrusiveRefCount {
};

// A counted reference.  src: PC_PDB_2019 0x1426fee70 (parameter type)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSScript {

// An object's script and the values of its properties, which follow it in memory.  src: PC_PDB_2019 BSScript::BoundScript
class BoundScript {
public:
    enum DiffType {};

    // A property value.  src: PC_PDB_2019 BSScript::BoundScript::SimpleValue
    class SimpleValue {
    public:
        SimpleValue(const SimpleValue& other);
        ~SimpleValue() { DestructValue(); }

        uint32_t eType : 16;
        DiffType eDiffType : 16;
        int64_t data[2];

    private:
        void DestructValue();
    };

    // A property's name and value.  src: PC_PDB_2019 BSScript::BoundScript::PropertySetting
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };

    static void MakeDiff(BSTSmartPointer<BoundScript>& arOutDiff, const BoundScript& arChild);

    const PropertySetting* GetProperties() const { return reinterpret_cast<const PropertySetting*>(this + 1); }

    uint32_t refCount;
    BSFixedString sType;
    DiffType eDiffType : 3;
    uint32_t uiPropertyCount : 29;
};

} // namespace BSScript

// BSScript::BoundScript::Create<BSScrapArrayAllocator>.  src: f4decomp_symbols.json
void BSScript_BoundScript_Create_2(BSTSmartPointer<BSScript::BoundScript>& arOutBound, const BSFixedString& arType, BSScript::BoundScript::DiffType aeDiffType,
                   Unknown1426fee70Array<BSScript::BoundScript::PropertySetting>& arProperties);

namespace BSScript {

// Builds in arOutDiff a script of the child's type holding only the child's properties whose values are not
// inherited.  src: PC_PDB_2019 0x1426fee70
void BoundScript::MakeDiff(BSTSmartPointer<BoundScript>& arOutDiff, const BoundScript& arChild)
{
    Unknown1426fee70ContextScope context(0x16);
    Unknown1426fee70Array<PropertySetting> nonInherited(arChild.uiPropertyCount);
    const PropertySetting* properties = arChild.GetProperties();
    uint32_t count = arChild.uiPropertyCount;
    for (uint32_t i = 0; i < count; ++i) {
        const PropertySetting& property = properties[i];
        if (property.value.eDiffType != 2) {
            nonInherited.Add(property);
        }
    }
    BSScript_BoundScript_Create_2(arOutDiff, arChild.sType, arChild.eDiffType, nonInherited);
}

} // namespace BSScript
}   // namespace f4m_1426fee70

// @f4 0x142700030
// BSScript::BoundScript::Create<BSScrapArrayAllocator>   bsscriptboundscript.h:289
namespace f4m_142700040 {
// Files the thread's allocations under a memory context for its scope.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

class BSFixedString;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() { return size ? static_cast<T*>(Allocator::data) : 0; }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::BoundScript: the count at 0x00, a 0x18-byte header, then its property settings)
    class BoundScript
    {
    public:
        enum DiffType
        {
            DIFF_NONE = 0
        };

        // src: PC_PDB_2019 (BoundScript::PropertySetting, 32 bytes)
        struct PropertySetting
        {
            char cData[0x20];
        };

        ~BoundScript();

        long DecRef() { return _InterlockedDecrement(&iRefCount); }

        // Makes a bound script holding a copy of the property settings.
        template <class Allocator>
        static void Create(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, Allocator>& arValues);

        // Allocates the script with room for its settings after it.
        void* operator new(size_t auiSize, unsigned int auiSettingCount) { return MemoryManager::Instance().Allocate(auiSize + auiSettingCount * sizeof(PropertySetting), 0, false); }
        void operator delete(void* apMemory, unsigned int) { MemoryManager::Instance().Deallocate(apMemory, false); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        volatile long iRefCount;   // 0x00
        char cData04[0x18 - 4];

    private:
        BoundScript(const BSFixedString& asType, DiffType aeDiffType, unsigned int auiSettingCount, const PropertySetting* const apSettings);
    };
}

// BoundScript's scalar deleting destructor (delete with flag 1)
void* BSScript_BoundScript_scalar_deleting_destructor(BSScript::BoundScript* apScript, unsigned int auiFlags);

// A bound script is deleted through its scalar deleting destructor.
template <>
inline void BSTSmartPointerIntrusiveRefCount::Release<BSScript::BoundScript>(BSScript::BoundScript* apObject)
{
    if (apObject->DecRef() == 0)
        BSScript_BoundScript_scalar_deleting_destructor(apObject, 1);
}

// src: PC_PDB_2019 0x142700040
template <class Allocator>
void BSScript::BoundScript::Create(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, Allocator>& arValues)
{
    ScopedMemoryContext kContext(0x16);
    const unsigned int uiCount = arValues.size;
    arOutResult = new (uiCount) BoundScript(asType, aeDiffType, uiCount, uiCount ? static_cast<PropertySetting*>(arValues.Allocator::data) : 0);
}

template void BSScript::BoundScript::Create<BSScrapArrayAllocator>(BSTSmartPointer<BoundScript>& arOutResult, const BSFixedString& asType, DiffType aeDiffType, BSTArray<PropertySetting, BSScrapArrayAllocator>& arValues);
}   // namespace f4m_142700040

// @f4 0x1427001e0
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,B   bstbtree.h:531
namespace f4m_1427001f0 {
class BSFixedString {
public:
  const void *entry;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
  bool operator<=(const BSFixedString &rhs) const {
    const char *key = QString();
    return key <= rhs.QString();
  }
  bool operator==(const BSFixedString &rhs) const { return entry == rhs.entry; }
};
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSFixedString, BSFixedString,
                       BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    StringScrapTree;

template <>
class BSTBTreePolicy<BSFixedString, BSFixedString,
                     BSTScrapSet<BSFixedString>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSFixedString Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
  };
  static void ShiftRight(Node *, unsigned, unsigned);
  static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PC_PDB_2019 0x1427001f0
template <>
bool StringScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
    const Key &arKey, const Key &arValue,
    PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  bool ok;
  {
    Node *child = apNode->children[hi];
    EntryAccum accum;
    accum.right = 0;
    if (child) {
      ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue,
                       arPreviousValue, abRequireUnique);

    } else {
      accum.entry.key = arKey;
      aruiHeightModified = 1;
    }
    if (aruiHeightModified) {
      if (size < Capacity) {
        ShiftRight(apNode, hi, size);
        new (apNode->keys + hi) Entry(accum.entry);
        apNode->children[hi + 1] = accum.right;
        apNode->size = size + 1;
        aruiHeightModified = 0;
      } else {
        Node *right = NewNode();
        if (hi < Half) {
          arAccum.AdoptNodeEntry(apNode, Half - 1);
          const unsigned moveCount = Half - 1 - hi;
          if (moveCount) {
            size_t bytes = moveCount * sizeof(Entry);
            memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
            bytes = moveCount * sizeof(Node *);
            memmove_s(apNode->children + 2 + hi, bytes,
                      apNode->children + 1 + hi, bytes);
          }
          new (apNode->keys + hi) Entry(accum.entry);
          apNode->children[hi + 1] = accum.right;
          memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
                   Half * sizeof(Entry));
          memcpy_s(right->children + 1, Half * sizeof(Node *),
                   apNode->children + Half + 1, Half * sizeof(Node *));
        } else {
          unsigned dest = 0;
          const unsigned shift = hi - Half;
          if (shift) {
            arAccum.AdoptNodeEntry(apNode, Half);
            const unsigned prefix = shift - 1;
            MoveToNode(right, 0, apNode, Half + 1, prefix);
            new (right->keys + prefix) Entry(accum.entry);
            right->children[prefix + 1] = accum.right;
            dest = shift;
          } else {
            arAccum.entry.key = accum.entry.key;
            arAccum.right = accum.right;
          }
          if (dest < Half)
            MoveToNode(right, dest, apNode, Half + dest, Half - dest);
        }
        apNode->size = Half;
        right->size = Half;
        right->children[0] = arAccum.right;
        arAccum.right = right;
      }
      ok = true;
    }
  }
  return ok;
}
}   // namespace f4m_1427001f0

// @f4 0x142700550
// BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BSFixedString,BSFixedString,BSTScrapSet<BSFixedString>::Entry,B   bstbtree.h:461
namespace f4m_142700560 {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];
        Node* children[7];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += 6;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x142700560
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FixedStringTreePolicy;

template bool FixedStringTreePolicy::InsertEntry<FixedStringTreePolicy::NoOpFunctor>(FixedStringTreePolicy::Node*&, const BSFixedString&, const BSFixedString&, FixedStringTreePolicy::NoOpFunctor&, bool);
}   // namespace f4m_142700560

// @f4 0x1427011e0
// BSTArray<BSScript::BoundScript::PropertySetting,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1427011f0 {
// The engine's pooled string handle.  src: f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1427011f0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSScript {

// An object's script and the values of its properties.  src: PC_PDB_2019 BSScript::BoundScript
class BoundScript {
public:
    enum DiffType {};

    // A property value.  src: PC_PDB_2019 BSScript::BoundScript::SimpleValue
    class SimpleValue {
    public:
        SimpleValue(const SimpleValue& other);
        ~SimpleValue() { DestructValue(); }

        uint32_t eType : 16;
        DiffType eDiffType : 16;
        int64_t data[2];

    private:
        void DestructValue();
    };

    // A property's name and value.  src: PC_PDB_2019 BSScript::BoundScript::PropertySetting
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };
};

} // namespace BSScript

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown1427011f0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::Add.  src: PC_PDB_2019 0x1427011f0
    uint32_t BSTArray_Add(const BSScript::BoundScript::PropertySetting& aValue);
};

uint32_t Unknown1427011f0Array::BSTArray_Add(const BSScript::BoundScript::PropertySetting& aValue)
{
    Unknown1427011f0Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSScript::BoundScript::PropertySetting));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<BSScript::BoundScript::PropertySetting*>(data) + index) BSScript::BoundScript::PropertySetting(aValue);
    }
    return index;
}
}   // namespace f4m_1427011f0
