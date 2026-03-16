#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <set>

#define STOP_WORDS_FILE "stop_words.txt"
#define FILE_IN "file_in.txt"
#define FILE_OUT "file_out.txt"

class Parser {
    private:
        std::vector<std::wstring> tokens;
        std::set<std::wstring> stopWords;

        static Parser *instance;
        Parser();

    public:
        Parser(const Parser&) = delete;
        void operator=(const Parser&) = delete;
        ~Parser();

        static Parser *getInstance();

        void clear();
        void parseStopWords();

        friend std::wistream &operator>>(std::wistream &is, Parser &parser);
        friend std::wostream &operator<<(std::wostream &os, const Parser &parser);
};
