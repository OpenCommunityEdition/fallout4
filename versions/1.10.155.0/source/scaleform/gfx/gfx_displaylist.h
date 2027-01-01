#pragma once
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class ASString; class CharPosInfo; class DisplayObject; class DisplayObjectBase; class EventId; class InteractiveObject; class ResourceId; }}
namespace Scaleform { namespace Render { template <class T> class Matrix2x4; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class DisplayList : public Scaleform::NewOverrideBase<322> {
public:
    enum AddFlags {
        Flags_ReplaceIfDepthIsOccupied = 1,
        Flags_DeadOnArrival,
        Flags_PlaceObject = 4,
    };
    class DisplayEntry {
    public:
        enum FrameFlags {
            Flag_MarkedForRemove = 1,
        };
        DisplayEntry(const Scaleform::GFx::DisplayList::DisplayEntry & src) : pCharacter(NULL) { operator=(src); }
        DisplayEntry() : pCharacter(0), TreeIndex(0xFFFFFFFF), MaskTreeIndex(0xFFFFFFFF) {}
        ~DisplayEntry() {
            if (pCharacter)
                pCharacter->Release();
        }

        void operator=(const Scaleform::GFx::DisplayList::DisplayEntry & src) {
            SetDisplayObject(src.pCharacter);
            TreeIndex = src.TreeIndex;
            MaskTreeIndex = src.MaskTreeIndex;
        }

        void SetDisplayObject(Scaleform::GFx::DisplayObjectBase * pch) {
            if (pCharacter)
                pCharacter->Release();
            pCharacter = pch;
            if (pCharacter)
                pCharacter->AddRef();
        }

        Scaleform::GFx::DisplayObjectBase * GetDisplayObject() const { return pCharacter; }
        int GetDepth() const { return pCharacter->GetDepth(); }
        int GetClipDepth() const { return pCharacter->GetClipDepth(); }
        bool IsMarkedForRemove() const { return pCharacter->IsMarkedForRemove(); }
        bool CanAdvanceChar() const;
        void MarkForRemove(bool v) { pCharacter->MarkForRemove(v); }
        void ClearMarkForRemove() { pCharacter->ClearMarkForRemove(); }
        bool IsInRenderTree() const { return TreeIndex != 0xFFFFFFFF; }
        bool IsMaskedTreeNode() const { return MaskTreeIndex != 0xFFFFFFFF; }
    private:
        Scaleform::GFx::DisplayObjectBase * pCharacter;  // 0x0
    public:
        unsigned int TreeIndex;  // 0x8
        unsigned int MaskTreeIndex;  // 0xc
    };
    struct MemberVisitor {
        virtual ~MemberVisitor();
        virtual void Visit(const Scaleform::GFx::ASString &, Scaleform::GFx::InteractiveObject *) = 0;
    };
    struct DepthToIndexMapElem {
        DepthToIndexMapElem(int depth = -1, unsigned int index = ~0u) : Depth(depth), Index(index) { }
        int Depth;  // 0x0
        unsigned int Index;  // 0x4
    };
    struct DepthToIndexContainer : public Scaleform::NewOverrideBase<322> {
        void SetElement(unsigned __int64 i, int depth, unsigned int index) {
            const DepthToIndexMapElem elem(depth, index);
            if (i < Array.GetSize())
                Array[i] = elem;
            else
                Array.PushBack(elem);
        }

