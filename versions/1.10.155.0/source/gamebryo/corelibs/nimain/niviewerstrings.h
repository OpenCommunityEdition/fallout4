#pragma once

// Lines for the viewer that shows an object: a name and a value. They come from new, and the array of strings frees them.
char *NiGetViewerString(const char *pcPrefix);
char *NiGetViewerString(const char *pcPrefix, bool bValue);
char *NiGetViewerString(const char *pcPrefix, char cValue);
char *NiGetViewerString(const char *pcPrefix, unsigned char ucValue);
char *NiGetViewerString(const char *pcPrefix, short sValue);
char *NiGetViewerString(const char *pcPrefix, unsigned short usValue);
char *NiGetViewerString(const char *pcPrefix, int iValue);
char *NiGetViewerString(const char *pcPrefix, __int64 i64Value);
char *NiGetViewerString(const char *pcPrefix, unsigned int uiValue);
char *NiGetViewerString(const char *pcPrefix, unsigned __int64 ui64Value);
char *NiGetViewerString(const char *pcPrefix, float fValue);
char *NiGetViewerString(const char *pcPrefix, double dValue);
char *NiGetViewerString(const char *pcPrefix, void *pvValue);
char *NiGetViewerString(const char *pcPrefix, const char *pcValue);
