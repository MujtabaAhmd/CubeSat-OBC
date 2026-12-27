#ifndef MODES_CONFIG_H
#define MODES_CONFIG_H

typedef enum {
    MODE_SAFE = 0,
    MODE_IDLE,
    MODE_SCIENCE,
    MODE_DOWNLINK,
    MODE_DOUBLE,
    MODE_OTA,

    MODE_COUNT
} Mode_t;

#endif /* MODES_CONFIG_H */