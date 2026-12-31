# FemtoLM roadmap

FemtoLM is a small, portable inference runtime for constrained hardware, with transparent performance and memory accounting. It continues PicoLM.

## Priorities

1. Reproducible benchmarks and correctness on Linux, macOS and Windows.
2. Low-memory, storage-backed model execution with explicit tradeoffs.
3. Hardware-specific optimized kernels: ARM NEON and x86 SIMD first, RISC-V later.
4. A portable architecture for deterministic offline inference.
5. An optional inference server or integration with other tools.
6. Experiments on microcontrollers and accelerators, only if the evidence justifies them.

## Stages

1. Baseline and architecture audit.
2. Correctness, safe model loading and tests.
3. Performance profiling and optimization.
4. Portable runtime and low-memory mode.
5. Single-board computer and microcontroller experiments.

See [PLAN.md](PLAN.md) for the detailed baseline and milestones.

## Benchmarks

Publish a performance claim only after reproducing it. Record the model, quantization, compiler and flags, operating system and architecture, and compare against the same settings.

## Licensing

FemtoLM is distributed under the MIT License. Preserve the original upstream copyright and attribution.
