#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/testexture.h"

BGSMessageIcon::BGSMessageIcon() {
    Icon.InitializeDataComponent();
}

BGSMessageIcon::~BGSMessageIcon() {
    Icon.ClearDataComponent();
}

void BGSMessageIcon::InitializeDataComponent() {
    Icon.InitializeDataComponent();
}

void BGSMessageIcon::ClearDataComponent() {
    Icon.ClearDataComponent();
}

void BGSMessageIcon::LoadMessageIcon(BGSMessageIcon *apIcon, TESFile *apFile) {
    TESTexture::LoadTextureChunk(&apIcon->Icon, apFile);
}
