#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

int  nus_service_init(void);
int  nus_send(const uint8_t *data, size_t len);
bool nus_is_connected(void);
