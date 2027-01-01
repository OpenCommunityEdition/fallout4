#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_cxform.h"
#include "scaleform/render/render_filters.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_states.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ButtonActionBase; class ButtonRecord; class LoadProcess; class Stream; struct Scale9Grid; }}
namespace Scaleform { namespace Render { class FilterSet; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class ButtonRecord {
public:
    enum MouseState {
        MouseUp,
        MouseDown,
        MouseOver,
    };
    enum RecordFlags {
        Mask_HitTest = 1,
        Mask_Down,
        Mask_Over = 4,
        Mask_Up = 8,
        Mask_All = 15,
    };
    ButtonRecord() : Flags(0) { }
    bool MatchMouseState(Scaleform::GFx::ButtonRecord::MouseState) const;
    bool Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    bool IsHitTest() const;
    bool IsDown() const;
    bool IsOver() const;
    bool IsUp() const;
    unsigned char GetFlags() const { return Flags; }
    Scaleform::Render::Matrix2x4<float> ButtonMatrix;  // 0x0
    Scaleform::Render::Cxform ButtonCxform;  // 0x20
    Scaleform::Ptr<Scaleform::Render::FilterSet> pFilters;  // 0x40
    Scaleform::GFx::ResourceId CharacterId;  // 0x48
    unsigned short Depth;  // 0x4c
    Scaleform::Render::BlendMode BlendMode;  // 0x50
    unsigned char Flags;  // 0x54
};

class ButtonActionBase : public Scaleform::RefCountBase<Scaleform::GFx::ButtonActionBase, 258> {
public:
    virtual void Read(Scaleform::GFx::Stream *, Scaleform::GFx::TagType, unsigned int) = 0;
protected:
    virtual ~ButtonActionBase();
};

class ButtonDef : public Scaleform::GFx::CharacterDef {
public:
    ButtonDef();
    virtual ~ButtonDef();
    void InitEmptyButtonDef() { }
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Button; }
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float morphRatio) const { return Render::Rect<float>(0); }
    void SetScale9Grid(const Scaleform::Render::Rect<float> & r) {
        if (!pScale9Grid)
            pScale9Grid = SF_HEAP_AUTO_NEW(this) Scale9Grid(r);
        else
            *pScale9Grid = r;
    }

    Scaleform::Render::Rect<float> GetScale9Grid() const { return pScale9Grid ? pScale9Grid->Rect : Render::Rect<float>(0); }
    bool HasScale9Grid() const;
    virtual unsigned int GetResourceTypeCode() const { return 0x8100; }
    const Scaleform::GFx::ButtonRecord & GetRecordAt(unsigned __int64 i) const { return ButtonRecords[i]; }
    unsigned __int64 GetRecordsCount() const { return ButtonRecords.GetSize(); }
    const Scaleform::GFx::ButtonActionBase * GetButtonAction(unsigned __int64) const;
    unsigned __int64 GetButtonActionsCount() const;
    void AddButtonAction(Scaleform::GFx::ButtonActionBase *);
protected:
    Scaleform::ArrayLH<Scaleform::GFx::ButtonRecord, 258, Scaleform::ArrayDefaultPolicy> ButtonRecords;  // 0x20
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258, Scaleform::ArrayDefaultPolicy> ButtonActions;  // 0x38
    Scaleform::GFx::Scale9Grid * pScale9Grid;  // 0x50
    bool Menu;  // 0x58
};

}  // namespace GFx

}  // namespace Scaleform
