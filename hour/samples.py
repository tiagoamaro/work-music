"""Build a temporary bank of stereo floats for the C++ sampler."""
import array
from pathlib import Path
import struct
import subprocess

SOURCES = Path(__file__).resolve().parents[1] / "samples" / "vsco"
# The cello and marimba filenames use C3 for middle C.
BANK = [
    ("UR1_{}_pp_RR1.wav", 12, "C2 G2 C3 G3 C4 G4 C5"),
    ("KSHarp_{}_mf.wav", 12, "A2 C3 E3 G3 B3 D4 F4 A4 C5"),
    ("Marimba_hit_Outrigger_{}_loud_01.wav", 24, "C2 G2 B2 F3 C4 G4 B4"),
    ("pizzT_{}_v1_RR1.wav", 24, "G1 B1 D2 F2 A2 C3 E3 G3"),
]


def build_bank(path):
    with path.open("wb") as out:
        for instrument, (pattern, base, keys) in enumerate(BANK):
            for key in keys.split():
                midi = base + 12 * int(key[1]) + "C D EF G A B".index(key[0])
                src = SOURCES / pattern.format(key)
                data = array.array("f", subprocess.check_output([
                    "ffmpeg", "-v", "error", "-i", src, "-ar", "48000",
                    "-ac", "2", "-f", "f32le", "-"
                ]))
                peak = max(map(abs, data))
                # Keep 6 ms before the attack so quiet plucks stay on the beat.
                onset = next(i for i, x in enumerate(data) if abs(x) > peak * .04)
                start = max(0, onset // 2 - 288)
                out.write(struct.pack("<iiif", instrument, midi, len(data)//2-start, peak))
                data[2*start:].tofile(out)
