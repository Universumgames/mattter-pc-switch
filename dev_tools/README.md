# ESP32 Partition Generator for Matter Setup and QR Code Generation
This tool is designed to generate partition file for ESP32 devices, specifically tailored for Matter. You can specify settings like discriminator, setup pin code, and vendor/product information. 
The generated partition file has to be used for flashing the ESP32 device.

In addition, when generating the partition file, the typical matter commissioning QR code is also generated. This QR code can be used for easy commissioning of the device with Matter-compatible controllers.

An example configuration is provided in the Makefile of this directory.
The assets used for generating the QR code are from the Matter specification and the code for the flash file generation for the ESP32 is copied from the Matter SDK from SiliconLabs. Here is the original README instructions https://github.com/SiliconLabsSoftware/matter_sdk/blob/main/docs/platforms/esp32/factory_data.md the dependencies and files necessary have been copied from all over the repository.