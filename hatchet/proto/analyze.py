import numpy as np, wave, sys
w=wave.open(sys.argv[1]); sr=w.getframerate(); x=np.frombuffer(w.readframes(w.getnframes()),dtype=np.int16).astype(float)/32768
notes=[int(a) for a in sys.argv[2:]]
seg=int(sr*2.0)
for i,n in enumerate(notes):
    s=x[i*seg:(i+1)*seg]
    a=s[int(.15*sr):int(1.2*sr)]
    f0=440*2**((n-69)/12)
    # autocorrelation pitch, refined parabolic
    a=a-a.mean(); N=len(a)
    F=np.fft.rfft(a*np.hanning(N), 1<<19); ac=np.fft.irfft(abs(F)**2)
    lo=int(sr/(f0*1.12)); hi=int(sr/(f0/1.12))+2
    k=lo+np.argmax(ac[lo:hi]); y0,y1,y2=ac[k-1],ac[k],ac[k+1]; k=k+0.5*(y0-y2)/(y0-2*y1+y2)
    f=sr/k; cents=1200*np.log2(f/f0)
    def rms(t0,t1): q=s[int(t0*sr):int(t1*sr)]; return 20*np.log10(np.sqrt((q**2).mean())+1e-9)
    e1,e2=rms(.2,.4),rms(1.3,1.5)
    # spectral centroid of sustained part
    sp=abs(np.fft.rfft(a*np.hanning(N))); fr=np.fft.rfftfreq(N,1/sr); cen=(sp*fr).sum()/sp.sum()
    print(f"note {n:3d} target {f0:7.1f} Hz  got {f:7.1f}  {cents:+6.1f} c  peak {abs(s).max():.3f}  rms@0.3s {e1:6.1f} dB  decay {(e2-e1)/1.1:6.1f} dB/s  centroid {cen:6.0f} Hz  rel.tail {rms(1.9,2.0):6.1f} dB")
