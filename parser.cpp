#include "parser.h"
#include <exception>
#include <iostream>

Parser *Parser::instance = nullptr;
Parser::Parser() {
    parseStopWords();
}
Parser::~Parser() = default;

Parser *Parser::getInstance() {
    if (instance == nullptr) {
        instance = new Parser;
    }
    return instance;
}

void Parser::clear() {
    tokens.clear();
}

void Parser::parseStopWords() {
    std::wifstream ifile(STOP_WORDS_FILE);
    if (!ifile.is_open()) {
        std::string msg = std::string("Couldnt open file ") + STOP_WORDS_FILE;
        throw std::runtime_error(msg.c_str());
    }

    std::wstring word;
    while (ifile.peek() != EOF && ifile >> word) {
        for (wchar_t &c : word) c = std::towlower(c);
        stopWords.insert(word);
    }
}

std::wistream &operator>>(std::wistream &is, Parser &parser) {
    std::wstring word;
    while (is >> word) {
        if (word.empty()) continue;

        std::wstring parsed;
        for (wchar_t c : word) {
            if (!std::iswalnum(c)) continue;
            parsed.push_back(std::towlower(c));
        }

        if (parsed.empty()) continue;
        if (parser.stopWords.contains(parsed)) continue;

        parser.tokens.push_back(parsed);
    }
    return is;
}

std::wostream &operator<<(std::wostream &os, const Parser &parser) {
    for (const auto &token : parser.tokens) {
        os << token;
        if (token != parser.tokens.back()) os << std::endl;
    }
    return os;
}
