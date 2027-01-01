import sys,struct,numpy as np
d=open(sys.argv[1],'rb').read(); i=12
while i<len(d):
    t,l=d[i:i+4],struct.unpack('<I',d[i+4:i+8])[0]
    if t==b'fmt ': f,ch,r=struct.unpack('<HHI',d[i+8:i+16]); bits=struct.unpack('<H',d[i+22:i+24])[0]
    if t==b'data': x=np.frombuffer(d[i+8:i+8+l],dtype=np.float32 if f==3 else np.int16).reshape(-1,ch); break
    i+=8+l+(l&1)
m=np.abs(x).max(1); k=r//100; e=m[:len(m)//k*k].reshape(-1,k).max(1)
print('fmt',f,bits,'rate',r,'seconds %.1f'%(len(m)/r),'peak %.3f'%m.max(),'finite',np.isfinite(x).all())
q=e<3e-5; i=0; tot=0
while i<len(q):
    if q[i]:
        j=i
        while j<len(q) and q[j]: j+=1
        if j-i>=5: print('silent %6.2f to %6.2f: %.2f s'%(i*.01,j*.01,(j-i)*.01))
        i=j
    else: i+=1
