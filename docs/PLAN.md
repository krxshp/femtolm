# FemtoLM refined plan

Date: 2026-12-31 (America/Toronto)
Owner: Krish Patel
Repo: https://github.com/krxshp/femtolm (private)
HEAD at planning: `6d33a97240bca3be8c57b0edd8f3806af262d2ef`
Upstream pin: `cf3f2dfca389e4f19a10dd36ce110c41ea12c899` (`RightNow-AI/picolm`, archived)

This plan covers only FemtoLM. The eul project in `docs/MASTER-PLAN.md` is out of scope.

Measured results are marked **measured**. Contributor reports and README figures are marked **unverified**.

---

## 1. Goal

Continue PicoLM as a small, private C11 inference engine. First earn a reproducible baseline, correctness tests, and the known bug fixes. Performance, Pi, MCU, and FPGA work wait on that evidence.

North-star constraints from the kickoff:

1. Keep the repo private.
2. Do not post outside `krxshp/femtolm`.
3. Do not contact upstream maintainers or contributors.
4. Do not download large models without approval.
5. Do not use the Raspberry Pi 5 until it is reachable and specified.
6. Credit upstream PR authors when reusing their patches.

---

## 2. Current baseline (measured)

### 2.1 Repository

| Item | Value |
|---|---|
| Default branch | `main` |
| Origin | `https://github.com/krxshp/femtolm.git` (private: true) |
| Upstream | `https://github.com/RightNow-AI/picolm.git` (push disabled) |
| Upstream archived | yes |
| Upstream stars / forks | 2216 / 274 (GitHub API, 2026-12-31) |
| License | MIT, `LICENSE` and `NOTICE` present |
| Local models | none found under `C:\farm` (`*.gguf`) |
| Existing issues on `krxshp/femtolm` | none |

C source line counts on this tree:

| File | Lines |
|---|---:|
| `picolm/model.c` | 715 |
| `picolm/quant.c` | 468 |
| `picolm/tensor.c` | 266 |
| `picolm/tokenizer.c` | 242 |
| `picolm/picolm.c` | 237 |
| `picolm/grammar.c` | 147 |
| `picolm/sampler.c` | 89 |
| Headers | 362 |
| **Total C + headers** | **2526** |

The README claim of about 2500 lines is consistent with this count.

### 2.2 KRISH-NODE host

| Item | Measured value |
|---|---|
| Hostname | KRISH-NODE |
| Machine | Dell XPS 13 9350 |
| CPU | Intel Core Ultra 7 258V, 8 logical CPUs |
| RAM | 33895956480 bytes (about 31.6 GiB) |
| OS | Windows 10.0.26300, x64 |
| Compiler | MinGW.org GCC 6.3.0 at `C:\MinGW\bin\gcc.exe` (32-bit) |
| Make | `C:\MinGW\bin\mingw32-make.exe` |
| WSL / Docker / MSVC / Linux cross compiler | not used; kickoff says do not install WSL |

### 2.3 Untouched Windows build

Command, from `picolm/`:

```text
mingw32-make native
```

Result: compile succeeded, link failed.

```text
gcc -O2 -std=c11 -D_GNU_SOURCE -Wall -Wextra -Wpedantic -march=native -o picolm picolm.c model.c tensor.c quant.c tokenizer.c sampler.c grammar.c -lm -lpthread
ld.exe: cannot find -lpthread
```

`C:\MinGW\lib` has no pthread library. `tensor.c` uses Win32 `CreateThread` under `_WIN32`, so `-lpthread` is unused on this host.

Workaround used only for the baseline probe, not a committed fix:

```text
gcc -O2 -std=c11 -Wall -Wextra -Wpedantic -c picolm.c model.c tensor.c quant.c tokenizer.c sampler.c grammar.c
```

Compile exit code 0, no warnings printed.

```text
gcc -O2 -std=c11 -o picolm.exe picolm.c model.c tensor.c quant.c tokenizer.c sampler.c grammar.c -lm
```

Link exit code 0. `picolm.exe` size 144551 bytes. Running with no args printed usage and exited 1. No model was loaded. No tokens/s number exists yet.

### 2.4 GitHub Actions

Workflow `.github/workflows/build.yml` is active. Latest `main` push `53026464154` succeeded in 36s on 2026-12-31. Jobs: Linux x86-64 native, Linux ARM64 cross, macOS native, Windows MSVC, RISC-V cross. These jobs compile only. They do not run unit tests or sanitizers.

The `v*` release workflow is present. Do not push version tags.

