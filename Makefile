ROM_NAME = n64-model-viewer
BUILD_DIR = build
SOURCE_DIR = src

all: $(ROM_NAME).z64
.PHONY: all

include $(N64_INST)/include/n64.mk

CFLAGS += -I$(BUILD_DIR)

OBJS = $(BUILD_DIR)/main.o

$(BUILD_DIR)/models.h: models/model1.obj models/model2.obj tools/obj_to_header.py
	@mkdir -p $(BUILD_DIR)
	python3 tools/obj_to_header.py models/model1.obj models/model2.obj $@

$(BUILD_DIR)/main.o: $(BUILD_DIR)/models.h

$(ROM_NAME).elf: $(OBJS)
$(ROM_NAME).z64: $(OBJS)
$(ROM_NAME).z64: N64_ROM_TITLE = "N64 Model Viewer"

clean:
	rm -rf $(BUILD_DIR) $(ROM_NAME).z64 $(ROM_NAME).elf

.PHONY: clean
-include $(wildcard $(BUILD_DIR)/*.d)
