"""Rebuild the G long version from the chosen F master and the original local MP3.

Run with Python 3.9+, numpy, scipy, soundfile, FFmpeg and Rubber Band 3.
Pass a fresh output path to keep older auditions intact. With no arguments this
writes the WAV and M4A beside the other auditions if both names are available.
"""

from pathlib import Path
import argparse, subprocess, tempfile
from functools import lru_cache
import numpy as np
import soundfile as sf
from scipy import signal, ndimage

base = Path(__file__).resolve().parents[1]

L = 60 / 215
g = 92 / 60 + 16.263020833333332
S = lambda sec: round(sec * s)
B = lambda b: S(L * b)
T = lambda b: g + b * L
I = lambda b: S(T(b))
J = lambda b: S(92 / 60 + b * L)
H = lambda b: S(14.4900 + b * L)


def db(a):
    return 10 * np.log10(max(1e-14, np.mean(a * a, dtype=float)))


def wide(name):
    return tones[name]


def ft(a, n):
    return F[I(a) : I(a) + B(n)]


def ot(a, n):
    return O[J(a) : J(a) + B(n)]


def rt(a, n):
    return F[H(a) : H(a) + B(n)]


def cut(x, b, n):
    return x[B(b) : B(b) + B(n)]


def empty(b):
    return np.zeros((B(b), 2), dtype="float32")


def grow(x, rate=2):
    return signal.resample_poly(x, rate, 1, axis=0, window=("kaiser", 9.0)).astype("float32")


def filt(x, hz, typ="low", k=3):
    sos = signal.butter(k, hz, btype=typ, fs=s, output="sos")
    return signal.sosfiltfilt(sos, x, axis=0).astype("float32")


def hi(x, hz, k=3):
    return filt(x, hz, "high", k)


def norm(x, d):
    return x * 10 ** ((d - db(x)) / 20)


def env(x, points):
    p, v = zip(*points)
    return np.interp(np.arange(len(x)), [B(b) for b in p], v).astype("float32")[:, None]


def vol(x, points):
    return x * env(x, points)


def ease(n):
    return (0.5 - 0.5 * np.cos(np.linspace(0, np.pi, n, dtype="float32")))[:, None]


