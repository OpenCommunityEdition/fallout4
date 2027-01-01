inline unsigned int NiMessageBox::DisplayMessage(const char *pcText, const char *pcCaption, void *pvExtraData) {
    if (!ms_pfnMessageBox) {
        return 0;
    }

    return ms_pfnMessageBox(pcText, pcCaption, pvExtraData);
}

inline unsigned int NiMessageBox(const char *pcText, const char *pcCaption, void *pvExtraData = 0) {
    return NiMessageBox::DisplayMessage(pcText, pcCaption, pvExtraData);
}
