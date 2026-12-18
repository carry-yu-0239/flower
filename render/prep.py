from scipy.io import wavfile
from scipy import ndimage as nd
import numpy as np
sr,y=wavfile.read('mono.wav')
n=1600
s=np.abs(np.fft.rfft(np.lib.stride_tricks.sliding_window_view(np.pad(y.astype('f')/32768,(n//2,n)),n)[::160]*np.hanning(n)))
a=[]
for l,r in [(2,12),(12,200),(250,740)]:
 z=np.sqrt((s[:,l:r]**2).mean(1))
 a.append(np.clip(nd.gaussian_filter1d(nd.maximum_filter1d(z,5,origin=1),3)/np.percentile(z,97),0,1.25))
f=np.maximum(np.diff(np.log(.65+s),axis=0,prepend=0),0).mean(1)
a.append(np.clip(nd.gaussian_filter1d(nd.maximum_filter1d(f,6,origin=2),2)/np.percentile(f,96),0,1.5))
np.stack(a,1).astype('f').tofile('amp')
np.random.seed(376)
N=2048
def noise(k):
 p=np.random.randn(k,k)
 return nd.zoom(p,N/k,order=1 if k>=256 else 3,grid_mode=True,mode='grid-wrap')
def fract(k,d):
 t=sum(noise(2**i)*d**(i-k) for i in range(k,12))
 return t/t.std()
u,v=np.indices((N,N))
def distort(k,d,z):
 t=fract(k,d)
 return nd.map_coordinates(t,[u+fract(k+1,.63)*z,v+fract(k+1,.63)*z],order=1,mode='grid-wrap')
t=distort(2,.72,53)
g=distort(3,.68,23)
np.stack((t,g),2).astype('f').tofile('tex')
