#!/usr/bin/env python3
"""Render with python3 render.py. Requires clang++, FFmpeg and ffprobe."""
import concurrent.futures as cf
import json
from pathlib import Path
import re
import subprocess as sp
import tempfile
import argparse

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
HOURLONG = False
ALBUM = "Soft Hours"
SCORE = [
    ("Glass Meridian", "Synthwave", 104),
    ("Terrace Lights", "Deep house", 119),
    ("Perihelion", "Melodic techno", 123),
    ("Negative Space", "Minimal electronic", 109),
    ("Tidal Maps", "Downtempo electronica", 92),
    ("Paper Windows", "Lo-fi instrumental", 78),
    ("High Cirrus", "Ambient electronic", 72),
    ("Rain on Vega", "Atmospheric synth and rain", 68),
]
CHAPTER = 225
FADE = 6

RATE = 48000
FF = ["ffmpeg", "-nostdin", "-hide_banner", "-loglevel", "error", "-y"]
MP3 = ["-c:a", "libmp3lame", "-b:a", "320k"]
LIMIT = "alimiter=limit=0.77:attack=5:release=90:level=0:latency=1"


def run(*args, **options):
    sp.run([*FF, *args], check=True, **options)


def measure(audio):
    result = sp.run(["ffmpeg", "-nostdin", "-hide_banner", "-i", audio, "-af",
                     "ebur128=peak=true:framelog=verbose", "-f", "null", "-"],
                    capture_output=True, text=True, check=True).stderr
    loudness = float(re.findall(r'I:\s+(-?[\d.]+) LUFS', result)[-1])
    peak = float(re.findall(r'Peak:\s+(-?[\d.]+) dBFS', result)[-1])
    return loudness, peak


def fades(length):
    return f"afade=t=in:d=4:curve=hsin,afade=t=out:st={length-6}:d=6:curve=hsin"


def render(i):
    title, genre, bpm = SCORE[i]
    length = CHAPTER + (FADE//2 if i in (0,len(SCORE)-1) else FADE)
    raw = tmp/f"raw{i}.wav"
    path = tmp/f"{i}.wav"
    print(f"Rendering {title}", flush=True)
    command = [tmp/"synth", str(i), str(bpm), str(length)]
    if HOURLONG:
        command.append(tmp/"bank")
    with sp.Popen(command, stdout=sp.PIPE) as proc:
        run("-f", "f32le", "-ar", str(RATE), "-ac", "2", "-i", "pipe:0",
            "-c:a", "pcm_f32le", raw, stdin=proc.stdout)
        if proc.wait():
            raise RuntimeError(f"Synth failed on {title}")
    before, peak = measure(raw)
    target = -18 if i<len(SCORE)*3//4 else -19
    gain = min(target-before, -0.7-peak)
    run("-i", raw, "-af", f"volume={gain:.2f}dB,{LIMIT}", "-c:a", "pcm_s24le", path)
    raw.unlink()
    single = tmp/f"{i+1:02} - {title}.mp3"
    run("-i", path, "-af", fades(length), *MP3, "-metadata", f"title={title}",
        "-metadata", f"album={ALBUM}", "-metadata", f"track={i+1}/{len(SCORE)}",
        "-metadata", f"genre={genre}", "-metadata", f"TBPM={bpm}", single)
    loud, pk = measure(single)
    print(f"{title} {length}s, {loud} LUFS, {pk} dBTP", flush=True)
    if pk > -0.7 or abs(loud-target)>2.5:
        raise RuntimeError(f"Review levels of {title}")
    return path, single


def assemble(sources):
    inputs = []
    graph = []
    prev = "[0:a]"
    meta = [";FFMETADATA1", f"title={ALBUM} - {TOTAL//60} Minute Mix", f"album={ALBUM}"]
    for i,(title,genre,bpm) in enumerate(SCORE):
        inputs.extend(["-i", sources[i]])
        if i:
            graph.append(f"{prev}[{i}:a]acrossfade=d={FADE}:c1=qsin:c2=qsin[m{i}]")
            prev = f"[m{i}]"
        meta.extend(["[CHAPTER]", "TIMEBASE=1/1000", f"START={1000*i*CHAPTER}",
                     f"END={1000*(i+1)*CHAPTER}", f"title={title} - {genre}"])
    meta_path = tmp/"chapters.txt"
    meta_path.write_text("\n".join(meta)+"\n")
    graph.append(f"{prev}{fades(TOTAL)},{LIMIT}[master]")
    master = tmp/f"{ALBUM}.wav"
    run(*inputs, "-filter_complex", ";".join(graph), "-map", "[master]",
        "-c:a", "pcm_s24le", "-metadata", f"title={ALBUM}", master)
    mix = tmp/f"{ALBUM}.mp3"
    run("-i", master, "-i", meta_path, "-map", "0:a", "-map_metadata", "1",
        "-map_chapters", "1", *MP3, mix)
    info = json.loads(sp.check_output(["ffprobe","-v","error","-show_chapters",
                                      "-show_format","-of","json",mix]))
    if len(info["chapters"]) != len(SCORE) or abs(float(info["format"]["duration"])-TOTAL)>.05:
        raise RuntimeError("Unexpected mix length or chapter count")
    for path in (master,mix):
        loud, pk = measure(path)
        print(f"{path.name} {loud} LUFS, {pk} dBTP",flush=True)
        if pk > -.7:
            raise RuntimeError("Review master headroom")
        path.replace(ROOT/path.name)


if __name__=="__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--hour", action="store_true", help="render the sampled hour mix")
    HOURLONG = parser.parse_args().hour
    if HOURLONG:
        import sys
        ROOT = HERE.parents[1] / "hour"
        sys.path.insert(0, str(ROOT))
        from score import SCORE
        from samples import build_bank
        ALBUM = "Coastal Hours"
    TOTAL = CHAPTER * len(SCORE)
    TRACKS = ROOT / "tracks"
    TRACKS.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=ROOT) as directory:
        tmp = Path(directory)
        sp.run(["clang++","-O3","-std=c++17","-Wall","-Wextra",HERE/"pilot.cpp",
                "-o",tmp/"synth"], check=True)
        if HOURLONG:
            build_bank(tmp/"bank")
        with cf.ThreadPoolExecutor(max_workers=2) as pool:
            results = list(pool.map(render, range(len(SCORE))))
        print("Crossfading and encoding",flush=True)
        assemble([p for p,_ in results])
        playlist=["#EXTM3U"]
        for i,(_,single) in enumerate(results):
            title,genre,bpm=SCORE[i]
            single.replace(TRACKS/single.name)
            playlist.extend([f"#EXTINF:-1,{title} — {genre} ({bpm} BPM)",f"tracks/{single.name}"])
        (ROOT/"Individual tracks.m3u8").write_text("\n".join(playlist)+"\n")
