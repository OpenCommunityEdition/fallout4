#pragma once
#include "scaleform/gfx/gfx_loader.h"

class BSScaleformFileOpener;
namespace Scaleform { class File; class Log; }

class BSScaleformFileOpener : public Scaleform::GFx::FileOpener {
    BSScaleformFileOpener(const BSScaleformFileOpener &);
public:
    BSScaleformFileOpener();
    virtual ~BSScaleformFileOpener();
    virtual Scaleform::File * OpenFile(const char * purl, int flags, int mode);
    virtual __int64 GetFileModifyTime(const char *);
    virtual Scaleform::File * OpenFileEx(const char *, Scaleform::Log *, int, int);
    static void InitSDM();
    static void FlushReleases(bool abAllBuckets);
    static void KillSDM();
    static bool ExistsIn(const char * apFilePath);
private:
    const BSScaleformFileOpener & operator=(const BSScaleformFileOpener &);
};
