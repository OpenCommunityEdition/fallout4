#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1421e3a40
// Scaleform::GFx::CharacterHandle::CharacterHandle   gfx_displayobject.cpp:2066
namespace f4m_1421e3a50 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned char UByte;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }
        void AppendString(const char* putf8str, SPInt utf8StrSz = -1);
        String& operator+=(const char* psrc)
        {
            AppendString(psrc);
            return *this;
        }

        DataDesc* pData;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString& operator=(const ASString& src)
            {
                src.pNode->AddRef();
                pNode->Release();
                pNode = src.pNode;
                return *this;
            }
            ASStringManager* GetManager() const { return pNode->pManager; }
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            __forceinline ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            __forceinline ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            __forceinline ASString CreateString(const String& str) { return CreateString(str.ToCStr(), str.GetSize()); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
        };

        class ASMovieRootBase
        {
        public:
            UByte GetAVMVersion() const { return AVMVersion; }

            void* unk00[4];
            UByte AVMVersion;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void GetAbsolutePath(String* ppath) const;
        };

        // stand-in: only the movie root and the AVM object offset are reached here
        class DisplayObject
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
            bool HasAvmObject() const { return AvmObjOffset != 0; }
            AvmDisplayObjBase* GetAvmObjImpl() const { return reinterpret_cast<AvmDisplayObjBase*>((UByte*)this + ((UPInt)AvmObjOffset << 2)); }

            void* unk00[4];
            ASMovieRootBase* pASRoot;
            void* unk28[8];
            UByte unk68[5];
            UByte AvmObjOffset;
        };

        class CharacterHandle
        {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            int RefCount;
            DisplayObject* pCharacter;
            ASString Name;
            ASString NamePath;
            ASString OriginalName;
        };

        // src: PC_PDB_2019 0x1421e3a50
        CharacterHandle::CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter)
            : Name(name), NamePath(name.GetManager()->CreateEmptyString()), OriginalName(name)
        {
            RefCount = 1;
            pCharacter = pcharacter;
            if (pcharacter && pcharacter->GetASMovieRoot()->GetAVMVersion() == 1)
            {
                String path;
                if (pparent)
                {
                    if (pparent->HasAvmObject())
                        pparent->GetAvmObjImpl()->GetAbsolutePath(&path);
                    path += ".";
                }
                path += Name.ToCStr();
                NamePath = name.GetManager()->CreateString(path);
            }
        }
    }
}
}   // namespace f4m_1421e3a50

// @f4 0x1421e6490
// Scaleform::GFx::DisplayObjectBase::GetRendererFloat   gfx_displayobject.cpp:1597
namespace f4m_1421e64a0 {
namespace Scaleform {
namespace Render {
class ContextImpl {
public:
    class Entry {
    public:
        void AddRef() { ++RefCount; }
        void Release() {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    public:
        void* pNext;
        size_t RefCount;   // 08
    };
};
class TreeNode : public ContextImpl::Entry {
public:
    float GetRendererFloat() const;
};
}
template <class C>
class Ptr {
public:
    Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
    float GetRendererFloat();
};
}
}

// src: PC_PDB_2019 0x1421e64a0
float Scaleform::GFx::DisplayObjectBase::GetRendererFloat() {
    Ptr<Render::TreeNode> node = GetRenderNode();
    return node->GetRendererFloat();
}
}   // namespace f4m_1421e64a0

// @f4 0x1421e7be0
// Scaleform::GFx::DisplayObjectBase::RemoveIndirectTransform   gfx_displayobject.cpp:1513
namespace f4m_1421e7bf0 {
// src: PC_PDB_2019 0x1421e7bf0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, slots)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int StatId>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (slot 0, member, AddRef, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

