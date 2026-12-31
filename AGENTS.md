# FemtoLM

FemtoLM is a private continuation of [RightNow-AI/picolm](https://github.com/RightNow-AI/picolm), a C11 local language model inference engine for constrained hardware.

- Read the PicoLM section (sections 7 to 11) and the cross-project sections (0 to 2 and 12 to 16) of `docs/MASTER-PLAN.md`. The refined plan belongs in `docs/PLAN.md`.
- Source is in `picolm/`. The upstream Makefile uses GNU make and GCC with `-std=c11`, for example `make native` or `make debug` inside that folder.
- Push only to `origin` (https://github.com/krxshp/femtolm). Default branch is `main`. The `upstream` remote is read-only.
- Keep this repository private. Krish has authorized commits, pushes, issues and pull requests in this private repository only. Do not make it public, post outside it, contact maintainers or contributors, change anything upstream, buy hardware, provision paid services, or publish releases without Krish's explicit approval. Do not push `v*` tags, which trigger the upstream release workflow.
- Preserve the MIT license and upstream attribution in `LICENSE` and `NOTICE`. Credit original PR authors in the commit and PR description when reusing their work. Never rewrite upstream history or force-push.
- Reproduce performance, memory and bug claims before stating them as facts. Do not commit model weights or secrets.
- Confirm hardware ownership, availability and specifications before using a physical device. The Raspberry Pi 5 exists in Krish's setup, but verify its current state before assuming anything.
