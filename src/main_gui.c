#include <stdlib.h>
#include <time.h>

#include "ui_sdl.h"

int main(void){
    srand((unsigned int)time(NULL));
    return ui_run();
}
