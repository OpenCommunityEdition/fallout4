
namespace BSDFPrePassShaderMacros {

unsigned int GetHullShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x10000) != 0 && (auiID & 0x800) != 0 ? auiID & ~0x10800 : auiID;
    if ((uiValue & 0x80000) == 0 && (uiValue & 0x100000) == 0)
        return 0;
    return uiValue;
}

unsigned int GetDomainShaderID(unsigned int auiID) {
    unsigned int uiValue = (auiID & 0x10000) != 0 && (auiID & 0x800) != 0 ? auiID & ~0x10800 : auiID;
    if ((uiValue & 0x80000) == 0 && (uiValue & 0x100000) == 0)
        return 0;
    return uiValue;
}

unsigned int GetPixelShaderID(unsigned int auiID) {
    return auiID & ~0x1018;
}

unsigned int GetShaderVersion() {
    return 0;
}

}  // namespace BSDFPrePassShaderMacros
