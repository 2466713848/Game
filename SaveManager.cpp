#include "SaveManager.h"

bool SaveManager::save(const char* path, const SaveData& data) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;
    fwrite(&data, sizeof(SaveData), 1, f);
    fclose(f);
    return true;
}

bool SaveManager::load(const char* path, SaveData& data) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    fread(&data, sizeof(SaveData), 1, f);
    fclose(f);
    return true;
}

bool SaveManager::exists(const char* path) {
    FILE* f = fopen(path, "rb");
    if (f) { fclose(f); return true; }
    return false;
}
