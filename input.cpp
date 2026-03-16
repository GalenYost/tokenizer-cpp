#include "input.h"
#include <iostream>

InputBuffer *InputBuffer::instance = nullptr;
InputBuffer::InputBuffer() = default;
InputBuffer::~InputBuffer() = default;

InputBuffer *InputBuffer::getInstance() {
    if (instance == nullptr) {
        instance = new InputBuffer;
    }
    return instance;
}

InputBuffer &InputBuffer::bind(const std::wstring &key, const std::wstring &desc, InputBufferCallback callback) {
    buffer.insert({std::make_pair(key, desc), callback});
    return *this;
}

void InputBuffer::prompt(const std::wstring &msg) {
    std::wcout << msg << std::endl;
    for (auto pair : buffer) {
        std::wcout << pair.first.first << L" - " << pair.first.second << std::endl;
    }
}

void InputBuffer::await(const std::wstring &msg) {
    std::wcout << msg;

    std::wstring input;
    std::wcin >> input;

    for (auto pair : buffer) {
        if (pair.first.first == input) {
            pair.second();
            return;
        }
    }

    std::wcout << L"Option not found '" << input << L"'" << std::endl;
}
