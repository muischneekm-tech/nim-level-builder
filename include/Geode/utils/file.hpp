#pragma once

namespace geode {

class FileUtils {
public:
    static std::string getStringFromFile(const std::string& path);
    static bool writeStringToFile(const std::string& path, const std::string& content);
};

} // namespace geode