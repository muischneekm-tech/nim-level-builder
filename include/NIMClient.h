#pragma once

#include <Geode/Geode.hpp>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <cstdint>

namespace nim {

struct ChatMessage {
    std::string role;
    std::string content;
};

struct CompletionResult {
    std::string text;
    std::string model;
    int finishReason = 0;
    std::string error;
    bool ok = false;
};

struct ClientConfig {
    std::string baseUrl = "https://integrate.api.nvidia.com";
    std::string apiKey;
    std::string model = "nvidia/nemotron-4-340b-instruct";
    std::string endpoint;
    int timeoutMs = 60000;
    bool selfHosted = false;
};

class HttpClient {
public:
    explicit HttpClient(const ClientConfig& cfg);

    struct Response {
        long statusCode = 0;
        std::string body;
        std::string error;
    };

    Response postJson(const std::string& path,
                      const std::string& jsonBody,
                      const std::multimap<std::string, std::string>& extraHeaders = {});

private:
    ClientConfig m_cfg;
};

class NIMClient {
public:
    explicit NIMClient(const ClientConfig& cfg = ClientConfig{});

    CompletionResult generateLevelDesign(const std::string& prompt,
                                         int maxTokens = 1500,
                                         double temperature = 0.7);

    void setApiKey(std::string key);
    void setBaseUrl(std::string url);
    void setModel(std::string model);

    const ClientConfig& config() const { return m_cfg; }

private:
    ClientConfig m_cfg;
    HttpClient m_http;

    CompletionResult parseCompletion(const std::string& body);
    std::string jsonEscape(const std::string& s);
};

} // namespace nim