#include <stdio.h>      // For printf, fprintf
#include <stdlib.h>     // For atoi, exit
#include <string.h>     // For string operations
#include "HPS3DBase_IF.h"
#include "HPS3DUser_IF.h"

int main(int argc, char *argv[])
{
    // Default connection parameters
    const char *ip_address = "192.168.30.31";
    int port = 12345;
    int handle = -1;  // Initialize to invalid handle
    HPS3D_StatusTypeDef ret = HPS3D_RET_ERROR;
    
    // Parse command-line arguments if provided
    if (argc >= 2) {
        ip_address = argv[1];
    }
    if (argc >= 3) {
        port = atoi(argv[2]);
        if (port <= 0 || port > 65535) {
            if (fprintf(stderr, "Error: Invalid port number %d. Must be 1-65535.\n", port) < 0) {
                return 2; // fprintf failed
            }
            return 1;
        }
    }
    
    // Display connection attempt
    if (printf("Attempting to connect to %s:%d...\n", ip_address, port) < 0) {
        return 2; // printf failed
    }
    
    // Attempt connection
    ret = HPS3DAPI_EthernetConnectDevice(ip_address, port, &handle);
    
    // Debug output
    if (printf("HPS3DAPI_EthernetConnectDevice returned: %d\n", ret) < 0) {
        return 2; // printf failed
    }
    if (printf("HPS3D_RET_OK: %d, HPS3D_RET_ERROR: %d\n", HPS3D_RET_OK, HPS3D_RET_ERROR) < 0) {
        return 2; // printf failed
    }
    
    if (ret != HPS3D_RET_OK) {
        if (fprintf(stderr, "Failed to connect to device at %s:%d (error code: %d)\n", 
                   ip_address, port, ret) < 0) {
            return 2; // fprintf failed
        }
        return ret; // Return actual error code
    }
    
    if (printf("Successfully connected to device.\n") < 0) {
        return 2; // printf failed
    }
    
    // Validate connection by checking if device is connected
    int is_connected = HPS3DAPI_IsConnect(handle);
    if (printf("Connection validation: %s\n", is_connected ? "Connected" : "Not connected") < 0) {
        return 2; // printf failed
    }
    
    if (!is_connected) {
        if (fprintf(stderr, "Warning: Connection validation failed.\n") < 0) {
            return 2; // fprintf failed
        }
    }
    
    // Add further logic here as needed
    if (printf("Device handle: %d\n", handle) < 0) {
        return 2; // printf failed
    }
    
    // Cleanup: Close the device connection
    if (printf("Closing device connection...\n") < 0) {
        return 2; // printf failed
    }
    
    int close_ret = HPS3DAPI_CloseDevice(handle);
    if (close_ret != HPS3D_RET_OK) {
        if (fprintf(stderr, "Warning: Failed to close device properly (error code: %d)\n", close_ret) < 0) {
            return 2; // fprintf failed
        }
    } else {
        if (printf("Device connection closed successfully.\n") < 0) {
            return 2; // printf failed
        }
    }
    
    return 0; // Success
}