def smooth(x, attack=0.001, release=0.004):
    y = x.copy()
    i = min(len(y) // 2, S(attack))
    j = min(len(y) // 2, S(release))
    if i:
        y[:i] *= ease(i)
    if j:
        y[-j:] *= ease(j)[::-1]
    return y


def add(bus, b, x, gain=1, attack=0.001, release=0.004, pan=0):
    j = B(b)
    if j >= len(bus):
        return
    v = smooth(x[: len(bus) - j], attack, release)
    if pan:
        v *= np.sqrt([1 - pan, 1 + pan])
    bus[j : j + len(v)] += v * gain


def echo(x, d=0.75, dry=1, wet=0.3, fall=0.48, count=5, flip=True):
    y = x * dry
    fx = filt(hi(x, 350), 7300)
    for i in range(1, count + 1):
        if B(i * d) >= len(y):
            break
        y[B(i * d) :] += (fx[: -B(i * d), ::-1] if flip and i % 2 else fx[: -B(i * d)]) * (
            wet * fall ** (i - 1)
        )
    return y


def space(x, seconds=3.0, pre=0.025, low=230, top=8200):
    # Diffuse a send with a dense set of short delays. Only the source signal can excite it.
    n = S(seconds)
    rng = np.random.default_rng(134)
    impulse = rng.normal(size=(n, 2)).astype("float32")
    impulse *= np.exp(np.linspace(0, -6.91, n, dtype="float32"))[:, None]
    impulse[: S(0.03)] *= ease(S(0.03))
    impulse /= np.sqrt(np.sum(impulse**2, axis=0))
    f = filt(hi(x, low), top)
    m = f.mean(axis=1, keepdims=True)
    ret = signal.oaconvolve(0.55 * f + 0.45 * m, impulse, mode="full", axes=0)
    return np.pad(ret, ((S(pre), 0), (0, 0)))[: len(x)]


def gate(x, period, points, depth=1):
    n = B(period)
    a = env(x[:n], points)
    return x * ((1 - depth) + depth * np.tile(a, (len(x) // len(a) + 1, 1))[: len(x)])


def pump(x, period, depth):
    return gate(
        x,
        period,
        [
            (0, 0),
            (0.066, 0),
            (0.18, 0.08),
            (0.44, 0.73),
            (0.68, 1),
            (period - 0.012, 1),
            (period, 0),
        ],
        depth,
    )


def blur(x, d=0.5, wet=0.2):
    return echo(x, d, 1, wet)


def rollfilter(x, points, hz=800):
    dull = filt(x, hz)
    return dull + (x - dull) * env(x, points)


def shift_width(x, v):
    mid = x.mean(axis=1, keepdims=True)
    return mid + (x - mid) * v


# Percussive transients are all cut from the two recordings.
def onehit(x, d, expo, rel=0.018):
    cut = x[: B(d)].copy()
    cut *= np.exp(np.linspace(0, -expo, len(cut))).astype("float32")[:, None]
    return smooth(cut, 0.0005, rel)


@lru_cache(maxsize=1)
def kit():
    k = onehit(filt(ft(240, 1), 156, k=4), 0.82, 0.64)
    top = onehit(hi(ft(160, 1), 1700), 0.22, 4)
    k = shift_width(norm(k, -12), 0.07)
    k[: len(top)] += norm(top, -19)
    sn = onehit(hi(ft(144, 1), 175), 0.98, 2.75)
    sn = norm(sn, -15)
    a = onehit(filt(hi(ft(145, 1), 130), 430), 0.55, 2.5)
    sn[: len(a)] += norm(a, -18)
    sn = sn + 0.36 * space(sn, 0.50, 0.011, 700, 11000)
    hat = norm(onehit(hi(ft(228, 1), 9100), 0.48, 3.7), -21)
    return k, sn, hat


def rhythm(x, start, end, kick=0.6, snare=0.55, hat=0.36, half=False, ghost=True):
    k, sn, h = kit()
    period = 8 if half else 4
    for i in range(start, end, period):
        add(x, i, k, kick)
        if not half:
            add(x, i + 2, k, kick * 0.52)
        add(x, i + period * 0.5, sn, snare)
        if ghost and (i - start) // period % 2 == 1:
            add(x, i + period * 0.75, k, kick * 0.64)
        for j in range(period):
            add(x, i + j, h, hat * (0.38 if not j % 2 else 0.9), pan=0.28 * (-1) ** (j // 2))
            if j == period - 1 and i % 16 > 7:
                add(x, i + j + 0.5, h, hat * 0.5, pan=-0.36)


def streak(x, pos, src, bars, unit, g0, g1, le=0.75):
    for j in range(round(bars / unit)):
        u = j * unit / bars
        add(
            x,
            pos + j * unit,
            src[: B(unit * le)],
            g0 + u * (g1 - g0),
            0.0008,
            0.004,
            0.24 * np.sin(j * 1.6),
        )


def trade():
    # 48 bars, from the short vocal pickup at beat 224 to its original answer.
    x = empty(192)

    # A slower-feeling, lower-octave reading of the two buzzing riffs.
    def call(pos, src, b, cutoff=105, h=0.25):
        y = grow(ft(src, b / 2))
        v = hi(y, cutoff)
        y = v + 0.24 * (y - v)
        r = hi(ft(src, b), 3900)
        add(x, pos, y, 0.94)
        add(x, pos, r, h)

    call(0, 224, 12)
    call(16, 232, 8)
    call(24, 236, 4)
    call(32, 240, 12)
    call(48, 248, 8)
    # Tail the sampled bass into answers at the original pitch.
    for target, src, le in [(12, 608, 4), (28, 236, 4), (44, 620, 4), (56, 248, 8)]:
        add(x, target, ft(src, le), 0.89)
    for target, src, le in [(4, 164, 2), (20, 180, 2), (36, 164, 2), (52, 196, 2)]:
        a = hi(ft(src, le), 550)
        add(x, target, gate(a, 0.5, [(0, 0.35), (0.07, 1), (0.32, 1), (0.5, 0.35)]), 0.47)
    for start, stop in [(0, 12), (16, 28), (32, 44), (48, 56)]:
        rhythm(x, start, stop, 0.78, 0.55, 0.45)
    z = empty(64)
    for i in [7, 23, 39, 51]:
        add(z, i, hi(ft(186, 1), 700), 0.52, release=0.045, pan=(-1) ** (i // 8) * 0.3)
    add(x, 0, blur(z, 0.75, 0.45))
    # 16 bars. Exchange the high synth and the opening dance phrase on downbeats.
    for target, src, le in [
        (64, 608, 8),
        (72, 168, 8),
        (80, 624, 8),
        (88, 184, 8),
        (96, 192, 4),
        (100, 612, 4),
        (104, 200, 4),
        (108, 628, 4),
        (112, 172, 2),
        (114, 176, 2),
        (116, 608, 2),
        (118, 612, 2),
        (120, 184, 4),
    ]:
        add(x, target, ft(src, le), 0.99)
    # One bar of turntable-style repeats and a single unbroken vocal.
    streak(x, 124, ft(186, 2), 1, 0.5, 0.96, 0.94, 0.94)
    streak(x, 125, ft(186, 2), 1, 0.25, 0.92, 0.77, 0.86)
    add(x, 126, ft(190, 2), 0.95)
    # 16 bars. Start with the orchestra below a filter, bring the full drums back in.
    y = ft(480, 32)
    y = rollfilter(y, [(0, 0.4), (2, 0.12), (8, 0.18), (16, 0.65), (24, 1), (32, 1)], 1150)
    y = pump(y, 2, 0.44)
    add(x, 128, y, 0.78)
    rhythm(x, 128, 144, 0.61, 0.48, 0.35, True)
    rhythm(x, 144, 160, 0.63, 0.42, 0.26)
    add(x, 160, ft(512, 12), 0.94)
    add(x, 172, ft(140, 4), 0.94)
    add(x, 176, ft(208, 8), 0.95)
    v = ft(406, 10)
    add(x, 182, vol(v, [(0, 0), (1, 0.72), (2, 1), (10, 0.98)]))
    turn = empty(8)
    add(turn, 0, ft(216, 2), 0.98)
    streak(turn, 2, ft(218, 1), 2, 0.5, 0.94, 0.90, 0.93)
    streak(turn, 4, ft(218, 1), 2, 0.25, 0.9, 0.87, 0.88)
    streak(turn, 6, ft(218, 1), 1, 0.125, 0.88, 0.79, 0.85)
    add(x, 184, vol(turn, [(0, 0.61), (5, 0.57), (7, 0.20), (8, 0)]))
    for j in (12, 44, 64, 80, 100, 108, 116, 118):
        # carry a little of the high synth out of the break
        q = j + (8 if j in (64, 80) else (2 if j in (116, 118) else 4))
        z = hi(cut(x, q - 0.75, 0.75), 600)
        add(x, q, z, 0.31, release=0.14, pan=(-1) ** (j // 8) * 0.35)
    return x


def tide_turn():
    # A staggered pair of the clean string phrase and the trumpet-like answer.
    m = empty(64)
    lead = ft(416, 32)
    high = ft(544, 64)
    low = ot(32, 64)
    body = ft(448, 32)
    response = empty(64)

    def hit(pos, source, offset, length, atten):
        q = cut(source, offset, length)
        add(response, pos, hi(q, 270), atten, attack=0.004, release=0.026)

    for base in (0, 16):
        hit(base, lead, base, 4, 0.89)
        hit(base + 4, body, base + 4, 4, 0.84)
        hit(base + 8, lead, base + 8, 4, 0.88)
        hit(base + 12, low, base + 12, 4, 0.89)
    for base in (32, 48):
        hit(base, lead, base - 32, 2, 0.82)
        hit(base + 2, high, base + 2, 2, 0.70)
        hit(base + 4, body, base - 28, 4, 0.84)
        hit(base + 8, low, base + 8, 2, 0.86)
        hit(base + 10, lead, base - 22, 2, 0.84)
        hit(base + 12, body, base - 20, 4, 0.82)
    m += echo(response, 0.75, 1, 0.155, 0.36)
    m += space(response, 1.22, 0.016, 1100, 6800) * 0.12
    body2 = np.concatenate((body, body))
    m += filt(body2, 285) * 0.93
    m += hi(low, 580) * 0.31
    m += gate(hi(body2, 9000), 0.5, [(0, 0.1), (0.12, 1), (0.3, 0.86), (0.44, 0.1)], 0.75) * 0.44
    k, sn, h = kit()
    for j in range(0, 64, 2):
        add(m, j, hi(k, 175), 0.42)
        add(m, j + 1, sn, 0.35)
        add(m, j + 0.5, h, 0.25, pan=0.3)
        add(m, j + 1.5, h, 0.25, pan=-0.3)
    for j in (8, 24, 40):
        z = cut(m, j, 2).copy()
        add(m, j - 1.5, hi(z[::-1], 2100), 0.35, attack=0.16, release=0.13)
    for j in (15, 31, 47):
        zz = cut(m, j, 0.25).copy()
        streak(m, j + 0.5, zz, 0.5, 0.25, 0.6, 0.55, 0.7)
    add(
        m,
        0,
        vol(
            hi(body2, 320),
            [(0, 0.26), (4, 0.04), (16, 0.06), (32, 0.14), (40, 0.06), (60, 0.11), (63, 0)],
        ),
    )
    return m


def drift():
    z = empty(192)
    # Water, the first chord of the break and a long piano decay.
    waves = F[S(2.1) : S(14.26)]
    wavebus = empty(116)
    for i in range(3):
        add(wavebus, i * 37, waves[:, :: (-1) ** i], 0.93, 0.65, 1.2)
    add(z, 0, vol(wavebus, [(0, 0.36), (12, 1.22), (40, 1.33), (64, 1), (116, 0)]))
    splash = empty(32)
    add(splash, 0, ft(384, 4), 0.85, 0.0003, 0.75)
    splash = rollfilter(splash, [(0, 1), (0.2, 1), (1, 0.3), (3, 0)], 1400)
    add(z, 0, splash + 0.76 * space(splash, 6, 0.035, 270, 8200))
    # Draw out the water-piano motif and carry the resonance between strikes.
    p = wide("piano")
    p = rollfilter(p, [(0, 0.28), (10, 0.56), (32, 0.9), (60, 1)], 4800)
    add(z, 0, p, 1.04, 0.003, 0.018)
    lead = empty(82)
    add(lead, 0, p)
    add(z, 0, space(lead, 5.8, 0.058, 245, 7100), 0.36)
    add(z, 0, echo(lead, 1.5, 0, 0.18, 0.6))
    bass = hi(filt(grow(ot(0, 32)), 285), 34)
    add(
        z,
        0,
        vol(norm(bass, -22), [(0, 0.3), (20, 0.65), (32, 0.72), (50, 0.61), (63, 0.49)]),
        release=0.24,
    )
    # Long reverse reflections before the second statement.
    wash = space(lead[::-1], 4.8, 0.075, 490, 6300)[::-1]
    add(z, 0, vol(wash, [(0, 0), (18, 0.22), (28, 0.62), (32, 0.15), (52, 0.36), (62, 0.12)]))
    bell = hi(F[S(41.62) : S(42.28)], 1680)
    sparks = empty(88)
    for i, b in enumerate([11, 27, 43, 51, 59, 61]):
        add(sparks, b, norm(bell, -33), 0.98, 0.065, 0.17, (-1) ** i * 0.55)
    add(z, 0, echo(sparks, 1.5, 1, 0.56, 0.51) + 0.4 * space(sparks, 3.7))
    ac = wide("acoustic")
    st = wide("strings")
    # A shadow of the rising phrase anticipates the percussion.
    w = space(np.pad(ac[: B(6)], ((0, B(12)), (0, 0))), 4.3, 0.024, 240, 6900)
    add(z, 48, vol(w[::-1], [(0, 0), (10, 0.28), (16, 0.57), (18, 0)]))
    # The alternate and orchestral readings share the same progression.
    a = hi(ac, 38)
    top = rollfilter(a, [(0, 0.68), (32, 1), (64, 0.95), (120, 0.76)], 4400)
    add(
        z,
        64,
        vol(
            top,
            [(0, 0.96), (40, 1), (63, 0.98), (72, 0.65), (96, 0.55), (120, 0.33), (128, 0.20)],
        ),
    )
    add(z, 64, echo(a, 1.5, 0, 0.17, 0.52))
    add(z, 64, space(a, 3.2, 0.039, 440, 6700), 0.16)
    st = rollfilter(
        st,
        [(0, 0.02), (24, 0.08), (48, 0.16), (61, 0.39), (64, 0.93), (88, 0.97), (112, 1)],
        1020,
    )
    st = vol(
        st,
        [
            (0, 0),
            (17, 0.05),
            (28, 0.18),
            (52, 0.28),
            (63, 0.46),
            (64, 0.75),
            (96, 0.86),
            (116, 0.89),
            (128, 0.91),
        ],
    )
    add(z, 64, pump(st, 4, 0.25))
    add(z, 64, space(st, 2.75, 0.035, 530, 5600), 0.15)
    low = hi(filt(grow(ot(32, 64)), 145), 31)
    add(
        z, 64, vol(norm(low, -21.7), [(0, 0.19), (24, 0.35), (61, 0.62), (72, 0.52), (122, 0.32)])
    )
    # Tempo stays on the 215 grid while the drum accents move closer together.
    k, sn, h = kit()
    for j in range(32, 64, 8):
        add(z, j, filt(k, 125), 0.15 + (j - 32) * 0.0045)
        add(z, j + 1.5, filt(k, 125), 0.06 + (j - 32) * 0.002)
    rhythm(z, 80, 96, 0.24, 0.12, 0.07, True, False)
    rhythm(z, 96, 128, 0.38, 0.20, 0.13, True)
    rhythm(z, 128, 160, 0.61, 0.37, 0.24, True)
    rhythm(z, 160, 184, 0.60, 0.34, 0.28)
    streak(z, 184, sn, 4, 1, 0.24, 0.41)
    streak(z, 188, sn, 2, 0.5, 0.30, 0.40)
    streak(z, 190, sn, 1.5, 0.25, 0.32, 0.45)
    add(z, 190, hi(ft(414, 2)[::-1], 750), 0.16, 0.128, 0.025)
    return z


def chorus():
    z = empty(160)
    # A full-speed string reprise over the faster pulse.
    main = ot(32, 64)
    add(z, 0, pump(hi(main, 56), 2, 0.36), 0.92)
    add(z, 0, hi(rt(32, 64), 850), 0.21)
    add(z, 0, hi(ft(448, 32), 11000), 0.25)
    rhythm(z, 0, 32, 0.71, 0.45, 0.36)
    rhythm(z, 32, 60, 0.71, 0.43, 0.33)
    k, sn, h = kit()
    for j in range(0, 60, 2):
        add(z, j + 1, k, 0.23 if j < 32 else 0.43)
    layer = vol(ft(448, 32), [(0, 0.18), (6, 0.30), (16, 0.40), (24, 0.49), (30, 0.13)])
    add(z, 32, hi(layer, 150), 0.76)
    z[: B(64)] = vol(z[: B(64)], [(0, 1.055), (27, 1.045), (35, 0.992), (53, 0.918), (63, 1)])
    streak(z, 60, sn, 2, 0.5, 0.34, 0.55)
    streak(z, 62, sn, 1.75, 0.25, 0.38, 0.54)
    # A melodic answer above the opening dance phrase, then the strings in shorter cuts.
    opening = ft(96, 32)

    def reprise(pos, thin=False):
        lead = (
            rollfilter(opening, [(0, 1), (15, 0.76), (23, 0.52), (28, 0.3), (32, 0.12)], 1350)
            if thin
            else opening
        )
        add(z, pos, lead, 0.96)
        chime = hi(ot(0, 32), 500)
        add(z, pos, echo(chime, 1.5, 1, 0.26), 0.76)
        add(z, pos, hi(ft(448, 32), 9300), 0.19)

    add(z, 64, tide_turn(), 0.95)
    reprise(128, True)
    z[B(148) :] = vol(z[B(148) :], [(0, 1), (6, 0.94), (9, 0.74), (10, 0.35), (11, 0.0)])
    add(z, 156, vol(ft(380, 4), [(0, 0), (1, 0.38), (2, 0.94), (3, 1)]))
    return z


def make():
    x = drift()
    y = chorus()
    return np.concatenate((x, y))


def maxblocks(x, block=48):
    # Stereo linked oversampled envelope. Use 1 ms control intervals.
    stack = []
    chunk = 2 * s
    for i in range(0, len(x), chunk):
        j = min(len(x), i + chunk)
        a, b = max(i - 64, 0), min(j + 64, len(x))
        dense = signal.resample_poly(x[a:b], 4, 1, axis=0, window=("kaiser", 9.0))[
            (i - a) * 4 : (j - a) * 4
        ]
        if len(dense) % (4 * block):
            dense = np.pad(dense, ((0, 4 * block - len(dense) % (4 * block)), (0, 0)))
        stack.append(np.max(np.abs(dense).reshape(-1, 8 * block), axis=1))
    return np.concatenate(stack)


def finish(x, label):
    peaks = maxblocks(x)
    need = np.maximum(20 * np.log10(np.maximum(peaks, 1e-6)) + 1.22, 0.0)
    reduction = ndimage.maximum_filter1d(need, 7, origin=0, mode="nearest")
    for i in range(1, len(reduction)):
        reduction[i] = max(reduction[i], reduction[i - 1] * 0.948)
    reduction = ndimage.uniform_filter1d(reduction, 5, mode="nearest")
    print(
        label,
        "gain reduction in dB, avg %.3f, p99 %.3f, highest %.3f"
        % (reduction.mean(), np.quantile(reduction, 0.99), reduction.max()),
    )
    gains = 10.0 ** (-reduction / 20)
    line = np.interp(np.arange(len(x)), np.arange(len(gains)) * 48 + 23.5, gains).astype(
        np.float32
    )
    return x * line[:, None]


def arrange():
    a = trade()
    a[: B(64)] *= 1.025
    a = finish(a, "dance")
    b = make()
    b = finish(b, "piano")
    i = I(224)
    j = I(384)
    print("inserts", i / s, (i + len(a)) / s, (j + len(a)) / s, (j + len(a) + len(b)) / s)
    print("lengths", len(a), len(b), B(544), len(a) + len(b))
    # Both recordings share the final sweep before F’s piano break.
    # Hand it back early so its piano attack and final section stay bit-identical.
    end = S(0.14)
    u = ease(end - S(0.055))
    b[-end : -S(0.055)] = b[-end : -S(0.055)] * (1 - u) + F[j - end : j - S(0.055)] * u
    b[-S(0.055) :] = F[j - S(0.055) : j]
    y = np.concatenate((F[:i], a, F[i:j], b, F[j:]))
    for q in (i, i + len(a), j + len(a)):
        y[q - S(0.0015) : q] *= ease(S(0.0015))[::-1]
        y[q : q + S(0.00055)] *= ease(S(0.00055))
    # Dither the edited regions only. Keep all untouched frames as read.
    rng = np.random.default_rng(711)
    scale = 2**23
    for p, q in [
        (i - S(0.0015), i + len(a) + S(0.00055)),
        (j + len(a) - S(0.0015), j + len(a) + len(b) - S(0.055)),
    ]:
        for a0 in range(p, q, s):
            buf = y[a0 : min(a0 + s, q)]
            val = buf.astype(float) * scale
            val += rng.random(buf.shape) - rng.random(buf.shape)
            buf[:] = np.rint(val) / scale
    return y


def prepare(tmp):
    global s, F, O, tones
    F, s = sf.read(base / "LORELEI - F - Full arrangement.wav", dtype="float32")
    source = base.parent / "Rapids" / "Source" / "LORELEI.mp3"
    subprocess.run(
        [
            "ffmpeg",
            "-nostdin",
            "-v",
            "error",
            "-i",
            str(source),
            "-map",
            "0:a:0",
            "-vn",
            "-ar",
            "48000",
            "-ac",
            "2",
            "-c:a",
            "pcm_f32le",
            str(tmp / "original.wav"),
        ],
        check=True,
    )
    O, rate = sf.read(tmp / "original.wav", dtype="float32")
    if rate != s or s != 48000 or len(F) != 10695732 or len(O) != 9915107:
        raise ValueError("Expected the 48 kHz version F and the original Rapids source.")
    O *= 10 ** (-4.35 / 20.0)
    tones = {}
    for name, a in [("piano", ot(0, 32)), ("strings", ot(32, 64)), ("acoustic", rt(32, 64))]:
        src = tmp / (name + ".wav")
        dst = tmp / ("wide-" + name + ".wav")
        sf.write(src, a, s, "FLOAT")
        subprocess.run(
            ["rubberband", "-q", "-3", "--centre-focus", "-t", "2", str(src), str(dst)],
            check=True,
        )
        tones[name] = sf.read(dst, dtype="float32")[0]


def render(target):
    player = target.with_suffix(".m4a")
    if target.suffix.lower() != ".wav" or target.exists() or player.exists():
        raise FileExistsError("Choose an unused .wav name for both exports.")
    with tempfile.TemporaryDirectory(prefix="lorelei-") as folder:
        temp = Path(folder)
        prepare(temp)
        result = arrange()
        assert np.max(np.abs(result)) < 1 and np.isfinite(result).all()
        sf.write(target, result, s, subtype="PCM_24")
        times = [
            (0, "Opening"),
            (I(96), "First drop"),
            (I(224), "Half-time bass"),
            (I(224) + B(192), "Return to the first drop"),
            (I(384) + B(192), "Water and piano"),
            (I(384) + B(320), "Strings"),
            (I(384) + B(384), "Full tempo"),
            (I(384) + B(544), "Piano break"),
            (I(544) + B(544), "Melodic drop"),
            (I(656) + B(544), "Final drop"),
            (len(result), "End"),
        ]
        meta = temp / "cues.txt"
        with meta.open("w", encoding="utf-8") as f:
            print(";FFMETADATA1", file=f)
            print("title=LORELEI - G - Long version", file=f)
            print("album=LORELEI PV", file=f)
            for (start, title), (end, _) in zip(times, times[1:]):
                print(
                    "[CHAPTER]",
                    "TIMEBASE=1/48000",
                    "START=" + str(start),
                    "END=" + str(end),
                    "title=" + title,
                    sep=chr(10),
                    file=f,
                )
        subprocess.run(
            [
                "ffmpeg",
                "-nostdin",
                "-n",
                "-v",
                "error",
                "-i",
                str(target),
                "-f",
                "ffmetadata",
                "-i",
                str(meta),
                "-map",
                "0:a:0",
                "-map_metadata",
                "1",
                "-map_chapters",
                "1",
                "-c:a",
                "aac",
                "-b:a",
                "320k",
                "-movflags",
                "+faststart",
                str(player),
            ],
            check=True,
        )


if __name__ == "__main__":
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument(
        "output", nargs="?", type=Path, default=base / "LORELEI - G - Long version.wav"
    )
    render(args.parse_args().output)
