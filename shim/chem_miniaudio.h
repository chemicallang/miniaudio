#ifndef CHEM_MINIAUDIO_H
#define CHEM_MINIAUDIO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct chem_ma_decoded_audio {
    float* samples;
    uint64_t frame_count;
    uint32_t channels;
    uint32_t sample_rate;
    uint32_t format;
} chem_ma_decoded_audio;

const char* chem_ma_version_string(void);
const char* chem_ma_result_description(int result);
int chem_ma_decode_f32_memory(const void* data, size_t data_size, uint32_t channels, uint32_t sample_rate, chem_ma_decoded_audio* out_audio);
void chem_ma_free(void* ptr);

#ifdef __cplusplus
}
#endif

#endif