        void AddRef() const { RefCount++; }
        void Release() const;

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* source)
        {
            if (source)
            {
                source->AddRef();
            }
            pObject = source;
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Matrix2x4;
        template <class T> class Matrix3x4;

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix2x4<float>
        {
        public:
            float M[2][4];
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Matrix3x4<float>
        {
        public:
            float M[3][4];
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (member, AddRef, Release, destroyHelper)
            class Entry
            {
            public:
                void AddRef() { ++RefCount; }
                void Release()
                {
                    if (--RefCount == 0)
                    {
                        destroyHelper();
                    }
                }

                uint8_t unknown000[0x8];
                unsigned __int64 RefCount;

            protected:
                void destroyHelper();
            };
        }

        // src: PDB 1.10.155 (base, Clear3D, SetMatrix, SetMatrix3D, SetOrigScale9Parent)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            void Clear3D();
            void SetMatrix(const Matrix2x4<float>& matrix);
            void SetMatrix3D(const Matrix3x4<float>& matrix);
            void SetOrigScale9Parent(TreeNode* parent);
        };
    }

    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;
        class MovieImpl;

        // src: PDB 1.10.155 (FindDisplayIndex, InsertIntoRenderTree)
        class DisplayList
        {
            friend class DisplayObjectBase;

        public:
            __int64 FindDisplayIndex(const DisplayObjectBase* object) const;

        private:
            void InsertIntoRenderTree(DisplayObjectBase* container, unsigned __int64 position);
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (base, members, IndirectTransformDataType, HasIndirectTransform, GetMovieImpl, GetRenderNode, RemoveIndirectTransform)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            struct IndirectTransformDataType : public NewOverrideBase<322>
            {
                Render::Matrix3x4<float> OrigTransformMatrix;
                bool IsOrig3D;
            };

            Render::TreeNode* GetRenderNode() const;
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // 0x8000 in Flags: the object has an indirect transform
            bool HasIndirectTransform() const { return (Flags & 0x8000) != 0; }

        protected:
            void RemoveIndirectTransform();

        public:
            uint8_t unknown010[0x10];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x38];
            IndirectTransformDataType* pIndXFormData;
            unsigned short ClipDepth;
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (member, GetDisplayList)
        class DisplayObjContainer : public DisplayObjectBase
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            uint8_t unknown070[0x68];
            DisplayList mDisplayList;
        };

        // src: PDB 1.10.155 (IndirectTransPair with its members, RemoveIndirectTransformPair)
        class MovieImpl
        {
        public:
            struct IndirectTransPair
            {
                Ptr<Render::TreeNode> TransformParent;
                Ptr<DisplayObjectBase> Obj;
                Ptr<DisplayObjContainer> OriginalParent;
                int OrigParentDepth;
            };

            IndirectTransPair RemoveIndirectTransformPair(DisplayObjectBase* target);
        };

        void DisplayObjectBase::RemoveIndirectTransform()
        {
            if (HasIndirectTransform())
            {
                Ptr<Render::TreeNode> node = GetRenderNode();

                // put back the transform the node had before the indirect one
                if (!pIndXFormData->IsOrig3D)
                {
                    node->Clear3D();
                    node->SetMatrix(reinterpret_cast<const Render::Matrix2x4<float>&>(pIndXFormData->OrigTransformMatrix));
                }
                else
                {
                    node->SetMatrix3D(pIndXFormData->OrigTransformMatrix);
                }
                delete pIndXFormData;
                pIndXFormData = 0;
                Flags &= ~0x8000;

                // the movie drops its record; the object goes back into its first parent's render tree
                MovieImpl::IndirectTransPair p = GetMovieImpl()->RemoveIndirectTransformPair(this);
                if (p.OriginalParent.pObject)
                {
                    DisplayList& list = p.OriginalParent->GetDisplayList();
                    __int64 index = list.FindDisplayIndex(this);
                    if (index != -1)
                    {
                        list.InsertIntoRenderTree(p.OriginalParent.pObject, index);
                    }
                }

                node->SetOrigScale9Parent(0);
            }
        }
    }
}
}   // namespace f4m_1421e7bf0