### 2.5 Raspberry Pi 5

Kickoff says a Pi 5 exists. This session could not confirm a live device:

| Check | Result |
|---|---|
| `hardware-inventory.json` | no Pi 5 entry |
| ping `192.168.2.130` | timeout, 2/2 lost |
| SSH `krish@192.168.2.130` | connection timed out |
| `picrab.local` | host not found |
| Older farm logs (2026-12-17) | mentioned `picrab` at that IP as Cortex-A76, 4 cores, 2400 MHz, likely 8 GB from branch name `rpi5-8gb` |

Treat those older notes as stale. Do not SSH, copy files, or benchmark the Pi until it answers and specs are re-read from the live machine.

### 2.6 Candidate small models (not downloaded yet)

No local GGUF files were found. Small fixtures that stay under the large-download bar:

| File | Size (HF `X-Linked-Size`) | Source | Notes |
|---|---:|---|---|
| `tinyllamas/stories260K.gguf` | 1185376 bytes | https://huggingface.co/ggml-org/models-moved | HF card: llama.cpp CI models, not for production. ETag `270cba1bd5109f42d03350f60406024560464db173c0e387d91f0426d3bd256d`. License on the HF repo is not stated. |
| `tinyllamas/stories15M-q4_0.gguf` | 19077344 bytes | same repo | PR #35 author used this for the missing `head_count_kv` case. |

TinyLlama 1.1B Q4_K_M is about 638 MB. That is a large download and needs Krish's approval.

`llama2.c` itself is MIT. That does not automatically license the GGUF files. Record SHA256 after any download and do not commit weights.

---

## 3. Architecture audit

Call flow:

```text
picolm.c CLI
  -> model_load (mmap + parse_gguf + allocate_run_state)
  -> tokenizer_load
  -> optional kvcache_load
  -> tokenizer_encode
  -> loop: model_forward -> grammar_apply -> sampler_sample
  -> optional kvcache_save
```

Modules:

| Module | Role | Notes |
|---|---|---|
| `model.c` | GGUF v2/v3, mmap, forward pass, KV save/load | Reader does not check remaining bytes. Missing metadata stays 0. |
| `quant.c` | FP16, dequant, fused Q4_K / Q6_K / F32 dots | x86 Q4_K fused path is scalar today. SSE2 is used for F32 dots and some tensor ops. Q6_K fused path is scalar. |
| `tensor.c` | matmul threads, RMSNorm, softmax, RoPE, SiLU | Windows uses `CreateThread`. POSIX uses pthreads. |
| `tokenizer.c` | SentencePiece-style BPE from GGUF arrays | No remaining-byte checks while reading vocab strings. |
| `sampler.c` | greedy / temperature / top-p | Greedy is deterministic. |
| `grammar.c` | JSON logit mask | `--json` mode. |

Platform assumptions:

1. Linux/macOS: `mmap` + `madvise(MADV_SEQUENTIAL)` + pthreads.
2. Windows: `MapViewOfFile` + `CreateThread`.
3. SIMD: NEON if `__ARM_NEON`, SSE2 if `__SSE2__` or MSVC x64. No runtime dispatch. No AVX2 in the current tree.
4. `Makefile` always passes `-lpthread`, including MinGW.

Memory notes:

1. Runtime buffers are one calloc plus a separate FP16 KV cache.
2. Weights stay in the mapped file. README "45 MB RAM" is **unverified** here and is runtime-state accounting, not full process RSS.
3. `acc[256]` in attention assumes `head_dim <= 256`.

---

## 4. Upstream PR audit (#34 to #38)

All five PRs are still OPEN on the archived upstream repo. None are in this tree. Review is from the PR diffs and from reading current source. Runtime claims from authors are **unverified** until reproduced here.

### 4.1 PR #38, token limit

- Author: Ajay KP (`ajaykr0905`), commit `aa7d451c5f6af28c6296321dcfc0908d69cf29a1`
- Files: `picolm/picolm.c`
- Change: `total_steps = n_prompt - 1 + max_tokens`
- Current code: `total_steps = n_prompt + max_tokens`, loop `for (; pos < total_steps; pos++)`, generation starts at `pos == n_prompt - 1`
- Audit: the off-by-one is real on this source. `-n N` can emit N+1 tokens if EOS does not fire first.
- Interaction: PR #37 notes that a cache hit currently reports a different count. Apply #38 first, then #37, then re-check counts.
- Disposition: accept after a failing test exists.

### 4.2 PR #35, `n_kv_heads` fallback

