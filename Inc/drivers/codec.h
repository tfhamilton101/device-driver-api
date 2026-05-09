#ifndef CODEC_H_
#define CODEC_H_

#include <stdlib.h>
#include <stdint.h>
#include "device.h"

/**
 * Codec configuration parameters
 */
struct codec_config 
{
    uint32_t sample_rate;      /* Sample rate in Hz */
    uint8_t channels;          /* Number of audio channels (1=mono, 2=stereo) */
    uint8_t bits_per_sample;   /* Bits per sample (8, 16, 24, 32) */
};

/**
 * Codec properties that can be configured
 */
typedef enum
{
    CODEC_PROPERTY_VOLUME,
    CODEC_PROPERTY_MUTE,
} codec_property_t;

/**
 * Codec driver API
 * 
 * Function pointer table that defines the codec driver interface.
 * Each codec implementation must provide these functions.
 */
struct codec_api 
{
    int (*init)(const struct device* dev);
    int (*configure)(const struct device* dev, struct codec_config* config);
    int (*set_property)(const struct device* dev, codec_property_t property, uint32_t val);
    int (*play)(const struct device* dev, uint8_t* data, size_t size);
    int (*drain)(const struct device* dev);
    int (*shutdown)(const struct device* dev);
};

/* ============================================================================
 * Public API - Hardware-agnostic codec interface
 * ============================================================================ */

/**
 * These inline functions provide a clean API for applications.
 * They simply forward calls to the driver's function pointers.
 * With optimization enabled, these have ZERO overhead.
 */

/**
 * @brief Initializes Codec
 * 
 * Initializes codec peripherals and hardware
 * 
 * @param dev pointer to codec device 
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Init(const struct device* dev)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->init(dev);
}

/**
 * @brief Configures Codec
 * 
 * Configures codec settings for playback
 * 
 * @param dev    pointer to codec device structure
 * @param config pointer to codec config structure
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Configure(const struct device* dev, struct codec_config* config)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->configure(dev, config);
}

/**
 * @brief Sets Codec Property
 * 
 * Sets a codec property such as volume, mute, etc.
 * 
 * @param dev      pointer to codec device structure
 * @param property codec property to set
 * @param val      value to set the property to
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Set_Property(const struct device* dev, codec_property_t property, uint32_t val)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->set_property(dev, property, val);
}

/**
 * @brief Plays audio data through the codec
 * 
 * @param dev   pointer to codec device structure
 * @param data  pointer to audio data buffer
 * @param size  size of audio data buffer in bytes
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Play(const struct device* dev, uint8_t* data, size_t size)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->play(dev, data, size);
}

/**
 * @brief Drains the codec's audio buffers
 * 
 * This function should block until all pending audio data has been played.
 * It is typically used before shutting down the codec to ensure all audio is output.
 * 
 * @param dev pointer to codec device structure
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Drain(const struct device* dev)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->drain(dev);
}

/**
 * @brief Shuts down the codec
 * 
 * This function should gracefully shut down the codec, releasing any resources 
 * and putting it into a low-power state if possible.
 * 
 * @param dev pointer to codec device structure
 * 
 * @return 0 on success, negative error code on failure
 */
static inline int Codec_Shutdown(const struct device* dev)
{
    const struct codec_api *api = (const struct codec_api *)dev->api;

    return api->shutdown(dev);
}

#endif /* CODEC_H_ */
