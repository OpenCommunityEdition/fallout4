
extern const char *(*pConfigNameHandler)();
extern const char *(*pComputerNameHandler)();
extern const char *(*pGetVersionHandler)();
extern const char *(*pTargetFileNameHandler)();

namespace {

const char *GetConfigName_Default() {
    return "BSDiag-UnknownConfig";
}

const char *GetComputerName_Default() {
    return "Unknown";
}

const char *GetVersion_Default() {
    return "Unknown Version";
}

const char *GetTargetName_Default() {
    return "Unknown Target Name";
}

}  // namespace

namespace BSBuildInfo {

const char *GetConfigName() {
    return pConfigNameHandler();
}

const char *GetCompName() {
    return pComputerNameHandler();
}

const char *GetVersionNumber() {
    return pGetVersionHandler();
}

const char *GetTargetName() {
    return pTargetFileNameHandler();
}

}  // namespace BSBuildInfo
