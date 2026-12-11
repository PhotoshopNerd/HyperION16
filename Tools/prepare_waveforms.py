#!/usr/bin/env python3
"""
HyperION16 - HyperAnalog Synthesizer — Raw Waveform Slicer & Normalizer
Converts raw hardware synth recordings or single-cycle WAV files (AKWF 600-sample,
Virus TI 2048-sample, Novation Peak 5x512, etc.) into normalized 2048-sample/frame
32-bit float WAV files ready to drop into HyperION16 - HyperAnalog Synthesizer.

Usage:
    python prepare_waveforms.py input_file_or_folder output_folder [--frames 5]
"""
import argparse
import os
import wave
import numpy as np


def read_wav_mono(path: str) -> tuple[np.ndarray, int]:
    with wave.open(path, "rb") as wf:
        channels = wf.getnchannels()
        sampwidth = wf.getsampwidth()
        sr = wf.getframerate()
        nframes = wf.getnframes()
        raw = wf.readframes(nframes)

    if sampwidth == 1:
        data = (np.frombuffer(raw, dtype=np.uint8).astype(np.float32) - 128.0) / 128.0
    elif sampwidth == 2:
        data = np.frombuffer(raw, dtype=np.int16).astype(np.float32) / 32768.0
    elif sampwidth == 3:
        raw_u8 = np.frombuffer(raw, dtype=np.uint8).reshape(-1, 3)
        ints = (raw_u8[:, 0].astype(np.int32)
                | (raw_u8[:, 1].astype(np.int32) << 8)
                | (raw_u8[:, 2].astype(np.int32) << 16))
        ints = np.where(ints >= 0x800000, ints - 0x1000000, ints)
        data = ints.astype(np.float32) / 8388608.0
    elif sampwidth == 4:
        data = np.frombuffer(raw, dtype=np.int32).astype(np.float32) / 2147483648.0
    else:
        raise ValueError(f"Unsupported sample width: {sampwidth}")

    if channels > 1:
        data = data.reshape(-1, channels).mean(axis=1)
    return data, sr


def resample_fft(cycle: np.ndarray, target_len: int = 2048) -> np.ndarray:
    spec = np.fft.rfft(cycle)
    out_spec = np.zeros(target_len // 2 + 1, dtype=np.complex128)
    copy_bins = min(len(spec), len(out_spec))
    out_spec[:copy_bins] = spec[:copy_bins]
    out_spec[0] = 0.0  # Strip DC offset
    resampled = np.fft.irfft(out_spec, n=target_len).astype(np.float32)

    rms = float(np.sqrt(np.mean(resampled ** 2)))
    if rms > 1e-6:
        scale = 0.48 / rms
        peak = float(np.max(np.abs(resampled)))
        if peak * scale > 0.96:
            scale = 0.96 / peak
        resampled *= scale
    return resampled


def extract_zero_crossing_cycles(samples: np.ndarray, max_frames: int = 5) -> list[np.ndarray]:
    # Detect rising zero crossings
    crossings = np.where((samples[:-1] <= 0.0) & (samples[1:] > 0.0))[0]
    if len(crossings) < 2:
        return [resample_fft(samples, 2048)]

    lengths = np.diff(crossings)
    median_len = int(np.median(lengths))
    valid_starts = [crossings[i] for i in range(len(lengths))
                    if 0.85 * median_len <= lengths[i] <= 1.15 * median_len]

    if not valid_starts:
        return [resample_fft(samples, 2048)]

    indices = np.linspace(0, len(valid_starts) - 1, num=min(max_frames, len(valid_starts)), dtype=int)
    frames = []
    for idx in indices:
        start = valid_starts[idx]
        # Find next rising crossing
        next_idx = np.searchsorted(crossings, start + 1)
        end = crossings[next_idx] if next_idx < len(crossings) else min(len(samples), start + median_len)
        frames.append(resample_fft(samples[start:end], 2048))
    return frames


def write_wav_16bit(path: str, data: np.ndarray, sr: int = 44100) -> None:
    clipped = np.clip(data, -1.0, 1.0)
    pcm = (clipped * 32767.0).astype(np.int16)
    with wave.open(path, "wb") as wf:
        wf.setnchannels(1)
        wf.setsampwidth(2)
        wf.setframerate(sr)
        wf.writeframes(pcm.tobytes())


def process_file(in_path: str, out_dir: str, max_frames: int) -> None:
    samples, sr = read_wav_mono(in_path)
    total = len(samples)

    # Check if input is already an exact multiple of 2048, 600 (AKWF), or 512 (Peak)
    frames = None
    for stride in (2048, 1024, 600, 512):
        if total >= stride and total % stride == 0 and (total // stride) <= 64:
            n = total // stride
            frames = [resample_fft(samples[i * stride:(i + 1) * stride], 2048) for i in range(n)]
            break

    if frames is None:
        frames = extract_zero_crossing_cycles(samples, max_frames=max_frames)

    os.makedirs(out_dir, exist_ok=True)
    base = os.path.splitext(os.path.basename(in_path))[0]
    out_path = os.path.join(out_dir, f"{base}_2048.wav")
    write_wav_16bit(out_path, np.concatenate(frames), sr)
    print(f"Exported {out_path} ({len(frames)} frame(s) x 2048 samples)")


def main() -> None:
    parser = argparse.ArgumentParser(description="Prepare raw synth WAVs for HyperION16 - HyperAnalog Synthesizer")
    parser.add_argument("input", help="Input .wav file or directory")
    parser.add_argument("output", help="Output directory")
    parser.add_argument("--frames", type=int, default=5, help="Max frames to extract from long captures")
    args = parser.parse_args()

    if os.path.isfile(args.input):
        process_file(args.input, args.output, args.frames)
    elif os.path.isdir(args.input):
        for name in sorted(os.listdir(args.input)):
            if name.lower().endswith(".wav"):
                process_file(os.path.join(args.input, name), args.output, args.frames)


if __name__ == "__main__":
    main()
