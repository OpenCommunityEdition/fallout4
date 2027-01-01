#pragma once

class BSFixedString;
class BGSSoundDescriptorForm;

namespace SendHUDMessage {

void SetInsideMemoryHUDMode(bool aInsideMemory);
void SetCharGenHUDMode(unsigned int aCharGenMode);
void ShowPerkVaultBoyOnHUD(const BSFixedString &arPerkVaultBoySwfName, const BGSSoundDescriptorForm *apSoundForm);
void ShowFatigueWarningOnHUD();

}  // namespace SendHUDMessage

namespace HUDMenuUtils {

void InitializeMarkerDistances();

}  // namespace HUDMenuUtils
