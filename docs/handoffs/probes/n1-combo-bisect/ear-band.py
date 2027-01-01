# N1 scratch: 4-16 kHz on the ear clips (float32 stereo 48 kHz, change at 0.5 s). Per clip: the loudest 40 ms power from
# the change to +0.1 s over the mean power of the 0.4 s before (dB); and the mean power of the half second after in dB
# over the same 0.4 s before. Median of the clips of a point.
# usage: python3 ear-band.py <B>/ear <point> ...
import sys, glob, numpy as np
def one(p):
    x = np.fromfile(p, np.float32).reshape(-1, 2).T.astype(float); n = x.shape[1]
    F = np.fft.rfft(x, axis=1); f = np.fft.rfftfreq(n, 1 / 48000); F[:, (f < 4000) | (f > 16000)] = 0
    y = (np.fft.irfft(F, n, axis=1) ** 2).sum(0); r = 48000
    before = y[int(0.1 * r):int(0.5 * r)].mean()
    w = int(0.04 * r); c = np.concatenate([[0], np.cumsum(y)]); m = (c[w:] - c[:-w]) / w
    loud = m[int(0.5 * r):int(0.6 * r)].max(); after = y[int(0.5 * r):int(1.0 * r)].mean()
    return 10 * np.log10(loud / before), 10 * np.log10(after / before), 10 * np.log10(after)
for pt in sys.argv[2:]:
    v = np.array([one(p) for p in sorted(glob.glob(f'{sys.argv[1]}/{pt}_*.raw'))])
    print(f'{pt}: n {len(v)} | shift loudest 40 ms over the 0.4 s before {np.median(v[:,0]):+.1f} dB | half second after over before {np.median(v[:,1]):+.1f} dB | half second after, abs {np.median(v[:,2]):+.1f} dB')
