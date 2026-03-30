#include "chem_miniaudio.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "../upstream/miniaudio.h"

const char* chem_ma_version_string(void)
{
    return ma_version_string();
}

const char* chem_ma_result_description(int result)
{
    return ma_result_description((ma_result)result);
}

int chem_ma_decode_f32_memory(const void* data, size_t data_size, uint32_t channels, uint32_t sample_rate, chem_ma_decoded_audio* out_audio)
{
    ma_decoder decoder;
    ma_decoder_config config;
    ma_result result;
    ma_format format;
    ma_uint32 actual_channels;
    ma_uint32 actual_sample_rate;
    ma_uint64 frame_count;
    ma_uint64 frames_read;
    size_t sample_count;
    float* samples;

    if (out_audio == NULL || data == NULL || data_size == 0) {
        return MA_INVALID_ARGS;
    }

    memset(out_audio, 0, sizeof(*out_audio));

    config = ma_decoder_config_init(ma_format_f32, channels, sample_rate);
    result = ma_decoder_init_memory(data, data_size, &config, &decoder);
    if (result != MA_SUCCESS) {
        return result;
    }

    format = ma_format_unknown;
    actual_channels = 0;
    actual_sample_rate = 0;
    result = ma_decoder_get_data_format(&decoder, &format, &actual_channels, &actual_sample_rate, NULL, 0);
    if (result != MA_SUCCESS) {
        ma_decoder_uninit(&decoder);
        return result;
    }

    frame_count = 0;
    result = ma_decoder_get_length_in_pcm_frames(&decoder, &frame_count);
    if (result != MA_SUCCESS) {
        ma_decoder_uninit(&decoder);
        return result;
    }

    if (frame_count > 0 && actual_channels > 0 && frame_count > (UINT64_MAX / actual_channels)) {
        ma_decoder_uninit(&decoder);
        return MA_TOO_BIG;
    }

    sample_count = (size_t)(frame_count * actual_channels);
    if (sample_count > 0 && sample_count > (SIZE_MAX / sizeof(float))) {
        ma_decoder_uninit(&decoder);
        return MA_TOO_BIG;
    }

    samples = NULL;
    if (sample_count > 0) {
        samples = (float*)malloc(sample_count * sizeof(float));
        if (samples == NULL) {
            ma_decoder_uninit(&decoder);
            return MA_OUT_OF_MEMORY;
        }
    }

    frames_read = 0;
    result = ma_decoder_read_pcm_frames(&decoder, samples, frame_count, &frames_read);
    ma_decoder_uninit(&decoder);
    if (result != MA_SUCCESS && result != MA_AT_END) {
        free(samples);
        return result;
    }

    out_audio->samples = samples;
    out_audio->frame_count = frames_read;
    out_audio->channels = actual_channels;
    out_audio->sample_rate = actual_sample_rate;
    out_audio->format = (uint32_t)format;
    return MA_SUCCESS;
}

void chem_ma_free(void* ptr)
{
    free(ptr);
}
