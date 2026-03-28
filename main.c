#define MINIAUDIO_IMPLEMENTATION

#include <stdio.h>
#include <windows.h>
#include "include/miniaudio.h"

int main() {
    
    ma_result result;
    ma_engine engine;
    ma_sound sound;

    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        printf("Error loading engine");
        return result;
    }

    result = ma_sound_init_from_file(&engine, "test.mp3", 0, NULL, NULL, &sound);
    if (result != MA_SUCCESS) {
        printf("Error loading sound");
        return result;
    }
    while(true) {
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
            ma_sound_start(&sound);
        }
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            printf("Exiting loop");
            break;
        }
    }

    return 0;
}