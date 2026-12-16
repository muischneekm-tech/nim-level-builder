#pragma once

namespace geode {

struct Platform {
    static bool isWindows() { return true; }
    static bool isMac() { return false; }
    static bool isAndroid() { return false; }
    static bool isIOS() { return false; }
};

} // namespace geode