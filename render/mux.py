from pathlib import Path
import sys,json,subprocess as sp
P=Path
starts=[0,845,1690,2533,3140,3741,4410,5060,5692,6435,7178,7517]
prefix=sys.argv[1]
target={'high':'小镇里的花-1080p.mp4','small':'小镇里的花-720p.mp4','part':'小镇里的花-高码率.mp4','test':'test.mp4'}[prefix]
resolution={'small':720}.get(prefix,1080)
def media(path):
 return json.loads(sp.check_output(['ffprobe','-loglevel','error','-of','json','-show_format','-show_streams',path]))
chunks=[]
for a,b in zip(starts,starts[1:]):
 name=f'{prefix}{a}.mp4'
 if prefix=='test':
  name='high0.mp4'
 else:
  info=media(name)['streams'][0]
  assert info['r_frame_rate']=='24/1' and int(info['nb_frames'])==b-a and info['height']==resolution,info
 chunks.append(f"file '{name}'\nduration {(b-a)/24:.9f}\n")
 if prefix=='test':break
P(prefix+'.list').write_text(''.join(chunks))
name='../'+target if prefix!='test' else 'test.mp4'
cmd=['ffmpeg','-hide_banner','-loglevel','warning','-nostdin','-y','-f','concat','-safe','0','-i',prefix+'.list','-i','song.m4a','-i','../小镇里的花.srt','-map','0:v:0','-map','1:a:0','-map','2:s:0','-map_metadata','-1','-c:v','copy','-bsf:v','h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1','-c:a','copy','-c:s','mov_text','-metadata','title=小镇里的花 · 花冠','-metadata','artist=华晨宇','-metadata:s:a:0','language=zho','-metadata:s:a:0','handler_name=小镇里的花 · 华晨宇日出演唱会特辑','-metadata:s:s:0','language=zho','-metadata:s:s:0','handler_name=简体中文歌词','-disposition:s:0','0','-video_track_timescale','12288','-movflags','+faststart']
if prefix=='test':cmd+=['-t','35.2']
sp.run(cmd+[name],check=True)
import subtitle
subtitle.optional(name)
info=media(name)
for stream in info['streams']:
 print(name,stream['codec_name'],stream['duration'],stream.get('nb_frames'),stream['disposition']['default'],stream.get('color_space'),stream.get('color_transfer'))
print(info['format']['size'])
if prefix!='test':
 v,a,s=info['streams']
 assert int(v['nb_frames'])==7517 and abs(float(v['duration'])-float(a['duration']))<1/24
 assert v['r_frame_rate']=='24/1' and s['codec_name']=='mov_text' and a['channels']==2
 q=sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=pts','-of','csv=p=0',name])
 pts=sorted(int(t) for t in q.splitlines())
 assert pts==[i*512 for i in range(7517)],[(i,t) for i,t in enumerate(pts) if t!=i*512][:10]
 print('Verified 7517 continuous video timestamps')