- Author: Ajay KP (`ajaykr0905`), commit `bc5b88590c8befd2a6598cd1f0ff526874799add`
- Files: `picolm/model.c`
- Change: if `n_kv_heads == 0`, set it to `n_heads`
- Current code: `n_kv_heads` is never defaulted. `model_load` zeros the struct. `kv_mul = n_heads / n_kv_heads` divides by zero.
- Audit: the bug is real on this source. TinyLlama files that include `llama.attention.head_count_kv` are unaffected.
- Extra risk: if `n_heads` is also missing, the fallback still leaves 0. Parser hardening should reject that.
- Disposition: accept after a synthetic GGUF test. stories15M is optional later.

### 4.3 PR #37, cache hit

- Author: Ajay KP (`ajaykr0905`), commit `ee7af0674ee414abcc478f3e0159c699e211f412`
- Files: `picolm/picolm.c`
- Change: delete the `if (pos < start_pos) { token = prompt_tokens[pos]; continue; }` block
- Current code: on a full cache hit, `pos` starts at `start_pos - 1`, that block skips the forward pass, then the next step feeds the last prompt token again at `start_pos`
- Audit: the skip is present. The author's stories260K transcript is **unverified** here.
- Extra issue: `kvcache_load` does not check that cached tokens match the current prompt. A stale cache file can be reused. Track separately.
- Disposition: accept after #38, with a cache hit test.

### 4.4 PR #34, AVX2 / FMA

- Author: Kevin Giannandrea (`giankev`), commit `30d41d1cc425e9ccf34a93c04404ea62e47ce2d1`
- Files: `picolm/quant.c`, `picolm/quant.h`
- Change: AVX2+FMA kernels for Q4_K and Q6_K fused dots, compile-time if `__AVX2__` and `__FMA__`
- Claimed speed: TinyLlama on i7-10510U, about 1.4 tok/s to 4.2-4.3 tok/s. **Unverified.**
- Audit notes:
  1. Current x86 Q4_K fused kernel is the scalar `#else` path. SSE2 is not used there.
  2. `PICOLM_AVX2` is checked after NEON, so ARM builds stay on NEON.
  3. The new code calls `hsum_sse`, which is declared only when `PICOLM_SSE2` is set. AVX2 implies SSE2 on GCC/Clang, but the dependency should be explicit.
  4. Q6_K AVX2 covers the inner loops; the scalar tail structure must be re-read before merge.
  5. `make native` uses `-march=native`, so GitHub `ubuntu-latest` may enable AVX2. Need a scalar build for reference tests.
- Disposition: do not merge until scalar golden tests exist and AVX2 matches scalar within a stated tolerance. Do not quote the author's tok/s as ours.

### 4.5 PR #36, PicoClaw docs

- Author: Ajay KP (`ajaykr0905`), commit `0e852bf23512bc31d30b88543a9f4a4c2ca25f77`
- Files: `README.md`
- Claim: PicoClaw has no `picolm` provider; config from the README fails on v0.3.1
- This session:
  - `gh search code picolm --repo sipeed/picoclaw` returned no hits
  - `sipeed/picoclaw` latest release is still `v0.3.1` (2026-07-03)
  - PR `sipeed/picoclaw#499` is closed, not merged (2026-03-25)
- Not re-run: PicoClaw binary with the README config. Treat the author's v0.3.1 error text as **unverified** here, but the missing provider is consistent with the empty code search.
- Disposition: docs-only PR after the correctness work. Also fix `install.sh`, which still writes the same provider block. Do not contact PicoClaw maintainers.

---

## 5. Other defects found while reading source

These are not in PRs #34-#38.

1. MinGW `make native` fails because `-lpthread` is required and missing.
2. GGUF reader functions (`read_u32`, `read_gguf_string`, array skips) do not check `pos` against `size`. Truncated files can read past the mapping.
3. `n_heads == 0` makes `cfg->n_embd / cfg->n_heads` divide by zero.
4. `n_layers` is not clamped against `MAX_LAYERS` before use in later loops; `parse_gguf` ignores layer index `>= MAX_LAYERS` when binding tensors, then `allocate_run_state` still loops `n_layers`.
5. `kvcache_load` trusts the file and does not bind it to a prompt hash or model checksum.
6. `parse_gguf` calls `exit(1)` on unknown metadata types instead of returning an error.
7. Attention uses `float acc[256]` with no check that `head_dim <= 256`.
8. README, CLI usage, and comments still describe PicoLM / PicoLLM. FemtoLM naming can wait until correctness lands. New writing in this repo must not use em dashes.

