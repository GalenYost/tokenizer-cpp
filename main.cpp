#include "parser.h"
#include "input.h"

#include <fstream>
#include <limits>
#include <iostream>
#include <sstream>

void write_output(Parser &p) {
    std::wofstream ofile(FILE_OUT);
    if (!ofile.is_open()) {
        std::wcerr << L"Failed to open " << FILE_OUT << std::endl;
        return;
    }

    ofile << p;
    ofile.close();

    std::wcout << L"Parsing output is located in " << FILE_OUT << std::endl;
    
    std::wifstream read_file(FILE_OUT);
    if (!read_file.is_open()) {
        std::wcerr << L"Failed to read " << FILE_OUT << std::endl;
        return;
    }

    if (read_file.peek() != EOF) {
        std::wcout << read_file.rdbuf();
        std::wcout << std::endl;
    }

    p.clear();
}

int main(void) {
    std::locale::global(std::locale(""));
    std::wcin.imbue(std::locale());

    Parser *p = Parser::getInstance();
    InputBuffer *buffer = InputBuffer::getInstance();

    InputBufferCallback exit_cb = [] { exit(0); };
    InputBufferCallback parse_kb = [&p] {
        std::wcout << L"Input text : ";
        
        if (std::wcin.peek() == L'\n') {
            std::wcin.ignore(10000, L'\n');
        }

        std::wstring line;
        std::getline(std::wcin, line);

        std::wstringstream wss(line);
        wss >> *p;

        write_output(*p);
    };
    InputBufferCallback parse_file = [&p] {
        std::wifstream ifile(FILE_IN);
        if (!ifile.is_open()) {
            std::wcerr << L"Failed to open " << FILE_IN << std::endl;
            return;
        }

        ifile >> *p;
        ifile.close();

        write_output(*p);
    };
    InputBufferCallback update_stop_words = [&p] {
        p->parseStopWords();
    };

    buffer->bind(L"e", L"exit", exit_cb)
          .bind(L"3", L"update stop words", update_stop_words)
          .bind(L"2", L"parse from file", parse_file)
          .bind(L"1", L"parse from keyboard", parse_kb)
        ;

    do {
        buffer->prompt(L"--- Options ---");
        buffer->await(L"Input: ");
    } while (true);

    return 0;
}
