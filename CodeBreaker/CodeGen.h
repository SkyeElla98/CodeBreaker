//
// Created by skye on 12/11/25.
//

#ifndef CODEBREAKER_CODEGEN_H
#define CODEBREAKER_CODEGEN_H

// Secret Code Generation
void CodeGen(int code_length, char*sec_code) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const int charset_size = 26;

    for (int i = 0; i < code_length; i++) {
        sec_code[i] = charset[rand() % charset_size];;
    }
    sec_code[code_length] = '\0';
}


#endif //CODEBREAKER_CODEGEN_H