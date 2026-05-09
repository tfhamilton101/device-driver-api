#ifndef DEVICE_H_
#define DEVICE_H_

/**
 *  Generic Device Structure
 * 
 * Components:
 * - name: Device identifier
 * - config: Hardware-specific compile-time configuration
 * - api: Pointer to function table
 * - data: Hardware-specific runtime data
 */
struct device
{
    /* Device name for identification */
    const char *name;
    /* Device Configuration data */
    const void *config;
    /* API structure vtable */
    const void *api;
    /* Private data for this driver instance */
    void *data;
};

#endif /* DEVICE_H_ */
