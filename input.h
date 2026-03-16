#pragma once

#include <map>
#include <utility>
#include <string>
#include <functional>

typedef std::function<void()> InputBufferCallback;

struct PairHash {
    std::size_t operator()(const std::pair<std::wstring, std::wstring>& k) const {
        std::size_t h1 = std::hash<std::wstring>{}(k.first);
        std::size_t h2 = std::hash<std::wstring>{}(k.second);
        return h1 ^ (h2 << 1); 
    }
};

class InputBuffer {
    private:
        std::unordered_map<
            std::pair<std::wstring, std::wstring>,
            InputBufferCallback,
            PairHash
        > buffer;
        static InputBuffer *instance;

        InputBuffer();

    public:
        InputBuffer(const InputBuffer&) = delete;
        void operator=(const InputBuffer&) = delete;
        ~InputBuffer();

        static InputBuffer *getInstance();
        InputBuffer &bind(const std::wstring &key, const std::wstring &desc, InputBufferCallback callback);

        void prompt(const std::wstring &msg);
        void await(const std::wstring &msg);
};
