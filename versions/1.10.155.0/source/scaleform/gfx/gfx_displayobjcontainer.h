#pragma once
#include "scaleform/gfx/gfx_displaylist.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"

namespace Scaleform { class AmpMovieObjectDesc; class MemoryHeap; struct ArrayDefaultPolicy; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayLH; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class AvmDisplayObjContainerBase; class CharPosInfo; class CharacterDef; class EventId; class FontManager; class MovieDef; class MovieDefImpl; class MovieDefRootNode; class ResourceId; class Sprite; class SwfEvent; struct CharacterCreateInfo; }}
namespace Scaleform { namespace Render { template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class AvmDisplayObjContainerBase : public Scaleform::GFx::AvmInteractiveObjBase {
public:
    virtual void FillTabableArray(Scaleform::GFx::InteractiveObject::FillTabableParams *) = 0;
};

class DisplayObjContainer : public Scaleform::GFx::InteractiveObject {
public:
    virtual Scaleform::GFx::DisplayObjectBase * AddDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, const Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *, 260, Scaleform::ArrayDefaultPolicy> *, const void *, unsigned int, unsigned long, Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::InteractiveObject *) {
        return 0;
    }
    virtual void ExecuteImportedInitActions(Scaleform::GFx::MovieDef *) { }
    virtual Scaleform::GFx::Sprite * GetHitArea() const { return 0; }
    virtual Scaleform::GFx::Sprite * GetHitAreaHolder() const { return 0; }
    virtual void OnInsertionAsLevel(int);
    virtual void CreateAndReplaceDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, Scaleform::GFx::DisplayObjectBase **);
    DisplayObjContainer(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~DisplayObjContainer();
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return mDisplayList.GetBounds(transform);
    }

    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return 0; }
    virtual void PropagateScale9GridExists();
    virtual void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> & transform) const {
        return mDisplayList.GetRectBounds(transform);
    }

    virtual Scaleform::GFx::FontManager * GetFontManager() const;
    virtual void SetStateChangeFlags(unsigned char);
    void ClearDisplayList() {
        mDisplayList.Clear(this);
        SetDirtyFlag();
    }

    bool Contains(Scaleform::GFx::DisplayObjectBase *) const;
    virtual void ForceShutdown();
    Scaleform::GFx::DisplayObjectBase * GetCharacterAtDepth(int index, bool * pbool) {
        return mDisplayList.GetDisplayObjectAtDepth(index, pbool);
    }
    Scaleform::GFx::DisplayObjectBase * GetCharacterAtDepth(int);
    Scaleform::GFx::DisplayObjectBase * GetChildAt(unsigned int) const;
    Scaleform::GFx::DisplayObjectBase * GetChildByName(const Scaleform::GFx::ASString & asString) const {
        return mDisplayList.GetDisplayObjectByName(asString, true);
    }
    __int64 GetChildIndex(Scaleform::GFx::DisplayObjectBase * pdisplayObjectBase) const {
        return mDisplayList.FindDisplayIndex(pdisplayObjectBase);
    }
    Scaleform::GFx::ResourceId GetIdAtDepth(int);
    int GetLargestDepthInUse() const;
    unsigned int GetNumChildren() const { return static_cast<unsigned>(mDisplayList.GetCount()); }
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    void MoveDisplayObject(const Scaleform::GFx::CharPosInfo &);
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    virtual void PropagateKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual void PropagateFocusGroupMask(unsigned int);
    void ReplaceDisplayObject(const Scaleform::GFx::CharPosInfo &, Scaleform::GFx::DisplayObjectBase *, const Scaleform::GFx::ASString &);
    virtual void RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *);
    void RemoveDisplayObject();
    void RemoveDisplayObject(int, Scaleform::GFx::ResourceId);
    void VisitChildren(Scaleform::GFx::DisplayList::MemberVisitor *) const;
    const Scaleform::GFx::DisplayList & GetDisplayList() const { return mDisplayList; }
    Scaleform::GFx::DisplayList & GetDisplayList() { return mDisplayList; }
    void GetChildDescTree(Scaleform::AmpMovieObjectDesc *, Scaleform::MemoryHeap *) const;
    void FillTabableArray(Scaleform::GFx::InteractiveObject::FillTabableParams *);
    void DumpDisplayList(int, const char *);
    void CalcDisplayListHitTestMaskArray(Scaleform::Array<unsigned char, 2, Scaleform::ArrayDefaultPolicy> *, const Scaleform::Render::Point<float> &, bool) const;
    Scaleform::GFx::MovieDefRootNode * FindRootNode() const;
    virtual bool Has3D();
    virtual void UpdateViewAndPerspective();
protected:
    void AssignRootNode(bool);
private:
    Scaleform::MemoryHeap * GetMovieHeap() const;
    Scaleform::GFx::AvmDisplayObjContainerBase * GetAvmDispContainer() { return GetAvmObjImpl()->ToAvmDispContainerBase(); }
protected:
    Scaleform::GFx::DisplayList mDisplayList;  // 0xd8
    Scaleform::GFx::MovieDefRootNode * pRootNode;  // 0x108
};

}  // namespace GFx

}  // namespace Scaleform
