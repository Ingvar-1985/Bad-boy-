# Bad Boy — JCM800 TS-9 Preamp VST3

This is a CMake/JUCE starter project prepared from the supplied Celine schematic `JCM 800 BAD BOY. TS-9 + preamp`.

## What's included

- `PluginProcessor.h/.cpp` — JUCE audio processor, parameter state and plugin entry point.
- `PluginEditor.h/.cpp` — Marshall-inspired gold/black control panel.
- `BadBoyDSP.h/.cpp` — real-time DSP core.
- `CMakeLists.txt` — pins JUCE 9.0.6 and defines VST3 + Standalone targets.
- `.github/workflows/build-vst3.yml` — Windows GitHub Actions build and VST3 artifact upload.

## Controls

Input Trim, Boost on/off, Boost Drive/Tone/Level, Gain, Treble, Middle, Bass, Master.

The plugin is mono or stereo, has no power-amp section and no cabinet/IR stage. Put NadIR after it in your DAW.

## Build verification status

The ZIP structure and required source files have been checked, and the workflow/CMake setup was cross-checked against the official GitHub Actions and JUCE CMake documentation. A Windows compiler run has **not** been executed from this environment because this repository connection is read-only and no Windows Actions runner can be started from here. The first run in your repository is the definitive compiler check; if it fails, send me the failed Actions log and I will correct the exact error.

## Build on GitHub

1. Extract this ZIP.
2. In your repository, upload the **contents** of this folder (not the outer `BadBoy_VST3_Package` folder) to the repository root, preserving the `.github/workflows` folder. The six C++ files are directly in the repository root; there is no `Source` folder.
3. Commit/push to `main` (or `master`).
4. Open the repository's **Actions** tab and select **Build Bad Boy VST3**.
5. When the run completes, open it and download the `BadBoy-Windows-VST3` artifact.
6. Extract the artifact ZIP. Copy the `Bad Boy.vst3` folder into `C:\Program Files\Common Files\VST3` and rescan plugins in your DAW.

The workflow also supports the **Run workflow** button via `workflow_dispatch`.

## DSP fidelity note — read this

The supplied Celine file defines the circuit components and values, including two ideal op-amp blocks and 1N4148 diodes in the TS-style boost, four 12AX7 triode blocks (JJ/EHX), the coupling capacitors, tone-stack controls, 392 V / 405 V B+ sources, and a 1 MOhm Master pot. The IR is intentionally not included. The B+ rails are recorded as source-schematic data but are not solved as a live DC supply network in this DSP version.

This first plugin implementation is a **schematic-informed real-time approximation**, not a full Celine/SPICE-equivalent nonlinear circuit solver. The triode stages use a smooth asymmetric transfer model and the RC networks are represented by corresponding frequency-shaping sections. Therefore it should not be described as a bit-for-bit or component-perfect emulation of Celine. The exact Celine device equations and pin-level netlist are not exported into this project. A true circuit-solver port would require those equations and a verified mapping of every Celine component terminal/net.

## Oversampling

The audio path uses JUCE polyphase-IIR 2x oversampling (one oversampling stage). Plugin latency is reported to the host.

## JUCE licensing

JUCE is fetched from its upstream repository at stable tag `9.0.6` (released 19 November 2026). JUCE 9 is dual-licensed under AGPLv3 and a commercial JUCE licence. Review the licence before distributing the plugin; a closed-source commercial release generally needs the appropriate commercial licence.
