#pragma once
#include "havok/source/common/base/system/io/platform/win32/hkwin32filesystem.h"

class hkReferencedObject;
class hkStreamWriter;

class HavokStreambufFactory : public hkWin32FileSystem {
public:
    virtual hkStreamWriter * openWriter(const char * apName);
    static hkReferencedObject * create();
};
