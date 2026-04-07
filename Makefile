ROOT_DIR := $(dir $(abspath $(lastword $(MAKEFILE_LIST))))
BUILD_DIR := $(ROOT_DIR)/build

make:
	cmake -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON $(ROOT_DIR)
	cmake --build $(BUILD_DIR)

debug:
	cmake -B $(BUILD_DIR) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_BUILD_TYPE=Debug $(ROOT_DIR)
	cmake --build $(BUILD_DIR)

clean:
	rm -rf build

link:
	ln -sf $(BUILD_DIR)/compile_commands.json $(ROOT_DIR)

