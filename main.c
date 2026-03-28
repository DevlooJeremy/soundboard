#define MINIAUDIO_IMPLEMENTATION

#include <stdio.h>
#include <windows.h>
#include "include/miniaudio.h"

int main() {
    
    ma_result result;
    ma_engine engine;
    ma_sound sound;

    ma_context context;
    ma_device_info* pPlaybackDeviceInfos;
    ma_uint32 playbackDeviceCount;

    if (ma_context_init(NULL, 0, NULL, &context) != MA_SUCCESS) return -1;

    // 2. Enumerate playback devices
    result = ma_context_get_devices(&context, &pPlaybackDeviceInfos, &playbackDeviceCount, NULL, NULL);
    if (result != MA_SUCCESS) return -1;
/*
    for (ma_uint32 i = 0; i < playbackDeviceCount; i++) {
        printf("%d: %s\n", i, pPlaybackDeviceInfos[i].name);
    }
*/
    ma_engine_config engineConfig = ma_engine_config_init();
    engineConfig.pPlaybackDeviceID = &pPlaybackDeviceInfos[4].id;


    result = ma_engine_init(&engineConfig, &engine);
    if (result != MA_SUCCESS) {
        printf("Error loading engine");
        return result;
    }

    result = ma_sound_init_from_file(&engine, "horn.mp3", 0, NULL, NULL, &sound);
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