        void SetSize(unsigned __int64 n) { Array.Resize(n); }
        const Scaleform::GFx::DisplayList::DepthToIndexMapElem &operator[](unsigned __int64 aiValue) const { return Array[aiValue]; }
        Scaleform::GFx::DisplayList::DepthToIndexMapElem &operator[](unsigned __int64 aiValue) { return Array[aiValue]; }
        unsigned __int64 GetSize() const { return Array.GetSize(); }
        Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DepthToIndexMapElem, 2, Scaleform::ArrayDefaultPolicy> Array;  // 0x0
    };
private:
    static int DepthLess(const Scaleform::GFx::DisplayList::DisplayEntry & entry, int depth) { return entry.GetDepth() < depth; }
    static int DepthLess1(const Scaleform::GFx::DisplayList::DepthToIndexMapElem & depthToIndexMapElem, int value) {
        return depthToIndexMapElem.Depth < value;
    }
    void CheckAndInvalidateDepthMappings() {
        if ((Flags & Flags_DeadOnArrival) != 0)
            Flags = Flags | Flags_ReplaceIfDepthIsOccupied;
    }
    void InsertIntoRenderTree(Scaleform::GFx::DisplayObjectBase *, unsigned __int64);
    void RemoveFromRenderTree(Scaleform::GFx::DisplayObjectBase *, unsigned __int64);
    void ReplaceRenderTreeNode(Scaleform::GFx::DisplayObjectBase *, unsigned __int64);
    bool SwapRenderTreeNodes(Scaleform::GFx::DisplayObjectBase *, unsigned __int64, unsigned __int64);
public:
    DisplayList();
    ~DisplayList() { delete DepthToIndexMap; }
    void AddDisplayObject(Scaleform::GFx::DisplayObjectBase *, unsigned __int64, Scaleform::GFx::DisplayObjectBase *);
    void AddDisplayObject(Scaleform::GFx::DisplayObjectBase *, const Scaleform::GFx::CharPosInfo &, Scaleform::GFx::DisplayObjectBase *, unsigned long);
    void AddEntryAtIndex(Scaleform::GFx::DisplayObjectBase *, unsigned __int64, Scaleform::GFx::DisplayObjectBase *);
    void MoveDisplayObject(Scaleform::GFx::DisplayObjectBase *, const Scaleform::GFx::CharPosInfo &);
    void ReplaceDisplayObject(Scaleform::GFx::DisplayObjectBase *, const Scaleform::GFx::CharPosInfo &, Scaleform::GFx::DisplayObjectBase *);
    void ReplaceDisplayObjectAtIndex(Scaleform::GFx::DisplayObjectBase *, unsigned __int64, Scaleform::GFx::DisplayObjectBase *);
    bool RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *, const Scaleform::GFx::DisplayObjectBase *);
    void RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *, int, Scaleform::GFx::ResourceId);
    void RemoveEntryAtIndex(Scaleform::GFx::DisplayObjectBase *, unsigned __int64);
    void Clear(Scaleform::GFx::DisplayObjectBase *);
    bool UnloadAll(Scaleform::GFx::DisplayObjectBase *);
    void MarkAllEntriesForRemoval(Scaleform::GFx::DisplayObjectBase *, unsigned int);
    void UnloadMarkedObjects(Scaleform::GFx::DisplayObjectBase *);
    bool UnloadDisplayObjectAtIndex(Scaleform::GFx::DisplayObjectBase *, unsigned __int64);
    void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    void PropagateKeyEvent(const Scaleform::GFx::EventId &, int *);
    __int64 FindDisplayIndex(const Scaleform::GFx::DisplayObjectBase *) const;
    unsigned __int64 FindDisplayIndex(int) const;
    unsigned __int64 GetDisplayIndex(int) const;
    bool SwapDepths(Scaleform::GFx::DisplayObjectBase *, int, int, unsigned int);
    bool SwapEntriesAtIndexes(Scaleform::GFx::DisplayObjectBase *, unsigned __int64, unsigned __int64);
    int GetLargestDepthInUse() const;
    unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
    Scaleform::GFx::DisplayObjectBase * GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }
    Scaleform::GFx::DisplayObjectBase * GetCharacterAtDepth(int, Scaleform::GFx::ResourceId, unsigned __int64 *) const;
    Scaleform::GFx::DisplayList::DisplayEntry &GetDisplayEntry(unsigned __int64 aiValue) { return DisplayObjectArray[aiValue]; }
    const Scaleform::GFx::DisplayList::DisplayEntry &GetDisplayEntry(unsigned __int64 aiValue) const { return DisplayObjectArray[aiValue]; }
    Scaleform::GFx::DisplayObjectBase * GetDisplayObjectAtDepth(int, bool *) const;
    Scaleform::GFx::DisplayObjectBase * GetDisplayObjectAtDepthAndUnmark(Scaleform::GFx::DisplayObjectBase *, int);
    Scaleform::GFx::DisplayObject * GetDisplayObjectByName(const Scaleform::GFx::ASString &, bool) const;
    void VisitMembers(Scaleform::GFx::DisplayList::MemberVisitor *) const;
    void ResetCachedCharacter() { pCachedChar = 0; }
    Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    void InvalidateDepthMappings() { Flags |= 3; }
    unsigned int GetCurModId() const { return ModId; }
    void CheckConsistency(Scaleform::GFx::DisplayObjectBase *) const {}
private:
    Scaleform::ArrayLH<Scaleform::GFx::DisplayList::DisplayEntry, 2, Scaleform::ArrayDefaultPolicy> DisplayObjectArray;  // 0x0
    Scaleform::GFx::DisplayList::DepthToIndexContainer * DepthToIndexMap;  // 0x18
    Scaleform::GFx::DisplayObject * pCachedChar;  // 0x20
    unsigned short ModId;  // 0x28
    unsigned char Flags;  // 0x2a
};

}  // namespace GFx

}  // namespace Scaleform
