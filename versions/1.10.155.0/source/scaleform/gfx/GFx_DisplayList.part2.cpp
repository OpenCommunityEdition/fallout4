#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142205f30
// Scaleform::GFx::DisplayList::GetDisplayObjectByName   gfx_displaylist.cpp:208
namespace f4m_142205f40 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

extern "C" void GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);
extern "C" void GFx_ASStringNode_ResolveLowercase_Impl(ASStringNode* pNode);

class ASString {
public:
    ASStringNode* pNode;

    ASString() {}
    ~ASString() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(node);
        }
    }

    bool Compare_CaseInsensitive_Resolved(const ASString& str) const {
        if (!pNode->pLower)
            GFx_ASStringNode_ResolveLowercase_Impl(pNode);
        return str.pNode->pLower == pNode->pLower;
    }
};

class DisplayObject;

class DisplayObjectBase {
public:
    char pad[0x6b];
    unsigned char Flags;
};

class DisplayObject : public DisplayObjectBase {
public:
    ASString GFx_DisplayObject_GetName() const;
};

class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* pCharacter;
        unsigned int TreeIndex;
        unsigned int MaskTreeIndex;
    };

    struct DisplayArrayData {
        DisplayEntry* Data;
        unsigned __int64 Size;
        unsigned __int64 Policy;
    };

    struct DisplayArray {
        DisplayArrayData Data;
    };

    DisplayArray DisplayObjectArray;
    void* DepthToIndexMap;
    mutable DisplayObject* pCachedChar;
    unsigned short ModId;
    unsigned char Flags;

    // src: PC_PDB_2019 0x142205f40
    DisplayObject* GetDisplayObjectByName(const ASString& name, bool caseSensitive) const;
};

// src: PC_PDB_2019 0x142205f40
DisplayObject* DisplayList::GetDisplayObjectByName(const ASString& name, bool caseSensitive) const
{
    if (name.pNode->Size == 0)
        return nullptr;

    DisplayObjectBase* pCharacter = nullptr;

    if (caseSensitive) {
        if (pCachedChar && pCachedChar->GFx_DisplayObject_GetName().pNode == name.pNode)
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->GFx_DisplayObject_GetName().pNode == name.pNode) {
                pCharacter = pEntryChar;
                break;
            }
        }
    } else {
        if (!name.pNode->pLower)
            GFx_ASStringNode_ResolveLowercase_Impl(name.pNode);

        if (pCachedChar && pCachedChar->GFx_DisplayObject_GetName().Compare_CaseInsensitive_Resolved(name))
            return pCachedChar;

        const unsigned __int64 size = DisplayObjectArray.Data.Size;
        for (unsigned __int64 i = 0; i < size; ++i) {
            DisplayObjectBase* pEntryChar = DisplayObjectArray.Data.Data[i].pCharacter;
            if (pEntryChar && (pEntryChar->Flags & 1) != 0 &&
                ((DisplayObject*)pEntryChar)->GFx_DisplayObject_GetName().Compare_CaseInsensitive_Resolved(name)) {
                pCharacter = pEntryChar;
                break;
            }
        }
    }

    if (pCharacter) {
        pCachedChar = (DisplayObject*)pCharacter;
    } else {
        pCachedChar = nullptr;
    }
    return pCachedChar;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142205f40

