#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesicon.h"

class BGSMessageIcon;
class TESFile;

class BGSMessageIcon : public BaseFormComponent {
public:
    BGSMessageIcon();
    virtual ~BGSMessageIcon();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    static void LoadMessageIcon(BGSMessageIcon *apIcon, TESFile *apFile);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    TESIcon *GetIcon() { return &Icon; }
    const char *GetMessageIconTextureName() { return Icon.GetTextureNameFS().QString(); }
    unsigned int GetMessageIconTextureNameLength() const { return Icon.GetTextureNameFS().QLength(); }
    void SetMessageIconTextureName(const char *apTexture);
    static const unsigned int uiComponentType = 'IBMC';
private:
    TESIcon Icon;
};
