#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <cstdint>

namespace nim {

// A single message in a chat/completion request.
struct ChatMessage {
    std::string role;    // "system", "user", "assistant"
    std::string content;
};

// Result of a NIM completion call.
struct CompletionResult {
    std::string text;            // generated text
    std::string model;           // model that produced it
    int finishReason = 0;        // 0 = success/unknown, 1 = filtered, 2 = error
    std::string error;           // error message if any
    bool ok = false;
};

// Configuration for the NIM client.
struct ClientConfig {
    std::string baseUrl = "https://integrate.api.nvidia.com"; // OpenAI-compatible NIM endpoint
    std::string apiKey;          // nvapi-... key (optional for self-hosted NIM)
    std::string model = "nvidia/nemotron-4-340b-instruct";    // default LLM for level design
    std::string endpoint;        // override path, e.g. /v1/chat/completions
    int timeoutMs = 60000;       // request timeout
    bool selfHosted = false;     // true when baseUrl is not a NVIDIA cloud host
};

// Minimal cross-platform HTTP client backed by NIM.
// Windows uses WinHTTP (native HTTPS). Other platforms need a TLS-capable
// transport plugged in.
class HttpClient {
public:
    explicit HttpClient(const ClientConfig& cfg);

    // POST a JSON body, returns { statusCode, body }.
    // headers are additional headers merged on top of Content-Type/Authorization.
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

// High-level NIM wrapper for chat completions (level generation).
class NIMClient {
public:
    explicit NIMClient(const ClientConfig& cfg = ClientConfig{});

    // Ask the model to design a Geometry Dash level from a prompt.
    CompletionResult generateLevelDesign(const std::string& prompt,
                                         int maxTokens = 1500,
                                         double temperature = 0.7);

    // Raw chat completion for advanced use.
    CompletionResult chat(const std::vector<ChatMessage>& messages,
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
};

} // namespace nim