// @f4 0x1421e8320
// Scaleform::GFx::DisplayObjectBase::SetCacheAsBitmap   gfx_displayobject.cpp:524
namespace f4m_1421e8330 {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
public:
    struct Methods {
        void* beforeAlloc[10];
        void* (MemoryHeap::*Alloc)(size_t, const AllocInfo*);
    };
    const Methods* methods;
};
class RefCountVImpl {
public:
    void Release();
};
namespace Render {
class Filter;
class FilterSet : public RefCountVImpl {
public:
    FilterSet(Filter*);
    FilterSet* Clone(bool deepCopy, MemoryHeap* heap) const;
    void SetCacheAsBitmap(bool enable);
};
class State {};
class FilterState : public State {
public:
    const FilterSet* GetFilters() const;
};
enum StateType { State_Filter = 3 };
class TreeNode {
public:
    const State* GetState(StateType type) const;
};
}
namespace GFx {
class DisplayObjectBase {
public:
    struct Methods {
        void* beforeSetFilters[56];
        void (DisplayObjectBase::*SetFilters)(const Render::FilterSet*);
    };
    struct Dispatch { const Methods* methods; };
    Render::TreeNode* GetRenderNode() const;
    virtual void SetCacheAsBitmap(bool enable);
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" bool Render_FilterSet_GetCacheAsBitmap(const Scaleform::Render::FilterSet*);

// src: PC_PDB_2019 0x1421e8330
void Scaleform::GFx::DisplayObjectBase::SetCacheAsBitmap(bool enable)
{
    if (!GetRenderNode())
        return;

    const Render::FilterState* state = static_cast<const Render::FilterState*>(
        GetRenderNode()->GetState(Render::State_Filter));
    const Render::FilterSet* filters;
    Render::FilterSet* replacement;
    if (state && (filters = state->GetFilters()) != nullptr) {
        if (enable == Render_FilterSet_GetCacheAsBitmap(filters))
            return;
        replacement = filters->Clone(false, nullptr);
        replacement->SetCacheAsBitmap(enable);
    } else {
        if (!enable)
            return;
        MemoryHeap* heap = Scaleform_Memory_pGlobalHeap;
        void* storage = (heap->*heap->methods->Alloc)(0x38, nullptr);
        replacement = storage ? new (storage) Render::FilterSet(nullptr) : nullptr;
        replacement->SetCacheAsBitmap(true);
    }
    const Methods* dispatch = reinterpret_cast<const Dispatch*>(this)->methods;
    (this->*dispatch->SetFilters)(replacement);
    if (replacement)
        replacement->Release();
}
}   // namespace f4m_1421e8330

// @f4 0x1421e9880
// Scaleform::GFx::DisplayObject::SetName   gfx_displayobject.cpp:1712
namespace f4m_1421e9890 {
namespace Scaleform {
    typedef size_t UPInt;

    // src: PC_PDB_2019 (struct name).  The allocation's statistics id.
    struct AllocInfo {
        AllocInfo(unsigned int auiStatId) : StatId(auiStatId) {}
        unsigned int StatId;
    };

    // src: PC_PDB_2019 (class name).  Free is its 13th virtual, AllocAutoHeap its 15th.
    class MemoryHeap {
    public:
        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void VirtualFunction06();
        virtual void VirtualFunction07();
        virtual void VirtualFunction08();
        virtual void VirtualFunction09();
        virtual void VirtualFunction10();
        virtual void VirtualFunction11();
        virtual void Free(void* ptr);
        virtual void VirtualFunction13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
    namespace GFx {
        class DisplayObject;

        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class ASStringNode {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;      // 00
            void* pManager;         // 08
            ASStringNode* pNext;    // 10
            unsigned int RefCount;  // 18
            unsigned int HashFlags; // 1C
            unsigned int Size;      // 20
        };

        // src: PC_PDB_2019 (class name)
        class ASString {
        public:
            ~ASString() { pNode->Release(); }

            bool IsEmpty() const { return pNode->Size == 0; }

            ASStringNode* pNode;
        };

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class CharacterHandle {
        public:
            CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter);

            static void* operator new(UPInt sz, const void* pheapAddr)
            {
                AllocInfo kInfo(0x142);
                return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sz, &kInfo);
            }
            static void operator delete(void* p, const void*) { Scaleform_Memory_pGlobalHeap->Free(p); }
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

            void Release()
            {
                if (--RefCount <= 0)
                    delete this;
            }

            void ChangeName(const ASString& name, DisplayObject* pparent);

            int RefCount;               // 00
            DisplayObject* pCharacter;  // 08
            ASString Name;              // 10
            ASString NamePath;          // 18
            ASString OriginalName;      // 20
        };
    }

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Pickable {
    public:
        explicit Pickable(C* p) : pV(p) {}
        C* GetPtr() const { return pV; }
        C* pV;
    };

    // src: PC_PDB_2019 (class name)
    template <class C>
    class Ptr {
    public:
        Ptr& operator=(const Pickable<C>& p)
        {
            if (pObject)
                pObject->Release();
            pObject = p.GetPtr();
            return *this;
        }
        C* operator->() const { return pObject; }
        operator bool() const { return pObject != nullptr; }

