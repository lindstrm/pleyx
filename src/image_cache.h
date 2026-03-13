#pragma once

#include <string>
#include <unordered_map>
#include <chrono>
#include <mutex>

struct CacheEntry {
    std::string url;
    std::chrono::steady_clock::time_point uploadedAt;
};

class ImageCache {
public:
    ImageCache(const std::string& plexUrl, const std::string& plexToken);

    // Get litterbox URL for a Plex art path, uploading if needed
    std::string getCatboxUrl(const std::string& artPath);

private:
    std::vector<uint8_t> downloadFromPlex(const std::string& artPath);
    std::string uploadToCatbox(const std::vector<uint8_t>& imageData);

    static constexpr auto CACHE_TTL = std::chrono::minutes(50);

    std::string plexUrl;
    std::string plexToken;
    std::unordered_map<std::string, CacheEntry> cache;
    std::mutex cacheMutex;
};
