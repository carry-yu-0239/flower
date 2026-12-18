from struct import unpack,pack
def optional(name):
 with open(name,'r+b') as f:
  def boxes(l,r):
   while l+8<=r:
    f.seek(l)
    size,tag=unpack('>I4s',f.read(8))
    assert size>=8 and l+size<=r
    yield tag,l+8,l+size
    l+=size
  def child(l,r,type):
   return next(((i,j) for k,i,j in boxes(l,r) if k==type),None)
  end=f.seek(0,2)
  moov=child(0,end,b'moov')
  for tag,start,stop in boxes(*moov):
   if tag!=b'trak':continue
   mdia=child(start,stop,b'mdia')
   h=child(*mdia,b'hdlr')
   f.seek(h[0]+8)
   kind=f.read(4)
   if kind not in [b'text',b'sbtl',b'subt']:continue
   tk,_=child(start,stop,b'tkhd')
   f.seek(tk)
   flags=unpack('>I',f.read(4))[0]
   print('Closed captions',kind,flags)
   f.seek(tk)
   f.write(pack('>I',flags & ~1))
