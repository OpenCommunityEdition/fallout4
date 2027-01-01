#pragma once

namespace Scaleform {

class KeyModifiers {
public:
    KeyModifiers(unsigned char);
    KeyModifiers();
    void Reset();
    bool IsShiftPressed() const;
    bool IsCtrlPressed() const;
    bool IsAltPressed() const;
    bool IsCapsToggled() const;
    bool IsNumToggled() const;
    bool IsScrollToggled() const;
    bool IsExtendedKey() const;
    bool IsSpecialKeyPressed() const;
    void SetShiftPressed(bool);
    void SetCtrlPressed(bool);
    void SetAltPressed(bool);
    void SetCapsToggled(bool);
    void SetNumToggled(bool);
    void SetScrollToggled(bool);
    void SetExtendedKey(bool);
    bool IsInitialized() const;
    unsigned char States;  // 0x0
};

}  // namespace Scaleform
