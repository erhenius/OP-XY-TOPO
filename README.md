# TOPO

> **SDK 2 on main** · [Open-XY SDK 2 · 387f6132](https://github.com/etcetc000/open-xy/commit/387f61321ff725949a370529003f1bffd57339d8) · [SDK 1.46 source](https://github.com/erhenius/OP-XY-TOPO/tree/4f064cb9607715261316b6df3659eb5c96c4a57d)
>
> Host tests cover the wavetable engine and use a test provider for the display surface. The real sample selector and cycle surface provider still need integration. Check sample changes, all four cycle widths and the warp display on the device.
>
> The sample host test and preview passed. The saved-control comparison passed. Hardware validation is pending. Use the linked SDK 1.46 revision for older packages and instructions.

### Check the SDK 2 source

Use the pinned Open-XY checkout in a sibling folder named `open-xy`. From this repository's root, run the following host checks.

```sh
python3.12 ../open-xy/sdk.py test --no-cpu --machine userwt
```

---

A wavetable synth for the Teenage Engineering OP-XY. Load a WAV from your user samples, hold a note and turn **Position** to move through its waveforms. Each ridge on the instrument page is one cycle. The white ridge follows your scan, and **Shape** changes the way the oscillator reads it.

![TOPO scanning forward and back through the 32 cycles of Vowel-256](docs/Topo-scan.gif)

*Vowel-256, with Warp and Drift at zero. The animation illustrates the position sweep. The audio example plays the same bank at C4 through TOPO’s oscillator.* [Listen to the dry sweep (WAV)](docs/Topo-scan.wav) · [View the full M1 layout](docs/M1-preview.png)

**Earlier SDK 1.42 collection.** The Open-XY 0.0.8 collection for OP-XY OS 1.2.1 includes TOPO as `userwt`. A fresh build reproduced the baseline firmware digest. For a standalone build, use this repository’s documented SDK requirements. [Collection build and verification](https://github.com/erhenius/OP-XY-Mic-Trigger/blob/c6eddfa88a5ca1095d13f3c20a773ff55aa68e36/docs/BUILDING.md#sdk-142-collection-build)

## Legacy SDK 1.46 source

**[Download the SDK 1.46 source ZIP](https://github.com/erhenius/OP-XY-TOPO/raw/4f064cb9607715261316b6df3659eb5c96c4a57d/release/TOPO-0.2.0-SDK1.46.zip)** · [Open-XY v0.0.8.5](https://github.com/etcetc000/open-xy/tree/v0.0.8.5) · OP-XY OS 1.2.1

The host checks passed. The Linux Blackfin development build matched a fresh rebuild. Hardware testing is pending. This package contains source code. Supply your own stock OS for the build.

The sample engine, offline rendering and selector tests passed for all four table widths. Generate the candidate from this branch with `python3 tools/package_manager.py` before running the archive check.

## Earlier SDK 1.17 release

TOPO 0.2.0 targets **OP-XY OS 1.2.1** and **Open-XY SDK API 1.17**. The release has been checked with TE Builder 0.5.8 build 30.

1. In TE Builder, choose **File → Import Machine or Extension ZIP…** and open `TOPO-0.2.0.zip`. [Download the install ZIP](https://github.com/erhenius/OP-XY-TOPO/raw/4f064cb9607715261316b6df3659eb5c96c4a57d/release/TOPO-0.2.0.zip)
2. In **Available**, select **TOPO 0.2.0**, queue the change, and build and stage for the intended XY. If you already use **User Wavetable**, select the new version on its existing row. Both names use machine ID `userwt`.
3. On an instrument track, select **userwt** in the XY’s stock machine picker and load the default preset. The picker displays the internal ID. Hold a note and sweep K2. **Glass** moves from a sine toward a third harmonic. The **Reed** preset brings in a second harmonic instead.

## Controls

| M1 encoder | What you hear |
| --- | --- |
| **K1 · Cycle** | Sets samples per waveform to 256, 512, 1024 or 2048. Match this to your file. Glass and Reed use 2048. |
| **K2 · Position** | Crossfades continuously between adjacent waveforms. Fully left plays the first cycle, fully right the last. |
| **K3 · Shape** | Phase warp in Clean, alternate-cycle separation in Splice, sync ratio in Sync, and both amounts together in Both. Fully left is neutral. |
| **K4 · Drift** | Adds slow pitch drift. Fully left holds pitch steady. |

## Choose the oscillator mode

Press **K3** on the instrument page to switch K1 between **Cycle** and **Mode**. With **Mode** showing, turn **K1** to select Clean, Splice, Sync or Both. Press K3 again to return K1 to Cycle. The sample engine’s standard alternate page also opens with the other encoder clicks. K2, K3 and K4 keep their assignments. Mode uses the fifth saved engine parameter. Zero recalls Clean in the supplied presets and earlier TOPO presets with zero in that slot.

- **Clean** runs the original oscillator and phase warp. Use it for the lightest voice path.
- **Splice** alternates between two places in the table on successive oscillator cycles. K3 controls the distance. It can introduce a subharmonic. A one-cycle table has nowhere else to splice.
- **Sync** sweeps the read speed from 1× to about 7.5× while resetting every base period.
- **Both** applies Splice and Sync together. It is the heaviest mode. Bright tables and high notes can alias.

Hear the same phrase played twice in each mode, in order: Clean (0:00), Splice (0:03), Sync (0:06) and Both (0:09). [Listen to the four-mode audition (WAV)](docs/TOPO-modes.wav)

The landscape shows the source table. In Clean it follows Warp as before. In the other modes it shows the unwarped source, with the mode name near the lower right. Browser audition still previews the first cycle. Confirm a table and play notes to hear the modes.

## Load your own tables

Copy a WAV into the XY’s **user samples** folder. A `wavetables` subfolder is fine. Set K1, open the track’s sample browser and highlight the file. With sample preview enabled, a compatible file auditions its first cycle at C4 for half a second. Confirm to load the entire bank. Keep the file in place when saving and reopening a project.

For a first custom bank, copy [Vowel-256.wav](examples/Vowel-256.wav) to user samples and set **K1 to 256**. Its 32 cycles sweep two formants in opposite directions. New tables can be added after installation.

| WAV detail | Supported use |
| --- | --- |
| Tested format | 44.1 kHz, signed 16-bit PCM. Mono or stereo. Stereo uses the left channel. |
| Layout | Concatenate complete single cycles of equal width, without silence or padding between them. |
| Length | The active sample region must divide evenly by the K1 width. A single-cycle WAV works and sounds the same across K2. |
| Display | One ridge per cycle up to 32. For larger banks, the screen shows 32 representative cycles including both ends. Audio scans the whole bank. |

If the screen says **Check cycle length**, check the trim and K1. A wrong width can still divide evenly and change the tone. For bright tables at high pitches, try less Shape or a bank with fewer upper harmonics.

## Build and contribute

The root manifest, machine source and all three SDK integration patches are included. The source guide covers a standalone firmware build, host tests and regenerating the release ZIP. [Build from source](docs/BUILDING.md) · [Contributing](CONTRIBUTING.md) · [Release notes](CHANGELOG.md)

TOPO’s original code and documentation use **GPL-3.0-only**. Glass and Reed retain their CC0 dedication. The Open-XY MIT notice accompanies upstream material in the integration patches. [License](LICENSE) · [Component notices](LICENSES/README.md)
