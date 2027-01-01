#include "shared/fileio/bgspluginsfile.h"

namespace PluginsFile {

bool SupportsBackup() {
    return false;
}

bool BackupExists() {
    return false;
}

bool Backup(BackupRestoreType) {
    return false;
}

bool Restore(BackupRestoreType) {
    return false;
}

}  // namespace PluginsFile
