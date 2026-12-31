# Open-Source Revival Master Plan
## eul + PicoLM: dual-project engineering and community strategy

**Owner:** Krish Patel (GitHub: [krxshp](https://github.com/krxshp))  
**Research and planning snapshot:** December 31, 2026 (America/Toronto)  
**Status:** Proposed plan, not an assertion that either project has been forked, built, benchmarked, or released.  
**Audience:** Krish, Codex/Cursor and other cooperating development agents.

---

## 0. Executive decision

Build **both**, but for different reasons:

- **Project A: eul revival (working name: Joule):** a polished, lightweight, native macOS system monitor. Its main purpose is community adoption, reliable releases, and open-source project stewardship.
- **Project B: PicoLM revival (working name: EdgeCore):** a small, reproducible, resource-constrained local language-model inference engine. Its main purpose is computer architecture, embedded systems, performance engineering, and research-grade demonstrations.

Neither working name has been checked for trademarks, GitHub/package namespace availability, domain availability, or confusion with existing projects. Use internal project labels until Krish approves final names.

**Allocation:** approximately 30% of engineering capacity to eul, 70% to PicoLM. Run discovery simultaneously, then aim to release eul earlier if it passes quality and demand gates. Keep PicoLM as the flagship technical project. These are effort estimates, not calendar promises.

**First week target:** two separate local repositories with upstream history preserved, reproducible baselines or documented blockers, compatibility/architecture audits, a small number of validated bug fixes, and a written go/no-go decision for each project. Do not launch merely because an agent produced code.

**North-star principle:** the objective is not to collect stars by renaming somebody else's work. It is to earn a community by preserving what users value and demonstrating new, useful work. Credit upstream and all contributors.

## 1. Krish's context and constraints

- Third-year computer engineering student at McMaster, with electrical/R&D experience at Vitacore and controls/avionics work with McMaster Rocketry.
- Interests: FPGA acceleration, efficient computer architecture, hardware–software co-design, embedded firmware, robotics, and hardware-efficient ML.
- Existing open-source track record reported by Krish: seventh-highest contributor to Thaw; merged contributions to T3 Code; three Raycast extensions. Agents may verify public stats before using them publicly; rankings change over time.
- Available known development hardware: MacBook Pro M4 Pro. Other boards, test equipment, signing credentials, budgets and time availability must be confirmed; do not assume ownership.
- Research applications and coursework remain priorities. Avoid an unsustainable support burden.
- Preferred collaboration workflow: Codex as main builder; other agents can research, review, test, and prepare documentation. Prefer separate task branches/worktrees; no conflicting edits to shared files.

**Non-negotiable authorization rule:** agents may inspect public sources and prepare local work. They must not create or modify a public repository, post on GitHub/Discord/Reddit, contact maintainers, change an upstream resource, purchase hardware, provision paid services, publish releases, or upload proprietary/work data without explicit approval from Krish. Always back up before a consequential change. An approved local fork/clone does not authorize a push or public launch.

---

## 2. Findings that motivated these projects

The facts below are a snapshot from the investigation; agents must refresh mutable facts before using them externally. Stars, downloads, installations and contributor rankings are distinct metrics. None is a reliable measure of daily active users.

### 2.1 Thaw: how a revival actually succeeded

- [Ice](https://github.com/jordanbaird/Ice) is a GPL-3.0 macOS menu bar manager.
- Development slowed; macOS 26 introduced compatibility and stability issues.
- Stonerl worked on concrete fixes and tried upstream PRs. He said he sought co-maintainership and received no response; this is his public account, not proof of a private conversation.
- On January 9, 2026, [Ice discussion #847](https://github.com/jordanbaird/Ice/discussions/847) included unofficial builds and a detailed list of bug fixes. Users could test builds without any PR having to be merged.
- On February 5, 2026, he announced [Thaw on r/macapps](https://www.reddit.com/r/macapps/comments/1qwkq38/os_thaw_a_fork_of_ice_menu_bar_manager_for_macos/). The observed post had over 600 upvotes. The launch followed real testing and feedback, rather than preceding them.
- The successor built trust by preserving attribution, fixing urgent compatibility problems, and offering a migration path. It subsequently grew into [thaw-app/Thaw](https://github.com/thaw-app/Thaw). The observed project had around 13.5k GitHub stars in late December 2026.

**Lesson:** earn distribution before rebranding. Build a working patch, demonstrate concrete user benefit, engage respectfully, and invite the original community. Do not confuse permission to distribute a compliant open-source fork with an endorsement from the original author.

### 2.2 Alternatives investigated (not current workstreams)

| Project | Snapshot | Why not the current priority |
|---|---|---|
| [Hammerspoon v1](https://github.com/Hammerspoon/hammerspoon) | ~16.6k stars, MIT, archived Dec 26, 2026 | Large Objective-C/Lua codebase; official Swift/JavaScript v2 exists. [Official announcement](https://github.com/Hammerspoon/hammerspoon/issues/3916) explicitly welcomes forks under a different name. [DroppedSpoon](https://github.com/NightMachinery/droppedspoon) already offers personal fixes, no distributed releases when inspected. |
| [Obsidian Kanban](https://github.com/community-archive/obsidian-kanban) | ~4.6k stars, ~2.9M cumulative downloads, GPL-3.0 | Author requested maintainers Jan 12, 2026 via [MAINTAINERS.md](https://github.com/community-archive/obsidian-kanban/blob/main/MAINTAINERS.md). Transferred to a community preservation org, not proof of a selected development maintainer. Excellent OSS stewardship opportunity, less relevant to hardware research. |
| [IMSProg](https://github.com/bigbigmdm/IMSProg) | ~764 stars, GPL-3.0, active Dec 2026 | [Mac maintainer request](https://github.com/bigbigmdm/IMSProg/issues/238) is a real hardware opportunity but another commitment; would need physical programmers. |
| [FreeRTOS-rust](https://github.com/lobaro/FreeRTOS-rust) | ~487 stars, MIT | [Maintainer request](https://github.com/lobaro/FreeRTOS-rust/issues/31) is from 2022 and an existing developer has merged PRs. Do not call this a fresh vacancy. |
| [Kap](https://github.com/wulkano/Kap) | ~19.5k stars, MIT | Existing [NewKap](https://github.com/MuntasirMalek/NewKap) revival. |
| [FabGL](https://github.com/fdivitto/FabGL) | Archived Nov 2026 | Development continues in FabGL2; archive alone is not abandonment. |
| [ESP-IDF Rust](https://github.com/esp-rs/esp-idf) | Several older repos archived in 2026 | Moved into an official monorepo; not a dead project. |
| [Altium2KiCad](https://github.com/thesourcerer8/altium2kicad) | Archived June 2026 | Superseded by the Altium importer in KiCad itself. |

**Extension ecosystems for later:** VS Code, Obsidian, KiCad Plugin and Content Manager, Zed, Home Assistant, browser extensions. They are not additional launch commitments during these projects. If a hardware plugin is needed to support one of the two products, evaluate it later.

### 2.3 How to screen future revival opportunities

1. Confirm license in the actual revision being forked.
2. Verify archived status and date, last meaningful commit, release and maintainer response.
3. Check for a move, official successor, active fork, or a stale recruitment notice.
4. Find recent user pain, current downloads/usage proxies, and reproducible bugs.
5. Confirm a differentiated solution and a manageable maintenance burden.
6. Check existing forks, reach out respectfully, avoid fragmenting a healthy revival.
7. Treat community demand as a hypothesis until real users test the build.

---

# Project A: eul revival

## 3. Discovery and current evidence

**Upstream:** [gao-sun/eul](https://github.com/gao-sun/eul)  
**License:** MIT; retain copyright and permission notices, third-party notices, and original authorship.  
**Observed popularity:** 9,956 stars, 382 forks.  
**Observed distribution:** [Homebrew eul](https://formulae.brew.sh/cask/eul), version 1.6.2, 39/138/1,295 installations over 30/90/365 days when inspected. These are installation events, not active users; refresh before publishing.  
**Status:** not archived; default branch's last observed commit was January 7, 2022, and original 1.6.2 release was August 2021. Repo metadata showed a later push in 2024, but that did not represent a new main release. Gao still owns the repo.

### Maintainer situation

[Issue #243: Seek for maintainers](https://github.com/gao-sun/eul/issues/243) was opened March 4, 2022. Gao said his startup consumed his available time, and Apple Silicon SMC support required significant changes.

- A student expressed interest March 2026.
- [Issue #283](https://github.com/gao-sun/eul/issues/283) was opened November 21, 2026 by BEgilson, who offered collaboration, a transfer or a fork and had a working build/review in progress.
- December 28, 2026, a commenter proposed paid acquisition.
- No public acceptance or new active default-branch maintainer was identified. Retaining the owner name does not rule out collaborators or private negotiations.

Existing active forks identified: [BEgilson/eul](https://github.com/BEgilson/eul), [kevintsli/eul](https://github.com/kevintsli/eul), [williamnie/eul](https://github.com/williamnie/eul), [nastarynaz/eul](https://github.com/nastarynaz/eul), [matthewcorven/eul](https://github.com/matthewcorven/eul). Sampled forks had 0–5 stars; no dominant community successor was found. Recheck before public launch; collaborate rather than compete gratuitously.

### Relevant open PRs to audit

| PR | Claimed scope | Action |
|---|---|---|
| [#241](https://github.com/gao-sun/eul/pull/241) | Unreleased 1.6.3 work by original author | Review against default branch |
| [#273](https://github.com/gao-sun/eul/pull/273) | ARM adaptation | Compare with newer SMC fixes |
| [#275](https://github.com/gao-sun/eul/pull/275) | Apple Silicon temperature/GPU, graphs, build changes | Separate compatibility from optional color features |
| [#276](https://github.com/gao-sun/eul/pull/276) | Xcode/macOS build fixes, SMC struct layout, Bluetooth/network changes | Strong initial baseline candidate; inspect regressions |
| [#278](https://github.com/gao-sun/eul/pull/278) | RAM growth bug and features | Reproduce leak and isolate fix |
| [#280](https://github.com/gao-sun/eul/pull/280) | Disk usage calculation | Validate APFS behavior and regex |
| [#281](https://github.com/gao-sun/eul/pull/281) | Multiple macOS compatibility fixes | Review one patch at a time |
| [#282](https://github.com/gao-sun/eul/pull/282) | Follow-on to #275, modern launch at login | Validate SMAppService behavior |

These are PR author claims, not verified results. Do not cherry-pick entire overlapping PRs blindly. Preserve attribution and document conflicts; test each change.

## 4. Positioning: eul vs Stats

[Stats](https://github.com/exelban/stats) was observed at ~44.4k stars and actively maintained in December 2026. It is MIT-licensed and offers CPU, GPU, memory, disk, network, battery, sensor, Bluetooth, clock, desktop widgets, and remote monitoring features. Its fan control feature is identified by the upstream README as not maintained.

| Dimension | eul opportunity | Stats today |
|---|---|---|
| UI | SwiftUI-first, compact unified panel | Extensive modules, configurable menu items, combined options |
| Hardware compatibility | Significant restoration required | Mature Apple Silicon support |
| Functionality | Smaller scope intentionally | Broad feature set |
| Performance | Unknown until measured | Unknown comparatively until measured |
| Product identity | Minimal, coherent, efficient | Comprehensive and highly customizable |
| Widgets | CPU/memory/battery/network targets exist | Modern widgets including combined view |
| Community | Dormant but real residual interest | Established alternative |

**Important:** eul currently has no proven hardware-performance advantage over Stats. Merely copying Stats features into eul is unlikely to attract a large following. The objective is a well-defined alternative: concise UI, evidence-based resource efficiency, and a good Apple Silicon experience.

**Product hypothesis:** a native monitor for users who want a small, clear dashboard integrated with macOS rather than a fully featured system-monitor suite. Test this with real users. If evidence shows no meaningful need, release a modest maintenance build or stop rather than overinvest.

**License reuse:** Stats is MIT, so reuse of appropriately licensed code may be possible. Before copying any portion, confirm license at the exact revision, inspect dependencies and third-party headers, retain applicable notices, identify the source in the commit/NOTICE, and test. Prefer small well-understood adapters over wholesale duplication. Name and icon assets are distinct from code; use original branding and do not imply endorsement.

## 5. Architecture and modernization plan

Do not begin with a rewrite. Use the existing Xcode project, SwiftUI views, shared library, stores, status bar manager, and WidgetKit targets. Establish a baseline first.

```text
macOS APIs / sensor sources
          |
          v
  telemetry adapters
          |
          v
 sampling scheduler + normalized samples
          |
          +--> observable state --> SwiftUI menu/dashboard
          +--> bounded history --> charts
          +--> widget snapshot --> WidgetKit
          +--> optional diagnostics (local & opt-in)
```

### A0: Inventory and build (owner: A-core agent)

- [ ] Clone upstream locally, pin SHA and create baseline branch; record origin and license.
- [ ] Inspect Xcode project, targets, build phases, dependency manager, CI and signing assumptions.
- [ ] Record macOS/Xcode versions on actual M4 Pro machine.
- [ ] Attempt untouched build and save complete logs.
- [ ] Document observable bugs against recent macOS; distinguish build failures, unavailable sensors, UI regressions, and permissions.
- [ ] Audit PRs listed above. For each, record file scope, overlap, author, license, test result, disposition.
- [ ] Create a compatibility branch with smallest viable fix set, ideally first #276 build/SMC findings.

Illustrative local commands; discover actual scheme and signing dependencies before running:

```bash
git clone https://github.com/gao-sun/eul.git eul-local
cd eul-local
git remote rename origin upstream
git rev-parse HEAD
git switch -c revival/baseline
xcodebuild -list
# Replace placeholders with actual project/scheme discovered:
xcodebuild -project eul.xcodeproj -scheme '<actual-scheme>' \
  -configuration Debug CODE_SIGNING_ALLOWED=NO build
```

An unsigned build compiling successfully is not proof that privileged telemetry or widget functionality works. Record exactly which capabilities were actually exercised.

### A1: Telemetry and stability (owner: A-systems agent)

- [ ] CPU utilization: validate per-core/aggregate sampling, baseline tick deltas, avoid divide-by-zero and impossible percentages.
- [ ] GPU: verify selected IOKit source on specific Apple Silicon hardware; report unavailable, not zero, when a metric cannot be read.
- [ ] Memory: distinguish app/private allocation, active/wired/compressed/free memory, memory pressure; compare against Activity Monitor.
- [ ] Battery: charge state, battery percentage, supported power readings, permission/availability.
- [ ] Disk: check APFS shared container/available capacity, prevent double counting.
- [ ] Network: delta counters, interface selection, resets/wraps, sleep/wake; no expensive synchronous commands on the UI thread.
- [ ] Sensors: inspect SMC ABI/alignment, key availability and data formats, validate known thermal readings; use optional/unsupported state for inaccessible sensors.
- [ ] Bluetooth: assess public API vs expensive system_profiler polling; cache results and handle devices without exposed battery readings.
- [ ] Fan data: report only where supported; do not implement fan overrides in v1.
- [ ] Fix leaks, timers and observation lifecycle; use bounded buffers and cancel background work during shutdown.
- [ ] Handle sleep/wake, display changes, permissions and login startup cleanly.
- [ ] Evaluate structured concurrency migration only when it lowers risk.

### A2: UI / UX (owner: A-ui agent)

- [ ] Preserve essential existing layout and preferences initially.
- [ ] Design a distinct, calm native interface and original icon after name approval.
- [ ] Unified overview with immediately useful CPU/RAM/GPU/power and network readings; avoid clutter.
- [ ] Configurable module visibility and sampling rates, readable charts, proper Dark/Light mode, accessibility labels and keyboard navigation.
- [ ] Respect menu-bar space, notch and macOS menu-bar privacy controls; graceful fallbacks.
- [ ] WidgetKit validation, including signed build on real hardware where necessary.
- [ ] Add settings import only if an explicit migration test proves it safe; backup before transforming user preferences, and use a separate bundle ID.
- [ ] No new privacy permission solely for a speculative feature.

### A3: Differentiating feature candidates (post-MVP)

Rank by value and feasibility, do not promise all:

1. Adaptive polling with measured energy/CPU reductions.
2. Clean historical thermal, power and memory pressure summaries.
3. Explicit per-component sensor availability and explanations.
4. Memory bandwidth or GPU/ANE metrics only if reliable accessible telemetry exists on supported platforms; investigate unavailable/private APIs before promising.
5. Exportable local diagnostic snapshots, with opt-in and redaction.
6. Remote monitoring or plugin API only if requested by users and maintenance budget permits.

**Private macOS APIs caveat:** undocumented interfaces may break under OS updates, may require permissions, and can prevent some distribution channels. Isolate them behind versioned adapters; avoid unsafe kernel modifications, pretend data, or unsupported claims. Record which devices and OS versions were tested.

## 6. eul benchmarks, QA and launch gates

### 6.1 Fair comparison to Stats

Compare a fixed Stats version vs original eul (if it runs) vs proposed build:

- Same M4 Pro, OS, display config, battery/AC condition, same enabled modules and comparable refresh intervals.
- Measure baseline no-monitor state; subtract/compare with monitor running where appropriate.
- Ten-minute idle window after warm-up; active UI/popup; realistic workload; suspend then resume; multi-hour leak test.
- Record CPU time, resident/private memory, wakeups, energy proxy, sample latency, correctness and responsiveness.
- Repeat runs and publish variation, not just best numbers. macOS instruments/Activity Monitor/powermetrics can be useful where available; avoid requiring elevated permission for routine operation. Note instrument overhead.
- Test historical graphs bounded by configured duration.
- Record version/commit, machine, OS, settings, process accounting technique and limitations.

Example result schema (no fabricated values):

| metric | eul upstream | Stats | revival | notes |
|---|---:|---:|---:|---|
| CPU time over 10 min | TBD | TBD | TBD | Idle, same modules |
| Peak RSS / private memory | TBD | TBD | TBD | Include possible helper processes |
| Wakeups / second | TBD | TBD | TBD | same interval |
| Energy proxy | TBD | TBD | TBD | method/uncertainty |
| UI render delay | TBD | TBD | TBD | click to populated dashboard |

Proposed quality gate: release candidate has no known P0/P1 issue on tested hardware, no growing memory trend in the sustained test, reasonable overhead vs baseline, no fabricated metrics and no unsupported performance superiority. Propose a measurable target after baseline data, e.g. at least 20% improvement in one explicitly comparable overhead metric without accuracy loss. This is a goal, not a claim.

### 6.2 Distribution

- Separate original bundle ID, application name, icon, updater feed and preferences.
- Local developer builds first; user approval for distribution signing, identity and any fees. Do not share signing secrets with other agents or commit them.
- Signed/notarized macOS distribution when available; verify Gatekeeper with normal security checks, don't encourage bypassing security protections.
- Generate release notes and provenance; clearly communicate compatibility and limitations.
- Start with a GitHub release + appropriate checksum/signature strategy; Homebrew tap/cask after a working release. Check naming and the current Homebrew requirements, don't claim acceptance.
- Preserve MIT license and third-party attribution. No tracking by default.

### 6.3 Community & outreach

1. Request permission to send a short public message on [eul #243](https://github.com/gao-sun/eul/issues/243) and coordinate with [BEgilson](https://github.com/gao-sun/eul/issues/283).
2. Do not imply Gao approved or transferred ownership unless he explicitly does.
3. Share a source-backed compatibility build with clear instructions and a test matrix in issues/discussions **if enabled and appropriate**. An unarchived repo permits issue/PR participation subject to repository permissions.
4. Invite existing PR authors to review or collaborate; use a few respectful, relevant messages, not mass solicitations.
5. Publish with a clear benefit and existing migration path, then announce in r/macapps and relevant communities following posting rules. Prepare a short demonstration.
6. Track feedback, repeat users if voluntarily reported, unresolved issues, and contributor participation. Avoid inflated metrics.

Draft (approval required):

> Hey Gao, hope you're doing well. I'm interested in helping keep eul usable on current macOS. I'm a third-year Computer Engineering student at McMaster and a contributor to Thaw. I'm evaluating the outstanding Apple Silicon/Xcode PRs and would be happy to share reproducible tests or coordinate with existing contributors. Would you be open to additional maintainers or a community continuation if you're no longer maintaining it? GitHub: https://github.com/krxshp

Do not claim completion of a functioning build until tested.

---

# Project B: PicoLM revival

## 7. Discovery and current evidence

**Upstream:** [RightNow-AI/picolm](https://github.com/RightNow-AI/picolm).  
**License:** MIT.  
**Observed stars/forks:** about 2,216 stars and 275 forks.  
**Archived:** December 7, 2026.  
**History:** seven upstream commits, initial commit February 19, 2026 and final upstream commit February 22, 2026. No official GitHub releases found. Archive is recent but actual development cessation is older. No authoritative reason for archival was established; do not invent one.  
**Language/size:** approximately 2,500 lines C11 as described by upstream (verify line count); compact codebase, not trivial software.  
**Architecture:** GGUF loader, memory-mapped weights, LLaMA-style computation, quantized dot products, FP16 KV cache, online attention, tokenizer, sampling, JSON grammar and CLI. Designed primarily for Linux/desktop-class CPU inference; MCU support requires new backends.

### Real problems already identified

- [PR #36](https://github.com/RightNow-AI/picolm/pull/36) reports README/installer configure a PicoClaw provider that does not exist in tested PicoClaw v0.3.1. The proposed [PicoClaw integration #499](https://github.com/sipeed/picoclaw/pull/499) closed without merge. Verify against the latest version before acting. Related user reports include [PicoClaw #1006](https://github.com/sipeed/picoclaw/issues/1006) and [#488](https://github.com/sipeed/picoclaw/issues/488).
- [PR #34](https://github.com/RightNow-AI/picolm/pull/34) claims AVX2/FMA kernels improved TinyLlama generation from ~1.4 to ~4.2–4.3 tok/s on an i7-10510U. This is the contributor's result, not ours; reproduce.
- [PR #35](https://github.com/RightNow-AI/picolm/pull/35) proposes GGUF n_kv_heads fallback.
- [PR #37](https://github.com/RightNow-AI/picolm/pull/37) addresses context cache hit behavior.
- [PR #38](https://github.com/RightNow-AI/picolm/pull/38) addresses off-by-one token generation.
- No independent reproducibility or full test suite established. Source contains small modules, but audit for integer overflow, parsing and memory safety before public distribution.

### Existing forks and related software

| Project | What it means |
|---|---|
| [Experimental PicoLM fork](https://github.com/whoreson/picolm) | Active in Dec 2026, ~28 stars at inspection; expands architecture/model support. Not a dominant successor, but real competition. Evaluate quality and contact contributor respectfully if useful. |
| [giankev/picolm](https://github.com/giankev/picolm) | SIMD optimization work (see #34). |
| [wmik/picolm-server](https://github.com/wmik/picolm-server) | OpenAI-compatible HTTP wrapper, ~9 stars at inspection; potential integration model. |
| [llama.cpp](https://github.com/ggml-org/llama.cpp) | Primary benchmark and competitor for Linux, desktop and SBCs; mature quantization/architectures. |
| [karpathy/llama2.c](https://github.com/karpathy/llama2.c) | Educational small C reference design; relevant to MCU experiments. |
| [esp32-llm](https://github.com/DaveBben/esp32-llm) | Demonstrated 260k parameter TinyStories model on ESP32-S3. |
| [esp32-ai-noc](https://github.com/Marcus112-CS/esp32-ai-noc) | Project reports 28.9M parameters on ESP32-S3 at 9.88 tok/s; independently validate before comparisons. |
| [ESP32-S3 135M demonstration](https://www.youtube.com/watch?v=Epmw0wFaKR8) | Experimental SD-backed INT4 inference; not evidence of production usability. |
| [p-for-llm](https://github.com/cyfrit/p-for-llm) | Reports offline 180.9M on ESP32-P4, ~9 tok/s on selected model/board. Verify architecture, active parameter count, quantization and benchmark conditions; board has 32 MB PSRAM. |
| [pico-ai](https://github.com/kiliczsh/pico-ai) | RP2040/Raspberry Pi Pico W, 260k TinyStories model; reported ~41 tok/s. Distinct from Linux Raspberry Pi. |
| [Pi 5 8GB Qwen3-8B benchmark](https://github.com/NikoEller/raspberry-pi-local-llm-lab) | Reports ~2.3–2.45 generated tok/s at 3 GHz on overclocked Pi 5. Not a stock-clock or apples-to-apples comparison. |
| [Raspberry Pi AI HAT+ 2](https://www.raspberrypi.com/products/ai-hat-plus-2/) | Hailo-10H and 8GB onboard RAM; accelerator path distinct from general CPU runtime. |

**Strategic implication:** this market already exists. Revival is justified only if we can offer a reproducible advantage in low-memory (especially out-of-core) inference, device portability, energy, simplicity, or hardware integration. Do not claim a new size record just because a model loads.

## 8. Target product and research question

**Working product concept:** a small, portable inference runtime for constrained hardware, with transparent performance and memory accounting. Start with a proven CPU CLI; extend to MCU and FPGA experiments only after validation.

**Research question:** how do quantized model execution, storage-aware scheduling, memory bandwidth, and hardware-specific kernels affect inference latency and energy under strict physical RAM constraints?

Potential contribution dimensions, ranked:

1. Reproducible benchmarks and correctness on constrained Linux hardware.
2. Low-RAM, storage-backed model execution with explicit tradeoffs.
3. Hardware-specific optimized kernels (ARM NEON and x86 SIMD first, RISC-V where accessible).
4. Clear portable architecture and deterministic edge inference with no cloud requirement.
5. Optional embedded inference server or PicoClaw integration.
6. A genuinely constrained microcontroller port with a small model.
7. FPGA offload proof-of-concept only if profiling justifies it.

**Avoid scope trap:** broad model support, a GUI, web application, agent platform, custom training stack, GPU offloading and FPGA support are not v0.1 prerequisites. A working compact core with credible results is more valuable than many half-built backends.

### Hardware roadmap

| Tier | Suggested platforms | Initial scope | Gate |
|---|---|---|---|
| Dev | M4 Pro, local ARM64/x86 Linux CI | TinyLlama / small test fixtures | reproducible correctness |
| SBC | Raspberry Pi 4/5, Pi Zero 2 W | 1.1B first, possibly 3B/7B on sufficient RAM | physical board results |
| Low-RAM Linux | LicheeRV Nano / comparable RISC-V SBC | storage-backed model, constrained RAM | actual hardware page-fault and latency evidence |
| MCU | ESP32-S3/P4, suitable PSRAM; later STM32/RP2350 | small supported model, not 1B by default | fit memory, run useful inference |
| Accelerator | Available FPGA board | one quantized dot/GEMV kernel first | measured end-to-end improvement |

Check hardware ownership, exact RAM, clock, storage and power measurement capabilities with Krish before procurement. Do not assume all models run on all tiers. MCU ports are new engineering work, not a compiler flag; Linux mmap, threads and file APIs do not transfer directly.

### 8.1 Memory/bandwidth reality check

For P parameters at b bits, the raw minimum weight storage in bytes is:

```text
W_min = P * b / 8
```

| Parameters | Ideal 4-bit minimum |
|---:|---:|
| 100M | 50 MB |
| 1B | 500 MB |
| 3B | 1.5 GB |
| 7B | 3.5 GB |
| 14B | 7 GB |

Real files are larger due to block scales, metadata, alignment and mixed precision. Runtime memory includes KV cache, activations, stacks, buffers, allocator overhead and OS/page cache. File size, allocated heap, resident set, process proportional set, swap and total machine memory are different measurements.

Upstream describes a 638 MB TinyLlama GGUF and roughly 45 MB runtime state including an FP16 KV cache. **Do not advertise 45 MB as full measured system RAM or imply it is enough to store the entire model.** mmap can let the OS page weights from storage, but does not guarantee one-layer-only residence; pages may persist or fault repeatedly. Verify on hardware under controlled constraints.

For conventional dense decoder-only generation with weights fetched once per token from slow storage in the limiting case:

```text
approximate streaming upper bound [tok/s] ~= sustained_weight_bandwidth [bytes/s]
                                           / bytes_fetched_per_generated_token
```

Example: streaming 638 MB per token from storage sustaining 50 MB/s gives ~0.078 tokens/s *before compute overhead*, if almost all weights must be read anew. This is an illustrative limiting estimate, not a measured PicoLM result. Cache residency, reuse, quantization, architecture and prefetching can change actual bytes read. This is why out-of-core results must be measured, not marketed by RAM alone.

For a conventional transformer KV cache:

```text
KV_bytes = 2 * layers * kv_heads * head_dim * context_tokens
           * bytes_per_element * batch_size
```

Track GQA vs full multi-head attention; context and cache quantization can materially change memory. Use checked size arithmetic.

---

## 9. PicoLM execution plan

### B0: Baseline and architecture audit (owner: B-core agent)

- [ ] Clone upstream locally, preserve history and pin SHA. Check the MIT license at that SHA.
- [ ] Inventory C source files: model.c/h, quant.c/h, tensor.c/h, tokenizer.c/h, sampler.c/h, grammar.c/h, picolm.c, Makefile and scripts.
- [ ] Document call flow, tensor formats, file mapping, cache layout, thread ownership, dependencies, and architecture assumptions.
- [ ] Inspect compiler flags and platform guards; build with default and explicit scalar configuration if supported.
- [ ] Fetch a permitted small model fixture from its original license-authorized source only with owner approval for download/bandwidth. Record SHA256, license, source URL, architecture, quant variant and size.
- [ ] Run minimal greedy generation; record actual output and measured performance. User model files must not be committed.
- [ ] Preserve original CLI behavior where possible; record known bugs.
- [ ] Review PRs #34–#38 and establish patch order, authorship and tests.
- [ ] Read existing fork diffs to determine overlap. Do not merge unreviewed broad rewrites.

Illustrative commands (verify Makefile targets and flags):

```bash
git clone https://github.com/RightNow-AI/picolm.git picolm-local
cd picolm-local
git remote rename origin upstream
git rev-parse HEAD
git switch -c revival/baseline
cd picolm
make native
# Inspect actual CLI usage before running:
./picolm --help
```

### B1: Correctness, safety and test foundation (owner: B-quality agent)

- [ ] Unit tests for quantized dequantization/dot-product math against a scalar reference using deterministic vectors; realistic and boundary values.
- [ ] Define tolerances for floating-point comparisons and document expected differences between kernels. Reject unexplained large deviations.
- [ ] GGUF parser checks: magic/version, offsets, alignment, supported types, lengths, tensor bounds, multiplication overflow, malformed/truncated inputs, unsupported architecture, file mapping failure.
- [ ] Tests for cache hit/miss and context boundaries, n_kv_heads fallback, generation stopping and exact token limit.
- [ ] Tokenizer/BOS/EOS and grammar constraints; UTF-8 boundaries and empty/invalid inputs.
- [ ] Deterministic golden inference traces (small fixtures where legally permitted), compare token logits or top-k/greedy results against reference implementation using identical model and tokenizer/config.
- [ ] Check thread lifecycle and allocation failures; resource cleanup on any error.
- [ ] Enable compiler warnings, ASan/UBSan on supported platforms, static analysis and optional fuzzing on repo-owned synthetic inputs.
- [ ] Test CPU-only macOS ARM64 and Linux x86_64 in CI; cross-compile other targets if toolchains available, clearly mark untested hardware.
- [ ] No network server in v0.1 unless validated. Treat third-party models as untrusted input.

Suggested patch order: create tests, #38 token limit, #35 metadata fallback, #37 cache behavior, integrate verified #34 AVX2 after scalar reference exists, then fix #36 docs/integration separately. Each patch must stand on its own and cite original author. Do not blindly trust PR descriptions.

### B2: Performance and profiling (owner: B-kernel agent)

- [ ] Profile scalar baseline; identify real hotspots: dequantization/GEMV, attention, memory bandwidth or page faults.
- [ ] Verify existing NEON/SSE/scalar code and build flags.
- [ ] Implement robust CPU capability dispatch or safe per-target builds. Never execute unsupported instructions.
- [ ] Audit #34 AVX2/FMA implementation against reference kernels; validate across quant types and shape tails.
- [ ] Add ARM NEON/FP16 optimizations only where validated and supported.
- [ ] RISC-V: distinguish basic scalar cross-compile from actual RVV hardware; no RVV claims without compatible hardware and measurements.
- [ ] Tune threads and affinity experimentally; report config and energy/latency tradeoff.
- [ ] Record memory bandwidth, actual storage IO and page fault data; consider readahead/prefetch and weight block layout after profiling.
- [ ] Test context length scaling and cache options.
- [ ] Preserve portability and correctness; avoid speculative SIMD that is not benchmarked.

### B3: Portable runtime & low-memory mode (owner: B-architecture agent)

Proposed architecture, first refactor only what is justified:

```text
CLI / library interface
       |
model loader + tokenizer + sampler
       |
execution scheduler + KV cache
       |
weight access abstraction + bounded workspace
       |
kernel dispatcher
  |       |       |       |
scalar   ARM     x86    RISC-V
                       [later MCU/FPGA]
       |
platform shims: allocation, file IO, clock, threads
```

Define small interfaces for weight source (desktop mapped file, SBC storage-backed reader, eventual MCU flash/SD/PSRAM), arena allocation, kernel ops, timing and error reporting. Add explicit configuration for RAM budget and context; fail clearly on unsupported models rather than silently truncating structures.

- [ ] Keep C11 core, avoid pulling in a framework solely for portability.
- [ ] Implement an explicitly bounded weight reader/cache only if benchmarks show a need; compare to normal mmap.
- [ ] Ensure any mmap hints are portable or conditional; report behavior when unavailable.
- [ ] Avoid hard-coded model dimensions/quantization assumptions.
- [ ] Document backend capabilities and fallback behavior in a machine-readable matrix.

### B4: SBC / microcontroller experiments (owner: B-hardware agent)

- [ ] Identify which boards Krish owns. Request approval before purchases.
- [ ] Establish physical Pi benchmark using Linux baseline and reference llama.cpp.
- [ ] On low-RAM board, reserve realistic OS overhead; measure RSS/PSS, MemAvailable, actual disk IO, major faults and elapsed prefill/generation.
- [ ] MCU spike: pick **one** board (prefer ESP32-S3/P4 with PSRAM if available) and **one small model** already compatible with the chosen runtime or conversion path.
- [ ] Create firmware-side platform shim (ESP-IDF/board SDK) with explicit flash/SD reads, memory arena, no virtual-memory assumptions, deterministic task timing and watchdog friendliness.
- [ ] Verify model fits storage and workspace; use checksums, block alignment, and controlled SD throughput tests.
- [ ] Measure time to first token, output tokens/s, peak internal RAM and PSRAM separately, CPU frequency and power when available.
- [ ] If 1B weights vastly exceed physical RAM and IO bandwidth makes a demo impractical, stop trying to shoehorn a giant model. Focus on a smaller model/task or a genuinely useful low-power feature.
- [ ] STM32/Pico/RP2350 ports are subsequent branches, not simultaneous first-release tasks.

### B5: FPGA / architecture experiment (owner: B-research agent; stretch)

Only start after B2 profiling of a stable engine. Suggested research-grade workflow:

1. Choose a dominant quantized GEMV/dot-product kernel and characterize data layout, quantization scales and precision.
2. Specify a bit-accurate software reference and test vector protocol.
3. Model data movement and arithmetic intensity. Estimate memory transfer cost across chosen MCU/SBC/FPGA interface and compare it to CPU work saved.
4. Implement a small synthesizable datapath (e.g. unpack, scale, multiply-accumulate with documented fixed-point error). Avoid full transformer design initially.
5. Validate simulation vs software goldens; record LUT/FF/DSP/BRAM, timing, throughput and quantization error.
6. Integrate a host driver only if actual hardware is available; measure host/device transfer cost and total latency.
7. Report end-to-end inference speed and energy when measurable, not just theoretical peak MAC/s. A negative result is valid research.
8. Write a reproducible experiment report with architecture diagram, methodology, constraints, comparison and limitations.

Do not claim acceleration just because a kernel synthesizes or theoretical throughput exceeds a CPU.

## 10. PicoLM benchmark methodology (mandatory before public claims)

### Comparisons

Run pinned revisions of original PicoLM, new engine, and llama.cpp (where supported), using the **same exact model file**, quantization, prompts, context, generated-token count, batch, threads, clock, storage, power state and comparable CPU-only paths. For other model architectures or quant formats, report as separate experiments rather than direct comparisons. Note model license and redistribution restrictions.

- Use cold-cache and warm-cache trials; document how cold was obtained or if not controllable. Never alter system-wide cache settings without approval.
- Use identical sampler config (temperature 0 for deterministic tests), verify outputs, model behavior and token limits.
- Separate model loading, prefill time, time to first token, decode tokens/s, wall-clock, and peak RAM.
- At least 5 repetitions when practical; report median, range and sample count.
- Record machine, RAM, CPU clock, OS, compiler, flags, threads, model SHA256, git SHA, prompt/token count, cache state, context and storage type.
- Linux memory: RSS/PSS and machine memory changes, page faults, swap, bytes actually read; macOS use appropriate process and OS-level counters; disclose accounting differences.
- MCU: static RAM, heap and peak, internal memory and PSRAM, storage IO; actual board architecture and CPU speed.
- Power: use external meter or validated platform readings if available, measure idle baseline and total Joules, and report energy per generated token. If no calibrated instrument, label as unavailable, not inferred from CPU usage alone.
- Never report extrapolated speed as measured. Avoid fabricated precision.

Example result files:

```text
benchmarks/
  README.md
  scripts/
  configs/
  raw/<date>/<board>/<commit>/*.json
  results.csv
  comparison.md
  plots/
```

Machine-readable row schema:

```csv
run_id,date_utc,engine,engine_sha,board,cpu,ram_mb,os,compiler,flags,model,model_sha,quant,context,threads,prompt_tokens,generated_tokens,cache_state,load_ms,prefill_ms,ttft_ms,decode_tok_s,peak_rss_mb,peak_pss_mb,major_faults,bytes_read,energy_j,notes
```

Use blank/null for unmeasured fields, not made-up zeros. Document scripts and raw results.

Proposed release gate: original correctness regression fixed, tests and at least two supported build targets pass, and either (a) evidence of reduced RAM/energy or improved performance on at least one constrained hardware configuration, or (b) demonstrably improved reliability/integration with reproducible metrics. Set numerical improvement target only after baseline; a suggested stretch target is 20% on a clearly defined metric at matched correctness. No generic claims of superiority to llama.cpp.

---

## 11. PicoClaw and community integration

PicoLM's original integration claim is an opportunity because users reported a broken setup, but confirm current PicoClaw behavior first.

1. Inspect current PicoClaw upstream docs and code; check [closed PR #499](https://github.com/sipeed/picoclaw/pull/499) and [issues](https://github.com/sipeed/picoclaw/issues?q=picolm).
2. Fix PicoLM README to avoid the unsupported provider claim.
3. Evaluate subprocess adapter versus optional OpenAI-compatible local server (see wmik/picolm-server). Choose simplest robust route accepted by actual current PicoClaw interface.
4. If HTTP server is included, default to loopback, document authentication/network exposure, validate requests and resource limits. No remote listening by default.
5. Create end-to-end smoke test running a small prompt without cloud credentials.
6. Ask PicoClaw maintainers how best to contribute an upstream adapter rather than forcing them to support our fork.
7. Publish clear quickstart and limitations only after demonstrated integration.

**Market wedge:** reliable offline inference on a small Linux board with documented integration and true memory/performance measurements. Do not imply larger models are practically useful on every ESP32.

### 11.1 Reaching the original community

Original repo is archived, so do not attempt to post new issues/comments/PRs on it.

| Audience | Channel |
|---|---|
| Original developers | [RightNow-AI](https://github.com/RightNow-AI), [listed Discord](https://discord.com/invite/sSJqgNnq6X) |
| Users who filed integration bugs | Existing contributors / PicoClaw issues (respectful, relevant outreach only) |
| Active fork maintainers | Public fork repos and their contribution channels |
| Stargazers | [Public list](https://github.com/RightNow-AI/picolm/stargazers); GitHub does not provide a broadcast notification |
| PicoClaw | [GitHub](https://github.com/sipeed/picoclaw), [official community docs](https://docs.picoclaw.io/docs/), [Discord](https://discord.gg/V4sAZ9XWpN) |
| Original launch | [r/openclaw announcement](https://www.reddit.com/r/openclaw/comments/1r8llo8) (observed low engagement, not a guaranteed audience) |
| Embedded/AI | r/LocalLLaMA, r/embedded, r/raspberry_pi, Hacker News, relevant RISC-V/ESP32 forums, Hackaday / Hackster |

Verify Discord links and channel rules before posting. No scraping or mass-messaging stargazers. Contact a few authors about their specific code contributions, and invite feedback with useful information in the appropriate threads. Do not impersonate upstream or claim their blessing.

Draft for RightNow (approval required):

> Hey, I'm considering a community-maintained continuation of PicoLM, with an initial focus on reproducibility, constrained-device benchmarks and the reported PicoClaw integration issues. I appreciate the original work. Are there any reasons the project was archived or existing continuation plans I should know about? I'd like to avoid duplicating effort, preserve attribution and welcome contributors.

Draft launch framing (fill evidence; approval required):

> Show HN: [Name], a tiny portable inference runtime for constrained hardware, based on PicoLM. We fixed [specific validated bugs], and on [board/model/commit] measured [verified metric] using [public method]. The results and limitations are reproducible in [benchmark link]. Looking for testers on [specific devices].

---

# Cross-project execution

## 12. Multi-agent orchestration plan

Use **two separate repos** under a private workspace initially. Central plan has no secrets, employer files, proprietary firmware or user model weights. Multiple agents can be separate tools/processes on Krish's machine; they must not write to the same branch or file concurrently.

### 12.1 Suggested team

| Role | Primary ownership | Output |
|---|---|---|
| Krish | Product/research owner | approvals, budget, hardware access, name, public communications |
| Lead / Codex | Integration and reviews | milestones, interfaces, branch merge approvals, test summaries |
| A-core | eul build + compatibility | upstream pin, patch inventory, macOS build proof |
| A-systems/UI | eul telemetry and UX | measured fixes, UI regression tests |
| B-core | PicoLM loader/runtime | baseline CLI, tests, API contracts |
| B-kernels | SIMD/performance | scalar goldens, dispatch, raw benchmarks |
| B-hardware/research | Board tests, FPGA spike | hardware logs, architecture evidence |
| QA/docs | independent validation | reproducibility, attribution, docs, release checklist |
| Community agent | read-only research/prep | demand brief, draft outreach, competitor watch; never posts without approval |

One agent may take multiple roles. Scale to available machines, accounts and time. Prioritize one active builder per conflict domain. Codex is main integration builder; choose other agents only as useful, not as mandatory spend.

### 12.2 Repo and branch discipline

Suggested workspace (create locally only unless approved):

```text
oss-revivals/
  master-plan/                 # this plan, approval records, cross-project tracker
  eul-local/                   # separate Git repo, upstream remote
  picolm-local/                # separate Git repo, upstream remote
  benchmarks-local/            # raw results if too large/local-only
```

At kickoff, capture upstream repo URLs and SHAs, make clean backup of current branch/worktree, and use local branches or separate worktrees. Example:

```text
revival/baseline
feature/A-001-xcode-build
fix/A-002-smc-layout
test/B-001-scalar-golden
fix/B-002-token-limit
perf/B-003-avx2
experiment/B-004-pi-low-ram
```

Never force-push, rewrite upstream history, strip notices, use an upstream repository's write access, merge unreviewed changes, or delete files without verifying they are generated/recoverable. Use git status/diff before and after edits. If upstream is archived, keep a read-only upstream URL and don't attempt to mutate it.

Each PR or local review request should include:
- Issue/task ID, concise summary and scope.
- Original upstream PR/commit credit if reused.
- Exact files changed and why.
- Reproduction, test commands + actual output, platform coverage.
- Known limitations, risks and rollback strategy.
- Performance before/after with raw evidence if claiming improvement.

Lead reviews correctness, license, security and reproducibility, not just style. Tests must pass or failures must be explained. No merging large agent-generated code without human-understandable review.

### 12.3 Daily agent status format

```text
Project / task ID:
Owner:
Branch + commit:
Goal:
Changes:
Tests run (commands, pass/fail, hardware):
Evidence paths:
Risks / blockers:
Next smallest action:
Approval needed:
```

For multi-day work maintain a task board with Pending / In Progress / Review / Done / Blocked. Update actual evidence daily. Do not mark Done from a plan or an agent's self-reported success alone.

### 12.4 Ready-to-use agent prompts

**Lead / Codex kickoff**

> Read this master plan and the relevant repo-level instructions. You are the integration lead for two independent OSS revivals. Begin in a local workspace only. Pin upstream SHAs and licenses, create separate task branches/worktrees, assign non-overlapping tasks, and maintain a status log. Obtain baseline build and test evidence before accepting any modernization. Review upstream PRs individually and preserve attribution. Do not publish, push, contact anyone, purchase hardware or alter external resources without owner approval. Deliver a concrete first-week backlog and evidence-based go/no-go recommendation for each project.

**A-core**

> In eul-local, inspect Xcode project/schemes and existing SwiftUI/telemetry architecture. Capture baseline revision and machine versions, attempt an untouched local build, then audit PRs #241, #273, #275, #276, #278, #280, #281 and #282. Propose a minimal tested compatibility sequence, not a rewrite. Preserve attribution. Deliver build logs, patch matrix, test plan and a reviewable branch. Do not rebrand or publish.

**A-systems/UI**

> Work only on assigned eul task branches. Validate Apple Silicon metrics, investigate overhead and stale timers, and prioritize stability. Produce a faithful minimal dashboard design with original branding placeholders, not a clone of proprietary software. Measure CPU/memory overhead against pinned Stats using matched settings. Document missing permissions and unsupported sensors; use explicit unavailable states. Deliver tests and raw measurements.

**B-core / QA**

> In picolm-local, inspect the seven-commit upstream and C modules. Build untouched on the available machine; record the exact CLI, dependencies, flags and errors. Design scalar/golden tests and malformed GGUF tests before optimizing. Review PRs #35–38 and apply smallest justified fixes with attribution. Define compatible model fixtures and licenses; request approval before large downloads. Keep archived upstream untouched. Deliver reproducible build and test instructions.

**B-kernel**

> Profile PicoLM on a known model and hardware configuration. Build deterministic scalar references, validate NEON/x86 implementations, then evaluate #34. Keep kernels modular, validate tails and unsupported CPU features, and report numerical tolerances. Benchmark against original and llama.cpp with the identical model and settings. Do not claim performance or RAM improvements without raw measured results.

**B-hardware / research**

> Establish a board capability and memory/storage matrix from verified specs and actual hardware inventory. Select one SBC and one MCU experiment; request any hardware purchase. Measure out-of-core inference with physical RAM/page faults/storage bandwidth accounting. Do not target 1B on ESP32 without feasibility evidence. If CPU profiling identifies a kernel suitable for FPGA offload, propose a discrete simulation-first experiment and end-to-end benchmark. Deliver reproducible logs and a technical report, not marketing.

**Community / research agent**

> Refresh repo owners, archive status, latest meaningful commits, releases, active forks, open maintainer messages and genuine user demand. Identify respectful public channels and draft targeted messages; do not post or message anyone. For launch, require a working build, tested improvement and explicit limitations. Distinguish stars/downloads from adoption and source claims from our own measured results.

---

## 13. Timeline and gates (proposed, adjustable)

Do not overcommit during research applications. The target is a solid first week, not a rushed final public release.

| Window | eul (~30%) | PicoLM (~70%) | Exit gate |
|---|---|---|---|
| Day 1 | A0 baseline, upstream PR matrix | B0 build + architecture map | Both pinned; logs; no public changes |
| Day 2 | Minimal Xcode/SMC compatibility patch | Golden/scalar test harness, malformed file cases | Code review scope agreed |
| Day 3 | Validate core sensors, sleep/wake and menu | Token/cache/metadata fixes, reproducible CLI | Reviewable tested fixes |
| Day 4 | Stats/eul comparison instrumentation and UI audit | Original vs reference CPU benchmark | Raw baseline data, no fake speedups |
| Day 5 | Stability/leak run, assess signed-build gap | Profile, evaluate AVX2/NEON improvements | Regression check |
| Days 6–7 | Candidate beta plan and user feedback draft | Correctness + one performance result or documented blocker | Owner go/no-go for both |
| Week 2 | Harden core, limited UI polish, internal beta | Optimize proven bottleneck, SBC hardware run | Supported-platform matrix, reliable core |
| Week 3 | User-approved beta distribution and test feedback | Out-of-core tests, PicoClaw integration prototype | Clear benchmark and compatibility evidence |
| Week 4 | If validated, release; support and triage routine | Internal v0.1 release candidate; documentation | Owner approval, quality gate |
| Weeks 5–8 | Maintenance only unless demand warrants features | MCU feasibility and research/FPGA spike | Actual hardware results, decide next milestone |

If a baseline is broken or unavailable, pause the dependent milestone; do not silently replace it with a marketing mockup. Update owner if a task depends on Apple's signing identity, a physical board, privileged telemetry or external integration.

### 13.1 First-week task board

| ID | Owner | Deliverable | Dependency | Acceptance |
|---|---|---|---|---|
| A-001 | A-core | Upstream pin and license inventory | none | SHA and notices recorded |
| A-002 | A-core | Build baseline and compatibility PR matrix | A-001 | logs and exact platform |
| A-003 | A-systems | Minimal sensor/SMC correctness fixes | A-002 | real M4 readings or explicit unsupported results |
| A-004 | QA | Idle/active, sleep/wake and leak test | A-003 | raw logs and regression report |
| A-005 | A-ui | UX and original branding options | A-002 | owner review only |
| A-006 | Community | Existing fork/contact/demand review | A-001 | drafts, no external actions |
| B-001 | B-core | Untouched build and architecture map | none | reproducible log |
| B-002 | B-quality | Scalar, malformed GGUF and golden tests | B-001 | automated test results |
| B-003 | B-core | Token/cache/parser bug patches | B-002 | test per PR, credit retained |
| B-004 | B-kernel | Baseline benchmark + profile | B-001, B-002 | raw data / methods |
| B-005 | B-kernel | One validated optimized kernel | B-004 | reference correctness + repeated metric |
| B-006 | B-hardware | Board inventory and test matrix | owner input | specifications + physical test plan |
| B-007 | Community | PicoClaw current integration and outreach check | B-001 | documented reproduction; draft only |
| X-001 | Lead | Weekly report + go/no-go | all available | decisions and blockers clear |

---

## 14. Success metrics and risk register

### Success metrics

**eul:** successful build/test on supported macOS/hardware; stability; measured resource use; honest sensor coverage; installation/migration success; recurring user feedback. Growth goals are directional and not guarantees: 10 credible beta testers before a broad launch, then 50/100/500 stars as possible milestones. Never optimize fake star counts over usefulness.

**PicoLM:** reproducible tests, matched-model benchmarks, low-RAM board operation, energy/performance evidence, verified integration, useful contributor feedback. Potential research deliverable: technical report on storage-backed quantized inference or FPGA kernel offload. Aim for real adoption in a specific hardware niche, not vague claim to replace llama.cpp.

| Risk | Severity | Mitigation |
|---|---|---|
| eul has no meaningful advantage over Stats | High | Early demand and matched overhead tests; stop or narrow scope |
| Existing maintainer/fork has already taken over | Medium | Recheck, coordinate, collaborate |
| macOS private telemetry changes | High | Isolate adapters, use supported APIs where possible, disclose unsupported data |
| Apple signing/notarization costs or access | Medium | Local testing first, owner approval |
| PicoLM 45 MB claim misleading | High | Full RAM/storage accounting, share raw metrics |
| Larger models too slow on MCU/SD | High | Analytical feasibility first; choose small models; report failures honestly |
| llama.cpp already outperforms our engine | High | Target measurable constrained niche, no generalized claims |
| Unsound C parser/network code | High | Fuzzing/sanitizers, input checks, local-only service default |
| Model license restricts redistribution | High | Document exact weights and license, no weight blobs in repo by default |
| Agent-written code pileup | High | Small reviewed patches, clear ownership, baselines and tests |
| Maintaining two projects burns time | High | 30/70 effort cap, launch eul only if manageable, pause when exams/research require |
| Public announcements before readiness | Medium | Owner approval and evidence gate |

### Stop/go decisions

**eul:** Continue if current users genuinely want a stable alternative and the build delivers a defensible improvement; collaborate with a selected maintainer instead if one emerges. If no signal beyond historic stars, keep it a small maintenance/learning project.

**PicoLM:** Continue if we can reproduce inference and define a measurable low-resource advantage or useful research question. If nothing differentiates it from llama.cpp, pivot to a narrower kernel benchmark, MCU port or FPGA co-design experiment; do not spend months chasing feature parity.

## 15. Release readiness checklist (both)

- [ ] Current upstream status, ownership, license and competing forks rechecked.
- [ ] Original attribution preserved, copied commits reviewed, dependencies/licenses recorded.
- [ ] Repo name and branding checked and approved; distinct identity, no endorsement claims.
- [ ] Build/release is reproducible from tagged source.
- [ ] Correctness tests pass; independent reviewer checked changes.
- [ ] Supported/tested platforms explicitly indicated; unsupported hardware listed.
- [ ] Benchmarks reproducible; comparators/limitations visible; no inflated marketing claims.
- [ ] Security/privacy model described; no secrets or work files in repo.
- [ ] Release artifacts signed/verified appropriately; docs and example working.
- [ ] Contribution guide, issue templates, code review policy and maintainer expectations.
- [ ] Roadmap and known issues, no untested promised capabilities.
- [ ] Public launch and outbound communication expressly authorized by Krish.

## 16. Reference trail and refresh checklist

Primary source links are embedded throughout. Before public copy, refresh and timestamp them. Useful starting points:

- Ice: [repo](https://github.com/jordanbaird/Ice), [discussion #847](https://github.com/jordanbaird/Ice/discussions/847), [Thaw launch](https://www.reddit.com/r/macapps/comments/1qwkq38/), [Thaw](https://github.com/thaw-app/Thaw).
- eul: [repo](https://github.com/gao-sun/eul), [README](https://github.com/gao-sun/eul/blob/master/README.md), [maintainer thread](https://github.com/gao-sun/eul/issues/243), [maintenance offer](https://github.com/gao-sun/eul/issues/283), [Homebrew metrics](https://formulae.brew.sh/cask/eul), [Stats](https://github.com/exelban/stats).
- PicoLM: [repo and README](https://github.com/RightNow-AI/picolm), [AVX2 PR #34](https://github.com/RightNow-AI/picolm/pull/34), [integration documentation PR #36](https://github.com/RightNow-AI/picolm/pull/36), [PicoClaw provider PR #499](https://github.com/sipeed/picoclaw/pull/499), [active experimental fork](https://github.com/whoreson/picolm), [llama.cpp](https://github.com/ggml-org/llama.cpp).
- Hardware reference projects: [RP2040](https://github.com/kiliczsh/pico-ai), [ESP32-S3](https://github.com/Marcus112-CS/esp32-ai-noc), [ESP32-P4](https://github.com/cyfrit/p-for-llm), [Pi 5 benchmark](https://github.com/NikoEller/raspberry-pi-local-llm-lab).
- Communities: [RightNow AI Discord listed on org](https://github.com/RightNow-AI), [PicoClaw documentation](https://docs.picoclaw.io/docs/), [OSS Graveyard](https://ossgraveyard.dev/), [Obsidian Community Archive](https://github.com/community-archive).

Research was based on publicly observed GitHub data, documentation, related community posts and the conversation. No builds, performance measurements, ownership changes, public forks or approvals were performed as part of preparing this plan. Proposed features, scores, priorities, names, benchmark gates and timing are recommendations for Krish to review, not verified facts.

**Immediate instruction for agents: start with A-001 and B-001, document the baseline honestly, and deliver the first-week report.**