---

## 6. Risks

| Risk | Severity | Mitigation |
|---|---|---|
| No local model, so CLI generation is untested | High | Synthetic unit tests first. Download only the 1.2 MB and 19 MB fixtures. Ask before TinyLlama. |
| Parser reads untrusted GGUF with no bounds checks | High | Malformed-file tests, then bounds checks. |
| README RAM and tok/s figures copied as facts | High | Keep them labeled unverified until measured. |
| AVX2 merged on author numbers alone | High | Scalar goldens first. |
| Pi 5 unreachable or still running other work | High | Do not use it until ping/SSH and live specs succeed. |
| MinGW 32-bit is a weak host | Medium | Use GitHub Actions for Linux C11, ASan, UBSan. Keep local builds small. |
| T3 project identity currently resolves to `RightNow-AI/picolm` | High | Create issues and PRs only with `gh --repo krxshp/femtolm`. Never post upstream. |
| Small-model license unclear on the HF card | Medium | Record source, size, SHA256. Do not commit or redistribute weights. |
| Agent patch pileup | High | One issue, one branch, one small PR. |

---

## 7. Milestones

### M0: Plan published

- This file, GitHub milestones, labels, and issues.
- Exit: `docs/PLAN.md` on `main`.

### M1: Tests and recorded baseline

- Linux unit tests for FP16, quant dots, sampler, tensor ops.
- Synthetic GGUF fixtures for parser checks.
- CI runs tests on Linux, plus ASan/UBSan.
- Windows Makefile links without pthread.
- Optional small-model CLI smoke if the 1.2 MB fixture is downloaded and hashed.
- Exit: tests fail on the known bugs or document them, and CI is green.

### M2: Correctness patches

Order:

1. PR #38 token limit, credit Ajay KP.
2. PR #35 `n_kv_heads` fallback, credit Ajay KP.
3. PR #37 cache hit, credit Ajay KP.
4. GGUF bounds and zero-dimension checks.

Exit: each fix has a test, CI green.

### M3: Verified AVX2

- Scalar vs AVX2 Q4_K / Q6_K tests.
- Then integrate PR #34 with Kevin Giannandrea credit.
- Benchmark only after correctness. No speedup claim without a local or CI measurement.

### M4: Docs and hardware gate

- README / installer note that PicoClaw has no `picolm` provider, credit Ajay KP for PR #36.
- Recheck Pi 5. If still unreachable, leave board work blocked.

Later, only after M1-M4: TinyLlama download approval, Pi measurements, NEON validation, low-RAM experiments. MCU and FPGA stay stretch work.

---

## 8. Issue map

GitHub issues on `krxshp/femtolm`. Each issue is one reviewable change.

| Issue | Milestone | Title |
|---|---|---|
| #1 | M0 | Publish docs/PLAN.md |
| #2 | M1 | Record untouched Windows and CI baseline |
| #3 | M1 | Fix MinGW Makefile link without libpthread |
| #4 | M1 | Add FP16 conversion unit tests |
| #5 | M1 | Add scalar quant and fused-dot unit tests |
| #6 | M1 | Add tensor and sampler unit tests |
| #7 | M1 | Add synthetic GGUF parser tests |
| #8 | M1 | Run unit tests in GitHub Actions |
| #9 | M1 | Add Linux ASan and UBSan CI job |
| #10 | M1 | Download and hash stories260K.gguf fixture |
| #11 | M2 | Fix generation token limit off-by-one |
| #12 | M2 | Default n_kv_heads to n_heads when GGUF omits head_count_kv |
| #13 | M2 | Fix KV cache hit skipping the last prompt token |
| #14 | M2 | Add GGUF reader bounds checks |
| #15 | M2 | Reject GGUF models with zero heads or too many layers |
| #16 | M3 | Add scalar vs SIMD goldens for Q4_K and Q6_K |
| #17 | M3 | Integrate verified AVX2 Q4_K and Q6_K kernels |
| #18 | M4 | Document that PicoClaw has no picolm provider |
| #19 | M4 | Confirm Raspberry Pi 5 availability and specs |
| #20 | M4 | Ask before downloading TinyLlama 1.1B |
| #21 | M0 | FemtoLM kickoff status |

---

## 9. Approvals still needed

1. TinyLlama 1.1B Q4_K_M download (about 638 MB), if we want README-scale generation tests.
2. Raspberry Pi 5 access: current IP, power state, RAM, storage, and whether other jobs may use it.
3. Any public post, release, or version tag.

No public launch is in this plan.
