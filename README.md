# <img src="assets/logo.png" alt="" width="64" align="center"> Work Music

![A pixel-art capybara in teal headphones types by a rainy window overlooking Botafogo Bay and Sugarloaf Mountain in Rio de Janeiro.](assets/banner.png)

Generate instrumental music locally with C++ and FFmpeg. Start with **Afterglow**, a one-minute synthwave track at 119 BPM, or render a continuous focus mix. **Soft Hours** runs for 30 minutes. **Coastal Hours** runs for an hour and blends acoustic instruments with the synthesizers.

The repository contains the scores, synthesizers and rendering scripts. Both mixes render offline. The acoustic samples are included in the repository. No API keys or third-party Python packages are required.

## Play the Strudel scores

Open [Strudel](https://strudel.cc/), replace the editor contents with one complete score and press **Play**. Start with the transport stopped so the first bar lines up with the clock. Both pieces loop. Stop after one pass for the durations below.

- [Soft Hours](strudel/soft-hours.js) reimagines the 30-minute pilot as a lo-fi study mix. Soft triangle keys, a syncopated bass drum and a late brushed backbeat give way to two drumless chapters. The opening melody returns over the last progression.
- [Bay Signal](strudel/bay-signal.js) is a new four-minute synthwave track. A pulsing octave bass and a moving low-pass filter build toward the full arrangement at 02:33.6.

Each cycle is four beats. Soft Hours runs at 20 cycles per minute, with a 12-bar introduction, eight 72-bar chapters and a 12-bar outro. Bay Signal runs at 25 cycles per minute for 100 bars.

| Soft Hours start | Section |
| --- | --- |
| 00:00 | Introduction |
| 00:36 | Glass Meridian |
| 04:12 | Terrace Lights |
| 07:48 | Perihelion |
| 11:24 | Negative Space |
| 15:00 | Tidal Maps |
| 18:36 | Paper Windows |
| 22:12 | High Cirrus |
| 25:48 | Rain on Vega |
| 29:24 | Outro |

Both scores use original patterns and Strudel’s oscillator and noise voices. No recordings, sample packs or example tracks are included in these scores. [Strudel](https://strudel.cc/technical-manual/project-start/) runs separately under AGPL-3.0. The licenses below cover this repository’s contributions. The offline renderers still produce the original arrangements.

## Quick start

Use a Bash shell with `clang++` supporting C++17, Python 3.9 or later, and FFmpeg with `ffprobe` and the `libmp3lame` encoder. On macOS, install the Xcode Command Line Tools if needed and use Homebrew for Python and FFmpeg.

```sh
brew install python ffmpeg
```

Clone the project and render the one-minute test track.

```sh
gh repo clone tiagoamaro/work-music
cd work-music
./render.sh
```

Play `Afterglow.mp3` or `Afterglow.wav` from the project directory. On macOS, run `open Afterglow.mp3`.

## Render the one-hour mix

Allow about 4 GB of free disk space. From the project root, run

```sh
python3 pilot/source/render.py --hour
```

Play `hour/Coastal Hours.mp3` for the continuous 320 kbps mix with 16 chapters. The same folder contains a 48 kHz, 24-bit stereo WAV master, individual MP3s in `tracks/` and an `Individual tracks.m3u8` playlist. The standalone tracks total 61:30 because they include both sides of each six-second crossfade. Rendering again replaces only this mix’s outputs. Rendered files stay local and are ignored by Git.

### Coastal Hours

Sixteen new scores follow the instrumental arc of Soft Hours. Listen for the harp figure from First Ferry returning on piano in Last Ferry. The pulse builds through house and melodic techno, then slows into lo-fi beats. The drums drop out at 45 minutes.

| Start | Track | Style | BPM |
| --- | --- | --- | ---: |
| 00:00 | First Ferry | Synthwave | 101 |
| 03:45 | Marine Blue | Synthwave | 109 |
| 07:30 | Sunlit Steps | Deep house | 116 |
| 11:15 | Avenida | Deep house | 119 |
| 15:00 | Slipstream | Melodic techno | 122 |
| 18:45 | Orbital Garden | Melodic techno | 120 |
| 22:30 | Light Rail | Minimal electronic | 114 |
| 26:15 | Courtyard | Minimal electronic | 106 |
| 30:00 | Salt Lines | Downtempo electronica | 98 |
| 33:45 | Breakwater | Downtempo electronica | 90 |
| 37:30 | Side Street | Lo-fi instrumental | 84 |
| 41:15 | Reading Room | Lo-fi instrumental | 78 |
| 45:00 | Cloudbank | Ambient electronic | 74 |
| 48:45 | Far Anchorage | Ambient electronic | 72 |
| 52:30 | Window Light | Atmospheric synth and rain | 69 |
| 56:15 | Last Ferry | Atmospheric synth and rain | 66 |

## Render the original 30-minute mix

Allow about 2 GB of free disk space for temporary audio and finished files. Run this command from the project directory.

```sh
python3 pilot/source/render.py
```

The script compiles the synthesizer, renders two pieces at a time, adjusts their loudness and joins them with six-second crossfades. It checks the final duration, chapter count and peak levels. Running either renderer again replaces its previous outputs.

| Output | Contents |
| --- | --- |
| `pilot/Soft Hours.mp3` | Continuous mix with eight chapter markers, 320 kbps |
| `pilot/Soft Hours.wav` | Continuous stereo master, 48 kHz, 24-bit PCM |
| `pilot/tracks/` | Eight individual MP3 files with their own fades |
| `pilot/Individual tracks.m3u8` | Playlist for the separate tracks, 30:42 without overlaps |

## Soft Hours

| Start | Track | Style | BPM |
| --- | --- | --- | ---: |
| 00:00 | Glass Meridian | Synthwave | 104 |
| 03:45 | Terrace Lights | Deep house | 119 |
| 07:30 | Perihelion | Melodic techno | 123 |
| 11:15 | Negative Space | Minimal electronic | 109 |
| 15:00 | Tidal Maps | Downtempo electronica | 92 |
| 18:45 | Paper Windows | Lo-fi instrumental | 78 |
| 22:30 | High Cirrus | Ambient electronic | 72 |
| 26:15 | Rain on Vega | Atmospheric synth and rain | 68 |

The last two tempos set the timing of the chords and melodies. Both pieces are drumless.

## Research and design rationale

The Claude artifact [Focus sound evidence](https://claude.ai/artifact/WdWRJhGxfUXaxzFySAuqQp) inspired Work Music. Its author reviewed 40 studies on sound and attention, reading 10 in full and using abstracts for the other 30. Three choices grew out of that review.

- **No lyrics.** [Souza and Leal Barbosa (2023)](https://pmc.ncbi.nlm.nih.gov/articles/PMC10162369/) reported lower verbal and visual memory scores with lyrics. We kept every track instrumental with reading and writing in mind.
- **A steady beat at 119 BPM.** Afterglow and Terrace Lights use the average tempo of the “work flow” tracks in [Orpella et al. (2025)](https://pmc.ncbi.nlm.nih.gov/articles/PMC11819607/). Listeners in that group responded faster over a six-minute test. Accuracy stayed the same. The study had no silence comparison and didn't isolate tempo as the cause.
- **Softer high frequencies.** The review described those tracks as having most of their energy below about 6 kHz. We used that observation as a starting point for experimenting with brightness. Listen for the softer treble on Paper Windows compared with Glass Meridian.

The review found no studies testing synthwave or house specifically for focus. These tracks are experiments, and productivity gains are uncertain. To see what works for you, try the same task with a track and in silence. Compare both how much you finished and how focused you felt.

## Change the sound

- [afterglow.cpp](afterglow.cpp) contains the standalone prototype. [render.sh](render.sh) compiles it and encodes both formats.
- [instruments.hpp](pilot/source/instruments.hpp) builds the pilot's oscillators, filters, keys, pads, bass and drums. Try changing the envelope of the `Glass` voice in `note()` to shorten the ringing tail.
- [pilot.cpp](pilot/source/pilot.cpp) defines the chord progressions, phrases, rhythm patterns, ambience and stereo effects. The chord numbers in `pilotCharts` are scale degrees relative to each track's major tonic.
- [render.py](pilot/source/render.py) defines the titles and tempos in `SCORE`. To try a slower opening, change Glass Meridian from 104 to 100 BPM and render again. Keep the order aligned with the C++ `Style` enum and `pilotCharts` array.
- For Coastal Hours, edit the [tempos and titles](hour/score.py), [chords and motifs](hour/score.hpp) or [sampled phrases](hour/phrases.hpp). Each pair of chapters shares one style from the pilot.

## Sound sources and licensing

The arrangements and synthesis code were created with Codex. Oscillators and filters make the synthesized voices. Pitch sweeps, noise and envelopes make the percussion. Seeded noise and short synthesized transients create the rain, thunder and vinyl texture.

Afterglow and Soft Hours use only synthesis. Coastal Hours also uses 31 [CC0 recordings from Versilian Studios](samples/README.md) of upright piano, harp, marimba and pizzicato cello. See the [download links and checksums](samples/sources.tsv). The compiler, Python and FFmpeg are separate tools and are not bundled here.

## License

- **Source code:** [MIT License](LICENSE)
- **Original compositions and rendered music:** [CC0 1.0 Universal](LICENSE-MUSIC)
- **Pixel art:** The [banner](assets/banner.png) and [logo](assets/logo.png) are both covered by [CC0 1.0 Universal](assets/LICENSE). See the [artwork notes and generation prompts](assets/README.md).

To the extent permitted by law, the project dedicates its original music, banner and logo to the public domain.

You can use, modify, remix, share and sell the music and artwork without paying royalties or giving credit.