        C* pObject;
    };

    namespace GFx {
        // src: PC_PDB_2019 (class name).  Reasoned layout.
        class DisplayObjectBase {
        public:
            DisplayObject* GetParent() const { return pParent; }

            uint8_t pad00[0x38];
            DisplayObject* pParent;  // 38
            uint8_t pad40[0x70 - 0x40];
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class DisplayObject : public DisplayObjectBase {
        public:
            enum { Mask_InstanceBasedName = 0x2 };

            void SetName(const ASString& name);

            Ptr<CharacterHandle> pNameHandle;  // 70
            DisplayObject* pMaskCharacter;     // 78
            void* pScrollRect;                 // 80
            unsigned short Flags;              // 88
        };
    }
}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421e9890
void Scaleform::GFx::DisplayObject::SetName(const ASString& name)
{
    if (!name.IsEmpty())
        Flags &= ~Mask_InstanceBasedName;
    if (pNameHandle)
        pNameHandle->ChangeName(name, GetParent());
    else
        pNameHandle = Pickable<CharacterHandle>(new (this) CharacterHandle(name, GetParent(), this));
}
}   // namespace f4m_1421e9890

// @f4 0x1421e9a20
// Scaleform::GFx::DisplayObjectBase::SetProjectionCenter   gfx_displayobject.cpp:436
namespace f4m_1421e9a30 {
namespace Scaleform {
struct AllocInfo {
    unsigned StatId;
    explicit AllocInfo(unsigned statId) : StatId(statId) {}
};

class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
public:
    virtual void Free(void*);
private:
    virtual void HeapSlot13();
public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
template <class T> class Point {
public:
    T x, y;
    Point(const Point& other) : x(other.x), y(other.y) {}
    bool operator!=(const Point& other) const { return x != other.x || y != other.y; }
};
}

namespace GFx {
namespace NumberUtil {
union DoubleBits {
    double Value;
    uint64_t Bits;
    explicit DoubleBits(double value) : Value(value) {}
};

inline bool IsNaN(double value)
{
    DoubleBits number(value);
    return (number.Bits & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL &&
           (number.Bits & 0x000fffffffffffffULL) != 0;
}

inline bool IsNEGATIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0xfff0000000000000ULL;
}

inline bool IsPOSITIVE_INFINITY(double value)
{
    return DoubleBits(value).Bits == 0x7ff0000000000000ULL;
}
}

class DisplayObjectBase {
    struct PerspectiveDataType {
        float FieldOfView;
        float FocalLength;
        float ProjectionParameters[2];
        Render::Point<float> ProjectionCenter;
        __declspec(align(16)) float ViewMatrix[3][4];
        PerspectiveDataType();
        void* operator new(size_t size, const void* heapAddress, unsigned statId)
        {
            const AllocInfo info(statId);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(heapAddress, size, &info);
        }
        void operator delete(void* storage, const void*, unsigned)
        {
            Scaleform_Memory_pGlobalHeap->Free(storage);
        }
    };
    char unidentifiedDisplayState[0x50];
    PerspectiveDataType* pPerspectiveData;

public:
    virtual void SetProjectionCenter(Render::Point<float> center);
    virtual void UpdateViewAndPerspective();
};

// src: PC_PDB_2019 0x1421e9a30
void DisplayObjectBase::SetProjectionCenter(Render::Point<float> center)
{
    using namespace NumberUtil;
    if (IsNaN(center.x) || IsNaN(center.y))
        return;

    if (IsNEGATIVE_INFINITY(center.x) || IsPOSITIVE_INFINITY(center.x))
        center.x = 0.0f;
    if (IsNEGATIVE_INFINITY(center.y) || IsPOSITIVE_INFINITY(center.y))
        center.y = 0.0f;

    if (!pPerspectiveData)
        pPerspectiveData = new (this, 0x142) PerspectiveDataType;

    Render::Point<float>& projectionCenter = pPerspectiveData->ProjectionCenter;
    const float x = center.x;
    if (projectionCenter.x != x || projectionCenter.y != center.y) {
        const float y = center.y;
        projectionCenter.x = x;
        projectionCenter.y = y;
        DisplayObjectBase::UpdateViewAndPerspective();
    }
}
}
}
}   // namespace f4m_1421e9a30
