#include <CoreFoundation/CoreFoundation.h>
#include <string>

std::string resourcePath(const std::string& file) {
#ifdef __APPLE__
    CFBundleRef mainBundle = CFBundleGetMainBundle();
    CFURLRef resourcesURL = CFBundleCopyResourcesDirectoryURL(mainBundle);

    char path[PATH_MAX];
    if (CFURLGetFileSystemRepresentation(resourcesURL, true, (UInt8 *)path, PATH_MAX)) {
        CFRelease(resourcesURL);
        return std::string(path) + "/assets/" + file;
    }
    CFRelease(resourcesURL);
    return "assets/" + file; // fallback
#else
    return "assets/" + file;
#endif
}
