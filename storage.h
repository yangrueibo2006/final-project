#ifndef STORAGE_H
#define STORAGE_H
#include "store.h"

int storage_save(const Store *s, const char *path);
int storage_load(Store *s, const char *path);

#endif
