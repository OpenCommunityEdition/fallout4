#pragma once

// Text is in the same encoding everywhere on this platform.
inline char *ConvertToUni(const char *apString, unsigned int) { return const_cast<char *>(apString); }
inline char *ConvertFromUni(const char *apString, unsigned int) { return const_cast<char *>(apString); }
