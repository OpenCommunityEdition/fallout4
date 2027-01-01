#pragma once

namespace Scaleform { namespace GFx { class Bool3W; }}

namespace Scaleform {

namespace GFx {

class Bool3W {
public:
    Bool3W(const Scaleform::GFx::Bool3W &);
    Bool3W(bool);
    Bool3W();
    Scaleform::GFx::Bool3W & operator=(bool);
    Scaleform::GFx::Bool3W & operator=(const Scaleform::GFx::Bool3W &);
    bool operator==(bool) const;
    bool operator==(const Scaleform::GFx::Bool3W &) const;
    bool operator!=(bool) const;
    bool operator!=(const Scaleform::GFx::Bool3W &) const;
    bool IsDefined() const;
    bool IsTrue() const;
    bool IsFalse() const;
private:
    unsigned char Value;  // 0x0
};

enum PlayState {
    State_Playing,
    State_Stopped,
};

enum FocusMovedType {
    GFx_FocusMovedByMouse = 1,
    GFx_FocusMovedByKeyboard,
    GFx_FocusMovedByAS,
};

}  // namespace GFx

}  // namespace Scaleform
