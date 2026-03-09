#include <stdio.h>
#include "console.h"
#include "fileproc.h"

int main() {
    console_init();
    process_text_file();
    console_cleanup();
    return 0;
}

