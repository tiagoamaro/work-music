# Acoustic samples

The 31 original WAV files in [vsco](vsco/) come from [VS Chamber Orchestra 2 Community Edition](https://versilian-studios.com/vsco-community/) by Versilian Studios. Sam Gossner and Simon Dalzell recorded the instruments. Elan Hickler of Soundemote cut the samples. See the [upstream credits](vsco/README.md) and [upright piano notes](vsco/Notes.txt).

The publisher released the recordings under [CC0 1.0 Universal](vsco/LICENSE). You can copy, modify, redistribute and use them commercially without attribution. These credits are here so you can find the original library.

[Download manifest](sources.tsv) lists the local path, SHA-256 and direct download URL for each unmodified file, including the license and upstream notes. All come from [revision 4403009](https://github.com/sgossner/VSCO-2-CE/tree/440300901dfe9275fd84e0b7763af1f8443ae62e). To verify the local copies from the project root, run

```sh
awk -F '\t' 'NR>1 {print $2 "  " $1}' samples/sources.tsv | shasum -a 256 -c -
```

| Sound | Files | MIDI roots |
| --- | ---: | --- |
| Upright No. 1, pianissimo | 7 | 36, 43, 48, 55, 60, 67, 72 |
| Harp | 9 | 45, 48, 52, 55, 59, 62, 65, 69, 72 |
| Marimba | 7 | 48, 55, 59, 65, 72, 79, 83 |
| Cello section, pizzicato | 8 | 43, 47, 50, 53, 57, 60, 64, 67 |

The piano and harp label middle C as C4. The marimba and cello use C3. [Bank preparation](../hour/samples.py) accounts for this and trims leading silence in a temporary 48 kHz stereo copy. The sampler plays the nearest recording at the requested pitch, with a short attack and a tapered release.
