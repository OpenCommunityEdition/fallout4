#pragma once
#include "scaleform/gfx/gfx_buttondef.h"
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_displayobject.h"
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class AvmButtonBase; class ButtonDef; class EventId; class MovieDefImpl; class ResourceId; }}
namespace Scaleform { namespace Render { class TreeContainer; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}

namespace Scaleform {

namespace GFx {

class AvmButtonBase : public Scaleform::GFx::AvmInteractiveObjBase {
public:
    virtual void CreateCharacters() = 0;
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &) = 0;
    virtual bool OnButtonKeyEvent(const Scaleform::GFx::EventId &, int *) = 0;
    virtual void SwitchState(Scaleform::GFx::ButtonRecord::MouseState) = 0;
};

class Button : public Scaleform::GFx::InteractiveObject {
public:
    enum ButtonState {
        Up,
        Over,
        Down,
        Hit,
        StatesCount,
    };
    enum MouseFlags {
        IDLE,
        FLAG_OVER,
        FLAG_DOWN,
        OVER_DOWN,
        OVER_UP = 1,
        OUT_DOWN,
    };
    struct CharToRec {
        CharToRec(Scaleform::GFx::DisplayObjectBase * pch, const Scaleform::GFx::ButtonRecord * prec) : Char(pch), Record(prec) { }
        CharToRec() { }
        Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase> Char;  // 0x0
        const Scaleform::GFx::ButtonRecord * Record;  // 0x8
    };
    struct StateCharacters {
        Scaleform::Ptr<Scaleform::Render::TreeContainer> pRenNode;  // 0x0
        Scaleform::ArrayLH<Scaleform::GFx::Button::CharToRec, 2, Scaleform::ArrayDefaultPolicy> Characters;  // 0x8
    };
    typedef Scaleform::ArrayLH<Scaleform::GFx::Button::CharToRec, 2, Scaleform::ArrayDefaultPolicy> StateCharArray;
    Button(Scaleform::GFx::ButtonDef *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~Button();
    virtual void AdvanceFrame(bool, float);
    virtual void OnEventLoad();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::Button; }
    virtual Scaleform::Render::Rect<float> GetBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return pDef; }
    Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &, Scaleform::GFx::DisplayObjectBase *) const;
    virtual Scaleform::Render::Rect<float> GetRectBounds(const Scaleform::Render::Matrix2x4<float> &) const;
    virtual Scaleform::GFx::DisplayObjectBase::TopMostResult GetTopMostMouseEntity(const Scaleform::Render::Point<float> &, Scaleform::GFx::DisplayObjectBase::TopMostDescr *);
    virtual void OnEventUnload();
    virtual bool PointTestLocal(const Scaleform::Render::Point<float> &, unsigned char) const;
    virtual void Restart();
    virtual void SetStateChangeFlags(unsigned char);
    virtual void PropagateScale9GridExists();
    virtual void SetScale9Grid(const Scaleform::Render::Rect<float> &);
    virtual int CheckAdvanceStatus(bool);
    virtual Scaleform::Render::Rect<float> GetFocusRect() const;
    virtual bool OnMouseEvent(const Scaleform::GFx::EventId &);
    virtual void OnGettingKeyboardFocus(unsigned int, Scaleform::GFx::FocusMovedType);
    virtual bool OnKeyEvent(const Scaleform::GFx::EventId &, int *);
    virtual bool OnLosingKeyboardFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType);
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    virtual void PropagateNoAdvanceGlobalFlag();
    virtual void PropagateNoAdvanceLocalFlag();
    virtual void SetVisible(bool);
    void CreateCharacters();
    const Scaleform::GFx::AvmButtonBase * GetAvmButton() const { return GetAvmObjImpl()->ToAvmButttonBase(); }
    Scaleform::GFx::AvmButtonBase * GetAvmButton() { return GetAvmObjImpl()->ToAvmButttonBase(); }
    Scaleform::GFx::ButtonDef * GetButtonDef() const { return pDef; }
    Scaleform::Render::Rect<float> GetBoundsOfRecord(const Scaleform::Render::Matrix2x4<float> &, Scaleform::GFx::DisplayObjectBase *) const;
    Scaleform::Render::Rect<float> GetBoundsOfState(const Scaleform::Render::Matrix2x4<float> &, Scaleform::GFx::Button::ButtonState) const;
    Scaleform::GFx::Button::StateCharacters & GetCharacters(Scaleform::GFx::Button::ButtonState state) { return States[state]; }
    const Scaleform::GFx::Button::StateCharacters & GetCharacters(Scaleform::GFx::Button::ButtonState state) const { return States[state]; }
    const Scaleform::GFx::Button::StateCharacters & GetCharacters(Scaleform::GFx::ButtonRecord::MouseState ms) const {
        ButtonState state = Up;
        switch (ms) {
        case ButtonRecord::MouseUp:
            break;
        case ButtonRecord::MouseDown:
            state = Down;
            break;
        case ButtonRecord::MouseOver:
            state = Over;
            break;
        }
        return GetCharacters(state);
    }

    Scaleform::Render::TreeContainer * GetStateRenderContainer(Scaleform::GFx::Button::ButtonState state) const {
        return States[state].pRenNode;
    }

    Scaleform::Ptr<Scaleform::Render::TreeContainer> CreateStateRenderContainer(Scaleform::GFx::Button::ButtonState);
    virtual void RemoveDisplayObject(Scaleform::GFx::DisplayObjectBase *);
    void SetDirtyFlag();
    void SwitchState();
    void UnloadCharactersForState(Scaleform::GFx::Button::ButtonState);
    void ClearRenderTreeForState(Scaleform::GFx::Button::ButtonState);
    Scaleform::GFx::Button::ButtonState GetCurrentState() const { return GetButtonState(MouseState); }
    static Scaleform::GFx::Button::ButtonState GetButtonState(Scaleform::GFx::ButtonRecord::MouseState);
protected:
    Scaleform::GFx::ButtonDef * pDef;  // 0xd8
    Scaleform::GFx::Button::StateCharacters States[4];  // 0xe0
    int LastMouseFlags;  // 0x160
    int mMouseFlags;  // 0x164
    Scaleform::GFx::ButtonRecord::MouseState MouseState;  // 0x168
};

}  // namespace GFx

}  // namespace Scaleform
