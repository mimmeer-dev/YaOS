#ifndef YAOS_STORE
#define YAOS_STORE

typedef struct {
    uint32_t block_size;

    int (*read)(
        uint64_t lba,
        uint32_t count,
        void *buffer
    );

    int (*write)(
        uint64_t lba,
        uint32_t count,
        const void *buffer
    );
} StorageDriver;

#endif