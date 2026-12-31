# FemtoLM

FemtoLM is a compact, self-contained inference engine that runs language models locally on CPUs, from desktop machines to single-board computers. It is written in portable C11, builds into a single executable with no external libraries, and loads LLaMA-style models stored as GGUF files.

FemtoLM revives active development of this engine with a focus on correctness, safe model loading, and portable performance on memory-constrained hardware. After downloading a model, everything runs offline.

<p align="center">
  <img src="docs/assets/femtolm-architecture.svg" alt="FemtoLM architecture: an agent or shell script sends a prompt to the CLI, which runs a memory-mapped GGUF model and returns generated text" width="100%">
</p>

The diagram is also available as a [PNG](docs/assets/femtolm-architecture.png) and an [editable Excalidraw file](docs/assets/femtolm-architecture.excalidraw).

[What's new](#whats-new-vs-picolm) | [Get started](#get-started) | [Usage](#usage) | [Goals](#goals) | [Roadmap](#roadmap) | [Contributing](#contributing)

## What's new vs PicoLM

The following changes have been merged into FemtoLM.

| Area | PicoLM | FemtoLM |
| --- | --- | --- |
| Malformed models | The GGUF reader could read past the end of a truncated file. | The reader checks remaining bytes, limits metadata counts, and returns an error for truncated or out-of-range data ([#32](https://github.com/krxshp/femtolm/pull/32)). |
| Model validation | Invalid dimensions could cause division by zero, unbounded loops, or stack corruption. | The loader rejects models with zero attention heads, too many layers, or attention head dimensions above 256 ([#35](https://github.com/krxshp/femtolm/pull/35), [#41](https://github.com/krxshp/femtolm/pull/41)). |
| Model compatibility | GGUF files without `head_count_kv` loaded with zero key/value heads. | If that field is missing, the number of key/value heads defaults to the number of attention heads ([#30](https://github.com/krxshp/femtolm/pull/30)). |
| Token limits | `-n N` could generate N + 1 tokens. | Generation stops after at most N tokens ([#29](https://github.com/krxshp/femtolm/pull/29)). |
| Prompt caching | A cache hit could skip the last prompt token, and a cache saved for a different prompt could be reused. | The last prompt token is processed again on a cache hit, and a saved cache is reused only when its prompt prefix matches. Older cache files are ignored ([#31](https://github.com/krxshp/femtolm/pull/31), [#39](https://github.com/krxshp/femtolm/pull/39)). |
| x86 kernels | Fused Q4_K and Q6_K dot products used scalar code on x86. | These kernels use AVX2 and FMA when the build targets a CPU with those instructions, and are checked against reference values ([#34](https://github.com/krxshp/femtolm/pull/34), [#36](https://github.com/krxshp/femtolm/pull/36)). |
| Windows builds | The Makefile linked against libpthread even on MinGW, where that library is often unavailable. | Windows MinGW builds link without libpthread and use native Win32 threads ([#23](https://github.com/krxshp/femtolm/pull/23)). |
| Testing | CI compiled the project but did not run a unit test suite. | CI runs unit tests for FP16 conversion, quantization, tensor operations, sampling, and GGUF parsing. A separate Linux job repeats them under AddressSanitizer and UndefinedBehaviorSanitizer ([#33](https://github.com/krxshp/femtolm/pull/33), [workflow](.github/workflows/build.yml)). |
| PicoClaw setup | The installer wrote a PicoClaw provider configuration that PicoClaw does not support. | The installer no longer writes that configuration ([#37](https://github.com/krxshp/femtolm/pull/37)). |

## Get started

On Linux or macOS, install a C compiler and Make (build tools with `build-essential` on Debian or Ubuntu, or the Xcode Command Line Tools on macOS). Download and build:

```bash
git clone https://github.com/krxshp/femtolm.git
cd femtolm/picolm
make native
```

The executable and the source directory keep the original name `picolm`.

Download a model with curl. TinyLlama 1.1B Chat in Q4_K_M format is about 638 MB:

```bash
make model MODEL_DIR="$HOME/femtolm-models"

./picolm "$HOME/femtolm-models/tinyllama-1.1b-chat-v1.0.Q4_K_M.gguf" \
  -p "The capital of France is" -n 50
```

`make native` optimizes for the CPU of the machine doing the build. For a portable build or another target:

| Target | Command |
| --- | --- |
| Portable build | `make picolm` |
| Static single binary | `make static` |
| Raspberry Pi 3, 4, or 5 (64-bit ARM) | `make pi` |
| Cross-compile for 64-bit ARM Linux | `make cross-pi` |
| Cross-compile for 32-bit ARM (Pi Zero, Pi 1) | `make pi-arm32` |
| Cross-compile for 64-bit RISC-V Linux | `make riscv` |
| Debug build | `make debug` |

On Windows, run these commands from the `picolm` directory. With MinGW:

```bat
mingw32-make native
picolm.exe model.gguf -p "The capital of France is" -n 50
```

With an MSVC developer command prompt:

```bat
cl /O2 /W3 /Fe:picolm.exe picolm.c model.c tensor.c quant.c tokenizer.c sampler.c grammar.c
```

## Usage

```text
picolm <model.gguf> [options]
```

| Option | Meaning | Default |
| --- | --- | --- |
| `-p <prompt>` | Prompt text. Omit it to read the prompt from stdin. | None |
| `-n <int>` | Maximum number of generated tokens | `256` |
| `-t <float>` | Sampling temperature. Use `0` for greedy decoding. | `0.8` |
| `-k <float>` | Top-p nucleus sampling threshold | `0.9` |
| `-s <int>` | Random seed | `42` |
| `-c <int>` | Context length override | Model context |
| `-j <int>` | Number of threads | `4` |
| `--json` | Constrain generated tokens to produce a JSON object | Off |
| `--cache <file>` | Save and reuse the prompt's KV cache | Off |

### Pipe a prompt

```bash
echo "Write a short description of the ocean:" | ./picolm model.gguf -n 100
```

Generated text goes to stdout. Loading messages, timing, and memory statistics go to stderr, so a script can capture the generated text separately.

### Generate JSON

```bash
./picolm model.gguf --json -t 0.3 -n 80 \
  -p 'Write a JSON object describing a person named Alice from Toronto:'
```

### Reuse a prompt

```bash
./picolm model.gguf -c 1024 --cache prompt.kv -p "Summarize the following notes: ..." -n 100
```

The second run reuses the saved state if the cached tokens match the beginning of the new prompt.

### Call FemtoLM from a program or agent

Any program that can launch a subprocess can use FemtoLM as a local text generator. For example, in Python:

```python
import subprocess

result = subprocess.run(
    ["./picolm", "model.gguf", "--json", "-n", "80"],
    input='{"city": "Paris", "country": "France"}
{"city": "Rome", "country":',
    text=True,
    capture_output=True,
    check=True,
)
print(result.stdout)
```

An agent such as [PicoClaw](https://github.com/sipeed/picoclaw) can use the same command through shell or subprocess access. PicoClaw does not currently have a built-in `picolm` provider, so FemtoLM cannot be selected as a native model provider there.

### Models and memory

Use LLaMA-architecture GGUF v2 or v3 models. The dequantization code supports F32, F16, Q4_0, Q8_0, Q2_K, Q3_K, Q4_K, and Q6_K tensors. Q4_K and Q6_K also have fused dot-product kernels.

FemtoLM maps the model file into memory and lets the operating system page weights in as needed. It preallocates its working buffers and stores the KV cache as FP16. The memory figure printed at exit covers the allocated runtime state and does not include mapped model weights, so total memory use is higher. Lowering the context length with `-c` reduces the size of the KV cache.

## Goals

- Keep the core small enough to read, audit, and adapt, with no external dependencies.
- Make every change testable, comparing optimized kernels against simple reference implementations.
- Publish reproducible measurements of speed, memory, and power on real boards.
- Run on progressively smaller devices while staying within their memory limits.

## Roadmap

The open issues track the next steps:

- Set up a Raspberry Pi 5 test environment and record its hardware details ([#19](https://github.com/krxshp/femtolm/issues/19)).
- Run and measure a full TinyLlama 1.1B model on FemtoLM ([#20](https://github.com/krxshp/femtolm/issues/20)). The automated tests currently use small synthetic inputs.

After that baseline, the planned direction is:

1. **Benchmarks:** compare FemtoLM with the original PicoLM and llama.cpp using identical models and settings, reporting heap memory, mapped weights, and peak process memory separately.
2. **Kernels:** validate the ARM NEON paths on hardware and profile opportunities for RISC-V.
3. **Low-memory inference:** improve how weights are read from storage on low-RAM Linux boards.
4. **Integrations:** evaluate a subprocess adapter or an optional local HTTP server for agents such as PicoClaw.
5. **Experimental ports:** explore microcontrollers such as the ESP32-S3 and ESP32-P4 with smaller models, and consider FPGA offload if profiling shows a clear benefit.

## Contributing

Run the unit tests from the `picolm` directory. They do not require a model download:

```bash
make test

# On an x86-64 CPU with AVX2 and FMA
make test_quant_avx2 && ./test_quant_avx2
```

CI builds for Linux x86-64, Linux ARM64, Linux RISC-V 64, macOS, and Windows.

| File | Purpose |
| --- | --- |
| [`picolm/picolm.c`](picolm/picolm.c) | Command-line interface and generation loop |
| [`picolm/model.c`](picolm/model.c) | GGUF loading, forward pass, and KV cache storage |
| [`picolm/tensor.c`](picolm/tensor.c) | Multithreaded matrix multiplication and tensor operations |
| [`picolm/quant.c`](picolm/quant.c) | Quantization formats and dot-product kernels |
| [`picolm/tokenizer.c`](picolm/tokenizer.c) | Text encoding and decoding |
| [`picolm/sampler.c`](picolm/sampler.c) | Greedy and probabilistic token sampling |
| [`picolm/grammar.c`](picolm/grammar.c) | JSON output constraints |

Open an [issue](https://github.com/krxshp/femtolm/issues) to report a bug or propose a change. Send pull requests to `dev`; changes then move through `beta` to `main`. See [CONTRIBUTING.md](CONTRIBUTING.md) for details.

FemtoLM is available under the [MIT License](LICENSE).

## Credits

FemtoLM builds on [PicoLM](https://github.com/RightNow-AI/picolm), originally created by [RightNow-AI](https://github.com/RightNow-AI) and its contributors, used under the MIT License. See [NOTICE](NOTICE) for the original attribution. Several FemtoLM changes build on patches proposed by Ajay KP and on the [AVX2 kernels](https://github.com/RightNow-AI/picolm/pull/34) proposed by Kevin Giannandrea.