// @f4 0x142207c10
// Scaleform::GFx::DisplayList::SwapDepths   gfx_displaylist.cpp:123
namespace f4m_142207c20 {
namespace Scaleform {
template <class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template <class T, class A, class P> struct ArrayData {
  typedef T ValueType;
  T *Buffer;
  unsigned __int64 Size, Capacity;
  void Scaleform_ArrayDataBase_ResizeNoConstruct(const void *, unsigned __int64);
};
template <class D> class ArrayBase {
  typedef typename D::ValueType T;

public:
  typedef unsigned __int64 Index;
  D Data;
  T &operator[](Index i) { return Data.Buffer[i]; }
  void Scaleform_ArrayBase_RemoveAt(Index);
  void InsertAt(Index i, const T &v) {
    const Index old = Data.Size;
    Data.Scaleform_ArrayDataBase_ResizeNoConstruct(this, old + 1);
    for (Index n = old; n < old + 1; ++n)
      new (Data.Buffer + n) T;
    if (i < Data.Size - 1)
      memmove(Data.Buffer + i + 1, Data.Buffer + i,
              (Data.Size - i - 1) * sizeof(T));
    new (Data.Buffer + i) T(v);
  }
};
namespace GFx {

class DisplayObjectBase {
public:
  void *vtable;
  unsigned RefCount;
  char objectState[32];
  int Depth;
  unsigned CreateFrame;
  char placementState[54];
  unsigned short Flags;
  bool IsMarkedForRemove() const { return (Flags >> 15) & 1; }
  void AddRef() { ++RefCount; }
  void Scaleform_RefCountNTSImpl_Release() const;
};
class DisplayList {
  typedef unsigned __int64 Index;
  class DisplayEntry {
  public:
    DisplayEntry() : pCharacter(0), TreeIndex(~0u), MaskTreeIndex(~0u) {}
    DisplayObjectBase *pCharacter;
    unsigned TreeIndex, MaskTreeIndex;
    DisplayEntry(const DisplayEntry &o) {
      pCharacter = o.pCharacter;
      if (pCharacter)
        pCharacter->AddRef();
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
    }
    ~DisplayEntry() {
      if (pCharacter)
        pCharacter->Scaleform_RefCountNTSImpl_Release();
    }
    void SetCharacter(DisplayObjectBase *p) {
      if (pCharacter)
        pCharacter->Scaleform_RefCountNTSImpl_Release();
      pCharacter = p;
      if (p)
        p->AddRef();
    }
    __forceinline DisplayEntry &operator=(const DisplayEntry &o) {
      SetCharacter(o.pCharacter);
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
      return *this;
    }
  };
  ArrayBase<
      ArrayData<DisplayEntry, AllocatorLH<DisplayEntry, 2>, ArrayDefaultPolicy>>
      DisplayObjectArray;
  void *DepthToIndexMap;
  DisplayObjectBase *pCachedChar;
  unsigned short ModId;
  unsigned char Flags;

public:
  Index FindDisplayIndex(int) const;

private:
  bool SwapRenderTreeNodes(DisplayObjectBase *, Index, Index);
  void RemoveFromRenderTree(DisplayObjectBase *, Index);
  void InsertIntoRenderTree(DisplayObjectBase *, Index);
  static void SetDepth(DisplayObjectBase *ch, int depth, unsigned frame) {
    if (ch) {
      ch->Depth = depth;
      ch->CreateFrame = frame + 1;
    }
  }

public:
  bool SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                  unsigned frame);
};
// src: PC_PDB_2019 0x142207c20
bool DisplayList::SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                             unsigned frame) {
  if (depth1 == depth2)
    return true;
  Index i = FindDisplayIndex(depth1);
  if (i >= DisplayObjectArray.Data.Size ||
      DisplayObjectArray[i].pCharacter->Depth != depth1 || i == Index(-1))
    return false;
  Index j = FindDisplayIndex(depth2);
  if ((i < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[i].pCharacter->IsMarkedForRemove()) ||
      (j < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[j].pCharacter->IsMarkedForRemove()))
    return false;
  pCachedChar = 0;
  if (j < DisplayObjectArray.Data.Size &&
      DisplayObjectArray[j].pCharacter->Depth == depth2) {
    {
      DisplayEntry &left = DisplayObjectArray[i],
                   &right = DisplayObjectArray[j];
      DisplayEntry temp(left);
      left = right;
      right = temp;
    }
    SwapRenderTreeNodes(owner, i, j);
    SetDepth(DisplayObjectArray[i].pCharacter, depth1, frame);
  } else {
    DisplayEntry de(DisplayObjectArray[i]);
    RemoveFromRenderTree(owner, i);
    DisplayObjectArray.Scaleform_ArrayBase_RemoveAt(i);
    if (i < j)
      --j;
    DisplayObjectArray.InsertAt(j, de);
    InsertIntoRenderTree(owner, j);
  }
  SetDepth(DisplayObjectArray[j].pCharacter, depth2, frame);
  ++ModId;
  if (Flags & 2)
    Flags |= 1;
  return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142207c20

// @f4 0x142207ec0
// Scaleform::GFx::DisplayList::SwapEntriesAtIndexes   gfx_displaylist.cpp:181
namespace f4m_142207ed0 {
// src: PC_PDB_2019 0x142207ed0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, helper names, layouts, base classes, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, Mask_IndirectTransform, HasIndirectTransform)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            enum FlagMasks
            {
                Mask_IndirectTransform = 0x8000
            };

            bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }

            uint8_t unknown018[0x52];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (DisplayEntry and its members and helpers, members, GetCount, GetDisplayObject, SwapRenderTreeNodes)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayEntry(const DisplayEntry& other)
                {
                    pCharacter = 0;
                    *this = other;
                }
                ~DisplayEntry()
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                }

                void operator=(const DisplayEntry& other)
                {
                    SetDisplayObject(other.GetDisplayObject());
                    TreeIndex = other.TreeIndex;
                    MaskTreeIndex = other.MaskTreeIndex;
                }
                void SetDisplayObject(DisplayObjectBase* object)
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                    pCharacter = object;
                    if (object)
                    {
                        object->AddRef();
                    }
                }
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        private:
            bool SwapRenderTreeNodes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        public:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            void* DepthToIndexMap;
            void* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        bool DisplayList::SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2)
        {
            if (origIndex1 == origIndex2)
            {
                return true;
            }

            // keep the first entry while its slot is overwritten
            DisplayEntry first = DisplayObjectArray[origIndex1];

            // entries with an indirect transform are not swapped
            if (first.GetDisplayObject()->HasIndirectTransform() ||
                (origIndex2 < DisplayObjectArray.GetSize() && GetDisplayObject(origIndex2)->HasIndirectTransform()))
            {
                return false;
            }

            ++ModId;
            DisplayObjectArray[origIndex1] = DisplayObjectArray[origIndex2];
            DisplayObjectArray[origIndex2] = first;
            return SwapRenderTreeNodes(owner, origIndex1, origIndex2);
        }
    }
}
}   // namespace f4m_142207ed0

