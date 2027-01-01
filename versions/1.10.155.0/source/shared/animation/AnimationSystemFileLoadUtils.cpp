#include "bsanimation/bshkbhkxdb.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"

namespace AnimationFileLookupSingleton { const BSTArray<BSFixedString> &GetBehaviorProjectFilenames(const BSFixedString &arProject); }
namespace BShkbHkxDBUtils { const BSFixedString &QProjecthkxDBDataName(); }
namespace BShkbHkxDBUtils { const BSFixedString &QhkxDBDataName(); }
namespace FilePathUtilities { bool NormPath(const char *apFilePath, BSStaticStringT<260> &arsNormPath, bool abUseBackslashes); }
namespace FilePathUtilities { bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension); }
namespace FilePathUtilities { bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName); }

namespace AnimationSystemUtils {

bool QueueAnimationsForProject(const char *pBehaviorProjectPath, BShkbHkxDB::QueuedHandles &arHandleQueue, BSFixedString &arProjectName) {
    arHandleQueue.AddRequest(pBehaviorProjectPath, false, BShkbHkxDBUtils::QProjecthkxDBDataName());
    BSStaticStringT<260> projectName;
    BSStaticStringT<260> projectPath;
    BSStaticStringT<260> fileInProjectToLoad;
    BSStaticStringT<260> normFileInProjectToLoad;
    if (!FilePathUtilities::SplitPath(pBehaviorProjectPath, projectPath, projectName)
        || !FilePathUtilities::SplitExt(projectName.QString(), projectName, fileInProjectToLoad))
        return false;
    arProjectName = BSFixedString(projectName.QString());
    const BSTArray<BSFixedString> &rprojectFileA = AnimationFileLookupSingleton::GetBehaviorProjectFilenames(arProjectName);
    for (unsigned int uifile = 0; uifile < rprojectFileA.QSize(); ++uifile) {
        const char *filename = (&rprojectFileA.GetFirst())[uifile].QString();
        if (FilePathUtilities::Join(projectPath.QString(), filename, fileInProjectToLoad)) {
            if (!FilePathUtilities::NormPath(fileInProjectToLoad.QString(), normFileInProjectToLoad, true))
                normFileInProjectToLoad.Set(fileInProjectToLoad.QString(), 0);
            arHandleQueue.AddRequest(normFileInProjectToLoad.QString(), false, BShkbHkxDBUtils::QhkxDBDataName());
        }
    }
    return true;
}

}  // namespace AnimationSystemUtils
