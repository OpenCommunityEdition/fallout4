#include "f4_common.h"
#include <intrin.h>

// @f4 0x1420f5370
// Scaleform::Alg::QuickSortSliced<Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>,327,Scaleform::ArrayDefaultPolicy>,Scaleform::GFx::TabIndexSortFunctor>   sf_alg.h:171
namespace f4m_1420f5380 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    uint64_t vtable;
    mutable int32_t RefCount;
    void AddRef() const { RefCount++; }
    void Release() const;
};

template <class C>
class Ptr {
public:
    C* pObject;
    Ptr(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator=(const Ptr<C>& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    operator C*() const { return pObject; }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
public:
    uint8_t unk10[0xac];
    int16_t TabIndex;
};

class TabIndexSortFunctor {
public:
    bool operator()(const InteractiveObject* a, const InteractiveObject* b) const {
        return a->TabIndex < b->TabIndex;
    }
};

}  // namespace GFx

struct ArrayDH_IObj_1420f5380 {
    Ptr<GFx::InteractiveObject>* Data;
    Ptr<GFx::InteractiveObject>& operator[](size_t i) { return Data[i]; }
};

namespace Alg {

template <class T>
static __forceinline void Swap(T& a, T& b) {
    T temp(a);
    a = b;
    b = temp;
}

// src: PC_PDB_2019 0x1420f5380
void QuickSortSliced_1420f5380(
    ArrayDH_IObj_1420f5380& arr,
    size_t start,
    size_t end,
    GFx::TabIndexSortFunctor less) {
    enum {
        Threshold = 9
    };

    if (end - start < 2) {
        return;
    }

    intptr_t stack[80];
    intptr_t* top = stack;
    intptr_t base = static_cast<intptr_t>(start);
    intptr_t limit = static_cast<intptr_t>(end);

    for (;;) {
        intptr_t len = limit - base;
        intptr_t i;
        intptr_t j;
        intptr_t pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i])) {
                Swap(arr[j], arr[i]);
            }
            if (less(arr[base], arr[i])) {
                Swap(arr[base], arr[i]);
            }
            if (less(arr[j], arr[base])) {
                Swap(arr[j], arr[base]);
            }

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j) {
                    break;
                }

                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;

            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base) {
                        break;
                    }
                }
            }
            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

}  // namespace Alg
}  // namespace Scaleform
}   // namespace f4m_1420f5380

// @f4 0x1420ff360
// Scaleform::GFx::MovieImpl::CreateNewInstanceName   gfx_playerimpl.cpp:5041
namespace f4m_1420ff370 {
namespace Scaleform {

class MsgFormat {
public:
    class Sink {
    public:
        int Type;
        char* pBuffer;
        size_t BufferSize;
    };
    MsgFormat(Sink const& sink);
    void Parse(char const* format);
    template <class T> void FormatD1(T const& value);
    void FinishFormatD();
    virtual ~MsgFormat();
private:
    char reserved[0x400 - 8];
};

namespace GFx {

struct ASStringNode {
    char reserved[0x18];
    unsigned int RefCount;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(char const* text);
};

class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++node->RefCount; }
    ASString(ASString const& other) : pNode(other.pNode) { ++pNode->RefCount; }
    ~ASString() {}
};

struct ManagerTable {
    char reserved[0x1e0];
    ASStringManager* (*GetManager)(void* self);
};

struct MovieRoot {
    ManagerTable* pTable;
};

class MovieImpl {
    char reserved0[0x18];
    MovieRoot* pRoot;
    char reserved1[0x28c0 - 0x20];
public:
    unsigned long InstanceNameCount;
    ASString CreateNewInstanceName();
};

// src: PC_PDB_2019 0x1420ff370
ASString MovieImpl::CreateNewInstanceName()
{
    ++InstanceNameCount;
    char pbuffer[48] = {0};
    MsgFormat::Sink sink;
    sink.Type = 2;
    sink.BufferSize = sizeof(pbuffer);
    sink.pBuffer = pbuffer;
    {
        MsgFormat format(sink);
        format.Parse("instance{0}");
        format.FormatD1<unsigned long>(InstanceNameCount);
        format.FinishFormatD();
    }
    ASStringManager* manager = pRoot->pTable->GetManager(pRoot);
    return ASString(manager->CreateStringNode(pbuffer));
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420ff370

// @f4 0x14210a870
// Scaleform::GFx::Value::ToString   gfx_playerimpl.cpp:5313
namespace f4m_14210a880 {
namespace Scaleform {
struct MemoryHeap {
    struct Operations { void* earlier[12]; void (*Free)(MemoryHeap*, void*); } *ops;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
class String {
    struct DataDesc { size_t Size; long RefCount; };
    size_t HeapTypeBits;
public:
    String();
    String(const char*);
    String(const wchar_t*);
    void operator=(const String&);
    void operator=(const char*);
    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(3));
        if (!_InterlockedDecrement(&data->RefCount)) Scaleform_Memory_pGlobalHeap->ops->Free(Scaleform_Memory_pGlobalHeap, data);
    }
};
size_t SFsprintf(char*,size_t,const char*,...);
namespace GFx {
namespace NumberUtil { const char* ToString(double, char* const, size_t, int); }
class Value {
    class ObjectInterface { public: void ToString(String*, const Value&) const; };
    ObjectInterface* pObjectInterface;
    enum ValueType { VT_Undefined, VT_Null, VT_Boolean, VT_Int, VT_UInt, VT_Number, VT_String, VT_WString, VT_Object, VT_Array, VT_DisplayObject, VT_Closure };
    ValueType Type;
    ValueType GetType() const { return ValueType(Type & 0x8f); }
    bool IsManaged() const { return (Type & 64) != 0; }
    union { bool BValue; int IValue; unsigned UIValue; double NValue;
            const char* StringValue; const char** ManagedString; const wchar_t* WString; } Data;
public:
    String ToString() const;
};
// src: PC_PDB_2019 0x14210a880
String Value::ToString() const {
    String result;
    switch (GetType()) {
    case 0: result = String("undefined"); break;
    case 1: result = String("null"); break;
    case 2: result = String(Data.BValue ? "true" : "false"); break;
    case 5: { char buf[64]; result = String(NumberUtil::ToString(Data.NValue,buf,sizeof(buf),10)); break; }
    case 3: { char buf[32]; SFsprintf(buf,sizeof(buf),"%d",Data.IValue); result = String(buf); break; }
    case 4: { char buf[32]; SFsprintf(buf,sizeof(buf),"%u",Data.UIValue); result = String(buf); break; }
    case 6: result = String(IsManaged() ? *Data.ManagedString : Data.StringValue); break;
    case 7: result = String(Data.WString); break;
    case 8: case 9: case 10: case 11: pObjectInterface->ToString(&result,*this); break;
    default: result = "<bad type>"; break;
    }
    return result;
}
} }
}   // namespace f4m_14210a880

