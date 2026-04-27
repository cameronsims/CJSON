#define _CRT_SECURE_NO_WARNINGS 1

#include "CJSON.h"

#include <stdio.h>
#include <stdlib.h>

#include <string.h>

#include <stdlib.h>
#include <stdio.h>
#include <locale.h>

static void cut_cwd(wchar_t* cwd, wchar_t name[]) {
    size_t i = wcslen(cwd) - 1;

    const size_t nameSize = wcslen(name);

    while (i != 0) {
        if (cwd[i] == L'\\' || cwd[i] == L'/') {
            cwd[i] = L'\0';
        }

        if (wcscmp(&cwd[i], name) == 0) {
            cwd[i + nameSize] = L'\0';
            break;
        }
        i--;
    }
}

int main() {

    wchar_t jsonBuffer[4096] = {0};
    wchar_t cwd[256] = {0};

    wchar_t input_fname[256] = { 0 };
    wchar_t output_fname[256] = { 0 };

    cut_cwd(_wgetcwd(cwd, 256), L"CJSON");

    wcscpy(input_fname, cwd);
    wcscat(input_fname, L"\\tests\\test2\\data.json");

    wcscpy(output_fname, cwd);
    wcscat(output_fname, L"\\tests\\test2\\output.json");

    FILE* input_file = _wfopen(input_fname, L"r");
    if (!input_file) {
        wprintf(L"FILE FAIL: \"%ls\"\n", input_fname);
        return 1;
    }

    wchar_t c;
    size_t  i = 0;
    while (fscanf(input_file, "%lc", &c) != EOF) {
        jsonBuffer[i++] = c;
    }

    cJSON_Object* obj = cJSON_parse(jsonBuffer, i);
    if (!obj) {
        wprintf(L"FAIL!\n");
        return 2;
    }

    FILE* output_file = _wfopen(output_fname, L"w");
    if (!output_file) {
        wprintf(L"FILE FAIL \"%ls\"!\n", output_fname);
        return 1;
    }

    cJSON_format(obj, output_file);

    cJSON_free(obj);
    fclose(input_file);
    fclose(output_file);
    return 0;
}