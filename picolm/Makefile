CC      = gcc
CFLAGS  = -O2 -std=c11 -D_GNU_SOURCE -Wall -Wextra -Wpedantic
LDFLAGS = -lm
# Windows builds use Win32 threads in tensor.c. MinGW often has no libpthread.
ifneq ($(OS),Windows_NT)
LDFLAGS += -lpthread
endif
SRCS    = picolm.c model.c tensor.c quant.c tokenizer.c sampler.c grammar.c
TARGET  = picolm

PREFIX  ?= /usr/local
MODEL_DIR ?= /opt/picolm/models

# --- Native build (auto-detect CPU, enables SSE2/AVX on x86) ---
native: CFLAGS += -march=native
native: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# --- Static build for single-binary deployment ---
static: CFLAGS += -march=native
static: LDFLAGS += -static
static: $(TARGET)

# --- Pi 3/4/5 (64-bit ARM with NEON SIMD) ---
pi: CFLAGS += -march=armv8-a+simd
pi: $(TARGET)

# --- Pi Zero / Pi 1 (32-bit ARM) ---
pi-arm32: CC = arm-linux-gnueabihf-gcc
pi-arm32: CFLAGS += -march=armv6 -mfpu=vfp
pi-arm32: $(TARGET)

# --- Cross-compile for Pi64 from platforms (e.g. x86) ---
cross-pi: CC = aarch64-linux-gnu-gcc
cross-pi: CFLAGS += -march=armv8-a+simd
cross-pi: LDFLAGS += -static
cross-pi: $(TARGET)

# --- RISC-V (Sipeed LicheeRV, etc.) ---
riscv: CC = riscv64-linux-gnu-gcc
riscv: CFLAGS += -march=rv64gc -mabi=lp64d
riscv: $(TARGET)

# --- Cross-compile for RISC-V from platforms (e.g. x86) ---
cross-riscv: CC = riscv64-linux-gnu-gcc
cross-riscv: CFLAGS += -march=rv64gc -mabi=lp64d
cross-riscv: LDFLAGS += -static
cross-riscv: $(TARGET)

# --- Debug build ---
debug: CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -O0
debug: $(TARGET)

# --- Install ---
install: $(TARGET)
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 755 $(TARGET) $(DESTDIR)$(PREFIX)/bin/
	@echo "Installed $(TARGET) to $(DESTDIR)$(PREFIX)/bin/"

# --- Download default model ---
model:
	@mkdir -p $(MODEL_DIR)
	@if [ ! -f "$(MODEL_DIR)/tinyllama-1.1b-chat-v1.0.Q4_K_M.gguf" ]; then \
		echo "Downloading TinyLlama 1.1B Q4_K_M (638 MB)..."; \
		curl -L -o "$(MODEL_DIR)/tinyllama-1.1b-chat-v1.0.Q4_K_M.gguf" \
			"https://huggingface.co/TheBloke/TinyLlama-1.1B-Chat-v1.0-GGUF/resolve/main/tinyllama-1.1b-chat-v1.0.Q4_K_M.gguf"; \
		echo "Done."; \
	else \
		echo "Model already exists at $(MODEL_DIR)/tinyllama-1.1b-chat-v1.0.Q4_K_M.gguf"; \
	fi

# --- Unit tests ---
TEST_FP16 = test_fp16
TEST_QUANT = test_quant
TEST_TENSOR = test_tensor
TEST_PARSER = test_parser
test_fp16: tests/test_fp16.c quant.c quant.h
	$(CC) $(CFLAGS) -I. -o $(TEST_FP16) tests/test_fp16.c quant.c -lm

test_quant: tests/test_quant.c quant.c quant.h
	$(CC) $(CFLAGS) -I. -o $(TEST_QUANT) tests/test_quant.c quant.c -lm

test_quant_avx2: tests/test_quant.c quant.c quant.h
	$(CC) $(CFLAGS) -mavx2 -mfma -I. -o test_quant_avx2 tests/test_quant.c quant.c -lm

test_tensor: tests/test_tensor.c tensor.c sampler.c quant.c tensor.h sampler.h
	$(CC) $(CFLAGS) -I. -o $(TEST_TENSOR) tests/test_tensor.c tensor.c sampler.c quant.c -lm

test_parser: tests/test_parser.c model.c tensor.c quant.c model.h
	$(CC) $(CFLAGS) -I. -o $(TEST_PARSER) tests/test_parser.c model.c tensor.c quant.c $(LDFLAGS)

test: test_fp16 test_quant test_tensor test_parser
	./$(TEST_FP16)
	./$(TEST_QUANT)
	./$(TEST_TENSOR)
	./$(TEST_PARSER)

clean:
	rm -f $(TARGET) $(TARGET).exe $(TEST_FP16) $(TEST_FP16).exe $(TEST_QUANT) $(TEST_QUANT).exe test_quant_avx2 test_quant_avx2.exe $(TEST_TENSOR) $(TEST_TENSOR).exe $(TEST_PARSER) $(TEST_PARSER).exe *.obj *.o tests/*.o femtolm_bad_magic.gguf femtolm_trunc.gguf femtolm_trunc_counts.gguf femtolm_zero_heads.gguf femtolm_many_layers.gguf femtolm_large_head.gguf

.PHONY: native static pi pi-arm32 cross-pi riscv cross-riscv debug install model test test_fp16 test_quant test_quant_avx2 test_tensor test_parser clean
