init_submodules:
	git submodule update --init --recursive --depth 1

generate_nvs:
	cd dev_tools && make generate_chip_data

upload_nvs:
	esptool.py -p /dev/cu.usbmodem21401 write_flash 0x9000 dev_tools/out/factory_partition.bin