#pragma once

namespace Scaleform {

class KeyModifiers {
public:
    KeyModifiers(unsigned char);
    KeyModifiers() : States(0) {}
    void Reset();
    bool IsShiftPressed() const { return States & 1; }
    bool IsCtrlPressed() const { return (States >> 1) & 1; }
    bool IsAltPressed() const { return (States >> 2) & 1; }
    bool IsCapsToggled() const { return (States >> 3) & 1; }
    bool IsNumToggled() const { return (States >> 4) & 1; }
    bool IsScrollToggled() const { return (States >> 5) & 1; }
    bool IsExtendedKey() const { return (States >> 6) & 1; }
    bool IsSpecialKeyPressed() const { return (States & 0x7) != 0; }
    void SetShiftPressed(bool);
    void SetCtrlPressed(bool);
    void SetAltPressed(bool);
    void SetCapsToggled(bool);
    void SetNumToggled(bool);
    void SetScrollToggled(bool);
    void SetExtendedKey(bool);
    bool IsInitialized() const { return States != 0; }
    unsigned char States;  // 0x0
};

}  // namespace Scaleform
